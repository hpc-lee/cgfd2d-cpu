"""Command-line entry point for cgfd2d."""

from __future__ import annotations

import argparse
import sys

from . import __version__
from ._runtime import configure_single_thread


def _summary(cfg) -> str:
    dt = (
        f"{cfg.size_of_time_step:g}"
        if cfg.size_of_time_step > 0
        else "auto"
    )
    steps = (
        str(cfg.number_of_time_steps)
        if cfg.number_of_time_steps >= 0
        else "auto"
    )
    return (
        f"medium={cfg.medium.type} grid={cfg.ni}x{cfg.nk} "
        f"dt={dt} steps={steps}"
    )


def main(argv=None) -> int:
    configure_single_thread()
    from .config import load_config
    from .solver import run_config

    parser = argparse.ArgumentParser(
        prog="cgfd2d",
        description="Run the 2D curvilinear-grid elastic FD simulation.",
    )
    parser.add_argument(
        "config", nargs="?", help="Path to JSON configuration file"
    )
    parser.add_argument(
        "--quiet", "-q", action="store_true",
        help="Suppress progress messages",
    )
    parser.add_argument(
        "--check", action="store_true",
        help="Validate the configuration and print its summary only",
    )
    parser.add_argument(
        "--version", action="version", version=f"cgfd2d {__version__}"
    )
    args = parser.parse_args(argv)
    if not args.config:
        parser.error("the following arguments are required: config")
    try:
        cfg = load_config(args.config)
    except Exception as exc:
        print(f"cgfd2d: error: {exc}", file=sys.stderr)
        return 1
    if args.check:
        print(f"config OK: {_summary(cfg)}")
        return 0
    print(f"running: {_summary(cfg)}", flush=True)
    try:
        run_config(cfg, verbose=not args.quiet)
    except Exception as exc:
        print(f"cgfd2d: error: {exc}", file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
