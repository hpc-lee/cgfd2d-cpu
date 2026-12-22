"""Media type and field metadata shared with the standalone converter."""

from __future__ import annotations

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



def medium_component_names(kind: int, visco_kind: int = 0,
                           nmaxwell: int = 0) -> list:
    """Return the component variables stored for a medium kind."""
    kind = int(kind)
    names = ["rho"]
    if kind == 1:
        names.append("kappa")
    elif kind == 2:
        names.extend(["lambda", "mu"])
    elif kind == 3:
        names.extend(["c11", "c13", "c33", "c55"])
    elif kind == 4:
        names.extend(["c11", "c13", "c15", "c33", "c35", "c55"])
    elif kind == 5:
        names.extend(["lambda", "mu"])
        if int(visco_kind) == 2:
            names.extend(["Qp", "Qs"])
            for n in range(int(nmaxwell)):
                names.append(f"Ylam{n + 1}")
                names.append(f"Ymu{n + 1}")
        else:
            names.append("Qs")
    else:
        raise ValueError(f"unsupported medium kind: {kind}")
    return names
