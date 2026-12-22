"""Parser for the regular-grid (.md2grd) media ASCII table."""

from __future__ import annotations

import math
from typing import Any, Dict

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


def _check_media_type(media_type: str, path: str) -> None:
    if media_type not in MEDIA_TYPE_CODES:
        raise ValueError(
            f"Error: media_type={media_type} is not supported, please check "
            f"{path}"
        )


def parse_grid_file(path: str, Xmin: float, Xmax: float) -> Dict[str, Any]:
    """Parse a layered regular-grid media file (.md2grd) within [Xmin, Xmax].

    File layout: media type, layer count NL, NGz for each layer, then
    ``NX MINX DX``, followed by ``NI * NX`` entries grouped by layer and row
    (top to bottom) and then by column.  Adjacent layers repeat the interface
    elevation row.
    """
    toks = list(iter_media_tokens(path))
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
            f"Error: The GRID MEDIA FILE is wrong, please give a number of "
            f"layers! ({path})"
        )
    try:
        NL = int(toks[pos])
    except ValueError:
        raise ValueError(
            f"Error: The GRID MEDIA FILE is wrong, please give a number of "
            f"layers! ({path})"
        )
    pos += 1
    if NL < 1:
        raise ValueError("Error: No enough layers (minimum is 1)!")
    NGz = []
    for i in range(NL):
        if pos >= len(toks):
            raise ValueError(
                f"Error: please give the number of grids in the {i}-th "
                f"layer! ({path})"
            )
        try:
            n = int(toks[pos])
        except ValueError:
            raise ValueError(
                f"Error: please give the number of grids in the {i}-th "
                f"layer! ({path})"
            )
        if n < 1:
            raise ValueError(
                f"Error: each layer must have at least one row ({path})"
            )
        NGz.append(n)
        pos += 1
    NI = int(sum(NGz))

    if pos + 3 > len(toks):
        raise ValueError(
            f"Error: please check the given interfaces mesh in {path}!"
        )
    try:
        NX = int(toks[pos])
        MINX = f32(toks[pos + 1])
        DX = f32(toks[pos + 2])
    except ValueError:
        raise ValueError(
            f"Error: please check the given interfaces mesh in {path}!"
        )
    pos += 3
    if NX < 2:
        raise ValueError("Error: No enough point (NX >= 2)!")
    if float(DX) <= 0.0:
        raise ValueError("Error: grid media DX must be > 0!")

    Xmin32 = f32(Xmin)
    Xmax32 = f32(Xmax)
    ratio0 = f32(f32(Xmin32 - MINX) / DX)
    ix0 = int(float(ratio0))
    ratio1 = f32(f32(Xmax32 - MINX) / DX)
    ix1 = int(math.ceil(float(ratio1)))
    nx = ix1 - ix0 + 1
    minx = f32(f32(f32(ix0) * DX) + MINX)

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
    if NL >= 2:
        ipoint = 0
        for i in range(NL - 1):
            ipoint += NGz[i]
            if not bool(torch.equal(values[ipoint - 1, :, 0],
                                    values[ipoint, :, 0])):
                raise ValueError(
                    f"Error: The last elevations of #{i} layer should "
                    f"equal to the first elevations of #{i + 1} layer!, "
                    f"please check {path}!"
                )
    sub = values[:, ix0:ix1 + 1, :]
    if sub.shape[1] != nx:
        raise ValueError(
            "Error: media grid x range does not match the requested columns!"
        )

    result: Dict[str, Any] = {
        "media_type": media_type,
        "media_type_code": MEDIA_TYPE_CODES[media_type],
        "NL": NL,
        "NGz": NGz,
        "NI": NI,
        "NX": nx,
        "MINX": float(minx),
        "DX": float(DX),
    }
    for j, name in enumerate(columns):
        result[name] = sub[:, :, j].contiguous().reshape(-1)
    return result
