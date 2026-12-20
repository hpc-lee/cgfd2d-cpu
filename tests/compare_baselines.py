#!/usr/bin/env python3
"""Compare two simulation output directories within fp32 tolerances.

Usage:
    python tests/compare_baselines.py REF_DIR NEW_DIR [--rtol 1e-5]

REF_DIR is typically an output directory produced by the original C code
(CGFD2D-elastic) or stored reference output; NEW_DIR is produced by
`python -m cgfd2d`.
"""

from __future__ import annotations

import argparse
import glob
import os
import sys

import numpy as np
from netCDF4 import Dataset


def _compare_nc_file(ref_path: str, new_path: str, rtol: float):
    issues = []
    max_stats = []
    with Dataset(ref_path, "r") as a, Dataset(new_path, "r") as b:
        if list(a.dimensions) != list(b.dimensions):
            issues.append(
                f"dimensions {list(a.dimensions)} != {list(b.dimensions)}"
            )
        if list(a.variables) != list(b.variables):
            issues.append(
                f"variables {list(a.variables)} != {list(b.variables)}"
            )
        for name in a.ncattrs():
            if name not in b.ncattrs():
                issues.append(f"missing attribute {name}")
                continue
            va = np.asarray(a.getncattr(name))
            vb = np.asarray(b.getncattr(name))
            if va.shape != vb.shape or not np.array_equal(va, vb):
                issues.append(f"attribute {name} differs: {va} != {vb}")
        for name in b.ncattrs():
            if name not in a.ncattrs():
                issues.append(f"extra attribute {name}")
        for name in a.variables:
            if name not in b.variables:
                continue
            va = a.variables[name]
            vb = b.variables[name]
            if va.dimensions != vb.dimensions:
                issues.append(
                    f"{name}: dimensions {va.dimensions} != {vb.dimensions}"
                )
            xa = np.asarray(va[:])
            xb = np.asarray(vb[:])
            if xa.shape != xb.shape:
                issues.append(f"{name}: shape {xa.shape} != {xb.shape}")
                continue
            if xa.dtype != xb.dtype:
                issues.append(f"{name}: dtype {xa.dtype} != {xb.dtype}")
            if np.array_equal(xa, xb):
                max_stats.append((name, 0.0, 0.0, True))
                continue
            if not (
                np.issubdtype(xa.dtype, np.number)
                and np.issubdtype(xb.dtype, np.number)
            ):
                issues.append(f"{name}: non-numeric values differ")
                continue
            da = xa.astype(np.float64)
            db = xb.astype(np.float64)
            maxabs = float(np.max(np.abs(da - db)))
            peak = float(np.max(np.abs(da))) if da.size else 0.0
            rel = maxabs / max(peak, 1e-30)
            exact = maxabs == 0.0
            max_stats.append((name, maxabs, rel, exact))
            if rel > rtol:
                issues.append(
                    f"{name}: maxabs={maxabs:.3e}, relative={rel:.3e} "
                    f"> rtol={rtol:.1e}"
                )
    return issues, max_stats


def _compare_sac_file(ref_path: str, new_path: str, rtol: float):
    issues = []
    with open(ref_path, "rb") as f:
        ba = f.read()
    with open(new_path, "rb") as f:
        bb = f.read()
    if len(ba) != len(bb):
        return [f"length {len(ba)} != {len(bb)}"], (0.0, 0.0, False)
    if ba[:632] != bb[:632]:
        issues.append("SAC header bytes differ")
    da = np.frombuffer(ba[632:], dtype="<f4").astype(np.float64)
    db = np.frombuffer(bb[632:], dtype="<f4").astype(np.float64)
    if da.size == 0:
        return issues, (0.0, 0.0, True)
    maxabs = float(np.max(np.abs(da - db)))
    peak = float(np.max(np.abs(da)))
    rel = maxabs / max(peak, 1e-30)
    exact = maxabs == 0.0
    if rel > rtol:
        issues.append(
            f"data maxabs={maxabs:.3e}, relative={rel:.3e} > rtol={rtol:.1e}"
        )
    return issues, (maxabs, rel, exact)


def compare_directories(ref_dir: str, new_dir: str, rtol: float = 1e-5,
                        verbose: bool = True) -> bool:
    ok = True
    nc_ref = sorted(
        os.path.basename(p) for p in glob.glob(os.path.join(ref_dir, "*.nc"))
    )
    nc_new = sorted(
        os.path.basename(p) for p in glob.glob(os.path.join(new_dir, "*.nc"))
    )
    if nc_ref != nc_new:
        ok = False
        print(
            f"[NC] file set differs: missing={sorted(set(nc_ref)-set(nc_new))}"
            f" extra={sorted(set(nc_new)-set(nc_ref))}"
        )
    for fn in nc_ref:
        if fn not in nc_new:
            continue
        issues, stats = _compare_nc_file(
            os.path.join(ref_dir, fn), os.path.join(new_dir, fn), rtol
        )
        if issues:
            ok = False
            print(f"[NC] {fn}: FAIL - " + "; ".join(issues[:5]))
        elif verbose:
            worst = max(stats, key=lambda s: s[2]) if stats else None
            if worst is not None:
                print(
                    f"[NC] {fn}: PASS (worst {worst[0]} "
                    f"maxabs={worst[1]:.3e} rel={worst[2]:.3e} "
                    f"exact={worst[3]})"
                )
            else:
                print(f"[NC] {fn}: PASS")

    sac_ref = sorted(
        os.path.basename(p) for p in glob.glob(os.path.join(ref_dir, "*.sac"))
    )
    sac_new = sorted(
        os.path.basename(p) for p in glob.glob(os.path.join(new_dir, "*.sac"))
    )
    if sac_ref != sac_new:
        ok = False
        print(
            f"[SAC] file set differs: missing="
            f"{sorted(set(sac_ref)-set(sac_new))[:5]} "
            f"extra={sorted(set(sac_new)-set(sac_ref))[:5]}"
        )
    hdr_diff = 0
    worst_abs = 0.0
    worst_rel = 0.0
    worst_file = None
    n_checked = 0
    n_exact = 0
    for fn in sac_ref:
        if fn not in sac_new:
            continue
        issues, (maxabs, rel, exact) = _compare_sac_file(
            os.path.join(ref_dir, fn), os.path.join(new_dir, fn), rtol
        )
        n_checked += 1
        if exact:
            n_exact += 1
        if any("header" in s for s in issues):
            hdr_diff += 1
        if issues:
            ok = False
            if len([i for i in issues if "header" not in i]) > 0 or hdr_diff <= 3:
                print(f"[SAC] {fn}: FAIL - " + "; ".join(issues))
        if rel > worst_rel:
            worst_rel = rel
            worst_file = fn
        if maxabs > worst_abs:
            worst_abs = maxabs
    if verbose:
        print(
            f"[SAC] checked={n_checked} exact={n_exact} header_diff={hdr_diff} "
            f"maxabs={worst_abs:.3e} maxrel={worst_rel:.3e} "
            f"worst={worst_file}"
        )
    return ok


def main(argv=None) -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("ref_dir")
    parser.add_argument("new_dir")
    parser.add_argument("--rtol", type=float, default=1e-5)
    parser.add_argument("--quiet", action="store_true")
    args = parser.parse_args(argv)
    ok = compare_directories(
        args.ref_dir, args.new_dir, rtol=args.rtol, verbose=not args.quiet
    )
    print("RESULT:", "PASS" if ok else "FAIL")
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main())
