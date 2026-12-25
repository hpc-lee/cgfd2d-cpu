#!/usr/bin/env python3
"""Compare two simulation output directories within fp32 tolerances.

Per component, two error measures are reported:
  - max_abs / max|ref| = max_i |new_i - ref_i| / max_i |ref_i|
  - relative L2        = ||new - ref||_2 / ||ref||_2

Acceptance target: both <= 5e-5; acceptance upper limit: both <= 1e-4.

Usage:
    python dev/benchmark/compare_baselines.py REF_DIR NEW_DIR
    python dev/benchmark/compare_baselines.py --all \
        --new-root dev/benchmark/output --report dev/benchmark/COMPARISON.md
"""

from __future__ import annotations

import argparse
import fnmatch
import glob
import math
import os
import re
import sys
from datetime import datetime, timezone

import numpy as np
from netCDF4 import Dataset

DEFAULT_TARGET = 5e-5
DEFAULT_LIMIT = 1e-4

def _ratio(num: float, den: float) -> float:
    if den > 0.0:
        return num / den
    return 0.0 if num == 0.0 else math.inf


class Stats:
    def __init__(self):
        self.max_abs = 0.0
        self.max_ref = 0.0
        self.sum_sq_err = 0.0
        self.sum_sq_ref = 0.0
        self.n_values = 0

    def add_array(self, ref: np.ndarray, new: np.ndarray) -> None:
        da = ref.astype(np.float64)
        db = new.astype(np.float64)
        err = db - da
        if da.size == 0:
            return
        self.max_abs = max(self.max_abs, float(np.max(np.abs(err))))
        self.max_ref = max(self.max_ref, float(np.max(np.abs(da))))
        self.sum_sq_err += float(np.sum(err * err))
        self.sum_sq_ref += float(np.sum(da * da))
        self.n_values += int(da.size)

    @property
    def max_ratio(self) -> float:
        return _ratio(self.max_abs, self.max_ref)

    @property
    def rel_l2(self) -> float:
        return _ratio(math.sqrt(self.sum_sq_err), math.sqrt(self.sum_sq_ref))

    @property
    def is_exact(self) -> bool:
        return self.max_abs == 0.0


def _status_label(max_ratio: float, rel_l2: float, target: float,
                  limit: float, structural_ok: bool) -> str:
    if not structural_ok:
        return "FAIL"
    worst = max(max_ratio, rel_l2)
    if worst > limit:
        return "FAIL (>1e-4)"
    if worst <= target:
        return "PASS (<=5e-5)"
    return "PASS (<=1e-4)"


def _compare_nc_file(ref_path: str, new_path: str):
    """Compare one NetCDF file. Returns (issues, rows) where each row is
    dict(component, stats, structural_ok)."""
    issues = []
    rows = []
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
            var_issues = []
            if va.dimensions != vb.dimensions:
                var_issues.append(
                    f"{name}: dimensions {va.dimensions} != {vb.dimensions}"
                )
            xa = np.asarray(va[:])
            xb = np.asarray(vb[:])
            if xa.shape != xb.shape:
                var_issues.append(f"{name}: shape {xa.shape} != {xb.shape}")
                rows.append({"component": name, "stats": Stats(),
                             "structural_ok": False, "note": "; ".join(var_issues)})
                issues.extend(var_issues)
                continue
            if xa.dtype != xb.dtype:
                var_issues.append(f"{name}: dtype {xa.dtype} != {xb.dtype}")
            if not (
                np.issubdtype(xa.dtype, np.number)
                and np.issubdtype(xb.dtype, np.number)
            ):
                var_issues.append(f"{name}: non-numeric values differ")
                rows.append({"component": name, "stats": Stats(),
                             "structural_ok": False, "note": "; ".join(var_issues)})
                issues.extend(var_issues)
                continue
            stats = Stats()
            stats.add_array(xa, xb)
            rows.append({
                "component": name,
                "stats": stats,
                "structural_ok": len(var_issues) == 0,
                "note": "; ".join(var_issues),
            })
            issues.extend(var_issues)
    return issues, rows


def _read_sac_data(path: str) -> np.ndarray:
    with open(path, "rb") as f:
        raw = f.read()
    return np.frombuffer(raw[632:], dtype="<f4").copy()


def _decode_names(var) -> list:
    return [
        row.tobytes().decode("utf-8").rstrip("\x00 ")
        for row in np.asarray(var[:])
    ]


def _is_trace_nc_file(path: str) -> bool:
    fn = os.path.basename(path)
    if fn.endswith(".stations.nc"):
        return True
    try:
        with Dataset(path, "r") as ds:
            return "record" in ds.dimensions and "seq" in ds.variables
    except OSError:
        return False


def _compare_trace_netcdf(ref_dir: str, new_dir: str):
    """Compare NetCDF station/line traces component-wise."""
    issues = []
    rows = []
    skip_vars = {"time", "station_name", "x", "z", "seq"}
    new_nc = {
        os.path.basename(p) for p in glob.glob(os.path.join(new_dir, "*.nc"))
    }

    def collect(label: str, ref_files: list):
        stats_by_comp = {}
        ok_by_comp = {}
        notes_by_comp = {}
        for ref_path in ref_files:
            fn = os.path.basename(ref_path)
            if fn not in new_nc:
                issues.append(f"missing trace NetCDF {fn}")
                continue
            new_path = os.path.join(new_dir, fn)
            with Dataset(ref_path, "r") as a, Dataset(new_path, "r") as b:
                if list(a.dimensions) != list(b.dimensions):
                    issues.append(
                        f"{fn}: dimensions {list(a.dimensions)} != "
                        f"{list(b.dimensions)}"
                    )
                if set(a.variables) != set(b.variables):
                    issues.append(
                        f"{fn}: variables {sorted(a.variables)} != "
                        f"{sorted(b.variables)}"
                    )
                for name in sorted(a.variables):
                    if name in skip_vars:
                        continue
                    ok = True
                    notes = []
                    if name not in b.variables:
                        ok = False
                        notes.append(f"missing variable {name}")
                    else:
                        va = a.variables[name]
                        vb = b.variables[name]
                        if va.dimensions != vb.dimensions:
                            ok = False
                            notes.append(
                                f"{name}: dimensions {va.dimensions} != "
                                f"{vb.dimensions}"
                            )
                        ra = np.asarray(va[:])
                        rb = np.asarray(vb[:])
                        if ra.shape != rb.shape:
                            ok = False
                            notes.append(
                                f"{name}: shape {ra.shape} != {rb.shape}"
                            )
                        else:
                            if ra.dtype != rb.dtype:
                                ok = False
                                notes.append(
                                    f"{name}: dtype {ra.dtype} != {rb.dtype}"
                                )
                            stats_by_comp.setdefault(name, Stats()).add_array(
                                ra, rb
                            )
                    ok_by_comp[name] = ok_by_comp.get(name, True) and ok
                    if notes:
                        notes_by_comp.setdefault(name, []).extend(
                            f"{fn}: {note}" for note in notes
                        )
        for name in sorted(stats_by_comp):
            notes = notes_by_comp.get(name, [])
            issues.extend(notes)
            rows.append({
                "component": f"{label}: {name}",
                "stats": stats_by_comp[name],
                "structural_ok": ok_by_comp[name],
                "note": "; ".join(notes),
            })

    ref_nc = sorted(glob.glob(os.path.join(ref_dir, "*.nc")))
    station_refs = [
        p for p in ref_nc if os.path.basename(p).endswith(".stations.nc")
    ]
    line_refs = [
        p for p in ref_nc
        if not os.path.basename(p).endswith(".stations.nc")
        and _is_trace_nc_file(p)
    ]
    collect("Station", station_refs)
    collect("Line", line_refs)
    return issues, rows


def _compare_station_line(ref_dir: str, new_dir: str):
    """Compare reference traces with new station/line NetCDF files.

    Reference traces may be NetCDF files (CPU output) or legacy SAC files.
    """
    issues = []
    rows = []
    ref_sacs = sorted(glob.glob(os.path.join(ref_dir, "*.sac")))
    if not ref_sacs:
        return _compare_trace_netcdf(ref_dir, new_dir)
    station_refs = []
    line_refs = []
    for path in ref_sacs:
        base = os.path.basename(path)
        parts = base[:-4].split(".")
        if len(parts) < 3:
            continue
        comp = parts[-1]
        m = re.match(r"^no(\d+)$", parts[-2]) if len(parts) >= 4 else None
        if m is not None:
            event = parts[0]
            line = ".".join(parts[1:-2])
            seq = int(m.group(1))
            line_refs.append((event, line, seq, comp, path))
        else:
            event = ".".join(parts[:-2])
            station = parts[-2]
            station_refs.append((event, station, comp, path))

    new_nc = sorted(
        os.path.basename(p) for p in glob.glob(os.path.join(new_dir, "*.nc"))
    )
    station_files = [
        fn for fn in new_nc if fn.endswith(".stations.nc")
    ]

    # Station traces
    station_groups = {}
    for event, station, comp, path in station_refs:
        station_groups.setdefault((event, comp), []).append((station, path))
    for (event, comp), entries in sorted(station_groups.items()):
        expected_fn = f"{event}.stations.nc"
        stats = Stats()
        structural_ok = True
        notes = []
        target = (
            os.path.join(new_dir, expected_fn)
            if expected_fn in station_files
            else (os.path.join(new_dir, station_files[0])
                  if len(station_files) == 1 else None)
        )
        if target is None:
            structural_ok = False
            notes.append(f"missing station NetCDF for event {event}")
        else:
            with Dataset(target, "r") as ds:
                names = _decode_names(ds["station_name"])
                if comp not in ds.variables:
                    structural_ok = False
                    notes.append(f"missing station variable {comp}")
                else:
                    var = ds[comp]
                    for station, path in entries:
                        if station not in names:
                            structural_ok = False
                            notes.append(f"missing station {station}")
                            continue
                        idx = names.index(station)
                        ref = _read_sac_data(path)
                        new = np.asarray(var[:, idx], dtype=np.float32)
                        if ref.shape != new.shape:
                            structural_ok = False
                            notes.append(
                                f"{station}: shape {new.shape} != {ref.shape}"
                            )
                            continue
                        stats.add_array(ref.reshape(-1, 1),
                                        new.reshape(-1, 1))
        if notes:
            issues.extend(notes)
        rows.append({
            "component": f"Station: {comp}",
            "stats": stats,
            "structural_ok": structural_ok,
            "note": "; ".join(notes),
        })

    # Receiver-line traces (aggregate all lines per component)
    line_groups = {}
    for event, line, seq, comp, path in line_refs:
        line_groups.setdefault((event, comp), []).append((line, seq, path))
    for (event, comp), entries in sorted(line_groups.items()):
        stats = Stats()
        structural_ok = True
        notes = []
        for line, seq, path in entries:
            expected_fn = f"{event}.{line}.nc"
            target = os.path.join(new_dir, expected_fn)
            if expected_fn not in new_nc:
                structural_ok = False
                notes.append(f"missing line NetCDF {expected_fn}")
                continue
            with Dataset(target, "r") as ds:
                if comp not in ds.variables:
                    structural_ok = False
                    notes.append(f"missing line variable {comp}")
                    continue
                seqs = [int(v) for v in np.asarray(ds["seq"][:])]
                if seq not in seqs:
                    structural_ok = False
                    notes.append(f"{line}: missing seq {seq}")
                    continue
                idx = seqs.index(seq)
                ref = _read_sac_data(path)
                new = np.asarray(ds[comp][:, idx], dtype=np.float32)
                if ref.shape != new.shape:
                    structural_ok = False
                    notes.append(
                        f"{line} seq {seq}: shape {new.shape} != {ref.shape}"
                    )
                    continue
                stats.add_array(ref.reshape(-1, 1), new.reshape(-1, 1))
        if notes:
            issues.extend(notes)
        rows.append({
            "component": f"Line: {comp}",
            "stats": stats,
            "structural_ok": structural_ok,
            "note": "; ".join(notes),
        })

    return issues, rows

def compare_case_dirs(ref_dir: str, new_dir: str):
    """Compare one case directory; return structured result dict."""
    nc_issues = []
    nc_rows = []
    nc_ref = sorted(
        os.path.basename(p) for p in glob.glob(os.path.join(ref_dir, "*.nc"))
    )
    nc_new = sorted(
        os.path.basename(p) for p in glob.glob(os.path.join(new_dir, "*.nc"))
    )
    generic_ref = [
        fn for fn in nc_ref
        if not _is_trace_nc_file(os.path.join(ref_dir, fn))
    ]
    generic_new = [
        fn for fn in nc_new
        if not _is_trace_nc_file(os.path.join(new_dir, fn))
    ]
    if generic_ref != generic_new:
        nc_issues.append(
            f"file set differs: missing={sorted(set(generic_ref)-set(generic_new))} "
            f"extra={sorted(set(generic_new)-set(generic_ref))}"
        )
    for fn in generic_ref:
        if fn not in generic_new:
            continue
        issues, rows = _compare_nc_file(
            os.path.join(ref_dir, fn), os.path.join(new_dir, fn)
        )
        for row in rows:
            row["component"] = f"{fn}: {row['component']}"
        nc_issues.extend([f"{fn}: {msg}" for msg in issues])
        nc_rows.extend(rows)

    trace_issues, trace_rows = _compare_station_line(ref_dir, new_dir)
    return {
        "ref_dir": ref_dir,
        "new_dir": new_dir,
        "nc_issues": nc_issues,
        "nc_rows": nc_rows,
        "trace_issues": trace_issues,
        "trace_rows": trace_rows,
    }


def _evaluate_result(res, target: float, limit: float):
    for row in res["nc_rows"] + res["trace_rows"]:
        stats = row["stats"]
        row["max_ratio"] = stats.max_ratio
        row["rel_l2"] = stats.rel_l2
        row["status"] = _status_label(
            stats.max_ratio, stats.rel_l2, target, limit,
            row["structural_ok"],
        )
    structural_ok = (
        not res["nc_issues"]
        and not res["trace_issues"]
        and all(r["structural_ok"] for r in res["nc_rows"])
        and all(r["structural_ok"] for r in res["trace_rows"])
    )
    rows = res["nc_rows"] + res["trace_rows"]
    case_ok = structural_ok and all(
        r["max_ratio"] <= limit and r["rel_l2"] <= limit for r in rows
    )
    res["structural_ok"] = structural_ok
    res["case_ok"] = case_ok
    return res


def compare_directories(ref_dir: str, new_dir: str, target: float,
                        limit: float, verbose: bool = True):
    res = _evaluate_result(
        compare_case_dirs(ref_dir, new_dir), target, limit
    )
    if verbose:
        _print_case_result(res)
    return res


def _print_case_result(res):
    rows = res["nc_rows"] + res["trace_rows"]
    worst_ratio = max((r["max_ratio"] for r in rows), default=0.0)
    worst_l2 = max((r["rel_l2"] for r in rows), default=0.0)
    print(
        f"== {os.path.basename(res['new_dir'])}: "
        f"worst maxratio={worst_ratio:.3e} worst relL2={worst_l2:.3e} "
        f"structural_ok={res['structural_ok']} "
        f"status={'PASS' if res['case_ok'] else 'FAIL'}"
    )
    for r in rows:
        if r["max_ratio"] != 0.0 or r["rel_l2"] != 0.0 or not r["structural_ok"]:
            print(
                f"   {r['component']}: maxratio={r['max_ratio']:.6e} "
                f"relL2={r['rel_l2']:.6e} status={r['status']}"
            )
    if res["nc_issues"]:
        print("   NC issues:", "; ".join(res["nc_issues"][:5]))
    if res["trace_issues"]:
        print("   Trace issues:", "; ".join(res["trace_issues"][:5]))


def _fmt(val: float) -> str:
    if math.isinf(val):
        return "inf"
    return f"{val:.6e}"


def _display_path(path: str) -> str:
    repo_root = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
    abs_path = os.path.abspath(path)
    try:
        rel = os.path.relpath(abs_path, repo_root)
    except ValueError:
        return path
    return rel if not rel.startswith("..") else path


def write_markdown_report(results, path: str, ref_root: str, new_root: str,
                          target: float, limit: float) -> None:
    lines = []
    lines.append("# Numerical Comparison (cgfd2d vs Reference Solution)")
    lines.append("")
    lines.append(
        f"- Generated: {datetime.now(timezone.utc).strftime('%Y-%m-%d %H:%M:%S UTC')}"
    )
    lines.append(f"- Reference root: `{_display_path(ref_root)}`")
    lines.append(f"- Candidate root: `{_display_path(new_root)}`")
    lines.append("- Precision: FP32 single precision end-to-end")
    lines.append(
        "- Error measures per component: "
        "`max_abs/max|ref|` = max|new-ref| / max|ref|; "
        "`rel_L2` = ||new-ref||_2 / ||ref||_2"
    )
    lines.append(
        f"- Acceptance criteria: target <= {target:.0e}, "
        f"upper limit <= {limit:.0e} (both measures). "
        "Values > upper limit are FAIL."
    )
    lines.append(
        "- Station/line traces are compared component-wise "
        "(`Station: <cmp>`, `Line: <cmp>`); "
        "snapshot/geometry NetCDF rows are per variable."
    )
    lines.append("- All numbers below are computed by "
                 "`dev/benchmark/compare_baselines.py` from the actual output files.")
    lines.append("")
    lines.append("## Summary")
    lines.append("")
    lines.append("| Case | Components checked | Worst max_abs/max|ref| | "
                 "Worst rel_L2 | Structural check | Overall |")
    lines.append("|---|---|---|---|---|---|")
    for res in results:
        rows = res["nc_rows"] + res["trace_rows"]
        worst_ratio = max((r["max_ratio"] for r in rows), default=0.0)
        worst_l2 = max((r["rel_l2"] for r in rows), default=0.0)
        struct_txt = "PASS" if res["structural_ok"] else "FAIL"
        overall = "PASS" if res["case_ok"] else "FAIL"
        lines.append(
            f"| {res['case']} | {len(rows)} | {_fmt(worst_ratio)} | "
            f"{_fmt(worst_l2)} | {struct_txt} | {overall} |"
        )
    lines.append("")
    for res in results:
        lines.append(f"## {res['case']}")
        lines.append("")
        lines.append(
            f"Reference: `{_display_path(res['ref_dir'])}`  \n"
            f"Candidate: `{_display_path(res['new_dir'])}`"
        )
        lines.append("")
        rows = res["nc_rows"] + res["trace_rows"]
        worst_ratio = max((r["max_ratio"] for r in rows), default=0.0)
        worst_l2 = max((r["rel_l2"] for r in rows), default=0.0)
        struct_status = "PASS" if res["structural_ok"] else "FAIL"
        if res["nc_issues"] or res["trace_issues"]:
            struct_status += " (" + "; ".join(
                (res["nc_issues"] + res["trace_issues"])[:3]
            ) + ")"
        lines.append(
            f"- Overall: **{'PASS' if res['case_ok'] else 'FAIL'}**; "
            f"worst `max_abs/max|ref|` = {_fmt(worst_ratio)}; "
            f"worst `rel_L2` = {_fmt(worst_l2)}; "
            f"structural check (dims/vars/attrs/file sets): "
            f"{struct_status}"
        )
        lines.append("")
        lines.append("| Component | max_abs/max|ref| | rel_L2 | Result |")
        lines.append("|---|---|---|---|")
        for row in rows:
            status = row["status"]
            if row["note"]:
                status += f" ({row['note']})"
            lines.append(
                f"| {row['component']} | {_fmt(row['max_ratio'])} | "
                f"{_fmt(row['rel_l2'])} | {status} |"
            )
        lines.append("")
    with open(path, "w", encoding="utf-8") as f:
        f.write("\n".join(lines) + "\n")


def _discover_cases(ref_root: str, new_root: str, pattern: str = None):
    repo_root = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
    cases_dir = os.path.join(repo_root, "dev", "benchmark", "cases")
    cases = []
    if os.path.isdir(cases_dir):
        cases = sorted(
            name for name in os.listdir(cases_dir)
            if os.path.isdir(os.path.join(cases_dir, name))
        )
    if not cases:
        cases = sorted(
            name for name in os.listdir(ref_root)
            if os.path.isdir(os.path.join(ref_root, name))
            and os.path.isdir(os.path.join(new_root, name))
        )
    if pattern:
        cases = [name for name in cases if fnmatch.fnmatch(name, pattern)]
    return cases


def _resolve_ref_dir(ref_root: str, case: str) -> str:
    repo_root = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
    local_dir = os.path.join(repo_root, "dev", "benchmark", "reference_output", case)
    # Stored CPU reference outputs take precedence over any --ref-root.
    if os.path.isdir(local_dir):
        return local_dir
    ref_dir = os.path.join(ref_root, case)
    if os.path.isdir(ref_dir):
        return ref_dir
    return local_dir


def main(argv=None) -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("ref_dir", nargs="?")
    parser.add_argument("new_dir", nargs="?")
    parser.add_argument("--all", action="store_true",
                        help="Compare all baseline cases in one run")
    parser.add_argument(
        "--ref-root",
        default="dev/benchmark/reference_output",
    )
    parser.add_argument("--new-root", default="dev/benchmark/output")
    parser.add_argument("--report", default=None,
                        help="Write markdown comparison report to this path")
    parser.add_argument("--pattern", default=None,
                        help="Only compare cases matching this glob pattern")
    parser.add_argument("--target", type=float, default=DEFAULT_TARGET)
    parser.add_argument("--limit", type=float, default=DEFAULT_LIMIT)
    parser.add_argument(
        "--rtol", type=float, default=None,
        help="Deprecated: set both target and limit to this value",
    )
    parser.add_argument("--quiet", action="store_true")
    args = parser.parse_args(argv)
    if args.rtol is not None:
        args.target = args.rtol
        args.limit = args.rtol

    if args.all:
        cases = _discover_cases(args.ref_root, args.new_root, args.pattern)
        results = []
        all_ok = True
        for case in cases:
            ref_dir = _resolve_ref_dir(args.ref_root, case)
            new_dir = os.path.join(args.new_root, case)
            if not os.path.isdir(new_dir):
                print(f"== {case}: FAIL - missing candidate directory {new_dir}")
                all_ok = False
                continue
            res = compare_directories(
                ref_dir, new_dir, args.target, args.limit,
                verbose=not args.quiet,
            )
            res["case"] = case
            results.append(res)
            all_ok = all_ok and res["case_ok"]
        if args.report:
            write_markdown_report(
                results, args.report, args.ref_root, args.new_root,
                args.target, args.limit,
            )
            print(f"Report written to {args.report}")
        print("RESULT:", "PASS" if all_ok else "FAIL")
        return 0 if all_ok else 1

    if not args.ref_dir or not args.new_dir:
        parser.error("ref_dir and new_dir are required unless --all is used")
    res = compare_directories(
        args.ref_dir, args.new_dir, args.target, args.limit,
        verbose=not args.quiet,
    )
    res["case"] = os.path.basename(os.path.normpath(args.new_dir))
    if args.report:
        write_markdown_report(
            [res], args.report, os.path.dirname(args.ref_dir),
            os.path.dirname(args.new_dir), args.target, args.limit,
        )
        print(f"Report written to {args.report}")
    print("RESULT:", "PASS" if res["case_ok"] else "FAIL")
    return 0 if res["case_ok"] else 1


if __name__ == "__main__":
    sys.exit(main())
