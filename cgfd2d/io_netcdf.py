"""Compatibility facade for :mod:`cgfd2d.io.netcdf`."""

from .io.netcdf import (
    _ensure_dir,
    read_coord_file,
    read_media_components,
    read_metric_file,
    write_coord_file,
    write_media_file,
    write_metric_file,
    write_snapshot_file,
)

__all__ = [
    "read_coord_file",
    "read_media_components",
    "read_metric_file",
    "write_coord_file",
    "write_media_file",
    "write_metric_file",
    "write_snapshot_file",
]
