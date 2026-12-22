"""Pre-split depth-to-absolute-z conversion and index-depth validation."""

from __future__ import annotations

from dataclasses import replace

from .. import grid as grid_mod


def _index_depth_error(where: str) -> ValueError:
    return ValueError(
        f"{where}: coordinate_type 'index' with depth_from_surface=true is "
        "no longer supported; use absolute grid indices "
        "(depth_from_surface=false) instead"
    )


def validate_depth_inputs(stations, src_cfg) -> None:
    if int(src_cfg.is_coord) == 0 and int(src_cfg.is_depth) == 1:
        raise _index_depth_error("source file")
    for st in stations:
        if int(st["is_coord"]) == 0 and int(st["is_depth"]) == 1:
            raise _index_depth_error(
                f"station {st.get('name', '?')!r}"
            )


def convert_depth_inputs(cfg, stations, src_cfg, gd, parallel=None):
    """Convert physical depth-from-surface station/source z values.

    Rank 0 computes absolute z coordinates from the top surface row only and
    broadcasts them; every rank then receives a fresh in-memory copy marked
    as absolute coordinates without depth.  No complete grid is created.
    Returns ``(new_stations, new_src_cfg)``.  Callers validate index+depth
    inputs first with :func:`validate_depth_inputs`.
    """
    station_depth_idx = [
        idx for idx, st in enumerate(stations)
        if int(st["is_coord"]) == 1 and int(st["is_depth"]) == 1
    ]
    source_depth = (
        int(src_cfg.is_coord) == 1 and int(src_cfg.is_depth) == 1
    )
    if not station_depth_idx and not source_depth:
        return stations, src_cfg

    is_root = parallel is None or parallel.rank == 0
    z_stations = []
    z_sources = []
    if is_root:
        if parallel is None:
            xs = gd.x[gd.nk2, gd.ni1:gd.ni2 + 1]
            zs = gd.z[gd.nk2, gd.ni1:gd.ni2 + 1]
            xmin = float(gd.xmin)
            xmax = float(gd.xmax)
        else:
            xs, zs = grid_mod.surface_coords(cfg.grid, cfg.grid.shape)
            xmin = float(getattr(gd, "global_xmin", gd.xmin))
            xmax = float(getattr(gd, "global_xmax", gd.xmax))
        z_stations = [
            grid_mod.depth_to_axis_values(
                xs, zs, xmin, xmax,
                float(stations[idx]["x"]), float(stations[idx]["z"]),
            )
            for idx in station_depth_idx
        ]
        if source_depth:
            z_sources = [
                grid_mod.depth_to_axis_values(
                    xs, zs, xmin, xmax,
                    float(rec["x"]), float(rec["z"]),
                )
                for rec in src_cfg.sources
            ]
    if parallel is not None and parallel.size > 1:
        payload = (z_stations, z_sources) if parallel.rank == 0 else None
        z_stations, z_sources = parallel.comm.bcast(payload, root=0)

    new_stations = []
    for st in stations:
        entry = dict(st)
        entry["is_depth"] = 0
        new_stations.append(entry)
    for pos, idx in enumerate(station_depth_idx):
        new_stations[idx]["z"] = z_stations[pos]
    new_sources = [dict(rec) for rec in src_cfg.sources]
    if source_depth:
        for rec, z in zip(new_sources, z_sources):
            rec["z"] = z
    new_src_cfg = replace(src_cfg, is_depth=0, sources=new_sources)
    return new_stations, new_src_cfg
