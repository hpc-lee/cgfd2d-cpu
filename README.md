# cgfd2d-cpu

CPU-only Python + C++ refactoring of the 2D curvilinear-grid first-order
finite-difference elastic wave simulator (`CGFD2D-elastic`).

- Python package: `cgfd2d` (configuration, file I/O, orchestration, output).
- pybind11 C++ extension: `cgfd2d_cpu` (grid/metric, media discretization,
  source setup, DRP/MacCormack RK4 solver, CFSPML/ABLEXP/free-surface
  boundaries, receiver/line/snapshot sampling).
- Phase 1 scope: `elastic_iso` end-to-end, compatible with existing JSON
  configuration and NetCDF/SAC output formats.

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

## Status

Implemented Phase 1 (`elastic_iso`). Not yet implemented (Phase 2): other
physics (`acoustic_iso`, `elastic_vti`, `elastic_aniso`, viscoelastic),
`har`/`ari` equivalent-medium methods,
MPI, post-processing plotting helpers, and the future CUDA repository.
