"""Convert depth-below-surface points to absolute physical z coordinates.

This standalone tool only needs the grid description and a list of points.
Each input line contains ``x depth`` (whitespace or comma separated); the
corresponding output line contains ``x z`` with ``z`` converted from depth
below the grid's top surface to the absolute physical z using the same FP32
algorithm as the solver.  Input defaults to stdin and output defaults to
stdout; optional positional input and ``-o`` output files can be used.
Converted physical points are checked against the grid domain and the tool
fails with an error listing any point outside the grid.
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
    """Load a grid description from a full config or a grid-only JSON file."""
    raw = _load_json(path)
    if not isinstance(raw, dict):
        raise ValueError(f"{path}: expected a JSON object")
    section = raw["grid"] if isinstance(raw.get("grid"), dict) else raw
    return parse_grid(section)


def _build_grid(grid_cfg) -> grid_mod.Grid:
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
    xs = grid.x[grid.nk2, grid.ni1:grid.ni2 + 1]
    zs = grid.z[grid.nk2, grid.ni1:grid.ni2 + 1]
    return xs, zs, float(grid.xmin), float(grid.xmax)


def _fmt_f32(value: float) -> str:
    return format(float(f32(value)), ".9g")


def convert_points_text(grid_path: str, text: str) -> str:
    """Convert ``x depth`` lines to ``x z`` physical-coordinate lines."""
    grid_cfg = load_grid_config(grid_path)
    grid = _build_grid(grid_cfg)
    xs, zs, xmin, xmax = _surface_row(grid)
    out = []
    outside = []
    for line_no, raw_line in enumerate(text.splitlines(), 1):
        line = raw_line.strip()
        if not line or line.startswith("#"):
            continue
        tokens = line.replace(",", " ").split()
        if len(tokens) != 2:
            raise ValueError(
                f"points line {line_no}: expected 'x depth', got {raw_line!r}"
            )
        try:
            x = float(tokens[0])
            depth = float(tokens[1])
        except ValueError as exc:
            raise ValueError(
                f"points line {line_no}: expected numeric x and depth"
            ) from exc
        z = grid_mod.depth_to_axis_values(xs, zs, xmin, xmax, x, depth)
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


def _open_output(path: Optional[str]) -> Tuple[TextIO, bool]:
    if path is None or path == "-":
        return sys.stdout, False
    return open(path, "w", encoding="utf-8"), True


def _build_parser() -> argparse.ArgumentParser:
    parser = argparse.ArgumentParser(
        prog="cgfd2d-prepare-physical-coordinates",
        description=(
            "Convert points given as 'x depth' (depth below the grid top "
            "surface) to absolute physical coordinates 'x z'."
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
        "points", nargs="?", default="-",
        help=(
            "input points file with one 'x depth' pair per line; omit or use "
            "'-' to read stdin"
        ),
    )
    parser.add_argument(
        "-o", "--output", default="-",
        help="output file for 'x z' lines; omit or use '-' to write stdout",
    )
    return parser


def main(argv: Optional[Sequence[str]] = None) -> int:
    parser = _build_parser()
    args = parser.parse_args(argv)
    in_fp = None
    out_fp = None
    close_in = False
    close_out = False
    try:
        in_fp, close_in = _open_input(args.points)
        text = in_fp.read()
        out_text = convert_points_text(args.grid, text)
        out_fp, close_out = _open_output(args.output)
        out_fp.write(out_text)
    except Exception as exc:
        print(f"cgfd2d-prepare-physical-coordinates: error: {exc}", file=sys.stderr)
        return 1
    finally:
        if close_in and in_fp is not None:
            in_fp.close()
        if close_out and out_fp is not None:
            out_fp.close()
    return 0


if __name__ == "__main__":
    sys.exit(main())
