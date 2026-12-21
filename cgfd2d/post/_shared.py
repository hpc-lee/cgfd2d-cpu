"""Shared helpers for post-processing modules."""

from __future__ import annotations

import json

from ..config import load_config


def event_name(fname: str) -> str:
    """Return the event name from a JSON source input file."""
    with open(fname, "r", encoding="utf-8") as f:
        raw = json.load(f)
    if not isinstance(raw, dict) or not raw.get("event"):
        raise ValueError(f"source file {fname} has no string event name")
    return str(raw["event"])


def colormap(name):
    if name == "parula":
        return "viridis"
    return name
