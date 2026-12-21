"""cgfd2d: Python package for the CPU 2D curvilinear-grid FD simulator."""

from ._runtime import configure_single_thread
from ._version import __version__

__all__ = ["__version__", "configure_single_thread"]
