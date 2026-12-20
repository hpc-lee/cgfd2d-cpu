# Benchmark Baselines

This directory contains the 9 baseline cases used to verify numerical
compatibility between the original C implementation (`CGFD2D-elastic`) and
the refactored CPU implementation (`cgfd2d`).

The configs are copied unchanged from
`/data/lihl/code/CGFD2D-elastic/benchmark/cases/` and reference inputs under
`benchmark/assets/` and `example/grid_import/`.

## Cases

See `BASELINES.md` in the original `CGFD2D-elastic` repository for the full
design description.

| Case | Grid | Boundary | Source | Medium |
|---|---|---|---|---|
| b01 | Cartesian | CFSPML | analytic | code |
| b02 | Cartesian | ABLEXP | analytic | code |
| b03 | imported (topography) | CFSPML | analytic | code |
| b04 | imported (topography) | ABLEXP | analytic | code |
| b05 | Cartesian | CFSPML | discrete | code |
| b06 | Cartesian | CFSPML | analytic | import NetCDF |
| b07 | Cartesian | CFSPML | analytic | `.md2lay` |
| b08 | Cartesian | CFSPML | analytic | `.md2grd` |
| b09 | imported (topography) | ABLEXP | discrete | `.md2lay` |

## Running

Run from the repository root:

```bash
python -m cgfd2d benchmark/cases/b01_cart_cfspml_analytic_code/config.json
```

Each config writes to `benchmark/output/<case>/`, containing coordinate,
metric and media NetCDF files, the snapshot NetCDF file, and station/line
SAC files.

## Comparing against the original C outputs

If a reference output directory from `CGFD2D-elastic` is available, compare
with:

```bash
python tests/compare_baselines.py \
    /path/to/reference/output/b01_cart_cfspml_analytic_code \
    benchmark/output/b01_cart_cfspml_analytic_code \
    --rtol 1e-5
```

To run all 9 cases and regenerate the comparison report in one command:

```bash
python tests/compare_baselines.py --all \
    --ref-root /data/lihl/code/CGFD2D-elastic/benchmark/output \
    --new-root benchmark/output \
    --report benchmark/COMPARISON.md
```

The per-case, per-component `max_abs/max|ref|` and relative L2 errors are
documented in `benchmark/COMPARISON.md`. All 9 cases pass with target
<= 5e-5 / upper limit <= 1e-4 (all components are bitwise identical to the
original C outputs on the verification machine).
