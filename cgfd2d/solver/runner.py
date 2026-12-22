"""High-level orchestration of the two-stage 2D elastic solver."""

from __future__ import annotations

import time
from typing import Any, Dict, Optional
import warnings

import torch

from .. import _core
from .. import fd as fd_mod
from .. import source as source_mod

from ..config.models import SimulationConfig
from ..io import source as source_io
from ..io.station import parse_station_file
from ..localization import (
    grid_identity_from_config,
    localize_mpi_stage1,
    localize_stage1,
)
from ..parallel import ParallelContext, local_boundary_dict
from .inputs import SolverInputs
from .outputs import OutputWriters, estimate_snapshot_bytes
from .progress import (
    log_detail,
    log_diagnostic,
    log_info,
    set_log_enabled,
)
from .setup import prepare_grid, prepare_medium, prepare_metric
from .time import resolve_time


def _run_simulation(cfg: SimulationConfig, verbose: int,
                    parallel: Optional[ParallelContext]) -> Dict[str, Any]:
    torch.set_num_threads(1)
    t_start = time.perf_counter()
    is_root = parallel is None or parallel.rank == 0
    set_log_enabled(is_root)
    if parallel is not None and not is_root:
        warnings.simplefilter("ignore")
    ni, nk = cfg.grid.shape

    # Stage 1 input: user station and source descriptions.
    src_cfg = source_io.parse_source_file(cfg.source_file)
    stations = (
        parse_station_file(cfg.station_file) if cfg.station_file else []
    )

    # Stage 1 output: global integer indices, fractional offsets, grid id.
    if parallel is not None:
        loc = localize_mpi_stage1(cfg, stations, src_cfg, parallel)
    else:
        loc = localize_stage1(cfg, stations, src_cfg)

    # Stage 2 starts by validating that the localized indices belong to the
    # grid configured for this simulation.
    actual_identity = grid_identity_from_config(cfg.grid)
    loc.validate(actual_identity)

    # Stage 2: local (or full in serial) grid, metric, and medium preparation.
    gd = prepare_grid(cfg, verbose=verbose, parallel=parallel)
    fd_tables = fd_mod.build_fd_tables()
    prepare_metric(cfg, gd, fd_tables=fd_tables, verbose=verbose,
                   parallel=parallel)
    inputs = SolverInputs.from_grid_and_fd(gd, fd_tables)
    md = prepare_medium(cfg, inputs, verbose=verbose, parallel=parallel)

    dt, t0, steps = resolve_time(cfg, inputs, md, verbose=verbose,
                                 parallel=parallel)

    # Stage 2 consumes only localized source indices/offsets.
    src_data = source_mod.build_local_source_data(
        gd, (ni, nk), loc.sources, src_cfg, float(t0), float(dt),
        fd_tables.rk_rhs_time,
    )
    inputs.source = src_data.to_dict()

    skipped_sources = list(loc.skipped_sources)
    located_sources = [s for s in loc.sources if s.inside]
    if skipped_sources and is_root:
        warnings.warn(
            "source(s) outside calculation area skipped: "
            + ", ".join(str(idx) for idx in skipped_sources),
            RuntimeWarning,
            stacklevel=2,
        )
    log_detail(
        f"source: file={cfg.source_file}, event={src_cfg.evtnm}, "
        f"requested={src_cfg.in_num_source}, located={len(located_sources)}, "
        f"skipped={len(skipped_sources)}, stf_given={src_cfg.stf_given}",
        verbose,
    )
    log_detail("src located results:", verbose)
    for idx, src in enumerate(located_sources):
        log_detail(
            f"-- {idx}: indx=({src.si},{src.sk}), "
            f"inc=({src.sx_inc:.6f},{src.sz_inc:.6f})",
            verbose,
        )

    skipped_stations = list(loc.skipped_stations)
    if skipped_stations and is_root:
        warnings.warn(
            "station(s) outside calculation area skipped: "
            + ", ".join(skipped_stations),
            RuntimeWarning,
            stacklevel=2,
        )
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
            if is_root:
                warnings.warn(
                    f"receiver line {line.name!r} has no points inside "
                    "calculation area; skipped",
                    RuntimeWarning,
                    stacklevel=2,
                )
        else:
            if is_root:
                warnings.warn(
                    f"receiver line {line.name!r}: {outside} of {line.count} "
                    "points outside calculation area skipped",
                    RuntimeWarning,
                    stacklevel=2,
                )

    log_detail(
        f"outputs: station_file={cfg.station_file or '<none>'}, "
        f"stations={len(stations)}, located={len(loc.stations)}, "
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
        "stations": loc.station_params(),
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
    if parallel is not None:
        sim = _core.Simulation(inputs, md, params, parallel.comm)
    else:
        sim = _core.Simulation(inputs, md, params)
    meta = sim.metadata()
    result = dict(meta)
    result["active_snapshots"] = len(meta["snapshots"])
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
    if is_root:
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


def run_simulation(cfg: SimulationConfig, verbose: int = 1) -> Dict[str, Any]:
    parallel = ParallelContext.create(cfg)
    return _run_simulation(cfg, verbose, parallel)
