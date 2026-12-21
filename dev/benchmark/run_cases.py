#!/usr/bin/env python3
"""Run all development benchmark cases serially into dev/benchmark/output."""
from __future__ import annotations

import os
import shutil
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(HERE))
CASES = os.path.join(HERE, "cases")
OUT = os.path.join(HERE, "output")
LOGS = os.path.join(HERE, "logs")


def main() -> int:
    os.makedirs(LOGS, exist_ok=True)
    cases = sorted(
        d for d in os.listdir(CASES) if os.path.isdir(os.path.join(CASES, d))
    )
    failed = []
    for case in cases:
        out_dir = os.path.join(OUT, case)
        if os.path.isdir(out_dir):
            shutil.rmtree(out_dir)
        os.makedirs(out_dir, exist_ok=True)
        cfg = os.path.relpath(os.path.join(CASES, case, "config.json"), REPO)
        log = os.path.join(LOGS, case + ".log")
        print(f"=== {case}", flush=True)
        with open(log, "w", encoding="utf-8") as f:
            proc = subprocess.run(
                [sys.executable, "-m", "cgfd2d", cfg, "--quiet"],
                cwd=REPO, stdout=f, stderr=subprocess.STDOUT,
            )
        if proc.returncode != 0:
            print(f"FAILED {case}, exit={proc.returncode}; see {log}")
            failed.append(case)
    if failed:
        print(f"{len(failed)} failed: {failed}")
        return 1
    print(f"all {len(cases)} benchmark cases completed serially")
    return 0


if __name__ == "__main__":
    sys.exit(main())
