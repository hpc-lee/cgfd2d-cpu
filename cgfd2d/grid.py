"""PyTorch grid generation, metric calculation, and coordinate helpers."""

from __future__ import annotations

from typing import Dict, Optional, Tuple

import torch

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


def _metric_offset(arr: torch.Tensor, indx, coef: torch.Tensor,
                   grid: Grid, axis: int) -> torch.Tensor:
    out = None
    for n, sh in enumerate(indx):
        sh = int(sh)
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
    if coef is None or indx is None:
        from .fd import centered_operator
        c, i = centered_operator()
        if coef is None:
            coef = c
        if indx is None:
            indx = i
    else:
        coef = torch.as_tensor(coef, dtype=torch.float32)
    x_xi = _metric_offset(grid.x, indx, coef, grid, 0)
    z_xi = _metric_offset(grid.z, indx, coef, grid, 0)
    x_zt = _metric_offset(grid.x, indx, coef, grid, 1)
    z_zt = _metric_offset(grid.z, indx, coef, grid, 1)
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


def _f32_t(value) -> torch.Tensor:
    return torch.tensor(value, dtype=torch.float32)


def _is_inner(grid: Grid, i: int, k: int) -> bool:
    return grid.ni1 <= i <= grid.ni2 and grid.nk1 <= k <= grid.nk2


def _is_point_in_quad(px: torch.Tensor, py: torch.Tensor,
                      vertx: torch.Tensor, verty: torch.Tensor) -> bool:
    vx = torch.stack((vertx[0], vertx[1], vertx[3], vertx[2]))
    vy = torch.stack((verty[0], verty[1], verty[3], verty[2]))
    sum1 = _f32_t(0.0)
    sum2 = _f32_t(0.0)
    for i in range(4):
        j = 0 if i == 3 else i + 1
        ex = vx[j] - vx[i]
        ey = vy[j] - vy[i]
        pxv = px - vx[i]
        pyv = py - vy[i]
        cross = ex * pyv - ey * pxv
        sum1 = sum1 + cross
        sum2 = (
            sum2.to(torch.float64) + torch.abs(cross.to(torch.float64))
        ).to(torch.float32)
    if float(torch.abs(sum1.to(torch.float64))) - float(
        sum2.to(torch.float64)
    ) > 1e-6:
        return False
    return True


def _coord2index_sample(sx: torch.Tensor, sz: torch.Tensor,
                        points_x: torch.Tensor, points_z: torch.Tensor,
                        points_i: torch.Tensor,
                        points_k: torch.Tensor) -> Tuple[float, float]:
    n1 = torch.arange(101, dtype=torch.float32)
    n3 = torch.arange(101, dtype=torch.float32)
    denom = _f32_t(100.0)
    lx1 = n1 / denom
    lx0 = _f32_t(1.0) - lx1
    lz1 = n3 / denom
    lz0 = _f32_t(1.0) - lz1
    # C++ loops kk (n3) then ii (n1), accumulating p0..p3.
    x_pt = (lx0[None, :] * lz0[:, None]) * points_x[0]
    x_pt = x_pt + (lx1[None, :] * lz0[:, None]) * points_x[1]
    x_pt = x_pt + (lx0[None, :] * lz1[:, None]) * points_x[2]
    x_pt = x_pt + (lx1[None, :] * lz1[:, None]) * points_x[3]
    z_pt = (lx0[None, :] * lz0[:, None]) * points_z[0]
    z_pt = z_pt + (lx1[None, :] * lz0[:, None]) * points_z[1]
    z_pt = z_pt + (lx0[None, :] * lz1[:, None]) * points_z[2]
    z_pt = z_pt + (lx1[None, :] * lz1[:, None]) * points_z[3]
    dx = sx - x_pt
    dz = sz - z_pt
    dist = torch.sqrt(dx * dx + dz * dz)
    flat = int(torch.argmin(dist))
    min_k = flat // 101
    min_i = flat % 101
    si_curv = points_i[0] + _f32_t(min_i) / denom
    sk_curv = points_k[0] + _f32_t(min_k) / denom
    return float(si_curv), float(sk_curv)


def depth_to_axis(grid: Grid, sx: float, sz: float) -> float:
    sx_t = _f32_t(sx)
    sz_t = _f32_t(sz)
    if float(sx_t) < grid.xmin or float(sx_t) > grid.xmax:
        return float(sz_t)
    xs = grid.x[grid.nk2, grid.ni1:grid.ni2 + 1]
    zs = grid.z[grid.nk2, grid.ni1:grid.ni2 + 1]
    x0 = xs[:-1]
    x1 = xs[1:]
    mask = (sx_t >= x0) & (sx_t < x1)
    idxs = torch.nonzero(mask, as_tuple=False).flatten()
    if idxs.numel() > 0:
        idx = int(idxs[-1])
        xa = xs[idx]
        xb = xs[idx + 1]
        za = zs[idx]
        zb = zs[idx + 1]
    else:
        xa = xb = _f32_t(0.0)
        za = zb = _f32_t(0.0)
    ztopo = ((sx_t - xb) / (xa - xb)) * za + (
        (sx_t - xa) / (xb - xa)
    ) * zb
    return float(ztopo - sz_t)


def coord_to_local_index(
    grid: Grid, sx: float, sz: float
) -> Tuple[int, int, int, float, float]:
    sx_t = _f32_t(sx)
    sz_t = _f32_t(sz)
    if (float(sx_t) < grid.xmin or float(sx_t) > grid.xmax or
            float(sz_t) < grid.zmin or float(sz_t) > grid.zmax):
        return 0, -1000, -1000, 0.0, 0.0
    dx = grid.x - sx_t
    dz = grid.z - sz_t
    dist2 = dx * dx + dz * dz
    flat = int(torch.argmin(dist2))
    min_i = flat % grid.nx
    min_k = flat // grid.nx
    if not _is_inner(grid, min_i, min_k):
        return 0, -1000, -1000, 0.0, 0.0
    for kk in range(2):
        for ii in range(2):
            cur_i = min_i - 1 + ii
            cur_k = min_k - 1 + kk
            pxs = []
            pzs = []
            pis = []
            pks = []
            for n3 in range(2):
                for n1 in range(2):
                    gi = cur_i + n1
                    gk = cur_k + n3
                    pxs.append(grid.x[gk, gi])
                    pzs.append(grid.z[gk, gi])
                    pis.append(_f32_t(cur_i + n1))
                    pks.append(_f32_t(cur_k + n3))
            px = torch.stack(pxs)
            pz = torch.stack(pzs)
            pi_arr = torch.stack(pis)
            pk_arr = torch.stack(pks)
            if _is_point_in_quad(sx_t, sz_t, px, pz):
                si_curv, sk_curv = _coord2index_sample(
                    sx_t, sz_t, px, pz, pi_arr, pk_arr
                )
                return (
                    1, min_i, min_k,
                    float(_f32_t(si_curv) - _f32_t(min_i)),
                    float(_f32_t(sk_curv) - _f32_t(min_k)),
                )
    return 1, -1000, -1000, 0.0, 0.0


def resolve_stations(grid: Grid, stations) -> Dict[str, object]:
    located = []
    skipped = []
    for st in stations:
        rx = _f32_t(st["x"])
        rz = _f32_t(st["z"])
        is_coord = int(st["is_coord"])
        is_depth = int(st["is_depth"])
        rx_inc = _f32_t(0.0)
        rz_inc = _f32_t(0.0)
        if is_coord == 0:
            rx = rx + _f32_t(grid.fdx_nghosts)
            rz = rz + _f32_t(grid.fdz_nghosts)
            if is_depth == 1:
                rz = _f32_t(grid.nk2) - rz + _f32_t(grid.fdz_nghosts)
            ix = int(float(rx))
            iz = int(float(rz))
            rx_inc = rx - _f32_t(ix)
            rz_inc = rz - _f32_t(iz)
        else:
            if is_depth == 1:
                rz = _f32_t(depth_to_axis(grid, float(rx), float(rz)))
            _, ix, iz, rxi, rzi = coord_to_local_index(
                grid, float(rx), float(rz)
            )
            rx_inc = _f32_t(rxi)
            rz_inc = _f32_t(rzi)
            if float(rx_inc) < 0.0:
                rx_inc = _f32_t(1.0) + rx_inc
                ix -= 1
            if float(rz_inc) < 0.0:
                rz_inc = _f32_t(1.0) + rz_inc
                iz -= 1
        if not _is_inner(grid, ix, iz):
            skipped.append(st["name"])
            continue
        if is_coord == 0:
            rx = grid.x[iz, ix]
            rz = grid.z[iz, ix]
        located.append({
            "name": st["name"],
            "x": float(rx),
            "z": float(rz),
            "di": float(rx_inc),
            "dk": float(rz_inc),
            "i": int(ix),
            "k": int(iz),
        })
    return {"stations": located, "skipped": skipped}
