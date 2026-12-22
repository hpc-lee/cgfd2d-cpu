"""PyTorch grid generation, metric calculation, and coordinate helpers."""

from __future__ import annotations

from typing import Dict, Optional, Tuple

import torch

_NGHOSTS = 3


def _symmetry_sides(v: torch.Tensor, ni: int, nk: int,
                    physical=(True, True, True, True),
                    offset: int = _NGHOSTS) -> torch.Tensor:
    """Apply geometric symmetry on selected physical sides.

    ``physical`` is ``(x_low, x_high, z_low, z_high)``.  Split MPI sides
    skip reflection so neighbor values are retained.
    """
    ni1 = nk1 = offset
    ni2 = ni1 + ni - 1
    nk2 = nk1 + nk - 1
    nx = v.shape[1]
    nz = v.shape[0]
    left, right, bottom, top = physical
    if left and ni1 > 0:
        idx = torch.arange(ni1, device=v.device)
        mirror = 2 * ni1 - idx
        v[:, :ni1] = 2.0 * v[:, ni1:ni1 + 1] - v[:, mirror]
    if right and ni2 + 1 < nx:
        idx = torch.arange(ni2 + 1, nx, device=v.device)
        mirror = 2 * ni2 - idx
        v[:, ni2 + 1:] = 2.0 * v[:, ni2:ni2 + 1] - v[:, mirror]
    if bottom and nk1 > 0:
        idx = torch.arange(nk1, device=v.device)
        mirror = 2 * nk1 - idx
        v[:nk1, :] = 2.0 * v[nk1:nk1 + 1, :] - v[mirror, :]
    if top and nk2 + 1 < nz:
        idx = torch.arange(nk2 + 1, nz, device=v.device)
        mirror = 2 * nk2 - idx
        v[nk2 + 1:, :] = 2.0 * v[nk2:nk2 + 1, :] - v[mirror, :]
    return v


def _symmetry(v: torch.Tensor, ni: int, nk: int) -> torch.Tensor:
    """Apply the ghost-cell geometric symmetry used throughout the solver."""
    return _symmetry_sides(v, ni, nk)


class Grid:
    """Grid coordinate/metric tensors plus integer layout metadata.

    A serial grid covers the full physical domain.  A local MPI grid covers
    one process block and additionally records its global origin, physical
    boundary sides, process coordinates, and neighbor ranks.
    """

    def __init__(self, ni: int, nk: int, x: torch.Tensor, z: torch.Tensor,
                 physical=(True, True, True, True), gi0: int = 0,
                 gk0: int = 0, global_shape=None):
        self.ni = int(ni)
        self.nk = int(nk)
        self.physical = tuple(bool(v) for v in physical)
        if len(self.physical) != 4:
            raise ValueError("physical must have four side flags")
        self.gi0 = int(gi0)
        self.gk0 = int(gk0)
        if global_shape is None:
            self.global_ni = self.ni
            self.global_nk = self.nk
        else:
            self.global_ni = int(global_shape[0])
            self.global_nk = int(global_shape[1])
        self.mpi_rank = 0
        self.mpi_size = 1
        self.npx = 1
        self.npz = 1
        self.neigh_x_low = -1
        self.neigh_x_high = -1
        self.neigh_z_low = -1
        self.neigh_z_high = -1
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


_LOCAL_PAD = 6


def _local_padded_coords(grid_cfg, gi0: int, ni: int, gk0: int, nk: int,
                         physical, global_shape):
    """Build local coordinates with a 6-cell halo for metric stencils.

    The returned arrays cover global physical indices
    ``gi0-PAD .. gi0+ni+PAD-1`` and likewise in z.  For Cartesian grids the
    coordinate formula is used everywhere (matching serial ghost values); for
    imported grids only global physical points are read and physical outer
    sides are reflected with the same operation order as the serial grid.
    """
    gn_i, gn_k = int(global_shape[0]), int(global_shape[1])
    pad = _LOCAL_PAD
    nx_pad = ni + 2 * pad
    nz_pad = nk + 2 * pad
    if grid_cfg.type == "cartesian":
        dx, dz = grid_cfg.spacing
        x0, z0 = grid_cfg.origin
        dx_t = torch.tensor(dx, dtype=torch.float32)
        dz_t = torch.tensor(dz, dtype=torch.float32)
        x_start = torch.tensor(x0, dtype=torch.float32) + (
            torch.tensor(-_NGHOSTS, dtype=torch.float32) * dx_t
        )
        z_start = torch.tensor(z0, dtype=torch.float32) + (
            torch.tensor(-_NGHOSTS, dtype=torch.float32) * dz_t
        )
        idx_i = (
            torch.arange(nx_pad, dtype=torch.int64)
            + (gi0 - pad + _NGHOSTS)
        ).to(torch.float32)
        idx_k = (
            torch.arange(nz_pad, dtype=torch.int64)
            + (gk0 - pad + _NGHOSTS)
        ).to(torch.float32)
        xs = x_start + idx_i * dx_t
        zs = z_start + idx_k * dz_t
        x_pad = xs.unsqueeze(0).expand(nz_pad, nx_pad).contiguous()
        z_pad = zs.unsqueeze(1).expand(nz_pad, nx_pad).contiguous()
        return x_pad, z_pad

    from .io import netcdf as io_netcdf

    x_pad = torch.zeros((nz_pad, nx_pad), dtype=torch.float32)
    z_pad = torch.zeros_like(x_pad)
    g_i0 = max(0, gi0 - pad)
    g_i1 = min(gn_i, gi0 + ni + pad)
    g_k0 = max(0, gk0 - pad)
    g_k1 = min(gn_k, gk0 + nk + pad)
    if g_i1 > g_i0 and g_k1 > g_k0:
        x_reg, z_reg = io_netcdf.read_coord_region(
            grid_cfg.directory, g_i0, g_i1, g_k0, g_k1
        )
        if x_reg.shape != (g_k1 - g_k0, g_i1 - g_i0):
            raise ValueError(
                "Imported coord file shape does not match global grid shape"
            )
        pi0 = g_i0 - (gi0 - pad)
        pk0 = g_k0 - (gk0 - pad)
        x_pad[pk0:pk0 + (g_k1 - g_k0), pi0:pi0 + (g_i1 - g_i0)] = x_reg
        z_pad[pk0:pk0 + (g_k1 - g_k0), pi0:pi0 + (g_i1 - g_i0)] = z_reg
    _symmetry_sides(x_pad, ni, nk, physical, offset=pad)
    _symmetry_sides(z_pad, ni, nk, physical, offset=pad)
    return x_pad, z_pad


def generate_local_grid(grid_cfg, gi0: int, ni: int, gk0: int, nk: int,
                        physical, global_shape):
    """Generate a local grid block plus its temporary padded coordinates."""
    x_pad, z_pad = _local_padded_coords(
        grid_cfg, gi0, ni, gk0, nk, physical, global_shape
    )
    start = _LOCAL_PAD - _NGHOSTS
    x = x_pad[start:start + nk + 2 * _NGHOSTS,
              start:start + ni + 2 * _NGHOSTS].clone().contiguous()
    z = z_pad[start:start + nk + 2 * _NGHOSTS,
              start:start + ni + 2 * _NGHOSTS].clone().contiguous()
    gd = Grid(ni, nk, x, z, physical=physical, gi0=gi0, gk0=gk0,
              global_shape=global_shape)
    return gd, (x_pad, z_pad)


def _local_metric_offset(arr_pad: torch.Tensor, indx, coef: torch.Tensor,
                         grid: Grid, axis: int) -> torch.Tensor:
    start = _LOCAL_PAD - _NGHOSTS
    nz, nx = grid.nz, grid.nx
    out = None
    for n, sh in enumerate(indx):
        sh = int(sh)
        if axis == 0:
            sl = arr_pad[start:start + nz, start + sh:start + sh + nx]
        else:
            sl = arr_pad[start + sh:start + sh + nz, start:start + nx]
        term = coef[n] * sl
        out = term if out is None else out + term
    return out


def calc_metric_local(grid: Grid, x_pad: torch.Tensor, z_pad: torch.Tensor,
                      coef=None, indx=None) -> None:
    """Calculate metric terms on a local block including split-side ghosts."""
    if coef is None or indx is None:
        from .fd import centered_operator
        c, i = centered_operator()
        if coef is None:
            coef = c
        if indx is None:
            indx = i
    else:
        coef = torch.as_tensor(coef, dtype=torch.float32)
    x_xi = _local_metric_offset(x_pad, indx, coef, grid, 0)
    z_xi = _local_metric_offset(z_pad, indx, coef, grid, 0)
    x_zt = _local_metric_offset(x_pad, indx, coef, grid, 1)
    z_zt = _local_metric_offset(z_pad, indx, coef, grid, 1)
    cross_z = x_xi * z_zt - z_xi * x_zt
    jac_l = torch.sqrt((cross_z * cross_z).to(torch.float64)).to(
        torch.float32
    )
    raw = {
        "jac": jac_l,
        "xi_x": z_zt / jac_l,
        "xi_z": -x_zt / jac_l,
        "zeta_x": -z_xi / jac_l,
        "zeta_z": x_xi / jac_l,
    }
    gn_i, gn_k = grid.global_ni, grid.global_nk
    i_lo = max(0, _NGHOSTS - grid.gi0)
    i_hi = min(grid.nx - 1, _NGHOSTS + (gn_i - 1) - grid.gi0)
    k_lo = max(0, _NGHOSTS - grid.gk0)
    k_hi = min(grid.nz - 1, _NGHOSTS + (gn_k - 1) - grid.gk0)
    for name, values in raw.items():
        arr = torch.zeros((grid.nz, grid.nx), dtype=torch.float32)
        arr[k_lo:k_hi + 1, i_lo:i_hi + 1] =             values[k_lo:k_hi + 1, i_lo:i_hi + 1]
        _symmetry_sides(arr, grid.ni, grid.nk, grid.physical, offset=_NGHOSTS)
        setattr(grid, name, arr)


def import_metric_local(grid: Grid, directory: str) -> None:
    """Read local metric blocks from the global imported metric file."""
    from .io import netcdf as io_netcdf

    names = ["jac", "xi_x", "xi_z", "zeta_x", "zeta_z"]
    gi_first = max(0, grid.gi0 - _NGHOSTS)
    gi_end = min(grid.global_ni, grid.gi0 + grid.ni + _NGHOSTS)
    gk_first = max(0, grid.gk0 - _NGHOSTS)
    gk_end = min(grid.global_nk, grid.gk0 + grid.nk + _NGHOSTS)
    region = io_netcdf.read_metric_region(
        directory, names, gi_first, gi_end, gk_first, gk_end
    )
    i0 = gi_first - grid.gi0 + _NGHOSTS
    k0 = gk_first - grid.gk0 + _NGHOSTS
    for name in names:
        arr = torch.zeros((grid.nz, grid.nx), dtype=torch.float32)
        reg = region[name]
        if reg.shape != (gk_end - gk_first, gi_end - gi_first):
            raise ValueError(
                "Imported metric file shape does not match global grid shape"
            )
        arr[k0:k0 + reg.shape[0], i0:i0 + reg.shape[1]] = reg
        _symmetry_sides(arr, grid.ni, grid.nk, grid.physical, offset=_NGHOSTS)
        setattr(grid, name, arr)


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
                        points_x: torch.Tensor,
                        points_z: torch.Tensor) -> Tuple[float, float]:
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
    # Return fractional offsets relative to the cell lower-left corner; the
    # caller combines them with its small corner offset.  Do not add the
    # absolute grid index and subtract it later: float32 rounding at large
    # indices makes the weight depend on the process block origin.
    frac_i = _f32_t(min_i) / denom
    frac_k = _f32_t(min_k) / denom
    return float(frac_i), float(frac_k)


def depth_to_axis_values(xs: torch.Tensor, zs: torch.Tensor,
                         xmin: float, xmax: float, sx: float,
                         sz: float) -> float:
    """Existing depth-to-absolute-z algorithm on one surface coordinate row."""
    sx_t = _f32_t(sx)
    sz_t = _f32_t(sz)
    if float(sx_t) < xmin or float(sx_t) > xmax:
        return float(sz_t)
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


def surface_coords(grid_cfg, shape):
    """Return the top interior row coordinates without building the grid."""
    ni, nk = int(shape[0]), int(shape[1])
    if grid_cfg.type == "cartesian":
        dx, dz = grid_cfg.spacing
        x0, z0 = grid_cfg.origin
        dx_t = torch.tensor(dx, dtype=torch.float32)
        dz_t = torch.tensor(dz, dtype=torch.float32)
        x_start = torch.tensor(x0, dtype=torch.float32) + (
            torch.tensor(-_NGHOSTS, dtype=torch.float32) * dx_t
        )
        z_start = torch.tensor(z0, dtype=torch.float32) + (
            torch.tensor(-_NGHOSTS, dtype=torch.float32) * dz_t
        )
        idx_i = (
            torch.arange(ni, dtype=torch.int64) + _NGHOSTS
        ).to(torch.float32)
        xs = x_start + idx_i * dx_t
        row_index = torch.tensor([_NGHOSTS + nk - 1], dtype=torch.int64)
        z_row = z_start + row_index.to(torch.float32) * dz_t
        zs = z_row.expand(ni).clone()
        return xs, zs
    if grid_cfg.type == "import":
        from .io import netcdf as io_netcdf
        xrow, zrow = io_netcdf.read_coord_region(
            grid_cfg.directory, 0, ni, nk - 1, nk
        )
        return (xrow.reshape(-1).contiguous(),
                zrow.reshape(-1).contiguous())
    raise ValueError(f"unsupported grid type: {grid_cfg.type}")


def coord_to_local_index(
    grid: Grid, sx: float, sz: float, local_claim: bool = False
) -> Tuple[int, int, int, float, float]:
    """Locate a physical point relative to the nearest grid node.

    Returns ``(inside, min_i, min_k, di, dk)`` where ``min_i/min_k`` are
    local-array indices of the nearest node and ``di/dk`` are the fractional
    offsets to the containing-cell parametric coordinate.  In serial/full
    grids the nearest node must be in the interior.  With ``local_claim=True``
    on an MPI block the nearest node may lie in a ghost layer so points in a
    cell crossing a process seam are still found; ownership is decided after
    shifting negative offsets to the containing cell's lower-left node in
    :func:`resolve_stations`.
    """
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
    full_grid = (
        int(getattr(grid, "gi0", 0)) == 0 and
        int(getattr(grid, "gk0", 0)) == 0 and
        grid.ni == grid.global_ni and grid.nk == grid.global_nk
    )
    if (not local_claim or full_grid) and not _is_inner(
        grid, min_i, min_k
    ):
        return 0, -1000, -1000, 0.0, 0.0
    if local_claim and not (0 <= min_i < grid.nx and 0 <= min_k < grid.nz):
        return 0, -1000, -1000, 0.0, 0.0
    for kk in range(2):
        for ii in range(2):
            cur_i = min_i - 1 + ii
            cur_k = min_k - 1 + kk
            if local_claim and (
                cur_i < 0 or cur_i + 1 >= grid.nx or
                cur_k < 0 or cur_k + 1 >= grid.nz
            ):
                continue
            pxs = []
            pzs = []
            for n3 in range(2):
                for n1 in range(2):
                    gi = cur_i + n1
                    gk = cur_k + n3
                    pxs.append(grid.x[gk, gi])
                    pzs.append(grid.z[gk, gi])
            px = torch.stack(pxs)
            pz = torch.stack(pzs)
            if _is_point_in_quad(sx_t, sz_t, px, pz):
                frac_i, frac_k = _coord2index_sample(
                    sx_t, sz_t, px, pz
                )
                # Combine the small cell-corner offset (-1 or 0 relative to
                # the nearest node) with the cell-local fraction instead of
                # subtracting two large absolute indices.
                di = _f32_t(cur_i - min_i) + _f32_t(frac_i)
                dk = _f32_t(cur_k - min_k) + _f32_t(frac_k)
                return 1, min_i, min_k, float(di), float(dk)
    return 1, -1000, -1000, 0.0, 0.0


def resolve_stations(grid: Grid, stations, local_claim: bool = False,
                     global_shape=None) -> Dict[str, object]:
    """Resolve station coordinates to grid nodes and interpolation weights.

    For physical stations on an MPI local block (``local_claim=True``), the
    containing cell is found from the nearest-node offsets returned by
    :func:`coord_to_local_index`; negative fractional offsets are shifted to
    the containing cell's lower-left node, and the station is claimed only if
    that lower-left node lies in the local interior.  Cells crossing process
    seams therefore belong to exactly one block (the one owning the
    lower-left node).  On a full/serial grid the legacy nearest-node-interior
    rule is preserved.  Index-coordinate stations are absolute indices and
    are claimed by the block whose local interior contains the node.
    """
    located = []
    skipped = []
    gi0 = int(getattr(grid, "gi0", 0))
    gk0 = int(getattr(grid, "gk0", 0))
    for st in stations:
        rx = _f32_t(st["x"])
        rz = _f32_t(st["z"])
        is_coord = int(st["is_coord"])
        is_depth = int(st["is_depth"])
        if is_coord == 0 and is_depth == 1:
            raise ValueError(
                "coordinate_type 'index' with depth_from_surface=true is no "
                "longer supported; use absolute grid indices "
                "(depth_from_surface=false) instead"
            )
        rx_inc = _f32_t(0.0)
        rz_inc = _f32_t(0.0)
        if is_coord == 0:
            rx = rx + _f32_t(grid.fdx_nghosts)
            rz = rz + _f32_t(grid.fdz_nghosts)
            ix = int(float(rx))
            iz = int(float(rz))
            rx_inc = rx - _f32_t(ix)
            rz_inc = rz - _f32_t(iz)
            if local_claim:
                local_ix = ix - gi0
                local_iz = iz - gk0
                if not _is_inner(grid, local_ix, local_iz):
                    skipped.append(st["name"])
                    continue
                rx = grid.x[local_iz, local_ix]
                rz = grid.z[local_iz, local_ix]
                located.append({
                    "name": st["name"],
                    "x": float(rx),
                    "z": float(rz),
                    "di": float(rx_inc),
                    "dk": float(rz_inc),
                    "i": int(ix),
                    "k": int(iz),
                })
                continue
        else:
            # rxi/rzi are exact nearest-node-relative offsets computed from
            # the cell-local fractional sample (no large-index subtraction).
            _, ix, iz, rxi, rzi = coord_to_local_index(
                grid, float(rx), float(rz), local_claim=local_claim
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
            out_i, out_k = int(ix), int(iz)
        else:
            out_i = int(ix) + (gi0 if local_claim else 0)
            out_k = int(iz) + (gk0 if local_claim else 0)
        located.append({
            "name": st["name"],
            "x": float(rx),
            "z": float(rz),
            "di": float(rx_inc),
            "dk": float(rz_inc),
            "i": out_i,
            "k": out_k,
        })
    return {"stations": located, "skipped": skipped}
