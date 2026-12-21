"""Shared numeric conversion helpers for cgfd2d."""

from __future__ import annotations

from typing import Any

import numpy as np


def f32(value: Any) -> np.float32:
    """Convert a value to float32, preserving the original parser behavior."""
    return np.float32(value)
