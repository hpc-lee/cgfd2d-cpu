"""Stage 1: turn physical coordinates/depths into global grid indices.

The result of this stage is a self-contained :class:`LocalizationResult`
containing integer indices, in-cell fractional offsets, and the grid identity
that the indices belong to.  Stage 2 (simulation setup) consumes only this
result and checks the grid identity before using the indices.
"""

from __future__ import annotations

import gc
import hashlib
import os
from dataclasses import dataclass
from typing import Any, Dict, List, Optional, Tuple

from . import grid as grid_mod
from . import source as source_mod
from .io import netcdf as io_netcdf


@dataclass(frozen=True)
class GridIdentity:
    """Description of the grid that localized indices refer to."""

    ni: int
    nk: int
    grid_type: str
    origin_x: float = 0.0
    origin_z: float = 0.0
    spacing_x: float = 0.0
    spacing_z: float = 0.0
    coord_checksum: str = ""

    def validate(self, actual: "GridIdentity", what: str = "grid") -> None:
        if self != actual:
            raise ValueError(
                f"localization grid identity mismatch for {what}: "
                f"located grid {self} != stage-2 grid {actual}"
            )


def _coord_checksum(directory: str) -> str:
    path = os.path.join(directory, "coord_px0_pz0.nc")
    digest = hashlib.sha256()
    with open(path, "rb") as f:
        for chunk in iter(lambda: f.read(1024 * 1024), b""):
            digest.update(chunk)
    return digest.hexdigest()


def grid_identity_from_config(grid_cfg) -> GridIdentity:
    ni, nk = int(grid_cfg.shape[0]), int(grid_cfg.shape[1])
    if grid_cfg.type == "cartesian":
        return GridIdentity(
            ni=ni,
            nk=nk,
            grid_type="cartesian",
            origin_x=float(grid_cfg.origin[0]),
            origin_z=float(grid_cfg.origin[1]),
            spacing_x=float(grid_cfg.spacing[0]),
            spacing_z=float(grid_cfg.spacing[1]),
        )
    if grid_cfg.type == "import":
        return GridIdentity(
            ni=ni, nk=nk, grid_type="import",
            coord_checksum=_coord_checksum(grid_cfg.directory),
        )
    raise ValueError(f"unsupported grid type: {grid_cfg.type}")


@dataclass(frozen=True)
class LocatedStation:
    index: int
    name: str
    i: int
    k: int
    di: float
    dk: float
    x: float
    z: float


@dataclass(frozen=True)
class LocatedSource:
    index: int
    si: int
    sk: int
    sx_inc: float
    sz_inc: float
    inside: bool


@dataclass(frozen=True)
class LocalizationResult:
    grid: GridIdentity
    stations: Tuple[LocatedStation, ...]
    skipped_stations: Tuple[str, ...]
    sources: Tuple[LocatedSource, ...]
    skipped_sources: Tuple[int, ...]

    def validate(self, actual_grid: GridIdentity) -> None:
        self.grid.validate(actual_grid)

    def station_params(self) -> List[Dict[str, Any]]:
        return [
            {
                "name": st.name,
                "x": st.x,
                "z": st.z,
                "di": st.di,
                "dk": st.dk,
                "i": st.i,
                "k": st.k,
            }
            for st in self.stations
        ]

    def station_names(self) -> List[str]:
        return [st.name for st in self.stations]

    def source_arrays(self) -> Dict[str, List]:
        return {
            "si": [s.si for s in self.sources],
            "sk": [s.sk for s in self.sources],
            "sx_inc": [s.sx_inc for s in self.sources],
            "sz_inc": [s.sz_inc for s in self.sources],
            "inside": [1 if s.inside else 0 for s in self.sources],
        }


def build_full_grid(cfg):
    """Shared full-grid generator used by stage-1 localization."""
    ni, nk = cfg.grid.shape
    grid_cfg = cfg.grid
    if grid_cfg.type == "cartesian":
        dx, dz = grid_cfg.spacing
        x0, z0 = grid_cfg.origin
        return grid_mod.generate_cartesian(ni, nk, dx, dz, x0, z0)
    x, z = io_netcdf.read_coord_file(grid_cfg.directory)
    if x.shape != (nk, ni) or z.shape != (nk, ni):
        raise ValueError(
            f"Imported coord shape {tuple(x.shape)}/{tuple(z.shape)} "
            f"does not match grid (nk, ni)=({nk}, {ni})"
        )
    return grid_mod.import_coords(ni, nk, x, z)


def _index_station_coords(cfg_grid, shape, station_res):
    ni, nk = shape
    located = []
    for st in station_res["stations"]:
        gi = int(st["i"]) - grid_mod._NGHOSTS
        gk = int(st["k"]) - grid_mod._NGHOSTS
        x, z = grid_mod.coord_at_point(cfg_grid, gi, gk)
        located.append((x, z))
    return {"stations": station_res["stations"], "skipped": station_res["skipped"],
            "coords": located}


def localize_stage1(cfg, stations, src_cfg, full_grid_factory=None) -> LocalizationResult:
    """Run stage 1: locate all stations and sources and pack the result.

    A complete grid is constructed only when physical-coordinate input needs
    it, and is released before this function returns.
    """
    shape = (int(cfg.grid.shape[0]), int(cfg.grid.shape[1]))
    identity = grid_identity_from_config(cfg.grid)
    need_full = (
        any(int(st["is_coord"]) == 1 for st in stations) or
        int(src_cfg.is_coord) == 1
    )
    full = None
    try:
        if need_full:
            factory = full_grid_factory or build_full_grid
            full = factory(cfg)
        if stations:
            if any(int(st["is_coord"]) == 1 for st in stations):
                station_res = grid_mod.resolve_stations(full, stations)
                station_coords = None
            else:
                station_res = grid_mod.resolve_stations_index(shape, stations)
                station_coords = [
                    grid_mod.coord_at_point(
                        cfg.grid,
                        int(st["i"]) - grid_mod._NGHOSTS,
                        int(st["k"]) - grid_mod._NGHOSTS,
                    )
                    for st in station_res["stations"]
                ]
        else:
            station_res = {"stations": [], "skipped": []}
            station_coords = []
        src_locs = source_mod.localize_sources(
            src_cfg, grid=full, global_shape=shape
        )
        located_stations = []
        for idx, st in enumerate(station_res["stations"]):
            if station_coords is not None:
                x, z = station_coords[idx]
            else:
                x, z = float(st["x"]), float(st["z"])
            located_stations.append(LocatedStation(
                index=idx,
                name=st["name"],
                i=int(st["i"]),
                k=int(st["k"]),
                di=float(st["di"]),
                dk=float(st["dk"]),
                x=float(x),
                z=float(z),
            ))
        skipped_stations = tuple(station_res["skipped"])
        located_sources = []
        skipped_sources = []
        for idx in range(len(src_locs["si"])):
            inside = int(src_locs["inside"][idx]) == 1
            located_sources.append(LocatedSource(
                index=idx,
                si=int(src_locs["si"][idx]),
                sk=int(src_locs["sk"][idx]),
                sx_inc=float(src_locs["sx_inc"][idx]),
                sz_inc=float(src_locs["sz_inc"][idx]),
                inside=inside,
            ))
            if not inside:
                skipped_sources.append(idx)
        return LocalizationResult(
            grid=identity,
            stations=tuple(located_stations),
            skipped_stations=skipped_stations,
            sources=tuple(located_sources),
            skipped_sources=tuple(skipped_sources),
        )
    finally:
        full = None
        del full
        gc.collect()


def localize_mpi_stage1(cfg, stations, src_cfg, parallel,
                        full_grid_factory=None) -> LocalizationResult:
    """Stage 1 for MPI: rank 0 locates, broadcasts compact result."""
    if parallel.rank == 0:
        result = localize_stage1(
            cfg, stations, src_cfg, full_grid_factory=full_grid_factory
        )
    else:
        result = None
    return parallel.comm.bcast(result, root=0)
