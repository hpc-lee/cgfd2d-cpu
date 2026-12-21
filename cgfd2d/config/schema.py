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

# Recognized JSON keys, used to warn about typos and silently ignored options.
TOP_LEVEL_KEYS = (
    "number_of_total_grid_points_x",
    "number_of_total_grid_points_z",
    "size_of_time_step",
    "number_of_time_steps",
    "time_window_length",
    "time_start",
    "check_stability",
    "boundary_x_left",
    "boundary_x_right",
    "boundary_z_bottom",
    "boundary_z_top",
    "grid_generation_method",
    "is_export_grid",
    "grid_export_dir",
    "metric_calculation_method",
    "is_export_metric",
    "medium",
    "visco_config",
    "is_export_media",
    "media_export_dir",
    "in_source_file",
    "is_export_source",
    "source_export_dir",
    "output_dir",
    "in_station_file",
    "receiver_line",
    "snapshot",
    "check_nan_every_nummber_of_steps",
    "output_all",
)
BOUNDARY_KEYS = ("cfspml", "ablexp", "free")
CFSPML_KEYS = ("number_of_layers", "alpha_max", "beta_max", "ref_vel")
ABLEXP_KEYS = ("number_of_layers", "ref_vel")
GRID_METHOD_KEYS = ("cartesian", "import")
CARTESIAN_KEYS = ("origin", "inteval", "interval")
METRIC_KEYS = ("calculate", "import")
MEDIUM_KEYS = (
    "type",
    "input_way",
    "code",
    "import",
    "infile_layer",
    "infile_grid",
    "equivalent_medium_method",
)
VISCO_KEYS = (
    "visco_type",
    "type",
    "Qs_freq",
    "number_of_maxwell",
    "refer_freq",
    "min_freq",
    "max_freq",
)
RECEIVER_LINE_KEYS = (
    "name",
    "grid_index_start",
    "grid_index_incre",
    "grid_index_count",
)
SNAPSHOT_KEYS = (
    "name",
    "grid_index_start",
    "grid_index_count",
    "grid_index_incre",
    "time_index_start",
    "time_index_incre",
    "save_velocity",
    "save_stress",
    "save_strain",
)
