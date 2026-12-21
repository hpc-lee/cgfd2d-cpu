"""Public facade for the solver package."""

from ..io.station import parse_station_file
from .outputs import write_outputs
from .runner import run_simulation, run_simulation_from_file
from .setup import prepare_grid, prepare_medium, prepare_metric
from .strain import compute_strain_traces
from .time import _keep_three_digits, resolve_time

__all__ = [
    "run_simulation",
    "run_simulation_from_file",
    "parse_station_file",
    "prepare_grid",
    "prepare_metric",
    "prepare_medium",
    "resolve_time",
    "compute_strain_traces",
    "write_outputs",
    "_keep_three_digits",
]
