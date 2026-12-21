"""Compatibility facade for :mod:`cgfd2d.io.sac`."""

from .io.sac import SacTrace, read_sac, write_sac

__all__ = ["SacTrace", "read_sac", "write_sac"]
