"""High-level orchestration of the CPU 2D elastic solver."""

from __future__ import annotations

from typing import Any, Dict
import warnings

import cgfd2d_cpu as cpu

from .. import config as config_mod
from ..config.models import SimulationConfig, SourceConfig
from ..io import source as source_io
from ..io.station import parse_station_file
from .outputs import (
    SNAPSHOT_MEMORY_WARNING_BYTES,
    estimate_snapshot_bytes,
    write_outputs,
)
from .setup import prepare_grid, prepare_medium
from .time import _log, resolve_time


def run_config(cfg: SimulationConfig, verbose: bool = True) -> Dict[str, Any]:
    gd = prepare_grid(cfg, verbose=verbose)
    md = prepare_medium(cfg, gd, verbose=verbose)

    dt, t0, nt_total = resolve_time(cfg, gd, md, verbose)

    src_cfg = source_io.parse_source_file(cfg.source_file)
    src = cpu.build_source(gd, src_cfg.to_dict(), float(t0), float(dt))

    stations = (
        parse_station_file(cfg.station_file) if cfg.station_file else []
    )
    params = {
        "dt": float(dt),
        "nt_total": int(nt_total),
        "t0": float(t0),
        "boundary": cfg.boundary.to_dict(),
        "stations": stations,
        "lines": [line.to_dict() for line in cfg.receiver_lines],
        "snapshots": [snap.to_dict() for snap in cfg.snapshots],
    }

    snapshot_bytes = estimate_snapshot_bytes(cfg, int(nt_total))
    if snapshot_bytes > SNAPSHOT_MEMORY_WARNING_BYTES:
        warnings.warn(
            "estimated snapshot storage is "
            f"{snapshot_bytes / (1024.0 * 1024.0):.1f} MiB, above the "
            f"{SNAPSHOT_MEMORY_WARNING_BYTES // (1024 * 1024)} MiB warning "
            "threshold; snapshots are held in memory until the run finishes",
            RuntimeWarning,
            stacklevel=2,
        )
    _log(verbose, "start solver ...")
    result = cpu.run_simulation(gd, md, src, params)
    skipped = list(result.get("skipped_stations", []))
    if skipped:
        warnings.warn(
            "station(s) outside calculation area skipped: "
            + ", ".join(str(name) for name in skipped),
            RuntimeWarning,
            stacklevel=2,
        )
    result["evtnm"] = src_cfg.evtnm
    result["dt"] = float(dt)
    result["t0"] = float(t0)

    write_outputs(cfg, result, src_cfg, float(dt), int(nt_total))
    return result


def run_from_config_file(path: str, verbose: bool = True) -> Dict[str, Any]:
    cfg = config_mod.load_config(path)
    return run_config(cfg, verbose=verbose)
