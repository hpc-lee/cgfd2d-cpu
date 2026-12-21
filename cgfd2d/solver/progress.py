"""Numeric verbosity-controlled progress output."""

from __future__ import annotations

DEFAULT_VERBOSITY = 1
DETAIL_THRESHOLD = 100
DIAGNOSTIC_THRESHOLD = 1000


def log_info(message: str, verbose: int = DEFAULT_VERBOSITY) -> None:
    # Level 1 (and any smaller value) is the mandatory progress level.
    del verbose
    print(message, flush=True)


def log_detail(message: str, verbose: int = DEFAULT_VERBOSITY) -> None:
    if verbose > DETAIL_THRESHOLD:
        print(message, flush=True)


def log_diagnostic(message: str, verbose: int = DEFAULT_VERBOSITY) -> None:
    if verbose > DIAGNOSTIC_THRESHOLD:
        print(message, flush=True)
