"""Configuration constants, defaults, and accepted enumerations."""

from __future__ import annotations

BOUNDARY_SIDE_KEYS = {
    "x_left": "boundary_x_left",
    "x_right": "boundary_x_right",
    "z_bottom": "boundary_z_bottom",
    "z_top": "boundary_z_top",
}

MEDIUM_KINDS = {
    "acoustic_iso": 1,
    "elastic_iso": 2,
    "elastic_vti": 3,
    "elastic_aniso": 4,
    "elastic_viscoelastic_iso": 5,
    "viscoelastic_iso": 5,
}

MEDIUM_INPUT_WAYS = ("code", "import", "infile_layer", "infile_grid")
EQUIVALENT_METHODS = ("loc", "har", "ari", "tti")

VISCO_KINDS = {
    "graves_Qs": 1,
    "gmb": 2,
}
