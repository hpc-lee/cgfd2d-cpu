"""Snapshot, station-SAC, and receiver-line-SAC output writers."""

from __future__ import annotations

import os
from typing import Any, Dict

import numpy as np

from ..config.models import SimulationConfig, SourceConfig
from ..io import netcdf as io_netcdf
from ..io import sac
from .strain import compute_strain_traces

SNAPSHOT_MEMORY_WARNING_BYTES = 256 * 1024 * 1024


def estimate_snapshot_bytes(cfg: SimulationConfig, nt_total: int) -> int:
    """Estimate in-memory snapshot storage in bytes."""
    is_acoustic = cfg.medium.kind == 1
    total = 0
    for snap in cfg.snapshots:
        if nt_total <= snap.time_start:
            frames = 0
        else:
            frames = (nt_total - 1 - snap.time_start) // snap.time_increment + 1
        npoints = max(0, snap.count[0]) * max(0, snap.count[1])
        ncomp = 0
        if snap.save_velocity:
            ncomp += 2
        if snap.save_stress:
            ncomp += 1 if is_acoustic else 3
        if snap.save_strain and cfg.medium.kind in (2, 5):
            ncomp += 3
        total += frames * npoints * ncomp * 4
    return total


def write_outputs(cfg: SimulationConfig, result: Dict[str, Any],
                  src_cfg: SourceConfig, dt: float, nt_total: int) -> None:
    out_dir = cfg.output.directory
    os.makedirs(out_dir, exist_ok=True)

    for snap in result["snapshots"]:
        io_netcdf.write_snapshot_file(out_dir, snap)

    evtnm = src_cfg.evtnm
    cmp_names = list(result.get("cmp_names", ["Vx", "Vz", "Txx", "Tzz", "Txz"]))

    for recv in result["receivers"]:
        seismo = np.asarray(recv["seismo"], dtype=np.float32)
        lx = float(recv["x"])
        lz = float(recv["z"])
        for icmp, cmp_name in enumerate(cmp_names):
            fn = os.path.join(
                out_dir, f"{evtnm}.{recv['name']}.{cmp_name}.sac"
            )
            sac.write_sac(
                fn,
                seismo[icmp],
                delta=float(dt),
                stla=lx,
                stel=lz,
                npts=int(nt_total),
            )
        if int(result.get("medium_type", 2)) == 2:
            # Elastic isotropic strain components Txx,Tzz,Txz -> Exx,Ezz,Exz
            Exx, Ezz, Exz = compute_strain_traces(
                seismo, float(recv["lam0"]), float(recv["mu0"])
            )
            for name, trace in (("Exx", Exx), ("Ezz", Ezz), ("Exz", Exz)):
                fn = os.path.join(
                    out_dir, f"{evtnm}.{recv['name']}.{name}.sac"
                )
                sac.write_sac(
                    fn,
                    trace,
                    delta=float(dt),
                    stla=lx,
                    stel=lz,
                    npts=int(nt_total),
                )

    for line in result["lines"]:
        seismo = np.asarray(line["seismo"], dtype=np.float32)
        recv_seq = list(line["recv_seq"])
        recv_x = list(line["recv_x"])
        recv_z = list(line["recv_z"])
        for ir in range(int(line["nr"])):
            seq = recv_seq[ir]
            lx = float(recv_x[ir])
            lz = float(recv_z[ir])
            for icmp, cmp_name in enumerate(cmp_names):
                fn = os.path.join(
                    out_dir, f"{evtnm}.{line['name']}.no{seq}.{cmp_name}.sac",
                )
                sac.write_sac(
                    fn,
                    seismo[ir, icmp],
                    delta=float(dt),
                    stla=lx,
                    stel=lz,
                    npts=int(nt_total),
                )
