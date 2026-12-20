# cgfd2d-cpu

Single-core CPU Python + C++ refactoring of the 2D curvilinear-grid
first-order finite-difference wave simulator (`CGFD2D-elastic`).

- Python package: `cgfd2d` (configuration, file I/O, orchestration, output).
- pybind11 C++ extension: `cgfd2d_cpu` (grid/metric, media discretization,
  source setup, DRP/MacCormack RK4 solver, CFSPML/ABLEXP/free-surface
  boundaries, receiver/line/snapshot sampling).
- Supported media (Phase 1 + Phase 2): `elastic_iso`, `acoustic_iso`,
  `elastic_vti`, `elastic_aniso` (including TTI Bond rotation), and
  `elastic_viscoelastic_iso` (GMB and Graves Qs), with code, NetCDF import,
  layer `.md2lay`, and grid `.md2grd` input formats and `loc`/`har`/`ari`/
  `tti` equivalent-medium methods where supported by the original C solver.
- Out of scope: CUDA and MPI (single-core CPU program only).

## Build

```bash
python3 setup.py build_ext --inplace
```

The extension is compiled as C++17 with `-O3` (no `-ffast-math`).

## Run

```bash
python3 -m cgfd2d config.json
```

Optional `--quiet` suppresses progress messages.

## Tests

```bash
python3 -m unittest discover -s tests -v
```

Baseline inputs and configs are in `benchmark/`; see `benchmark/README.md`.
The comparison tool `tests/compare_baselines.py` checks NetCDF and SAC
outputs between a reference directory and a new run using fp32 tolerances.
The current test suite contains 30 unit/smoke/post-processing tests.

## Post-processing

`cgfd2d.post` provides ported plotting helpers compatible with the output
files:

- `gather_coord`, `gather_media`, `gather_metric`, `gather_snap`
- `draw_grid_coord`, `draw_media`, `draw_metric`, `draw_snap`
- `draw_seismo_recv`, `draw_seismo_line`
- `cgfd2d.sac.read_sac` for reading station/line SAC files

Example:

```python
from cgfd2d.post import draw_media, draw_snap
draw_media("benchmark/output/b01_cart_cfspml_analytic_code",
           varnm="Vs", flag_print=1, output_path="Vs.png")
draw_snap("benchmark/cases/b01_cart_cfspml_analytic_code/config.json",
          "benchmark/output/b01_cart_cfspml_analytic_code",
          varnm="Vx", ns=1, ne=5, savegif=1, save_dir=".")
```

## Verification summary (Phase 1)

The 9 baseline cases (Cartesian and imported topographic grid; CFSPML and
ABLEXP; analytic and discrete source; code, NetCDF import, `.md2lay` and
`.md2grd` media) were run through `python3 -m cgfd2d` and compared against
the original C outputs:

- `coord_px0_pz0.nc`, `metric_px0_pz0.nc`, `media_px0_pz0.nc`: exact.
- Snapshot NetCDF (`time`, `Vx`, `Vz`, attributes): exact.
- All 228 station/line SAC files per case: header bytes and float32 traces
  exact.

The solver maintains float32 arithmetic order and loop order from the
original implementation, which gives bitwise identical results on the
verification machine; the fp32 comparison tolerance in
`tests/compare_baselines.py` defaults to `1e-5` relative to peak amplitude.

## Verification summary (Phase 2)

62 additional small-grid reference cases cover `acoustic_iso`,
`elastic_vti`, `elastic_aniso`/TTI, `elastic_viscoelastic_iso` (GMB and
Graves Qs), all supported layer/grid media formats, and `loc`/`har`/`ari`/
`tti` equivalent-medium methods. Configs are in `benchmark/cases/p2_*`,
assets in `benchmark/assets/phase2/`, and original-C reference outputs in
`benchmark/reference_output/`. All 62 cases pass with bitwise identical
NetCDF/SAC outputs (all `max_abs/max|ref|` and `rel_L2` errors are 0.0);
see `benchmark/COMPARISON.md` and `REFACTOR_PLAN.md` §7/§9.

## Status

Task 1 (CPU refactor) media implementation complete. Follow-up Tasks 2/3
(GPU setup Python migration and GPU refactor) are recorded in
`REFACTOR_PLAN.md` §8 and have not been started.
