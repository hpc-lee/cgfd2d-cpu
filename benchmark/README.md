# Benchmarks and Reference Outputs

This directory contains the benchmark cases, input assets, precomputed
reference outputs, and validation instructions for `cgfd2d-cpu`.

## Cases

### Elastic isotropic cases (`b01`-`b09`)

| Case | Grid | Boundary | Source | Medium |
|---|---|---|---|---|
| b01 | Cartesian | CFSPML | analytic | code |
| b02 | Cartesian | ABLEXP | analytic | code |
| b03 | imported topography | CFSPML | analytic | code |
| b04 | imported topography | ABLEXP | analytic | code |
| b05 | Cartesian | CFSPML | discrete | code |
| b06 | Cartesian | CFSPML | analytic | NetCDF import |
| b07 | Cartesian | CFSPML | analytic | `.md2lay` |
| b08 | Cartesian | CFSPML | analytic | `.md2grd` |
| b09 | imported topography | ABLEXP | discrete | `.md2lay` |

Configurations are in `benchmark/cases/b01_*` through `b09_*`; shared inputs
are in `benchmark/assets/`; the imported topographic grid is in
`example/grid_import/`.

### Media cases (`p2_*`): 62 cases

Small-grid cases cover the full media matrix:

- `acoustic_iso`: code, force/moment source, import, layer/grid
  (`acoustic_isotropic`) with `loc`/`har`/`ari`, free-surface, and snapshot
  `Tii`/`Eii` handling.
- `elastic_vti`: code, import, layer/grid formats
  (`elastic_vti_prem`, `elastic_vti_thomsen`, `elastic_vti_cij`) with
  `loc`/`har`/`ari`.
- `elastic_aniso` / TTI: code, import, direct layer/grid formats
  (`elastic_tti_thomsen`, `elastic_tti_bond`, `elastic_aniso_cij`) with
  `loc`/`har`/`ari`; isotropic/VTI layer and grid inputs with `tti`
  equivalent-medium methods.
- `elastic_viscoelastic_iso`: GMB code/import/ABLEXP and Graves Qs code.
- `elastic_iso` layer/grid explicit `har`/`ari` cases.

Configs are in `benchmark/cases/p2_*`, assets in
`benchmark/assets/phase2/`, and precomputed reference outputs in
`benchmark/reference_output/<case>/`.

## Running cases

Run from the repository root:

```bash
python3 -m cgfd2d benchmark/cases/b01_cart_cfspml_analytic_code/config.json --quiet
python3 -m cgfd2d benchmark/cases/p2_acoustic_code/config.json --quiet
```

Each configuration writes to its `output_dir` (`benchmark/output/<case>/`),
containing NetCDF coordinate/metric/media and snapshot files and station/line
SAC files.

## Comparing with reference outputs

Compare one case:

```bash
python3 tests/compare_baselines.py \
    benchmark/reference_output/p2_acoustic_code \
    benchmark/output/p2_acoustic_code
```

Compare all cases matching a pattern:

```bash
python3 tests/compare_baselines.py --all --pattern 'p2_*' \
    --ref-root benchmark/reference_output \
    --new-root benchmark/output
```

For `b01`-`b09`, supply the directory containing the precomputed reference
outputs with `--ref-root`; the comparison tool falls back to
`benchmark/reference_output/<case>` when a case is not present in the given
root. Generate a full report with:

```bash
python3 tests/compare_baselines.py --all \
    --ref-root /path/to/reference_output \
    --new-root benchmark/output \
    --report benchmark/COMPARISON.md
```

The error metrics per component are `max_abs / max|ref|` and relative L2
`||err||_2 / ||ref||_2`; the acceptance target is `<= 5e-5` and the upper
limit is `<= 1e-4`. Thresholds are never relaxed.

## Results

The script-generated report is `benchmark/COMPARISON.md`. All 71 cases
(9 elastic isotropic plus 62 media) pass structural checks and the FP32 criteria;
all components report `max_abs/max|ref| = 0.0` and `rel_L2 = 0.0` against
the precomputed reference outputs on the verification machine. Coordinate,
metric, media, snapshot, and SAC headers/data are included in the
comparison.
