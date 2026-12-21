# Development Benchmark and Validation Tool

This directory is a **development-only** facility used to validate solver
changes against precomputed reference outputs. It is not required by the
package, CLI, examples, or unit tests.

## Contents

- `cases/`: benchmark configurations for the 35 active validation cases
  (`b01`-`b09` elastic isotropic cases and 26 `p2_*` media cases). The 36
  `p2_*` cases that exercised the removed `har`, `ari`, and `tti` equivalent
  methods are listed under [Removed cases](#removed-cases) below and are no
  longer part of the comparison set.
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
thresholds are never relaxed. Station and receiver-line traces are written as
NetCDF and compared against the stored reference SAC waveform arrays.

## Removed cases

The following 36 cases validated the deleted `har`, `ari`, and `tti`
equivalent-medium methods and were removed from `cases/` (their stored
reference outputs remain in `reference_output/` for historical reference):

- `p2_acoustic_grid_ari`, `p2_acoustic_grid_har`
- `p2_acoustic_layer_ari`, `p2_acoustic_layer_har`
- `p2_aniso_grid_cij_ari`, `p2_aniso_grid_cij_har`
- `p2_aniso_grid_iso_tti`
- `p2_aniso_grid_tti_bond_ari`, `p2_aniso_grid_tti_bond_har`
- `p2_aniso_grid_tti_thomsen_ari`, `p2_aniso_grid_tti_thomsen_har`
- `p2_aniso_grid_vti_tti`
- `p2_aniso_layer_cij_ari`, `p2_aniso_layer_cij_har`
- `p2_aniso_layer_iso_tti`
- `p2_aniso_layer_tti_bond_ari`, `p2_aniso_layer_tti_bond_har`
- `p2_aniso_layer_tti_thomsen_ari`, `p2_aniso_layer_tti_thomsen_har`
- `p2_aniso_layer_vti_tti`
- `p2_eliso_grid_ari`, `p2_eliso_grid_har`
- `p2_eliso_layer_ari`, `p2_eliso_layer_har`
- `p2_vti_grid_cij_ari`, `p2_vti_grid_cij_har`
- `p2_vti_grid_prem_ari`, `p2_vti_grid_prem_har`
- `p2_vti_grid_thomsen_ari`, `p2_vti_grid_thomsen_har`
- `p2_vti_layer_cij_ari`, `p2_vti_layer_cij_har`
- `p2_vti_layer_prem_ari`, `p2_vti_layer_prem_har`
- `p2_vti_layer_thomsen_ari`, `p2_vti_layer_thomsen_har`

The 9 remaining layer-input `loc` cases (`b07`, `b09`, and the seven
`p2_*_layer_loc` cases) now read `.md2grd` tables in
`assets/converted/` produced by `cgfd2d-prepare-medium layer` from the
original `.md2lay` files and use `input: "grid"`.
