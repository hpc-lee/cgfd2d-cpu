"""Shared helpers for post-processing modules."""

from __future__ import annotations

import json

from ..config import remove_comment_keys
from ..io.text import first_non_comment_line


def load_raw_config(fname: str) -> dict:
    with open(fname, "r", encoding="utf-8") as f:
        return remove_comment_keys(json.load(f))


def event_name(fname: str) -> str:
    return first_non_comment_line(fname)


def colormap(name):
    if name == "parula":
        return "viridis"
    return name
