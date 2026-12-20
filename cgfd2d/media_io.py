"""Parsers for the 2D layer (.md2lay) and grid (.md2grd) media ASCII files."""

from __future__ import annotations

import math
from typing import Any, Dict, Iterator, List

import numpy as np


def _f32(token: str) -> np.float32:
    return np.float32(token)


def _tokens(path: str) -> Iterator[str]:
    with open(path, "r", encoding="utf-8") as f:
        for line in f:
            if line.startswith("#") or line.startswith("\n"):
                continue
            for tok in line.split():
                yield tok


def _next_tokens(it: Iterator[str], n: int, what: str) -> List[str]:
    out = []
    for _ in range(n):
        try:
            out.append(next(it))
        except StopIteration:
            raise ValueError(f"Error: Insufficient data in {what}")
    return out


def _check_media_type(media_type: str, path: str) -> None:
    if media_type == "elastic_isotropic":
        return
    supported = {
        "one_component",
        "acoustic_isotropic",
        "elastic_isotropic",
        "elastic_vti_prem",
        "elastic_vti_thomsen",
        "elastic_vti_cij",
        "elastic_tti_thomsen",
        "elastic_tti_bond",
        "elastic_aniso_cij",
    }
    if media_type not in supported:
        raise ValueError(
            f"Error: media_type={media_type} is not supported, please check "
            f"{path}"
        )
    raise NotImplementedError(
        f"media_type={media_type} is not supported in Phase 1; only "
        "elastic_isotropic is implemented"
    )


def parse_layer_file(path: str) -> Dict[str, Any]:
    """Parse a 2D layer file (.md2lay) with elastic_isotropic properties."""
    it = _tokens(path)
    try:
        media_type = next(it)
    except StopIteration:
        raise ValueError(
            f"Error: Please give a media_type in {path}"
        )
    _check_media_type(media_type, path)

    try:
        NI = int(next(it))
    except (StopIteration, ValueError):
        raise ValueError(
            f"Error: please give a number of layers in {path}"
        )
    if NI < 1:
        raise ValueError(
            f"Error: No enough interfaces (minimum is 1), please check file "
            f"{path}"
        )

    interfaces = []
    for ni in range(NI):
        try:
            npoint = int(next(it))
        except (StopIteration, ValueError):
            raise ValueError(
                f"Error: please check the given interfaces mesh in {path}"
            )
        if npoint < 2:
            raise ValueError(
                f"Error: No enough point (minimum is 2), please check file "
                f"{path}"
            )

        xloc = np.zeros(npoint, dtype=np.float32)
        elevation = np.zeros(npoint, dtype=np.float32)
        rho = np.zeros(npoint, dtype=np.float32)
        rho_grad = np.zeros(npoint, dtype=np.float32)
        rho_pow = np.zeros(npoint, dtype=np.float32)
        vp = np.zeros(npoint, dtype=np.float32)
        vp_grad = np.zeros(npoint, dtype=np.float32)
        vp_pow = np.zeros(npoint, dtype=np.float32)
        vs = np.zeros(npoint, dtype=np.float32)
        vs_grad = np.zeros(npoint, dtype=np.float32)
        vs_pow = np.zeros(npoint, dtype=np.float32)

        for ip in range(npoint):
            vals = _next_tokens(it, 11, path)
            xloc[ip] = _f32(vals[0])
            elevation[ip] = _f32(vals[1])
            rho[ip] = _f32(vals[2])
            rho_grad[ip] = _f32(vals[3])
            rho_pow[ip] = _f32(vals[4])
            vp[ip] = _f32(vals[5])
            vp_grad[ip] = _f32(vals[6])
            vp_pow[ip] = _f32(vals[7])
            vs[ip] = _f32(vals[8])
            vs_grad[ip] = _f32(vals[9])
            vs_pow[ip] = _f32(vals[10])
            if ip > 0 and xloc[ip] < xloc[ip - 1]:
                raise ValueError(
                    f"Error: interface point must be sorted in increasing X, "
                    f"please check #{ip} point of #{ni} interface in {path}"
                )

        interfaces.append(
            {
                "npoint": npoint,
                "xloc": xloc,
                "elevation": elevation,
                "rho": rho,
                "rho_grad": rho_grad,
                "rho_pow": rho_pow,
                "vp": vp,
                "vp_grad": vp_grad,
                "vp_pow": vp_pow,
                "vs": vs,
                "vs_grad": vs_grad,
                "vs_pow": vs_pow,
            }
        )

    return {
        "media_type": media_type,
        "NI": NI,
        "interfaces": interfaces,
    }


def parse_grid_file(path: str, Xmin: float, Xmax: float) -> Dict[str, Any]:
    """Parse a 2D grid media file (.md2grd) restricted to [Xmin, Xmax]."""
    it = _tokens(path)
    try:
        media_type = next(it)
    except StopIteration:
        raise ValueError(
            f"Error: The GRID MEDIA FILE is wrong, please give a media_type! "
            f"({path})"
        )
    _check_media_type(media_type, path)

    try:
        NL = int(next(it))
    except (StopIteration, ValueError):
        raise ValueError(
            f"Error: The GRID MEDIA FILE is wrong, please give a number of "
            f"layers! ({path})"
        )
    if NL < 1:
        raise ValueError("Error: No enough layers (minimum is 1)!")

    NGz = []
    for i in range(NL):
        try:
            NGz.append(int(next(it)))
        except (StopIteration, ValueError):
            raise ValueError(
                f"Error: please give the number of grids in the {i}-th layer! "
                f"({path})"
            )
    NI = int(sum(NGz))

    try:
        NX = int(next(it))
        MINX = _f32(next(it))
        DX = _f32(next(it))
    except (StopIteration, ValueError):
        raise ValueError(
            f"Error: please check the given interfaces mesh in {path}!"
        )
    if NX < 2:
        raise ValueError("Error: No enough point (NX >= 2)!")

    Xmin32 = _f32(Xmin)
    Xmax32 = _f32(Xmax)
    ratio0 = _f32(_f32(Xmin32 - MINX) / DX)
    ix0 = int(float(ratio0))
    ratio1 = _f32(_f32(Xmax32 - MINX) / DX)
    ix1 = int(math.ceil(float(ratio1)))
    nx = ix1 - ix0 + 1
    minx = _f32(_f32(_f32(ix0) * DX) + MINX)

    if ix0 < 0 or ix1 > NX or nx <= 0:
        raise ValueError(
            "Error: The given media range is smaller than the calculation "
            "grid range in x-direction!"
        )

    inter_line = nx
    inter_slice = inter_line * NI
    elevation = np.zeros(inter_slice, dtype=np.float32)
    rho = np.zeros(inter_slice, dtype=np.float32)
    vp = np.zeros(inter_slice, dtype=np.float32)
    vs = np.zeros(inter_slice, dtype=np.float32)

    for ni in range(NI):
        for ix in range(NX):
            vals = _next_tokens(it, 4, path)
            if ix >= ix0 and ix <= ix1:
                ip = (ix - ix0) + ni * inter_line
                elevation[ip] = _f32(vals[0])
                rho[ip] = _f32(vals[1])
                vp[ip] = _f32(vals[2])
                vs[ip] = _f32(vals[3])

    # checkGridData: adjacent layer boundary elevations must match
    if NL >= 2:
        ipoint = 0
        for i in range(NL - 1):
            ipoint += NGz[i]
            for indx in range(nx):
                indx_top = indx + (ipoint - 1) * nx
                indx_bot = indx + ipoint * nx
                if elevation[indx_top] != elevation[indx_bot]:
                    raise ValueError(
                        f"Error: The last elevations of #{i} layer should "
                        f"equal to the first elevations of #{i + 1} layer!, "
                        f"please check {path}!"
                    )

    return {
        "media_type": media_type,
        "NL": NL,
        "NGz": NGz,
        "NI": NI,
        "NX": nx,
        "MINX": float(minx),
        "DX": float(DX),
        "elevation": elevation,
        "rho": rho,
        "vp": vp,
        "vs": vs,
    }
