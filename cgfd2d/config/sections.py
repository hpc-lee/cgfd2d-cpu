"""Pure section parsers/normalizers for the JSON configuration."""

from __future__ import annotations

from typing import Any, Dict, List, Tuple

from ..numeric import f32
from .schema import (
    BOUNDARY_SIDE_KEYS,
    EQUIVALENT_METHODS,
    MEDIUM_INPUT_WAYS,
    MEDIUM_KINDS,
    VISCO_KINDS,
)


def parse_boundary(raw: Dict[str, Any]) -> Dict[str, Dict[str, Any]]:
    result: Dict[str, Dict[str, Any]] = {}
    for name, key in BOUNDARY_SIDE_KEYS.items():
        side = {
            "pml": 0,
            "ablexp": 0,
            "free_surf": 0,
            "num_layers": 0,
            "alpha_max": 0.0,
            "beta_max": 0.0,
            "ref_vel": 0.0,
        }
        block = raw.get(key)
        if isinstance(block, dict):
            if "cfspml" in block and isinstance(block["cfspml"], dict):
                sub = block["cfspml"]
                side["pml"] = 1
                side["num_layers"] = int(sub.get("number_of_layers", 0))
                side["alpha_max"] = float(f32(sub.get("alpha_max", 0.0)))
                side["beta_max"] = float(f32(sub.get("beta_max", 0.0)))
                side["ref_vel"] = float(f32(sub.get("ref_vel", 0.0)))
            if "ablexp" in block and isinstance(block["ablexp"], dict):
                sub = block["ablexp"]
                side["ablexp"] = 1
                side["num_layers"] = int(sub.get("number_of_layers", 0))
                side["ref_vel"] = float(f32(sub.get("ref_vel", 0.0)))
            if "free" in block:
                if name != "z_top":
                    raise NotImplementedError(
                        "free boundary is only supported on boundary_z_top"
                    )
                side["free_surf"] = 1
        result[name] = side
    return result


def parse_time(raw: Dict[str, Any]) -> Tuple[Any, int, Any, Any, int]:
    """Parse/normalize time settings in the original validation order."""
    size_of_time_step = f32(raw.get("size_of_time_step", -1.0))
    number_of_time_steps = int(raw.get("number_of_time_steps", -1))
    time_window_length = f32(raw.get("time_window_length", -1.0))
    time_start = f32(raw.get("time_start", 0.0))
    check_stability = int(raw.get("check_stability", 1))

    if size_of_time_step < 0.0 and time_window_length < 0.0:
        raise ValueError(
            "Error: at least one of size_of_time_step and time_window_length "
            "should be > 0"
        )
    if size_of_time_step > 0.0:
        if number_of_time_steps < 0 and time_window_length < 0.0:
            raise ValueError(
                "Error: both size_of_time_step and time_window_length less 0"
            )
        if number_of_time_steps < 0:
            q = f32(time_window_length / size_of_time_step)
            number_of_time_steps = int(float(q) + 0.5)
        time_window_length = f32(
            size_of_time_step * f32(number_of_time_steps)
        )
    return (
        size_of_time_step,
        number_of_time_steps,
        time_window_length,
        time_start,
        check_stability,
    )


def parse_grid(raw: Dict[str, Any]) -> Dict[str, Any]:
    ggm = raw.get("grid_generation_method", {})
    if not isinstance(ggm, dict):
        ggm = {}
    if "cartesian" in ggm and isinstance(ggm["cartesian"], dict):
        cart = ggm["cartesian"]
        origin = cart.get("origin", [0.0, 0.0])
        interval = cart.get("inteval", cart.get("interval", [0.0, 0.0]))
        return {
            "method": "cartesian",
            "origin": [
                float(f32(origin[0])),
                float(f32(origin[1])),
            ],
            "interval": [
                float(f32(interval[0])),
                float(f32(interval[1])),
            ],
            "import_dir": "",
        }
    if "import" in ggm:
        return {
            "method": "import",
            "origin": [0.0, 0.0],
            "interval": [0.0, 0.0],
            "import_dir": str(ggm["import"]),
        }
    raise ValueError(
        "grid_generation_method must contain 'cartesian' or 'import'"
    )


def parse_metric(raw: Dict[str, Any]) -> Dict[str, Any]:
    mcm = raw.get("metric_calculation_method", {"calculate": 1})
    metric_cfg = {"method": "calculate", "import_dir": ""}
    if isinstance(mcm, dict):
        if "import" in mcm:
            metric_cfg["method"] = "import"
            metric_cfg["import_dir"] = str(mcm["import"])
        elif "calculate" in mcm:
            metric_cfg["method"] = "calculate"
    return metric_cfg


def parse_medium(raw: Dict[str, Any], size_of_time_step: Any) -> Dict[str, Any]:
    med_raw = raw.get("medium", {})
    if not isinstance(med_raw, dict):
        med_raw = {}
    media_type = str(med_raw.get("type", ""))
    if media_type not in MEDIUM_KINDS:
        raise ValueError(f"Unknown medium type: {media_type}")
    medium_kind = MEDIUM_KINDS[media_type]
    input_way = str(med_raw.get("input_way", ""))
    if input_way not in MEDIUM_INPUT_WAYS:
        raise ValueError(f"Unknown medium input_way: {input_way}")
    medium_cfg = {
        "type": media_type,
        "kind": medium_kind,
        "input_way": input_way,
        "code": str(med_raw.get("code", "")),
        "import_dir": str(med_raw.get("import", "")),
        "infile_layer": str(med_raw.get("infile_layer", "")),
        "infile_grid": str(med_raw.get("infile_grid", "")),
        "equivalent_medium_method": str(
            med_raw.get("equivalent_medium_method", "loc")
        ),
    }
    if input_way in ("infile_layer", "infile_grid"):
        if medium_cfg["equivalent_medium_method"] not in EQUIVALENT_METHODS:
            raise ValueError(
                "equivalent_medium_method must be one of loc/har/ari/tti"
            )
    if input_way == "import" and not medium_cfg["import_dir"]:
        raise ValueError("medium.import directory must be specified")
    if input_way == "infile_layer" and not medium_cfg["infile_layer"]:
        raise ValueError("medium.infile_layer path must be specified")
    if input_way == "infile_grid" and not medium_cfg["infile_grid"]:
        raise ValueError("medium.infile_grid path must be specified")
    if medium_kind == 4 and size_of_time_step < 0.0:
        raise ValueError(
            "ERROR: have not implemented dt estimation for anisotropic media"
        )
    return medium_cfg


def parse_visco(raw: Dict[str, Any], medium_cfg: Dict[str, Any],
                medium_kind: int) -> Dict[str, Any]:
    visco_kind = 0
    visco_cfg_raw = raw.get("visco_config", {})
    if not isinstance(visco_cfg_raw, dict):
        visco_cfg_raw = {}
    visco_type = str(
        visco_cfg_raw.get("visco_type", visco_cfg_raw.get("type", ""))
    )
    if visco_type:
        if visco_type in VISCO_KINDS:
            visco_kind = VISCO_KINDS[visco_type]
        else:
            raise ValueError(f"Unknown visco_type: {visco_type}")
    if medium_kind == 5 and visco_kind == 0:
        raise ValueError(
            "visco_config.visco_type must be specified for viscoelastic medium"
        )
    visco_cfg = {
        "type": visco_type,
        "kind": visco_kind,
        "Qs_freq": float(f32(visco_cfg_raw.get("Qs_freq", 0.0))),
        "number_of_maxwell": int(
            visco_cfg_raw.get("number_of_maxwell", 0)
        ),
        "refer_freq": float(f32(visco_cfg_raw.get("refer_freq", 0.0))),
        "min_freq": float(f32(visco_cfg_raw.get("min_freq", 0.0))),
        "max_freq": float(f32(visco_cfg_raw.get("max_freq", 0.0))),
    }
    medium_cfg["visco_kind"] = visco_kind
    medium_cfg["nmaxwell"] = visco_cfg["number_of_maxwell"]
    medium_cfg["visco"] = visco_cfg
    return visco_cfg


def parse_receiver_lines(raw: Dict[str, Any]) -> List[Dict[str, Any]]:
    receiver_lines = []
    for item in raw.get("receiver_line", []) or []:
        start = item.get("grid_index_start", [0, 0])
        incre = item.get("grid_index_incre", [0, 0])
        receiver_lines.append(
            {
                "name": str(item.get("name", "")),
                "start_i": int(start[0]),
                "start_k": int(start[1]),
                "inc_i": int(incre[0]),
                "inc_k": int(incre[1]),
                "count": int(item.get("grid_index_count", 0)),
            }
        )
    return receiver_lines


def parse_snapshots(raw: Dict[str, Any]) -> List[Dict[str, Any]]:
    snapshots = []
    for item in raw.get("snapshot", []) or []:
        start = item.get("grid_index_start", [0, 0])
        count = item.get("grid_index_count", [0, 0])
        incre = item.get("grid_index_incre", [1, 1])
        snapshots.append(
            {
                "name": str(item.get("name", "")),
                "start_i": int(start[0]),
                "start_k": int(start[1]),
                "count_i": int(count[0]),
                "count_k": int(count[1]),
                "inc_i": int(incre[0]),
                "inc_k": int(incre[1]),
                "time_start": int(item.get("time_index_start", 0)),
                "time_incre": int(item.get("time_index_incre", 1)),
                "save_velocity": int(item.get("save_velocity", 0)),
                "save_stress": int(item.get("save_stress", 0)),
                "save_strain": int(item.get("save_strain", 0)),
            }
        )
    return snapshots
