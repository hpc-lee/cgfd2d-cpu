# Benchmark Baselines

This directory contains the 9 Phase-1 baseline cases and 62 Phase-2 media
cases used to verify numerical compatibility between the original C
implementation (`CGFD2D-elastic`) and the refactored CPU implementation
(`cgfd2d`).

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

## Phase 2 media cases (`p2_*`)

62 additional small-grid cases cover all remaining media types and features
supported by the original C solver:

- `acoustic_iso`: code, force/moment source, import, layer/grid
  (`acoustic_isotropic`) with `loc`/`har`/`ari`, free-surface and snapshot
  `Tii`/`Eii` handling.
- `elastic_vti`: code, import, layer/grid formats
  (`elastic_vti_prem`, `elastic_vti_thomsen`, `elastic_vti_cij`) with all
  `loc`/`har`/`ari` methods.
- `elastic_aniso` / TTI: code, import, direct layer/grid formats
  (`elastic_tti_thomsen`, `elastic_tti_bond`, `elastic_aniso_cij`) with
  `loc`/`har`/`ari`; isotropic/VTI layer and grid inputs with `tti`
  equivalent-medium method.
- `elastic_viscoelastic_iso`: GMB code/import/ABLEXP and Graves Qs code.
- `elastic_iso` layer/grid explicit `har`/`ari` cases.

Input assets are in `benchmark/assets/phase2/`, configs in
`benchmark/cases/p2_*`, and original-C reference outputs in
`benchmark/reference_output/<case>/` (generated with the original C solver
in `/data/lihl/code/CGFD2D-elastic`; see `REFACTOR_PLAN.md` §9.5 for the
minimal uncommitted reference-enablement notes).

Run and compare a Phase 2 case from the repository root:

```bash
python -m cgfd2d benchmark/cases/p2_acoustic_code/config.json
python tests/compare_baselines.py \
    benchmark/reference_output/p2_acoustic_code \
    benchmark/output/p2_acoustic_code
```

To compare all Phase 2 cases against the local reference outputs:

```bash
python tests/compare_baselines.py --all --pattern 'p2_*' \
    --ref-root benchmark/reference_output \
    --new-root benchmark/output --quiet
```

For the original b01–b09 cases against the CGFD2D-elastic references:

```bash
python tests/compare_baselines.py --all --pattern 'b0*' \
    --ref-root /data/lihl/code/CGFD2D-elastic/benchmark/output \
    --new-root benchmark/output
```

(`--all` discovers cases from `benchmark/cases/`; b01–b09 references live
in `/data/lihl/code/CGFD2D-elastic/benchmark/output/`, while Phase 2
references are also stored locally under `benchmark/reference_output/`.
When a case is missing from `--ref-root`, `--all` falls back to
`benchmark/reference_output/<case>`.)

