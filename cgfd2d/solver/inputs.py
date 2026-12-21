"""Prepared solver inputs passed from Python to C++ in one structure."""

from __future__ import annotations

from dataclasses import dataclass
from typing import Any

import torch


@dataclass
class SolverInputs:
    # Grid layout and full-grid tensors (including ghost cells).
    ni: int
    nk: int
    nx: int
    nz: int
    ni1: int
    ni2: int
    nk1: int
    nk2: int
    fdx_nghosts: int
    fdz_nghosts: int
    xmin: float
    xmax: float
    zmin: float
    zmax: float
    x: torch.Tensor
    z: torch.Tensor
    jac: torch.Tensor
    xi_x: torch.Tensor
    xi_z: torch.Tensor
    zeta_x: torch.Tensor
    zeta_z: torch.Tensor
    fd: Any
    source: Any = None

    @classmethod
    def from_grid_and_fd(cls, grid, fd_tables) -> "SolverInputs":
        return cls(
            ni=grid.ni,
            nk=grid.nk,
            nx=grid.nx,
            nz=grid.nz,
            ni1=grid.ni1,
            ni2=grid.ni2,
            nk1=grid.nk1,
            nk2=grid.nk2,
            fdx_nghosts=grid.fdx_nghosts,
            fdz_nghosts=grid.fdz_nghosts,
            xmin=float(grid.xmin),
            xmax=float(grid.xmax),
            zmin=float(grid.zmin),
            zmax=float(grid.zmax),
            x=grid.x,
            z=grid.z,
            jac=grid.jac,
            xi_x=grid.xi_x,
            xi_z=grid.xi_z,
            zeta_x=grid.zeta_x,
            zeta_z=grid.zeta_z,
            fd=fd_tables,
        )
