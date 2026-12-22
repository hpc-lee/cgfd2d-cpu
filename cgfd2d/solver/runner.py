"""High-level orchestration of the 2D elastic solver."""

from __future__ import annotations

import time
from typing import Any, Dict
import warnings

import torch

from .. import _core
from .. import fd as fd_mod
from .. import grid as grid_mod
from .. import source as source_mod

from ..config.models import SimulationConfig
from ..io import source as source_io
from ..parallel import ParallelContext, local_boundary_dict
from ..io.station import parse_station_file
from .outputs import OutputWriters, estimate_snapshot_bytes
from .inputs import SolverInputs
from .setup import prepare_grid, prepare_medium, prepare_metric
from .progress import log_detail, log_diagnostic, log_info
from .time import resolve_time


def run_simulation(cfg: SimulationConfig, verbose: int = 1) -> Dict[str, Any]:
    torch.set_num_threads(1)
    t_start = time.perf_counter()
    parallel = ParallelContext.create(cfg)
    gd = prepare_grid(cfg, verbose=verbose, parallel=parallel)
    fd_tables = fd_mod.build_fd_tables()
    prepare_metric(cfg, gd, fd_tables=fd_tables, verbose=verbose,
                   parallel=parallel)
    inputs = SolverInputs.from_grid_and_fd(gd, fd_tables)
    md = prepare_medium(cfg, inputs, verbose=verbose, parallel=parallel)

    dt, t0, steps = resolve_time(cfg, inputs, md, verbose=verbose)

    src_cfg = source_io.parse_source_file(cfg.source_file)
    src_data = source_mod.build_source_data(
        gd, src_cfg, float(t0), float(dt), fd_tables.rk_rhs_time
    )
    inputs.source = src_data.to_dict()
    skipped_sources = list(src_data.skipped_source_indices)
    if skipped_sources:
        warnings.warn(
            "source(s) outside calculation area skipped: "
            + ", ".join(str(idx) for idx in skipped_sources),
            RuntimeWarning,
            stacklevel=2,
        )
    log_detail(
        f"source: file={cfg.source_file}, event={src_cfg.evtnm}, "
        f"requested={src_cfg.in_num_source}, located={src_data.total_number}, "
        f"skipped={len(skipped_sources)}, stf_given={src_cfg.stf_given}",
        verbose,
    )
    log_detail("src located results:", verbose)
    for idx in range(src_data.total_number):
        log_detail(
            f"-- {idx}: indx=({src_data.si[idx]},{src_data.sk[idx]}), "
            f"inc=({src_data.sx_inc[idx]:.6f},{src_data.sz_inc[idx]:.6f}), "
            f"it=[{int(src_data.it_begin[idx])},{int(src_data.it_end[idx])}]",
            verbose,
        )

    stations = (
        parse_station_file(cfg.station_file) if cfg.station_file else []
    )
    station_res = grid_mod.resolve_stations(gd, stations)
    skipped_stations = list(station_res["skipped"])
    if skipped_stations:
        warnings.warn(
            "station(s) outside calculation area skipped: "
            + ", ".join(skipped_stations),
            RuntimeWarning,
            stacklevel=2,
        )
    ni, nk = cfg.grid.shape
    for line in cfg.receiver_lines:
        outside = 0
        for ipt in range(line.count):
            gi = line.start[0] + ipt * line.increment[0]
            gk = line.start[1] + ipt * line.increment[1]
            if gi < 0 or gi >= ni or gk < 0 or gk >= nk:
                outside += 1
        if outside == 0 and line.count > 0:
            continue
        if outside == line.count:
            warnings.warn(
                f"receiver line {line.name!r} has no points inside "
                "calculation area; skipped",
                RuntimeWarning,
                stacklevel=2,
            )
        else:
            warnings.warn(
                f"receiver line {line.name!r}: {outside} of {line.count} "
                "points outside calculation area skipped",
                RuntimeWarning,
                stacklevel=2,
            )

    log_detail(
        f"outputs: station_file={cfg.station_file or '<none>'}, "
        f"stations={len(stations)}, located={len(station_res['stations'])}, "
        f"skipped={len(skipped_stations)}, lines={len(cfg.receiver_lines)}, "
        f"snapshots={len(cfg.snapshots)}",
        verbose,
    )
    boundary_params = (
        local_boundary_dict(cfg.boundaries, parallel.physical)
        if parallel is not None else cfg.boundaries.to_dict()
    )
    params = {
        "dt": float(dt),
        "steps": int(steps),
        "t0": float(t0),
        "boundary": boundary_params,
        "stations": station_res["stations"],
        "lines": [line.to_dict() for line in cfg.receiver_lines],
        "snapshots": [snap.to_dict() for snap in cfg.snapshots],
        "chunk_steps": int(cfg.output.chunk_steps),
    }

    snapshot_bytes = estimate_snapshot_bytes(cfg, int(steps))
    log_info(
        f"estimated snapshot storage: "
        f"{snapshot_bytes / (1024.0 * 1024.0):.2f} MiB",
        verbose,
    )
    log_info("start solver ...", verbose)
    sim = _core.Simulation(inputs, md, params)
    meta = sim.metadata()
    result = dict(meta)
    result["active_snapshots"] = len(meta["snapshots"])
    is_root = parallel is None or parallel.rank == 0
    writers = OutputWriters(cfg, meta, src_cfg) if is_root else None
    t_preprocess = time.perf_counter() - t_start
    t_solve = time.perf_counter()
    try:
        chunk_steps = int(cfg.output.chunk_steps)
        for start in range(0, int(steps), chunk_steps):
            chunk = sim.run_chunk(min(chunk_steps, int(steps) - start))
            if writers is not None:
                writers.write(chunk)
    finally:
        if writers is not None:
            writers.close()
    t_solve = time.perf_counter() - t_solve
    result["timings"] = {
        "preprocess": t_preprocess,
        "solve": t_solve,
        "total": t_preprocess + t_solve,
    }
    log_info(
        f"timing: preprocess={t_preprocess:.4f}s, solve={t_solve:.4f}s, "
        f"total={t_preprocess + t_solve:.4f}s",
        verbose,
    )
    log_detail(
        f"result: receivers={len(result.get('receivers', []))}, "
        f"lines={len(result.get('lines', []))}, "
        f"snapshots={len(result.get('snapshots', []))}, "
        f"steps={result.get('steps')}, ncmp={result.get('ncmp')}",
        verbose,
    )
    log_diagnostic(
        f"output directory: {cfg.output.directory}, "
        f"medium_type={result.get('medium_type')}, "
        f"visco_type={result.get('visco_type')}, "
        f"active_snapshots={result.get('active_snapshots')}",
        verbose,
    )
    return result
