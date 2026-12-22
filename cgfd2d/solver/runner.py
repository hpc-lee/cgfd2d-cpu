"""High-level orchestration of the 2D elastic solver."""

from __future__ import annotations

import time
from typing import Any, Dict, Optional
import warnings

import torch

from .. import _core
from .. import fd as fd_mod
from .. import grid as grid_mod
from .. import source as source_mod

from ..config.models import SimulationConfig
from ..io import source as source_io
from ..io.station import parse_station_file
from ..parallel import ParallelContext, local_boundary_dict
from .depth import convert_depth_inputs, validate_depth_inputs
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


def _gather_claims(parts, nsrc):
    si = [0] * nsrc
    sk = [0] * nsrc
    sx_inc = [0.0] * nsrc
    sz_inc = [0.0] * nsrc
    inside = [0] * nsrc
    for claims in parts:
        for isrc, s_i, s_k, d_i, d_k in claims:
            if inside[isrc] == 1:
                if (si[isrc], sk[isrc], sx_inc[isrc], sz_inc[isrc]) != (
                    s_i, s_k, d_i, d_k
                ):
                    raise RuntimeError(
                        f"source {isrc} claimed by multiple processes with "
                        "inconsistent indices"
                    )
                continue
            si[isrc] = s_i
            sk[isrc] = s_k
            sx_inc[isrc] = d_i
            sz_inc[isrc] = d_k
            inside[isrc] = 1
    return {
        "si": si,
        "sk": sk,
        "sx_inc": sx_inc,
        "sz_inc": sz_inc,
        "inside": inside,
    }


def _run_simulation(cfg: SimulationConfig, verbose: int,
                    parallel: Optional[ParallelContext]) -> Dict[str, Any]:
    torch.set_num_threads(1)
    t_start = time.perf_counter()
    is_root = parallel is None or parallel.rank == 0
    set_log_enabled(is_root)
    if parallel is not None and not is_root:
        warnings.simplefilter("ignore")
    ni, nk = cfg.grid.shape

    # Check input modes and reject unsupported index+depth at startup.
    src_cfg = source_io.parse_source_file(cfg.source_file)
    stations = (
        parse_station_file(cfg.station_file) if cfg.station_file else []
    )
    validate_depth_inputs(stations, src_cfg)

    gd = prepare_grid(cfg, verbose=verbose, parallel=parallel)
    stations, src_cfg = convert_depth_inputs(
        cfg, stations, src_cfg, gd, parallel
    )
    fd_tables = fd_mod.build_fd_tables()
    prepare_metric(cfg, gd, fd_tables=fd_tables, verbose=verbose,
                   parallel=parallel)
    inputs = SolverInputs.from_grid_and_fd(gd, fd_tables)
    md = prepare_medium(cfg, inputs, verbose=verbose, parallel=parallel)

    dt, t0, steps = resolve_time(cfg, inputs, md, verbose=verbose,
                                 parallel=parallel)

    if parallel is None:
        src_data = source_mod.build_source_data(
            gd, src_cfg, float(t0), float(dt), fd_tables.rk_rhs_time
        )
        skipped_sources = list(src_data.skipped_source_indices)
        station_res = grid_mod.resolve_stations(gd, stations)
        located_src_count = src_data.total_number
        src_si = src_data.si
        src_sk = src_data.sk
        src_sxi = src_data.sx_inc
        src_szi = src_data.sz_inc
        src_it = [
            (int(src_data.it_begin[idx]), int(src_data.it_end[idx]))
            for idx in range(src_data.total_number)
        ]
    else:
        if int(src_cfg.is_coord) == 0:
            src_locs = source_mod.localize_sources_index(
                src_cfg, (ni, nk)
            )
        else:
            local_claims = source_mod.localize_sources_local(gd, src_cfg)
            parts = parallel.allgather(local_claims)
            src_locs = _gather_claims(parts, len(src_cfg.sources))
        src_data = source_mod.build_local_source_data(
            gd, (ni, nk), src_locs, src_cfg, float(t0), float(dt),
            fd_tables.rk_rhs_time,
        )
        skipped_sources = [
            idx for idx, inside in enumerate(src_locs["inside"])
            if inside != 1
        ]
        located_indices = [
            idx for idx, inside in enumerate(src_locs["inside"])
            if inside == 1
        ]
        located_src_count = len(located_indices)
        src_si = [src_locs["si"][idx] for idx in located_indices]
        src_sk = [src_locs["sk"][idx] for idx in located_indices]
        src_sxi = [src_locs["sx_inc"][idx] for idx in located_indices]
        src_szi = [src_locs["sz_inc"][idx] for idx in located_indices]
        src_it = [None] * located_src_count

        local_st = grid_mod.resolve_stations(
            gd, stations, local_claim=True, global_shape=(ni, nk)
        )
        parts = parallel.allgather(local_st["stations"])
        claimed = {}
        for part in parts:
            for entry in part:
                name = entry["name"]
                if name in claimed:
                    raise RuntimeError(
                        f"station {name!r} claimed by multiple processes"
                    )
                claimed[name] = entry
        located_stations = [
            claimed[st["name"]] for st in stations if st["name"] in claimed
        ]
        skipped_stations = [
            st["name"] for st in stations if st["name"] not in claimed
        ]
        station_res = {
            "stations": located_stations,
            "skipped": skipped_stations,
        }

    inputs.source = src_data.to_dict()
    if skipped_sources:
        warnings.warn(
            "source(s) outside calculation area skipped: "
            + ", ".join(str(idx) for idx in skipped_sources),
            RuntimeWarning,
            stacklevel=2,
        )
    log_detail(
        f"source: file={cfg.source_file}, event={src_cfg.evtnm}, "
        f"requested={src_cfg.in_num_source}, located={located_src_count}, "
        f"skipped={len(skipped_sources)}, stf_given={src_cfg.stf_given}",
        verbose,
    )
    log_detail("src located results:", verbose)
    for idx in range(located_src_count):
        extra = ""
        if src_it[idx] is not None:
            extra = (
                f", it=[{src_it[idx][0]},{src_it[idx][1]}]"
            )
        log_detail(
            f"-- {idx}: indx=({src_si[idx]},{src_sk[idx]}), "
            f"inc=({src_sxi[idx]:.6f},{src_szi[idx]:.6f}){extra}",
            verbose,
        )

    skipped_stations = list(station_res["skipped"])
    if skipped_stations:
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
