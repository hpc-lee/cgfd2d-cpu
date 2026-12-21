"""Typed configuration models for the simulation JSON file."""

from __future__ import annotations

from dataclasses import asdict, dataclass, field
from typing import Any, Dict, List, Tuple


@dataclass
class TimeConfig:
    size_of_time_step: float
    number_of_time_steps: int
    time_window_length: float
    time_start: float
    check_stability: int


@dataclass
class SideBoundaryConfig:
    pml: int = 0
    ablexp: int = 0
    free_surf: int = 0
    num_layers: int = 0
    alpha_max: float = 0.0
    beta_max: float = 0.0
    ref_vel: float = 0.0


@dataclass
class BoundaryConfig:
    x_left: SideBoundaryConfig = field(default_factory=SideBoundaryConfig)
    x_right: SideBoundaryConfig = field(default_factory=SideBoundaryConfig)
    z_bottom: SideBoundaryConfig = field(default_factory=SideBoundaryConfig)
    z_top: SideBoundaryConfig = field(default_factory=SideBoundaryConfig)

    def to_dict(self) -> Dict[str, Dict[str, Any]]:
        return {
            name: asdict(getattr(self, name))
            for name in ("x_left", "x_right", "z_bottom", "z_top")
        }


@dataclass
class GridConfig:
    method: str
    origin: Tuple[float, float]
    interval: Tuple[float, float]
    import_dir: str = ""


@dataclass
class MetricConfig:
    method: str = "calculate"
    import_dir: str = ""


@dataclass
class ViscoConfig:
    type: str = ""
    kind: int = 0
    Qs_freq: float = 0.0
    number_of_maxwell: int = 0
    refer_freq: float = 0.0
    min_freq: float = 0.0
    max_freq: float = 0.0


@dataclass
class MediumConfig:
    type: str
    kind: int
    input_way: str
    code: str = ""
    import_dir: str = ""
    infile_layer: str = ""
    infile_grid: str = ""
    equivalent_medium_method: str = "loc"
    visco_kind: int = 0
    nmaxwell: int = 0
    visco: ViscoConfig = field(default_factory=ViscoConfig)


@dataclass
class ReceiverLineConfig:
    name: str
    start_i: int
    start_k: int
    inc_i: int
    inc_k: int
    count: int

    def to_dict(self) -> Dict[str, Any]:
        return asdict(self)


@dataclass
class SnapshotConfig:
    name: str
    start_i: int
    start_k: int
    count_i: int
    count_k: int
    inc_i: int = 1
    inc_k: int = 1
    time_start: int = 0
    time_incre: int = 1
    save_velocity: int = 0
    save_stress: int = 0
    save_strain: int = 0

    def to_dict(self) -> Dict[str, Any]:
        return asdict(self)


@dataclass
class SourceConfig:
    evtnm: str
    in_num_source: int
    stf_given: int
    stf_length: float
    stf_dt: float
    stf_nt: int
    cmp_type: int
    mechanism_type: int
    is_coord: int
    is_depth: int
    sources: List[Dict[str, Any]]

    def to_dict(self) -> Dict[str, Any]:
        return {
            "evtnm": self.evtnm,
            "in_num_source": self.in_num_source,
            "stf_given": self.stf_given,
            "stf_length": self.stf_length,
            "stf_dt": self.stf_dt,
            "stf_nt": self.stf_nt,
            "cmp_type": self.cmp_type,
            "mechanism_type": self.mechanism_type,
            "is_coord": self.is_coord,
            "is_depth": self.is_depth,
            "sources": self.sources,
        }


@dataclass
class SimulationConfig:
    ni: int
    nk: int
    size_of_time_step: float
    number_of_time_steps: int
    time_window_length: float
    time_start: float
    check_stability: int
    boundary: BoundaryConfig
    grid: GridConfig
    is_export_grid: int
    grid_export_dir: str
    metric: MetricConfig
    is_export_metric: int
    medium: MediumConfig
    visco_config: ViscoConfig
    is_export_media: int
    media_export_dir: str
    source_file: str
    output_dir: str
    station_file: str
    receiver_lines: List[ReceiverLineConfig]
    snapshots: List[SnapshotConfig]
    raw: Dict[str, Any] = field(default_factory=dict, repr=False)

    def summary(self) -> str:
        return (
            f"medium={self.medium.type} grid={self.ni}x{self.nk} "
            f"dt={self.size_of_time_step:g} steps={self.number_of_time_steps}"
        )
