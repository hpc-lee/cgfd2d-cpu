"""Parser for the regular-grid (.md2grd) media ASCII table."""

from __future__ import annotations

import math
from typing import Any, Dict, Iterator, List

import torch

from ..numeric import f32
from .text import iter_media_tokens

MEDIA_TYPE_CODES = {
    "one_component": 0,
    "acoustic_isotropic": 10,
    "elastic_isotropic": 21,
    "elastic_vti_prem": 22,
    "elastic_vti_thomsen": 23,
    "elastic_vti_cij": 24,
    "elastic_tti_thomsen": 25,
    "elastic_tti_bond": 26,
    "elastic_aniso_cij": 27,
}

# Grid fields per row; elevation is always the first column.
GRID_FIELDS = {
    "one_component": ["elevation", "var"],
    "acoustic_isotropic": ["elevation", "rho", "vp"],
    "elastic_isotropic": ["elevation", "rho", "vp", "vs"],
    "elastic_vti_prem": ["elevation", "rho", "vph", "vpv", "vsv", "eta"],
    "elastic_vti_thomsen": ["elevation", "rho", "vp0", "vs0", "epsilon", "delta"],
    "elastic_vti_cij": ["elevation", "rho", "c11", "c33", "c55", "c13"],
    "elastic_tti_thomsen": [
        "elevation", "rho", "vp0", "vs0", "epsilon", "delta", "dip",
    ],
    "elastic_tti_bond": [
        "elevation", "rho", "c11", "c33", "c55", "c13", "dip",
    ],
    "elastic_aniso_cij": [
        "elevation", "rho", "c11", "c13", "c15", "c33", "c35", "c55",
    ],
}

# Base property names without the leading elevation column.
MEDIA_FIELDS = {
    name: columns[1:] for name, columns in GRID_FIELDS.items()
}


def _f32(token: str) -> float:
    return f32(token)


def _tokens(path: str) -> Iterator[str]:
    return iter_media_tokens(path)


def _next_tokens(it: Iterator[str], n: int, what: str) -> List[str]:
    out = []
    for _ in range(n):
        try:
            out.append(next(it))
        except StopIteration:
            raise ValueError(f"Error: Insufficient data in {what}")
    return out


def _check_media_type(media_type: str, path: str) -> None:
    if media_type not in MEDIA_TYPE_CODES:
        raise ValueError(
            f"Error: media_type={media_type} is not supported, please check "
            f"{path}"
        )


def parse_grid_file(path: str, Xmin: float, Xmax: float) -> Dict[str, Any]:
    """Parse a regular-grid media file (.md2grd) restricted to [Xmin, Xmax].

    File layout: media type, NI rows, then ``NX MINX DX``, followed by
    ``NI * NX`` entries of ``elevation prop_1 ... prop_p`` ordered by row
    (top to bottom) and then by column.
    """
    toks = list(_tokens(path))
    if not toks:
        raise ValueError(
            f"Error: The GRID MEDIA FILE is wrong, please give a media_type! "
            f"({path})"
        )
    media_type = toks[0]
    _check_media_type(media_type, path)
    pos = 1
    if pos >= len(toks):
        raise ValueError(
            f"Error: The GRID MEDIA FILE is wrong, please give the number "
            f"of rows! ({path})"
        )
    try:
        NI = int(toks[pos])
    except ValueError:
        raise ValueError(
            f"Error: The GRID MEDIA FILE is wrong, please give the number "
            f"of rows! ({path})"
        )
    pos += 1
    if NI < 1:
        raise ValueError("Error: No enough rows (minimum is 1)!")
    if pos + 3 > len(toks):
        raise ValueError(
            f"Error: please check the given media mesh range in {path}!"
        )
    try:
        NX = int(toks[pos])
        MINX = _f32(toks[pos + 1])
        DX = _f32(toks[pos + 2])
    except ValueError:
        raise ValueError(
            f"Error: please check the given media mesh range in {path}!"
        )
    pos += 3
    if NX < 2:
        raise ValueError("Error: No enough point (NX >= 2)!")
    if float(DX) <= 0.0:
        raise ValueError("Error: grid media DX must be > 0!")

    Xmin32 = _f32(Xmin)
    Xmax32 = _f32(Xmax)
    ratio0 = _f32(_f32(Xmin32 - MINX) / DX)
    ix0 = int(float(ratio0))
    ratio1 = _f32(_f32(Xmax32 - MINX) / DX)
    ix1 = int(math.ceil(float(ratio1)))
    nx = ix1 - ix0 + 1
    minx = _f32(_f32(_f32(ix0) * DX) + MINX)

    if ix0 < 0 or ix1 >= NX or nx <= 0:
        raise ValueError(
            "Error: The given media range is smaller than the calculation "
            "grid range in x-direction!"
        )

    columns = GRID_FIELDS[media_type]
    ncol = len(columns)
    nvalues = NI * NX * ncol
    if pos + nvalues > len(toks):
        raise ValueError(f"Error: Insufficient data in {path}")
    values = torch.tensor(
        [float(tok) for tok in toks[pos:pos + nvalues]],
        dtype=torch.float32,
    ).reshape(NI, NX, ncol)
    sub = values[:, ix0:ix1 + 1, :]
    if sub.shape[1] != nx:
        raise ValueError(
            "Error: media grid x range does not match the requested columns!"
        )

    result: Dict[str, Any] = {
        "media_type": media_type,
        "media_type_code": MEDIA_TYPE_CODES[media_type],
        "NI": NI,
        "NX": nx,
        "MINX": float(minx),
        "DX": float(DX),
    }
    for j, name in enumerate(columns):
        result[name] = sub[:, :, j].contiguous().reshape(-1)
    return result
