"""Configuration parsing, validation, and typed normalization."""

from __future__ import annotations

import json
import warnings
from typing import Any, Dict, Iterable

from .models import SimulationConfig
from .schema import (
    ABLEXP_KEYS,
    BOUNDARY_KEYS,
    BOUNDARY_SIDE_KEYS,
    CARTESIAN_KEYS,
    CFSPML_KEYS,
    GRID_METHOD_KEYS,
    MEDIUM_KEYS,
    METRIC_KEYS,
    RECEIVER_LINE_KEYS,
    SNAPSHOT_KEYS,
    TOP_LEVEL_KEYS,
    VISCO_KEYS,
)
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


def _warn_unknown_keys(raw: Dict[str, Any]) -> None:
    def check_keys(obj: Any, path: str, valid: Iterable[str]) -> None:
        if not isinstance(obj, dict):
            return
        valid_set = set(valid)
        for key in obj:
            if key not in valid_set:
                warnings.warn(
                    f"Unknown configuration key '{path}.{key}'; valid keys: "
                    + ", ".join(sorted(valid_set)),
                    UserWarning,
                    stacklevel=4,
                )

    check_keys(raw, "config", TOP_LEVEL_KEYS)
    for side_name, key in BOUNDARY_SIDE_KEYS.items():
        block = raw.get(key)
        if isinstance(block, dict):
            check_keys(block, key, BOUNDARY_KEYS)
            for sub_name, sub_valid in (
                ("cfspml", CFSPML_KEYS),
                ("ablexp", ABLEXP_KEYS),
            ):
                sub = block.get(sub_name)
                if isinstance(sub, dict):
                    check_keys(sub, f"{key}.{sub_name}", sub_valid)
    ggm = raw.get("grid_generation_method")
    if isinstance(ggm, dict):
        check_keys(ggm, "grid_generation_method", GRID_METHOD_KEYS)
        cart = ggm.get("cartesian")
        if isinstance(cart, dict):
            check_keys(
                cart, "grid_generation_method.cartesian", CARTESIAN_KEYS
            )
    metric = raw.get("metric_calculation_method")
    if isinstance(metric, dict):
        check_keys(metric, "metric_calculation_method", METRIC_KEYS)
    medium = raw.get("medium")
    if isinstance(medium, dict):
        check_keys(medium, "medium", MEDIUM_KEYS)
    visco = raw.get("visco_config")
    if isinstance(visco, dict):
        check_keys(visco, "visco_config", VISCO_KEYS)
    for i, item in enumerate(raw.get("receiver_line", []) or []):
        check_keys(item, f"receiver_line[{i}]", RECEIVER_LINE_KEYS)
    for i, item in enumerate(raw.get("snapshot", []) or []):
        check_keys(item, f"snapshot[{i}]", SNAPSHOT_KEYS)


def parse_config(raw: Dict[str, Any]) -> SimulationConfig:
    """Normalize and validate a raw JSON config dictionary."""
    raw = remove_comment_keys(raw)
    _warn_unknown_keys(raw)

    if "number_of_total_grid_points_x" not in raw or (
        "number_of_total_grid_points_z" not in raw
    ):
        raise ValueError(
            "number_of_total_grid_points_x/z must be specified in config"
        )
    ni = int(raw["number_of_total_grid_points_x"])
    nk = int(raw["number_of_total_grid_points_z"])
    if ni <= 0 or nk <= 0:
        raise ValueError("grid dimensions must be positive")

    time_cfg = parse_time(raw)
    boundary = parse_boundary(raw)
    grid_cfg = parse_grid(raw)
    is_export_grid = int(raw.get("is_export_grid", 1))
    grid_export_dir = str(raw.get("grid_export_dir", ""))

    metric_cfg = parse_metric(raw)
    is_export_metric = int(raw.get("is_export_metric", 1))

    medium_cfg = parse_medium(raw, time_cfg.size_of_time_step)
    visco_cfg = parse_visco(raw, medium_cfg, medium_cfg.kind)

    is_export_media = int(raw.get("is_export_media", 1))
    media_export_dir = str(raw.get("media_export_dir", ""))

    source_file = str(raw.get("in_source_file", ""))
    if not source_file:
        raise ValueError("in_source_file must be specified")

    output_dir = str(raw.get("output_dir", ""))
    if not output_dir:
        raise ValueError("output_dir must be specified")
    station_file = str(raw.get("in_station_file", ""))

    receiver_lines = parse_receiver_lines(raw)
    snapshots = parse_snapshots(raw)

    return SimulationConfig(
        ni=ni,
        nk=nk,
        size_of_time_step=time_cfg.size_of_time_step,
        number_of_time_steps=time_cfg.number_of_time_steps,
        time_window_length=time_cfg.time_window_length,
        time_start=time_cfg.time_start,
        check_stability=time_cfg.check_stability,
        boundary=boundary,
        grid=grid_cfg,
        is_export_grid=is_export_grid,
        grid_export_dir=grid_export_dir,
        metric=metric_cfg,
        is_export_metric=is_export_metric,
        medium=medium_cfg,
        visco_config=visco_cfg,
        is_export_media=is_export_media,
        media_export_dir=media_export_dir,
        source_file=source_file,
        output_dir=output_dir,
        station_file=station_file,
        receiver_lines=receiver_lines,
        snapshots=snapshots,
        raw=raw,
    )


def load_config(path: str) -> SimulationConfig:
    try:
        with open(path, "r", encoding="utf-8") as f:
            raw = json.load(f)
    except FileNotFoundError as exc:
        raise FileNotFoundError(
            f"configuration file not found: {path}"
        ) from exc
    except json.JSONDecodeError as exc:
        raise ValueError(
            f"invalid JSON in configuration file {path} "
            f"(line {exc.lineno}, column {exc.colno}): {exc.msg}"
        ) from exc
    except OSError as exc:
        raise OSError(
            f"cannot read configuration file {path}: {exc}"
        ) from exc
    if not isinstance(raw, dict):
        raise ValueError(
            f"configuration file {path} must contain a JSON object"
        )
    return parse_config(raw)
