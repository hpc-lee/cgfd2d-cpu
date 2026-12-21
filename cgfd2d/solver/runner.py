"""High-level orchestration of the CPU 2D elastic solver."""

from __future__ import annotations

from typing import Any, Dict
import warnings

import cgfd2d_cpu

from .. import config as config_mod
from ..config.models import SimulationConfig, SourceConfig
from ..io import source as source_io
from ..io.station import parse_station_file
from .outputs import (
    SNAPSHOT_MEMORY_WARNING_BYTES,
    estimate_snapshot_bytes,
    write_outputs,
)
from .setup import prepare_grid, prepare_medium, prepare_metric
from .progress import log_detail, log_diagnostic, log_info
from .time import resolve_time


def run_simulation(cfg: SimulationConfig, verbose: int = 1) -> Dict[str, Any]:
    gd = prepare_grid(cfg, verbose=verbose)
    prepare_metric(cfg, gd, verbose=verbose)
    md = prepare_medium(cfg, gd, verbose=verbose)

    dt, t0, nt_total = resolve_time(cfg, gd, md, verbose=verbose)

    src_cfg = source_io.parse_source_file(cfg.source_file)
    src = cgfd2d_cpu.build_source(gd, src_cfg.to_dict(), float(t0), float(dt))
    skipped_sources = list(src.skipped_source_indices)
    if skipped_sources:
        warnings.warn(
            "source(s) outside calculation area skipped: "
            + ", ".join(str(idx) for idx in skipped_sources),
            RuntimeWarning,
            stacklevel=2,
        )
    log_detail(
        f"source: file={cfg.source_file}, event={src_cfg.evtnm}, "
        f"requested={src_cfg.in_num_source}, located={src.total_number}, "
        f"skipped={len(skipped_sources)}, stf_given={src_cfg.stf_given}",
        verbose,
    )
    log_detail("src located results:", verbose)
    for idx in range(src.total_number):
        log_detail(
            f"-- {idx}: indx=({src.si[idx]},{src.sk[idx]}), "
            f"inc=({src.sx_inc[idx]:.6f},{src.sz_inc[idx]:.6f}), "
            f"it=[{src.it_begin[idx]},{src.it_end[idx]}]",
            verbose,
        )

    stations = (
        parse_station_file(cfg.station_file) if cfg.station_file else []
    )
    log_detail(
        f"outputs: station_file={cfg.station_file or '<none>'}, "
        f"stations={len(stations)}, lines={len(cfg.receiver_lines)}, "
        f"snapshots={len(cfg.snapshots)}",
        verbose,
    )
    params = {
        "dt": float(dt),
        "nt_total": int(nt_total),
        "t0": float(t0),
        "boundary": cfg.boundaries.to_dict(),
        "stations": stations,
        "lines": [line.to_dict() for line in cfg.receiver_lines],
        "snapshots": [snap.to_dict() for snap in cfg.snapshots],
    }

    snapshot_bytes = estimate_snapshot_bytes(cfg, int(nt_total))
    log_detail(
        f"snapshot memory estimate: "
        f"{snapshot_bytes / (1024.0 * 1024.0):.2f} MiB",
        verbose,
    )
    if snapshot_bytes > SNAPSHOT_MEMORY_WARNING_BYTES:
        warnings.warn(
            "estimated snapshot storage is "
            f"{snapshot_bytes / (1024.0 * 1024.0):.1f} MiB, above the "
            f"{SNAPSHOT_MEMORY_WARNING_BYTES // (1024 * 1024)} MiB warning "
            "threshold; snapshots are held in memory until the run finishes",
            RuntimeWarning,
            stacklevel=2,
        )
    log_info("start solver ...", verbose)
    result = cgfd2d_cpu.run_simulation(gd, md, src, params)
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
    log_detail(
        f"result: receivers={len(result.get('receivers', []))}, "
        f"lines={len(result.get('lines', []))}, "
        f"snapshots={len(result.get('snapshots', []))}, "
        f"nt_total={result.get('nt_total')}, ncmp={result.get('ncmp')}",
        verbose,
    )
    log_diagnostic(
        f"output directory: {cfg.output.directory}, "
        f"medium_type={result.get('medium_type')}, "
        f"visco_type={result.get('visco_type')}, "
        f"active_snapshots={result.get('active_snapshots')}",
        verbose,
    )

    write_outputs(cfg, result, src_cfg, float(dt), int(nt_total))
    return result


def run_simulation_from_file(path: str, verbose: int = 1) -> Dict[str, Any]:
    cfg = config_mod.load_config(path)
    return run_simulation(cfg, verbose=verbose)
