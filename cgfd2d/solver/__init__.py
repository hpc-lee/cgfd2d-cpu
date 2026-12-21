"""Public facade for the solver package."""

from ..io.station import parse_station_file
from .outputs import write_outputs
from .runner import run_config, run_from_config_file
from .setup import prepare_grid, prepare_medium
from .strain import compute_strain_traces
from .time import _keep_three_digits, _log, resolve_time

# Compatibility aliases for historically imported private helpers.
_resolve_time = resolve_time
_compute_strain_traces = compute_strain_traces

__all__ = [
    "run_config",
    "run_from_config_file",
    "parse_station_file",
    "prepare_grid",
    "prepare_medium",
    "resolve_time",
    "compute_strain_traces",
    "write_outputs",
    "_keep_three_digits",
    "_log",
]
