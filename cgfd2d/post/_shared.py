"""Shared helpers for post-processing modules."""

from __future__ import annotations

import json


def event_name(fname: str) -> str:
    """Return the event name from a JSON source input file."""
    with open(fname, "r", encoding="utf-8") as f:
        raw = json.load(f)
    event = raw.get("event") if isinstance(raw, dict) else None
    if not isinstance(event, str) or not event:
        raise ValueError(f"source file {fname} has no string event name")
    return event


def colormap(name):
    if name == "parula":
        return "viridis"
    return name
