"""Runtime environment helpers."""

from __future__ import annotations

import os

SINGLE_THREAD_ENV_VARS = (
    "OPENBLAS_NUM_THREADS",
    "OMP_NUM_THREADS",
    "MKL_NUM_THREADS",
    "NUMEXPR_NUM_THREADS",
    "VECLIB_MAXIMUM_THREADS",
)


def configure_single_thread() -> None:
    """Prevent numerical libraries from spawning idle worker threads.

    Call this before importing numpy/scipy when embedding the solver as a
    library, or run through the ``cgfd2d`` CLI which calls it automatically.
    """
    for var in SINGLE_THREAD_ENV_VARS:
        os.environ.setdefault(var, "1")
