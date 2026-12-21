# Development Benchmark and Validation Tool

This directory is a **development-only** facility used to validate solver
changes against precomputed reference outputs. It is not required by the
package, CLI, examples, or unit tests.

## Contents

- `cases/`: benchmark configurations for the 71 validation cases
  (`b01`-`b09` elastic isotropic cases and 62 `p2_*` media cases).
- `assets/`: source, station, media, and imported-grid inputs used by the
  benchmark configurations.
- `reference_output/`: locally stored precomputed reference outputs for the
  `p2_*` cases.
- `compare_baselines.py`: comparison tool that reports per-component
  `max_abs / max|ref|` and relative L2 `||err||_2 / ||ref||_2` with target
  `<= 5e-5` and upper limit `<= 1e-4`.
- `run_cases.py`: runs all benchmark cases serially into `output/`.
- `COMPARISON.md`: script-generated comparison report.
- `output/` and `logs/`: generated during validation (not tracked).

## Running validation

Run from the repository root (all runs serial):

```bash
python3 dev/benchmark/run_cases.py
python3 dev/benchmark/compare_baselines.py --all \
    --ref-root /path/to/reference_output \
    --new-root dev/benchmark/output \
    --report dev/benchmark/COMPARISON.md
```

For `b01`-`b09`, provide the directory containing their precomputed reference
outputs via `--ref-root`; the comparison tool falls back to
`dev/benchmark/reference_output/<case>` for cases present there. The
`--pattern` option can restrict comparison to a subset (for example
`--pattern 'p2_*'` or `--pattern 'b0*'`).

The acceptance criteria are FP32, target `<= 5e-5`, upper limit `<= 1e-4`;
thresholds are never relaxed. `COMPARISON.md` currently records 71/71 cases
passing with `max_abs/max|ref| = 0.0` and `rel_L2 = 0.0` against the
reference outputs.
