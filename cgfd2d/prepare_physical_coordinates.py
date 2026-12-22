"""Convert or validate physical grid points from one points file.

Purpose
-------
This standalone preprocessing tool accepts:

* one grid description (``--grid``), either a full simulation configuration
  JSON with a ``grid`` section or a grid-only JSON object;
* one points file (optional positional argument, or stdin) whose lines
  contain ``x z`` pairs;
* one ``--z-type {depth,physical}`` flag that says how the input ``z`` column
  must be interpreted:

  - ``depth``: ``z`` is depth below the grid top surface; it is converted to
    the absolute physical z using the same FP32 surface-row algorithm as the
    solver (``grid.depth_to_axis_values``);
  - ``physical``: ``z`` is already an absolute physical z coordinate and is
    kept unchanged.

For every point, after resolving the physical ``(x, z)`` coordinate, the
tool checks whether that physical point lies inside the grid domain (using
``grid.coord_to_local_index`` on the complete grid).  If any point is
outside the grid, the tool fails with an error listing the offending input
line numbers and physical coordinates.  Otherwise it writes one line
``x z`` per valid point to stdout, with FP32-precision ``z`` values.

Input format: one ``x z`` pair per non-empty line (whitespace or comma
separated; lines starting with ``#`` are comments).  Omitting the points
argument or passing ``-`` reads stdin.  Grid-index points and source/station
JSON files are intentionally not handled by this tool; it only processes
physical point coordinates.
"""

from __future__ import annotations

import argparse
import json
import sys
from typing import Any, Optional, Sequence, TextIO, Tuple

from . import grid as grid_mod
from .config.sections import parse_grid
from .io import netcdf as io_netcdf
from .numeric import f32


def _load_json(path: str) -> Any:
    try:
        with open(path, "r", encoding="utf-8") as f:
            return json.load(f)
    except FileNotFoundError as exc:
        raise FileNotFoundError(f"file not found: {path}") from exc
    except json.JSONDecodeError as exc:
        raise ValueError(
            f"invalid JSON in {path} (line {exc.lineno}, column {exc.colno}): "
            f"{exc.msg}"
        ) from exc
    except OSError as exc:
        raise OSError(f"cannot read {path}: {exc}") from exc


def load_grid_config(path: str):
    """Read the grid section used to build the surface coordinates."""
    raw = _load_json(path)
    if not isinstance(raw, dict):
        raise ValueError(f"{path}: expected a JSON object")
    section = raw["grid"] if isinstance(raw.get("grid"), dict) else raw
    return parse_grid(section)


def _build_grid(grid_cfg) -> grid_mod.Grid:
    # Build the full grid only for surface interpolation and domain checks.
    ni, nk = grid_cfg.shape
    if grid_cfg.type == "cartesian":
        dx, dz = grid_cfg.spacing
        x0, z0 = grid_cfg.origin
        return grid_mod.generate_cartesian(ni, nk, dx, dz, x0, z0)
    x, z = io_netcdf.read_coord_file(grid_cfg.directory)
    if x.shape != (nk, ni) or z.shape != (nk, ni):
        raise ValueError(
            f"Imported coord shape {tuple(x.shape)}/{tuple(z.shape)} does not "
            f"match grid (nk, ni)=({nk}, {ni})"
        )
    return grid_mod.import_coords(ni, nk, x, z)


def _surface_row(grid: grid_mod.Grid) -> Tuple[Any, Any, float, float]:
    # Top interior row: x coordinates and surface elevations z(x), plus the
    # bounds used by the existing depth-to-axis interpolation routine.
    xs = grid.x[grid.nk2, grid.ni1:grid.ni2 + 1]
    zs = grid.z[grid.nk2, grid.ni1:grid.ni2 + 1]
    return xs, zs, float(grid.xmin), float(grid.xmax)


def _fmt_f32(value: float) -> str:
    return format(float(f32(value)), ".9g")


def prepare_points_text(grid_path: str, text: str, z_type: str) -> str:
    """Resolve input ``x z`` lines to physical coordinates and validate them.

    ``z_type == 'depth'`` converts z from depth-below-surface to absolute
    physical z; ``z_type == 'physical'`` keeps z unchanged.  Every resolved
    physical point is then checked to be inside the grid domain.  Returns
    the physical ``x z`` output text or raises ValueError listing all points
    outside the grid.
    """
    if z_type not in ("depth", "physical"):
        raise ValueError("z_type must be 'depth' or 'physical'")
    grid_cfg = load_grid_config(grid_path)
    grid = _build_grid(grid_cfg)
    xs, zs, xmin, xmax = _surface_row(grid)
    out = []
    outside = []
    # Parse one point per line; blank lines and # comments are ignored.
    for line_no, raw_line in enumerate(text.splitlines(), 1):
        line = raw_line.strip()
        if not line or line.startswith("#"):
            continue
        tokens = line.replace(",", " ").split()
        if len(tokens) != 2:
            raise ValueError(
                f"points line {line_no}: expected 'x z', got {raw_line!r}"
            )
        try:
            x = float(tokens[0])
            zin = float(tokens[1])
        except ValueError as exc:
            raise ValueError(
                f"points line {line_no}: expected numeric x and z"
            ) from exc
        # Resolve physical z according to the explicit z_type switch.
        if z_type == "depth":
            z = grid_mod.depth_to_axis_values(
                xs, zs, xmin, xmax, x, zin
            )
        else:
            z = zin
        # Check the physical point against the grid domain; collect all
        # failures so the user sees every offending input line at once.
        inside, _, _, _, _ = grid_mod.coord_to_local_index(
            grid, x, z, local_claim=False
        )
        if not inside:
            outside.append(
                f"line {line_no}: ({_fmt_f32(x)}, {_fmt_f32(z)})"
            )
        out.append(f"{tokens[0]} {_fmt_f32(z)}")
    if outside:
        raise ValueError(
            "physical point(s) outside grid: " + "; ".join(outside)
        )
    return "\n".join(out) + ("\n" if out else "")


def _open_input(path: Optional[str]) -> Tuple[TextIO, bool]:
    if path is None or path == "-":
        return sys.stdin, False
    return open(path, "r", encoding="utf-8"), True


def _build_parser() -> argparse.ArgumentParser:
    parser = argparse.ArgumentParser(
        prog="cgfd2d-prepare-physical-coordinates",
        description=(
            "Convert or validate physical 'x z' points from one points "
            "file; --z-type selects whether the input z is depth below the "
            "grid top surface or already physical."
        ),
    )
    parser.add_argument(
        "--grid", required=True,
        help=(
            "JSON file containing the grid description: either a simulation "
            "config with a 'grid' section or a grid-only JSON object"
        ),
    )
    parser.add_argument(
        "--z-type", required=True, choices=("depth", "physical"),
        help=(
            "interpretation of the input z column: 'depth' below the grid "
            "top surface or already 'physical'"
        ),
    )
    parser.add_argument(
        "points", nargs="?", default="-",
        help=(
            "input points file with one 'x z' pair per line; omit or use "
            "'-' to read stdin"
        ),
    )
    return parser


def main(argv: Optional[Sequence[str]] = None) -> int:
    parser = _build_parser()
    args = parser.parse_args(argv)
    in_fp = None
    close_in = False
    try:
        # Read the single points input (file or stdin), process/validate,
        # and emit physical x z lines to stdout.
        in_fp, close_in = _open_input(args.points)
        text = in_fp.read()
        out_text = prepare_points_text(args.grid, text, args.z_type)
        sys.stdout.write(out_text)
    except Exception as exc:
        print(
            f"cgfd2d-prepare-physical-coordinates: error: {exc}",
            file=sys.stderr,
        )
        return 1
    finally:
        if close_in and in_fp is not None:
            in_fp.close()
    return 0


if __name__ == "__main__":
    sys.exit(main())
