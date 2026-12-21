"""Shared numeric conversion helpers for cgfd2d."""

from __future__ import annotations

from typing import Any

import torch


def f32(value: Any) -> float:
    """Round a Python scalar to float32 and return it as a Python float."""
    return float(torch.tensor(float(value), dtype=torch.float32).item())
