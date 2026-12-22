#!/usr/bin/env python3
"""Measure batch (C++ run_chunk) vs Python-stepped orchestration overhead.

Runs each selected serial configuration once in each mode and reports the
solver's internal solve/total timings plus measured wall time.
"""
from __future__ import annotations

import contextlib
import io
import json
import os
import sys
import tempfile
import time

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, REPO)

from cgfd2d.config import load_config  # noqa: E402
from cgfd2d.solver import run_simulation  # noqa: E402


def run_case(name: str, config_path: str) -> dict:
    result = {"case": name, "modes": {}}
    for mode in ("batch", "stepped"):
        cfg = load_config(config_path)
        with tempfile.TemporaryDirectory() as out_dir:
            cfg.output.directory = out_dir
            cfg.output.grid_directory = out_dir
            cfg.output.medium_directory = out_dir
            t0 = time.perf_counter()
            with contextlib.redirect_stdout(io.StringIO()):
                res = run_simulation(cfg, mode=mode)
            wall = time.perf_counter() - t0
            result["modes"][mode] = {
                "wall": wall,
                "solve": float(res["timings"]["solve"]),
                "total": float(res["timings"]["total"]),
            }
    batch = result["modes"]["batch"]
    step = result["modes"]["stepped"]
    result["overhead"] = {
        "wall_abs": step["wall"] - batch["wall"],
        "wall_pct": 100.0 * (step["wall"] / batch["wall"] - 1.0),
        "solve_abs": step["solve"] - batch["solve"],
        "solve_pct": 100.0 * (step["solve"] / batch["solve"] - 1.0),
    }
    return result


def main() -> int:
    cases = [
        ("b01", os.path.join(HERE, "cases",
                             "b01_cart_cfspml_analytic_code", "config.json")),
        ("small_p2_acoustic_code",
         os.path.join(HERE, "cases", "p2_acoustic_code", "config.json")),
    ]
    out = []
    for name, path in cases:
        print(f"measuring {name} ...", flush=True)
        out.append(run_case(name, path))
    print(json.dumps(out, indent=2))
    return 0


if __name__ == "__main__":
    sys.exit(main())
