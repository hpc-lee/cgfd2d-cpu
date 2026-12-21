"""Compatibility facade for :mod:`cgfd2d.io.media`."""

from .io.media import (
    GRID_FIELDS,
    LAYER_FIELDS,
    MEDIA_TYPE_CODES,
    parse_grid_file,
    parse_layer_file,
)

__all__ = [
    "MEDIA_TYPE_CODES",
    "LAYER_FIELDS",
    "GRID_FIELDS",
    "parse_layer_file",
    "parse_grid_file",
]
