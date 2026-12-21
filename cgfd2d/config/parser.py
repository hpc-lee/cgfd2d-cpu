"""Configuration parsing orchestration."""

from __future__ import annotations

import json
from typing import Any, Dict

from .sections import (
    parse_boundary,
    parse_grid,
    parse_medium,
    parse_metric,
    parse_receiver_lines,
    parse_snapshots,
    parse_time,
    parse_visco,
)


def remove_comment_keys(obj: Any) -> Any:
    """Recursively drop JSON object keys starting with '#'."""
    if isinstance(obj, dict):
        return {
            k: remove_comment_keys(v)
            for k, v in obj.items()
            if not str(k).startswith("#")
        }
    if isinstance(obj, list):
        return [remove_comment_keys(v) for v in obj]
    return obj


def parse_config(raw: Dict[str, Any]) -> Dict[str, Any]:
    """Normalize a raw JSON config dictionary into the solver format."""
    raw = remove_comment_keys(raw)

    if "number_of_total_grid_points_x" not in raw or (
        "number_of_total_grid_points_z" not in raw
    ):
        raise ValueError(
            "number_of_total_grid_points_x/z must be specified in config"
        )
    ni = int(raw["number_of_total_grid_points_x"])
    nk = int(raw["number_of_total_grid_points_z"])

    (
        size_of_time_step,
        number_of_time_steps,
        time_window_length,
        time_start,
        check_stability,
    ) = parse_time(raw)

    boundary = parse_boundary(raw)
    grid_cfg = parse_grid(raw)
    is_export_grid = int(raw.get("is_export_grid", 1))
    grid_export_dir = str(raw.get("grid_export_dir", ""))

    metric_cfg = parse_metric(raw)
    is_export_metric = int(raw.get("is_export_metric", 1))

    medium_cfg = parse_medium(raw, size_of_time_step)
    medium_kind = medium_cfg["kind"]
    visco_cfg = parse_visco(raw, medium_cfg, medium_kind)

    is_export_media = int(raw.get("is_export_media", 1))
    media_export_dir = str(raw.get("media_export_dir", ""))

    source_file = str(raw.get("in_source_file", ""))
    if not source_file:
        raise ValueError("in_source_file must be specified")

    output_dir = str(raw.get("output_dir", ""))
    station_file = str(raw.get("in_station_file", ""))

    receiver_lines = parse_receiver_lines(raw)
    snapshots = parse_snapshots(raw)

    return {
        "raw": raw,
        "ni": ni,
        "nk": nk,
        "size_of_time_step": float(size_of_time_step),
        "number_of_time_steps": number_of_time_steps,
        "time_window_length": float(time_window_length),
        "time_start": float(time_start),
        "check_stability": check_stability,
        "boundary": boundary,
        "grid": grid_cfg,
        "is_export_grid": is_export_grid,
        "grid_export_dir": grid_export_dir,
        "metric": metric_cfg,
        "is_export_metric": is_export_metric,
        "medium": medium_cfg,
        "visco_config": visco_cfg,
        "is_export_media": is_export_media,
        "media_export_dir": media_export_dir,
        "source_file": source_file,
        "is_export_source": int(raw.get("is_export_source", 1)),
        "source_export_dir": str(raw.get("source_export_dir", "")),
        "output_dir": output_dir,
        "station_file": station_file,
        "receiver_lines": receiver_lines,
        "snapshots": snapshots,
        "check_nan_every_nummber_of_steps": int(
            raw.get("check_nan_every_nummber_of_steps", 0)
        ),
        "output_all": int(raw.get("output_all", 0)),
    }


def load_config(path: str) -> Dict[str, Any]:
    with open(path, "r", encoding="utf-8") as f:
        raw = json.load(f)
    return parse_config(raw)
