"""Shared helpers for post-processing modules."""

from __future__ import annotations

from ..config import load_config
from ..io.text import first_non_comment_line


def event_name(fname: str) -> str:
    return first_non_comment_line(fname)


def colormap(name):
    if name == "parula":
        return "viridis"
    return name
