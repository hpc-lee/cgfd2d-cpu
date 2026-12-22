"""NetCDF input/output for cgfd2d grid, metric, media, and snapshots."""

from __future__ import annotations

import math
import os
from typing import Any, Dict

import torch
from netCDF4 import Dataset


def _ensure_dir(path: str) -> None:
    if path:
        os.makedirs(path, exist_ok=True)


def _read_dataset(ds: Dataset) -> None:
    # Disable masked-array output so netCDF4 hands back plain arrays that can
    # be converted immediately to torch tensors.
    ds.set_auto_mask(False)


def _to_tensor(value: Any, dtype=torch.float32) -> torch.Tensor:
    return torch.as_tensor(value, dtype=dtype)


def _to_netcdf_array(value: Any) -> Any:
    tensor = torch.as_tensor(value)
    tensor = tensor.detach().cpu().contiguous()
    return tensor.__array__()


def _int32_attr(values) -> Any:
    return torch.tensor(values, dtype=torch.int32).__array__()


def counts_1based(nx: int, nz: int, subs, subc, subt):
    """Compute sample counts with 1-based start/count/stride."""
    if subc[0] == -1:
        xc = int(math.ceil((nx - subs[0] + 1) / subt[0]))
    else:
        xc = int(subc[0])
    if subc[1] == -1:
        zc = int(math.ceil((nz - subs[1] + 1) / subt[1]))
    else:
        zc = int(subc[1])
    return xc, zc


def subsample_bounds(nx: int, nz: int, subs, subc, subt):
    """Return (x0, z0, x1, z1) zero-based Python slice bounds."""
    xc, zc = counts_1based(nx, nz, subs, subc, subt)
    x0 = int(subs[0]) - 1
    z0 = int(subs[1]) - 1
    x1 = x0 + (xc - 1) * int(subt[0]) + 1
    z1 = z0 + (zc - 1) * int(subt[1]) + 1
    return x0, z0, x1, z1


def read_2d_var(ds, varnm, subs, subc, subt, time_index=None):
    """Read a (k, i) variable with 1-based [x, z] sub-sampling."""
    _read_dataset(ds)
    xzc = ds.getncattr("count_of_physical_points")
    nx, nz = int(xzc[0]), int(xzc[1])
    x0, z0, x1, z1 = subsample_bounds(nx, nz, subs, subc, subt)
    data = ds[varnm]
    if time_index is not None:
        v = data[time_index, z0:z1:int(subt[1]), x0:x1:int(subt[0])]
    else:
        v = data[z0:z1:int(subt[1]), x0:x1:int(subt[0])]
    return _to_tensor(v)


def _read_variable(ds: Dataset, name: str) -> torch.Tensor:
    _read_dataset(ds)
    return _to_tensor(ds.variables[name][:]).contiguous()


def read_coord_file(directory: str):
    path = os.path.join(directory, "coord_px0_pz0.nc")
    with Dataset(path, "r") as ds:
        x = _read_variable(ds, "x")
        z = _read_variable(ds, "z")
    return x, z


def read_metric_file(directory: str):
    path = os.path.join(directory, "metric_px0_pz0.nc")
    names = ["jac", "xi_x", "xi_z", "zeta_x", "zeta_z"]
    out = {}
    with Dataset(path, "r") as ds:
        for name in names:
            out[name] = _read_variable(ds, name)
    return out



def read_coord_region(directory: str, i0: int, i1: int, k0: int, k1: int):
    """Read a physical (k, i) coordinate window without loading the full grid."""
    if i1 <= i0 or k1 <= k0:
        raise ValueError("coordinate read region is empty")
    path = os.path.join(directory, "coord_px0_pz0.nc")
    with Dataset(path, "r") as ds:
        _read_dataset(ds)
        x = _to_tensor(ds.variables["x"][k0:k1, i0:i1]).contiguous()
        z = _to_tensor(ds.variables["z"][k0:k1, i0:i1]).contiguous()
    return x, z


def read_metric_region(directory: str, names, i0: int, i1: int,
                       k0: int, k1: int) -> Dict[str, torch.Tensor]:
    """Read physical metric windows without loading the full arrays."""
    if i1 <= i0 or k1 <= k0:
        raise ValueError("metric read region is empty")
    path = os.path.join(directory, "metric_px0_pz0.nc")
    out = {}
    with Dataset(path, "r") as ds:
        _read_dataset(ds)
        for name in names:
            out[name] = _to_tensor(
                ds.variables[name][k0:k1, i0:i1]
            ).contiguous()
    return out

def _create_2d_variable(ds: Dataset, name: str):
    return ds.createVariable(name, "f4", ("k", "i"))


def write_coord_file(directory: str, x: torch.Tensor, z: torch.Tensor,
                     ni: int, nk: int) -> None:
    _ensure_dir(directory)
    path = os.path.join(directory, "coord_px0_pz0.nc")
    with Dataset(path, "w", format="NETCDF3_CLASSIC") as ds:
        ds.createDimension("i", ni)
        ds.createDimension("k", nk)
        vx = _create_2d_variable(ds, "x")
        vz = _create_2d_variable(ds, "z")
        ds.setncattr("count_of_physical_points", _int32_attr([ni, nk]))
        vx[:] = _to_netcdf_array(
            torch.as_tensor(x, dtype=torch.float32).reshape(nk, ni)
        )
        vz[:] = _to_netcdf_array(
            torch.as_tensor(z, dtype=torch.float32).reshape(nk, ni)
        )


def write_metric_file(directory: str, metric: Dict[str, torch.Tensor],
                      ni: int, nk: int) -> None:
    _ensure_dir(directory)
    path = os.path.join(directory, "metric_px0_pz0.nc")
    with Dataset(path, "w", format="NETCDF3_CLASSIC") as ds:
        ds.createDimension("i", ni)
        ds.createDimension("k", nk)
        var_names = ["jac", "xi_x", "xi_z", "zeta_x", "zeta_z"]
        variables = {
            name: _create_2d_variable(ds, name) for name in var_names
        }
        ds.setncattr("count_of_physical_points", _int32_attr([ni, nk]))
        for name in var_names:
            variables[name][:] = _to_netcdf_array(
                torch.as_tensor(metric[name], dtype=torch.float32).reshape(
                    nk, ni
                )
            )


def write_media_file(directory: str, components: Dict[str, torch.Tensor],
                     ni: int, nk: int) -> None:
    _ensure_dir(directory)
    path = os.path.join(directory, "media_px0_pz0.nc")
    with Dataset(path, "w", format="NETCDF3_CLASSIC") as ds:
        ds.createDimension("i", ni)
        ds.createDimension("k", nk)
        variables = {
            name: _create_2d_variable(ds, name) for name in components
        }
        ds.setncattr("count_of_physical_points", _int32_attr([ni, nk]))
        for name, data in components.items():
            variables[name][:] = _to_netcdf_array(
                torch.as_tensor(data, dtype=torch.float32).reshape(nk, ni)
            )
