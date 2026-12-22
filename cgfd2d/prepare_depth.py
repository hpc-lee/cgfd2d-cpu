"""Pre-convert station/source depth coordinates to absolute z coordinates.

This is a standalone preparation tool; it is independent of simulation and
MPI.  It needs only the grid description plus the source and station JSON
files.  For physical inputs with ``depth_from_surface: true``, each ``z``
value is replaced by the absolute physical z computed from the grid's top
surface row (the same FP32 algorithm used by the solver).  Output files keep
the input filenames in ``--output-dir`` and set ``depth_from_surface`` to
``false`` so the simulation reads absolute coordinates directly.
"""

from __future__ import annotations

import argparse
import copy
import json
import os
import sys
from types import SimpleNamespace
from typing import Any, Dict, Optional, Sequence, Tuple

from . import grid as grid_mod
from .config.sections import parse_grid
from .io import netcdf as io_netcdf
from .io import station as station_io
from .io import source as source_io
from .solver.depth import validate_depth_inputs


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


def _convert_z(xs, zs, xmin: float, xmax: float, x: float,
               depth: float) -> float:
    return grid_mod.depth_to_axis_values(
        xs, zs, xmin, xmax, float(x), float(depth)
    )


def _output_path(output_dir: str, input_path: str) -> str:
    return os.path.join(output_dir, os.path.basename(input_path))


def prepare_depth_files(grid_path: str, source_path: Optional[str],
                        station_path: Optional[str],
                        output_dir: str) -> Dict[str, int]:
    """Convert depth-bearing source/station files into absolute-coordinate files."""
    if not source_path and not station_path:
        raise ValueError("at least one of --source or --station is required")
    grid_cfg = load_grid_config(grid_path)
    grid = _build_grid(grid_cfg)
    xs, zs, xmin, xmax = _surface_row(grid)

    src_cfg = (
        source_io.parse_source_file(source_path) if source_path else None
    )
    stations = (
        station_io.parse_station_file(station_path) if station_path else []
    )
    if src_cfg is None:
        validate_depth_inputs(
            stations, SimpleNamespace(is_coord=1, is_depth=0)
        )
    else:
        validate_depth_inputs(stations, src_cfg)

    out_source = (
        _output_path(output_dir, source_path) if source_path else None
    )
    out_station = (
        _output_path(output_dir, station_path) if station_path else None
    )
    if out_source and source_path and (
        os.path.abspath(out_source) == os.path.abspath(source_path)
    ):
        raise ValueError("output source file would overwrite the input")
    if out_station and station_path and (
        os.path.abspath(out_station) == os.path.abspath(station_path)
    ):
        raise ValueError("output station file would overwrite the input")
    if out_source and out_station and (
        os.path.abspath(out_source) == os.path.abspath(out_station)
    ):
        raise ValueError("source and station output filenames collide")

    converted = {"stations": 0, "sources": 0}
    if source_path:
        raw = copy.deepcopy(_load_json(source_path))
        if src_cfg.is_coord == 1 and src_cfg.is_depth == 1:
            for i, rec in enumerate(raw["sources"]):
                parsed = src_cfg.sources[i]
                rec["z"] = _convert_z(
                    xs, zs, xmin, xmax,
                    float(parsed["x"]), float(parsed["z"]),
                )
                converted["sources"] += 1
        raw["depth_from_surface"] = False
        os.makedirs(output_dir, exist_ok=True)
        with open(out_source, "w", encoding="utf-8") as f:
            json.dump(raw, f, indent=2)
            f.write("\n")

    if station_path:
        raw = copy.deepcopy(_load_json(station_path))
        if stations and int(stations[0]["is_coord"]) == 1 and (
            int(stations[0]["is_depth"]) == 1
        ):
            for i, rec in enumerate(raw["stations"]):
                st = stations[i]
                rec["z"] = _convert_z(
                    xs, zs, xmin, xmax,
                    float(st["x"]), float(st["z"]),
                )
                converted["stations"] += 1
        raw["depth_from_surface"] = False
        os.makedirs(output_dir, exist_ok=True)
        with open(out_station, "w", encoding="utf-8") as f:
            json.dump(raw, f, indent=2)
            f.write("\n")

    return converted


def _build_parser() -> argparse.ArgumentParser:
    parser = argparse.ArgumentParser(
        prog="cgfd2d-prepare-depth",
        description=(
            "Convert depth_from_surface coordinates in station/source JSON "
            "files to absolute physical z using the grid top surface row."
        ),
    )
    parser.add_argument(
        "--grid", required=True,
        help=(
            "JSON file containing the grid description: either a simulation "
            "config with a 'grid' section or a grid-only JSON object"
        ),
    )
    parser.add_argument("--source", default=None,
                        help="input source JSON file")
    parser.add_argument("--station", default=None,
                        help="input station JSON file")
    parser.add_argument(
        "--output-dir", required=True,
        help="directory for converted source/station JSON files",
    )
    return parser


def main(argv: Optional[Sequence[str]] = None) -> int:
    parser = _build_parser()
    args = parser.parse_args(argv)
    try:
        converted = prepare_depth_files(
            args.grid, args.source, args.station, args.output_dir
        )
    except Exception as exc:
        print(f"cgfd2d-prepare-depth: error: {exc}", file=sys.stderr)
        return 1
    if args.source:
        print(
            f"wrote {_output_path(args.output_dir, args.source)}: "
            f"converted_sources={converted['sources']}"
        )
    if args.station:
        print(
            f"wrote {_output_path(args.output_dir, args.station)}: "
            f"converted_stations={converted['stations']}"
        )
    return 0


if __name__ == "__main__":
    sys.exit(main())
