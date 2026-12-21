"""PyTorch grid generation, metric calculation, and coordinate helpers."""

from __future__ import annotations

from typing import Dict, Optional, Tuple

import torch

# Centered 7-point operator used for metric derivatives.
_METRIC_INDX = (-3, -2, -1, 0, 1, 2, 3)
_METRIC_COEF = (-0.02084, 0.1667, -0.7709, 0.0, 0.7709, -0.1667, 0.02084)
_NGHOSTS = 3


def _symmetry(v: torch.Tensor, ni: int, nk: int) -> torch.Tensor:
    """Apply the ghost-cell geometric symmetry used throughout the solver."""
    ni1 = nk1 = _NGHOSTS
    ni2 = ni1 + ni - 1
    nk2 = nk1 + nk - 1
    nx = v.shape[1]
    nz = v.shape[0]
    # x1 ghost columns
    if ni1 > 0:
        idx = torch.arange(ni1, device=v.device)
        mirror = 2 * ni1 - idx
        v[:, :ni1] = 2.0 * v[:, ni1:ni1 + 1] - v[:, mirror]
    # x2 ghost columns
    if ni2 + 1 < nx:
        idx = torch.arange(ni2 + 1, nx, device=v.device)
        mirror = 2 * ni2 - idx
        v[:, ni2 + 1:] = 2.0 * v[:, ni2:ni2 + 1] - v[:, mirror]
    # z1 ghost rows
    if nk1 > 0:
        idx = torch.arange(nk1, device=v.device)
        mirror = 2 * nk1 - idx
        v[:nk1, :] = 2.0 * v[nk1:nk1 + 1, :] - v[mirror, :]
    # z2 ghost rows
    if nk2 + 1 < nz:
        idx = torch.arange(nk2 + 1, nz, device=v.device)
        mirror = 2 * nk2 - idx
        v[nk2 + 1:, :] = 2.0 * v[nk2:nk2 + 1, :] - v[mirror, :]
    return v


class Grid:
    """Full-grid coordinate/metric tensors plus integer layout metadata."""

    def __init__(self, ni: int, nk: int, x: torch.Tensor, z: torch.Tensor):
        self.ni = int(ni)
        self.nk = int(nk)
        self.fdx_nghosts = _NGHOSTS
        self.fdz_nghosts = _NGHOSTS
        self.nx = self.ni + 2 * self.fdx_nghosts
        self.nz = self.nk + 2 * self.fdz_nghosts
        self.ni1 = self.fdx_nghosts
        self.ni2 = self.ni1 + self.ni - 1
        self.nk1 = self.fdz_nghosts
        self.nk2 = self.nk1 + self.nk - 1
        self.siz_iz = self.nx
        self.siz_icmp = self.nx * self.nz
        self.x = torch.as_tensor(x, dtype=torch.float32).contiguous()
        self.z = torch.as_tensor(z, dtype=torch.float32).contiguous()
        if self.x.shape != (self.nz, self.nx) or (
            self.z.shape != (self.nz, self.nx)
        ):
            raise ValueError(
                f"Grid coordinate shape {tuple(self.x.shape)} does not match "
                f"({self.nz}, {self.nx})"
            )
        self.jac: Optional[torch.Tensor] = None
        self.xi_x: Optional[torch.Tensor] = None
        self.xi_z: Optional[torch.Tensor] = None
        self.zeta_x: Optional[torch.Tensor] = None
        self.zeta_z: Optional[torch.Tensor] = None
        self.xmin = float(self.x.min())
        self.xmax = float(self.x.max())
        self.zmin = float(self.z.min())
        self.zmax = float(self.z.max())
        self._cpp = None

    @property
    def cpp(self):
        if self._cpp is None:
            from . import _core
            self._cpp = _core.Grid(self)
        return self._cpp

    def has_metric(self) -> bool:
        return all(
            t is not None
            for t in (self.jac, self.xi_x, self.xi_z, self.zeta_x, self.zeta_z)
        )


def _interior(v: torch.Tensor, ni: int, nk: int) -> torch.Tensor:
    return v[_NGHOSTS:_NGHOSTS + nk, _NGHOSTS:_NGHOSTS + ni]


def export_physical(grid: Grid, v: torch.Tensor) -> torch.Tensor:
    return _interior(v, grid.ni, grid.nk).clone().contiguous()


def generate_cartesian(ni: int, nk: int, dx: float, dz: float,
                       x0: float, z0: float) -> Grid:
    nx = ni + 2 * _NGHOSTS
    nz = nk + 2 * _NGHOSTS
    dx_t = torch.tensor(dx, dtype=torch.float32)
    dz_t = torch.tensor(dz, dtype=torch.float32)
    x_start = torch.tensor(x0, dtype=torch.float32) + (
        torch.tensor(-_NGHOSTS, dtype=torch.float32) * dx_t
    )
    z_start = torch.tensor(z0, dtype=torch.float32) + (
        torch.tensor(-_NGHOSTS, dtype=torch.float32) * dz_t
    )
    xs = x_start + torch.arange(nx, dtype=torch.float32) * dx_t
    zs = z_start + torch.arange(nz, dtype=torch.float32) * dz_t
    x = xs.unsqueeze(0).expand(nz, nx).contiguous()
    z = zs.unsqueeze(1).expand(nz, nx).contiguous()
    return Grid(ni, nk, x, z)


def import_coords(ni: int, nk: int, x_phys: torch.Tensor,
                  z_phys: torch.Tensor) -> Grid:
    x_phys = torch.as_tensor(x_phys, dtype=torch.float32).contiguous()
    z_phys = torch.as_tensor(z_phys, dtype=torch.float32).contiguous()
    if x_phys.shape != (nk, ni) or z_phys.shape != (nk, ni):
        raise ValueError(
            f"Imported coord shape {tuple(x_phys.shape)}/"
            f"{tuple(z_phys.shape)} does not match grid (nk, ni)=({nk}, {ni})"
        )
    nx = ni + 2 * _NGHOSTS
    nz = nk + 2 * _NGHOSTS
    x = torch.zeros((nz, nx), dtype=torch.float32)
    z = torch.zeros((nz, nx), dtype=torch.float32)
    x[_NGHOSTS:_NGHOSTS + nk, _NGHOSTS:_NGHOSTS + ni] = x_phys
    z[_NGHOSTS:_NGHOSTS + nk, _NGHOSTS:_NGHOSTS + ni] = z_phys
    _symmetry(x, ni, nk)
    _symmetry(z, ni, nk)
    return Grid(ni, nk, x, z)


def import_metric(grid: Grid, metric: Dict[str, torch.Tensor]) -> None:
    names = ("jac", "xi_x", "xi_z", "zeta_x", "zeta_z")
    for name in names:
        arr = torch.as_tensor(metric[name], dtype=torch.float32).contiguous()
        if arr.shape != (grid.nk, grid.ni):
            raise ValueError(
                f"Imported metric {name} shape {tuple(arr.shape)} does not "
                f"match ({grid.nk}, {grid.ni})"
            )
        dst = torch.zeros((grid.nz, grid.nx), dtype=torch.float32)
        dst[grid.nk1:grid.nk2 + 1, grid.ni1:grid.ni2 + 1] = arr
        _symmetry(dst, grid.ni, grid.nk)
        setattr(grid, name, dst)
    grid._cpp = None


def _metric_offset(arr: torch.Tensor, shift: torch.Tensor,
                   coef: torch.Tensor, grid: Grid, axis: int) -> torch.Tensor:
    out = None
    for n, sh in enumerate(_METRIC_INDX):
        if axis == 0:
            sl = arr[grid.nk1:grid.nk2 + 1,
                     grid.ni1 + sh:grid.ni2 + 1 + sh]
        else:
            sl = arr[grid.nk1 + sh:grid.nk2 + 1 + sh,
                     grid.ni1:grid.ni2 + 1]
        term = coef[n] * sl
        out = term if out is None else out + term
    return out


def calc_metric(grid: Grid, coef=None, indx=None) -> None:
    if coef is None:
        coef = torch.tensor(_METRIC_COEF, dtype=torch.float32)
    else:
        coef = torch.as_tensor(coef, dtype=torch.float32)
    if indx is not None:
        global _METRIC_INDX
        _METRIC_INDX = tuple(int(x) for x in indx)
    x_xi = _metric_offset(grid.x, None, coef, grid, 0)
    z_xi = _metric_offset(grid.z, None, coef, grid, 0)
    x_zt = _metric_offset(grid.x, None, coef, grid, 1)
    z_zt = _metric_offset(grid.z, None, coef, grid, 1)
    cross_z = x_xi * z_zt - z_xi * x_zt
    jac_l = torch.sqrt((cross_z * cross_z).to(torch.float64)).to(
        torch.float32
    )
    jac_full = torch.zeros((grid.nz, grid.nx), dtype=torch.float32)
    xix_full = torch.zeros_like(jac_full)
    xiz_full = torch.zeros_like(jac_full)
    ztx_full = torch.zeros_like(jac_full)
    ztz_full = torch.zeros_like(jac_full)
    sl = (slice(grid.nk1, grid.nk2 + 1), slice(grid.ni1, grid.ni2 + 1))
    jac_full[sl] = jac_l
    xix_full[sl] = z_zt / jac_l
    xiz_full[sl] = -x_zt / jac_l
    ztx_full[sl] = -z_xi / jac_l
    ztz_full[sl] = x_xi / jac_l
    for name, arr in (
        ("jac", jac_full),
        ("xi_x", xix_full),
        ("xi_z", xiz_full),
        ("zeta_x", ztx_full),
        ("zeta_z", ztz_full),
    ):
        _symmetry(arr, grid.ni, grid.nk)
        setattr(grid, name, arr)
    grid._cpp = None


def export_coord_x(grid: Grid) -> torch.Tensor:
    return export_physical(grid, grid.x)


def export_coord_z(grid: Grid) -> torch.Tensor:
    return export_physical(grid, grid.z)


def export_metric_jac(grid: Grid) -> torch.Tensor:
    return export_physical(grid, grid.jac)


def export_metric_xi_x(grid: Grid) -> torch.Tensor:
    return export_physical(grid, grid.xi_x)


def export_metric_xi_z(grid: Grid) -> torch.Tensor:
    return export_physical(grid, grid.xi_z)


def export_metric_zeta_x(grid: Grid) -> torch.Tensor:
    return export_physical(grid, grid.zeta_x)


def export_metric_zeta_z(grid: Grid) -> torch.Tensor:
    return export_physical(grid, grid.zeta_z)


def export_all_coords(grid: Grid) -> Tuple[torch.Tensor, torch.Tensor]:
    return export_coord_x(grid), export_coord_z(grid)


def export_metric(grid: Grid) -> Dict[str, torch.Tensor]:
    return {
        "jac": export_metric_jac(grid),
        "xi_x": export_metric_xi_x(grid),
        "xi_z": export_metric_xi_z(grid),
        "zeta_x": export_metric_zeta_x(grid),
        "zeta_z": export_metric_zeta_z(grid),
    }
