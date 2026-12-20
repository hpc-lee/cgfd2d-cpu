# cgfd2d-cpu Refactoring Plan

## 1. Goal

Refactor the original `CGFD2D-elastic` C/C++ CPU code into a clean
Python + C++ CPU implementation in this repository (`cgfd2d-cpu`).

- Python is responsible for:
  - command-line entry point
  - JSON configuration parsing and validation
  - file I/O (NetCDF grid/media/snapshot, SAC station/line output, source/media
    input files)
  - orchestration of the simulation and post-processing utilities
- C++ (compiled as a pybind11 extension `cgfd2d_cpu`) is responsible for all
  compute-intensive kernels:
  - grid coordinate handling, ghost filling, and metric calculation
  - medium discretization and interpolation
  - source localization, Gaussian spatial smoothing, and source time functions
  - finite-difference operators, boundary conditions, and RK time stepping
  - receiver/line sampling and snapshot extraction

The first runnable milestone targets the **2D elastic isotropic (`elastic_iso`)
solver** end-to-end, compatible with the existing JSON configuration format and
NetCDF/SAC output formats so that the 9 benchmark baselines established in
`/data/lihl/code/CGFD2D-elastic/benchmark` can be used directly as numerical
reference results.

A future separate repository (`cgfd2d-cuda`) will reuse the same Python-facing
design with CUDA C++ kernels; this repository is CPU-only.

## 2. Scope and Non-Goals

### Phase 1 (this milestone)

Supported:

- Grid generation:
  - Cartesian grid in code (`grid_generation_method.cartesian`)
  - imported grid coordinates (`grid_generation_method.import`,
    `coord_px0_pz0.nc`)
- Metric:
  - calculation in code (`metric_calculation_method.calculate`)
  - export `metric_px0_pz0.nc`
- Medium (elastic isotropic):
  - `type = elastic_iso`
  - input modes: `code`, `import` (`media_px0_pz0.nc`), `infile_layer`
    (`.md2lay`), `infile_grid` (`.md2grd`)
  - equivalent medium method: `loc`
- Source:
  - analytic wavelets by name: `ricker`, `ricker_deriv`, `gaussian`,
    `gaussian_deriv`
  - discrete source values with piecewise Lagrange interpolation
  - force, moment, and force+moment component modes
  - coordinate mode and grid-index mode source locations
- Boundary conditions:
  - CFSPML on x-left, x-right, z-bottom sides
  - ABLEXP on x-left, x-right, z-bottom sides
  - free surface `timg` on z-top
- Output:
  - `coord_px0_pz0.nc`, `metric_px0_pz0.nc`, `media_px0_pz0.nc`
  - snapshot NetCDF (`volume_vel.nc` etc., velocity/stress/strain options)
  - station SAC files (including elastic isotropic strain components
    `Exx, Ezz, Exz`)
  - receiver-line SAC files
- CLI:
  - `python -m cgfd2d <config.json>`

### Phase 2 (Task 1 scope, implemented 2026-12-21)

- Additional physics implemented and verified: `acoustic_iso`,
  `elastic_vti`, `elastic_aniso` (including TTI/Bond rotation),
  `elastic_viscoelastic_iso` (GMB / Graves Qs)
- Additional medium inputs implemented and verified: acoustic/VTI/TTI/
  anisotropic layer `.md2lay` and grid `.md2grd` formats, code and NetCDF
  import, equivalent methods `loc`/`har`/`ari`/`tti` where supported by
  original C; viscoelastic config parsing and GMB coefficient fitting
- Explicitly out of scope for Task 1 (per user scope adjustment): CUDA and
  MPI/multi-process execution; single-core CPU only
- CUDA/GPU work is deferred to recorded Task 2/Task 3 (§8), not started
  during Task 1
- Downstream plotting/post-processing helpers were added in M6 and are
  independent of the Phase 2 media work

## 3. Repository Layout (Implemented)

```text
cgfd2d-cpu/
├── REFACTOR_PLAN.md
├── README.md
├── pyproject.toml
├── setup.py
├── cgfd2d/
│   ├── __init__.py
│   ├── __main__.py          # CLI: python -m cgfd2d config.json
│   ├── config.py            # JSON config parser/validator ('#' keys dropped)
│   ├── media_io.py          # .md2lay/.md2grd ASCII parsers
│   ├── source_io.py         # .src parser (analytic/discrete STF)
│   ├── solver.py            # orchestration, time-step logic, SAC output
│   ├── io_netcdf.py         # NetCDF coord/metric/media/snapshot I/O
│   ├── sac.py               # SAC writer/reader compatible with sacLib.c
│   └── post/
│       ├── __init__.py
│       ├── netcdf_io.py     # gather_coord/media/metric/snap
│       ├── draw_grid_coord.py
│       ├── draw_media.py
│       ├── draw_metric.py
│       ├── draw_snap.py
│       ├── draw_seismo_recv.py
│       └── draw_seismo_line.py
├── src_cpp/
│   ├── include/
│   │   ├── constants.hpp
│   │   ├── grid.hpp
│   │   ├── medium.hpp
│   │   ├── source.hpp
│   │   ├── boundary.hpp
│   │   ├── fd_operators.hpp
│   │   └── solver.hpp
│   ├── grid.cpp
│   ├── medium.cpp
│   ├── media_discretize.cpp # layer/grid formats + loc/har/ari/tti methods
│   ├── source.cpp
│   ├── boundary.cpp
│   ├── fd_operators.cpp
│   ├── solver.cpp
│   └── pybind_module.cpp
├── tests/
│   ├── test_config.py
│   ├── test_media_io.py
│   ├── test_source_io.py
│   ├── test_sac.py
│   ├── test_grid_medium.py
│   ├── test_solver_smoke.py
│   ├── test_post.py
│   └── compare_baselines.py
├── benchmark/
│   ├── README.md
│   ├── COMPARISON.md
│   ├── cases/               # b01-b09 + p2_* Phase-2 configs
│   ├── assets/              # baseline + assets/phase2 inputs
│   ├── reference_output/    # original-C outputs for p2_* cases
│   └── output/              # candidate outputs (gitignored)
└── example/
    └── grid_import/         # imported topographic grid for baselines
```

Note: grid/metric/medium/source numerical kernels live in C++ (following
the plan's component mapping); Python handles JSON/ASCII parsing, NetCDF/SAC
I/O, and orchestration. `grid.py`/`medium.py`/`source.py` from the original
proposal were replaced by `media_io.py`/`source_io.py` plus C++ kernels.

## 4. Component Design and Mapping from Original Code

### 4.1 Configuration (`config.py`)

- Read JSON with `json.load` and drop keys beginning with `#` (same behavior
  as the C `cJSON` reader ignoring commented keys).
- Preserve exact field names from the original format:
  - `number_of_total_grid_points_x/z`, `size_of_time_step`,
    `number_of_time_steps`, `time_window_length`, `time_start`,
    `check_stability`
  - boundary blocks `boundary_x_left/right`, `boundary_z_bottom/top`
  - `grid_generation_method`, `metric_calculation_method`,
    `is_export_grid/metric/media`, export/import directories
  - `medium` block (`type`, `input_way`, `import`, `infile_layer`,
    `infile_grid`, `equivalent_medium_method`)
  - `in_source_file`, `in_station_file`, `receiver_line`, `snapshot`
- Validate unsupported Phase-1 combinations early with clear error messages
  (e.g. `type != elastic_iso`, unsupported `visco_config`).

### 4.2 Grid and Metric (`grid.py` + `src_cpp/grid.cpp`)

Reference implementation: `src/forward/gd_t.c` in `CGFD2D-elastic`.

C++ `Grid` class:

- Dimensions: `ni, nk` physical points, 3 ghost points on each side
  (`ni1=3, ni2=ni+2, nk1=3, nk2=nk+2`, `nx=ni+6, nz=nk+6`,
  `siz_iz=nx`, `siz_icmp=nx*nz`).
- Coordinate arrays stored in flat `float` arrays laid out as `k * nx + i`
  for all nodes including ghosts.
- Operations:
  - `generate_cartesian(dx, dz, x0_glob, z0_glob)`: fill all nodes as
    `x = x0 - 3*dx + i*dx`, `z = z0 - 3*dz + k*dz`.
  - `import_physical_coords(x_phys, z_phys)`: copy `(nk, ni)` physical arrays
    into the 3.. boundaries and fill ghosts with `geometric_symmetry`
    (`v[ghost] = 2*v[first] - v[second]`).
  - `set_minmax()` over all nodes including ghosts.
  - `calculate_metric()`: 7-point centered DRP derivative with coefficients
    `[-0.02084, 0.1667, -0.7709, 0.0, 0.7709, -0.1667, 0.02084]`; compute
    `jac`, `xi_x`, `xi_z`, `zeta_x`, `zeta_z`; apply `geometric_symmetry` to
    all five components. Metric formulas copied exactly from
    `gd_curv_metric_cal`.
  - `coordinate_to_local_index(sx, sz)` for source/station location on
    curvilinear grids (nearest node search + bilinear/quad search using
    `gd_curv_coord2index_sample` with 100x100 sampling; fallback behavior
    identical).
  - `depth_to_axis(sx, depth)` (top surface interpolation at row `nk2`).
  - `coord_get_x/z(i,k)`, `is_local_inner`, `is_physical_inner(_i/_k)`.
- Export arrays to Python for writing `coord_px0_pz0.nc` and
  `metric_px0_pz0.nc` with identical dimensions, variable names, dtypes and
  global attributes (`count_of_physical_points`).

### 4.3 Medium (`medium.py` + `src_cpp/medium.cpp`)

Reference implementation: `src/forward/md_t.c`,
`src/media/media_read_file.cpp`, `src/media/media_layer2model.cpp`,
`src/media/media_grid2model.cpp`, `src/media/media_utility.cpp`.

For `elastic_iso` store `rho`, `lambda`, `mu` as flat `float` arrays
(`siz_icmp`), with exact C-style conversion `mu = Vs*Vs*rho`,
`lambda = Vp*Vp*rho - 2*mu` in float precision.

Supported modes in Phase 1:

- `code`: fill entire grid (including ghosts) with
  `Vp=3000, Vs=2000, rho=1500`.
- `import`: Python reads `media_px0_pz0.nc` variables `rho`, `lambda`, `mu`
  `(k,i)`; C++ copies into the physical region then applies
  `geometric_symmetry` to each component.
- `infile_layer`: C++ parser for the 2D layer ASCII format
  (`elastic_isotropic`), then local interpolation `loc`:
  - find interface for each point from `xloc`/elevation interpolation,
  - `value = base + pow(elevation - z, pow) * coef`,
  - interface-boundary averaging when `dz == 0` as in `CalPointValue_layer`,
  - compute `lambda = Vp^2*rho - 2*mu`, `mu = Vs^2*rho`.
- `infile_grid`: C++ parser for the 2D grid ASCII format
  (`elastic_isotropic`), then local interpolation as in
  `parametrization_grid_el_iso_loc` / `AssignGridMediaPara2Point`.

`har`/`ari` and non-elastic media should raise a clear `NotImplementedError`
in Phase 1. After medium construction, keep `rho` for export, and pass
`slw = 1/rho` (converted only where `rho > 1e-10`, else `0`) into the solver,
matching `md_rho_to_slow` order (export before conversion).

### 4.4 Source (`source.py` + `src_cpp/source.cpp`)

Reference implementation: `src/forward/src_t.c`, `src/forward/sv_curv_col_el.c`,
`src/forward/interp.c`.

- Parse source file format:
  - event name, number of sources, STF flag (`0 length` or `1 dt nt`),
    `cmp_type`, `mechanism_type`, location mode (`is_coord`, `is_depth`),
    per-source locations, per-source wavelet/tensor/force data.
- Support analytic wavelets matching `fun_ricker`, `fun_ricker_deriv`,
  `fun_gauss`, `fun_gauss_deriv` exactly (float evaluation order).
- Support discrete STF values with the same `LagInterp_Piecewise_1d` order-3
  interpolation logic.
- Locate each source via `Grid::coordinate_to_local_index` (coordinate mode) or
  grid-index mode; keep only sources inside the physical domain; warn/error
  identically for out-of-range sources.
- Precompute per-source extended Gaussian spatial weights
  (`half_ext = 3`, `len_ext = 7`, Gaussian width `speed/2 = 1.5` grid cells,
  normalized over the 7x7 kernel, clipped to inner physical points) and
  per-time-step/per-RK-stage force/moment arrays.
- Source RHS adds:
  - force: `V = coef * slw[jac] / jac`, `hVx += fx*V`, `hVz += fz*V`
  - moment: `rjac = coef / jac`, `hTxx -= Mxx*rjac`,
    `hTzz -= Mzz*rjac`, `hTxz -= Mxz*rjac`

### 4.5 Finite-Difference Operators and RK Driver (`src_cpp/fd_operators.*`, `solver.*`)

Reference implementation: `src/forward/fd_t.c`,
`src/forward/sv_curv_col_el_iso.c`, `src/forward/drv_rk_curv_col.c`.

- Fixed DRP/opt MacCormack scheme:
  - 4th-order Runge-Kutta: `rk_a = [0.5, 0.5, 1.0]`,
    `rk_b = [1/6, 1/3, 1/3, 1/6]`,
    `rk_rhs_time = [0.0, 0.5, 0.5, 1.0]`, CFL = `1.3`
  - 7-point centered DRP coefficients for metric and diagnostics
  - 5-point one-sided forward/backward DRP stencils:
    `{-0.30874, -0.6326, 1.233, -0.3334, 0.04168}` and reversed signs
  - boundary layer stencils (2-point, 2-point, 3-point, 5-point DRP) near the
    free surface, combined in the 4 FD pairs `FF/BF/BB/FB` alternating with
    RK stage parity.
- C++ implementation uses small fixed arrays / `std::array` for operator
  tables and loops in the same memory order (`k` outer, `i` inner) with
  `float` arithmetic to match the reference numerical results.
- RK time loop:
  - state vectors `Vx, Vz, Txx, Tzz, Txz` with 4 time-level buffers
    `pre, tmp, rhs, end`
  - zero ghost edges of `rhs` after each step, swap `pre`/`end`
  - stage sequence and boundary/source application order identical:
    inner RHS -> free surface traction-image/vlow -> CFSPML correction ->
    source term; after full step: ABLEXP damping -> sampling/snapshot.
- Time-step logic:
  - if `size_of_time_step < 0` and `check_stability=1`: calculate `dtmax`
    from CFL / max Vp / minimum characteristic length (same neighbor geometry
    formula as `blk_dt_esti_curv`), round to 3 significant digits
    (`blk_keep_three_digi`), compute `nt_total` from `time_window_length`
  - otherwise use given `dt` and `number_of_time_steps + 1`
  - validate `dt <= dtmax` when `check_stability=1`.

### 4.6 Boundaries (`src_cpp/boundary.*`)

Reference implementation: `src/forward/bdry_t.c`,
`src/forward/sv_curv_col_el.c`, `src/forward/sv_curv_col_el_iso.c`.

- **Free surface (`timg` on z-top)**:
  - compute 2x2 conversion matrix `vecVx2Vz` at `k=nk2` from metric and
    `lambda/mu` (`sv_curv_col_el_iso_dvh2dvz`), using the exact C 2x2
    Gaussian elimination `fdlib_math_invert2x2`.
  - traction-image RHS (`sv_curv_col_el_rhs_timg_z2`): conservative traction
    derivatives with antisymmetric mirroring above surface, zero traction at
    surface; overwrite `hVx, hVz` for affected `k` rows.
  - near-surface velocity RHS (`sv_curv_col_el_iso_rhs_vlow_z2`): use 2-point/
    4-point/DRP stencils for the top 3 rows, convert normal derivative via
    `vecVx2Vz` at surface row, overwrite stress RHS.
- **CFSPML**:
  - for each active side initialize layer coefficients `A, B, D` using the C
    formulas (`Rpp`, `dmax`, `d(L)`, `a(L)`, `b(L)`, transformed
    `A += D/B`, `B = 1/B`) and average length/spacing `bdry_cal_abl_len_dh`
  - allocate per-side auxiliary memory for the 5 wavefield components across
    4 RK levels
  - apply correction and auxiliary RHS update on x/z side regions, including
    the free-surface interaction correction on the top row for x sides.
- **ABLEXP**:
  - per-side x/z masks `ablexp_Ex/Ez` using `bdry_ablexp_cal_mask`
  - 4 boundary blocks covering x/y edges and interior z blocks, mask applied
    to all 5 components of `w_end` after every full step
- Boundary setup order: CFSPML, ABLEXP, free-surface matrix; call order in RHS
  matches original code.

### 4.7 Output and Postprocessing (`io_netcdf.py`, `sac.py`, `solver.py`)

- NetCDF outputs use Python `netCDF4`/numpy with exact variable names, dims
  and attributes expected by `CGFD2D-elastic/python` tools:
  - `coord_px0_pz0.nc`: `x`, `z` shape `(k,i)`,
    `count_of_physical_points = [ni, nk]`
  - `metric_px0_pz0.nc`: `jac`, `xi_x`, `xi_z`, `zeta_x`, `zeta_z`
  - `media_px0_pz0.nc`: `rho`, `lambda`, `mu`
  - `<snapshot.name>.nc`: dims `(time, k, i)`, vars `time` and
    `Vx/Vz/Txx/Tzz/Txz`/optional `Exx/Ezz/Exz` depending on flags; export
    attributes `first_index_to_snapshot_output`,
    `first_index_in_this_thread_with_ghosts`, `index_stride_in_this_thread`
    compatible with original layout.
- Receiver/line sampling:
  - receiver location from station file, including coordinate/depth mode and
    interpolation weights; bilinear keep each time step
  - line location on grid indices; direct sampling per time step
  - output SAC files (little-endian SAC format identical to `sacLib.c`):
    `<event>.<station>.<cmp>.sac` and
    `<event>.<line>.no<seq>.<cmp>.sac`; station elastic isotropic strains
    `Exx/Ezz/Exz` computed from station stress traces and `lambda/mu` at the
    nearest station grid point.
- Python writes all output files; C++ extension returns numpy arrays/traces
  and snapshot frames (optionally callback/chunked later for memory).

### 4.8 pybind11 Extension (`src_cpp/pybind_module.cpp`)

- Expose minimal, typed API:
  - `Grid` and metric functions
  - `Medium` setup functions (`code`, `import`, `layer`, `grid`)
  - `Simulation` class configured with grid arrays, medium arrays, source data,
    boundary config, output sampling config; method `run()` returning:
    - receiver traces `(nrec, ncmp, nt)` (or station indices/metadata)
    - line traces
    - snapshot frames `(nt_snap, nk_snap, ni_snap)` for requested variables
- Use `py::array_t<float, py::array::c_style | py::array::forcecast>` and
  validate shapes/contiguity; release GIL during `run()`.
- No global mutable state; all arrays owned by C++ objects or numpy arrays
  passed in; exceptions converted to Python exceptions.

## 5. Build and Test Workflow

### Build

- `setup.py` / `pyproject.toml` with `setuptools` and `pybind11`:
  - extension name `cgfd2d_cpu`
  - C++17, `-O3`, no `-ffast-math` (to preserve IEEE behavior / baseline
    reproducibility)
  - `python3 -m pip install -e . --no-build-isolation` or
    `python3 setup.py build_ext --inplace`
- `cgfd2d` package can import `cgfd2d_cpu` from build output.

### Unit / Integration Tests

- Python unit tests under `tests/` using `unittest` (environment currently
  has no `pytest`): `python3 -m unittest discover -s tests -v`.
- Baseline regression:
  - Reuse the 9 baseline configs from
    `/data/lihl/code/CGFD2D-elastic/benchmark/cases/*/config.json` and
    assets from `benchmark/assets`, `example/grid_import`.
  - Run original C solver (`CGFD2D-elastic/main`) and new
    `python -m cgfd2d config.json` on identical configs/output directories.
  - Compare all output files:
    - NetCDF coordinate/metric/media arrays exact or near-exact
    - snapshot arrays and time values
    - station/line SAC data and time/header fields
    - medium output values
- Target tolerance:
  - Phase 1: match float32 results as closely as possible; ideally exact
    bitwise for same arithmetic order, acceptable maximum absolute difference
    `<= 1e-6` relative to peak amplitude for solver traces/snapshots and
    `<= 1e-5` relative for media/metric arrays. Any discrepancy must be
    investigated and documented.

### Milestones (Definition of Done)

1. **M0 Scaffold**:
   - repository layout, `pyproject.toml`/`setup.py`, empty extension builds,
     config parser and CLI skeleton, unit tests for config parsing pass.
2. **M1 Grid & Metric**:
   - Cartesian and imported grid + metric computed; exported coord/metric
     NetCDF match baseline `b01`/`b03` reference files exactly for values and
     attributes.
3. **M2 Medium (elastic_iso)**:
   - all four medium input modes implemented; exported `media_px0_pz0.nc`
     matches baseline `b01/b06/b07/b08` values; layer/grid parser validated
     against existing `.md2lay`/`.md2grd` files.
4. **M3 Source**:
   - analytic/discrete source parsing, wavelets, spatial kernel and RHS
     implemented; source localization matches reference logs/indices.
5. **M4 Boundaries & Solver**:
   - free-surface timg, CFSPML, ABLEXP, inner elastic isotropic RHS and RK
     driver implemented; run baseline `b01` and compare snapshots/traces.
6. **M5 Full Baseline Matrix**:
   - all 9 baselines run through `python -m cgfd2d`; numerical comparison
     report against reference C outputs passes; CLIs/docs complete.
7. **M6 Optional Python postprocessing**:
   - port/reuse plotting (`draw_grid_coord`, `draw_media`, `draw_metric`,
     `draw_snap`, `draw_seismo_*`) if desired; not required for numerical
     baseline equivalence.

## 6. Risks and Numerical-Fidelity Notes

- **Bit-level reproducibility**: the original code uses `float` arithmetic
  with specific loop/accumulation order. Keep float operations in C++ in the
  same order and avoid `-ffast-math` / auto-vectorization reordering if
  differences appear during baseline comparison.
- **Coordinate lookup algorithm**: source/station location on curvilinear
  grids uses nearest-point search plus 100x100 bilinear sampling
  (`gd_curv_coord2index_sample`), and it treats Cartesian grids through the
  curvilinear path (`type = GD_TYPE_CURV` always). Must port this exact
  path, including negative-offset index adjustments for stations.
- **Free-surface implementation details**: traction imaging mirrors stress
  components with `n_img` offset formulas and `vlow` uses stage-dependent
  2-point/4-point/DRP stencils near the top rows; porting only the interior
  DRP stencil is not sufficient for baseline agreement.
- **CFSPML coefficients**: `Rpp`/`dmax`/power-law transforms and the
  free-surface correction inside CFSPML x-side loops must match exactly.
- **Source spatial smoothing**: `npoint_half_ext = 3`, width 1.5 grid cells
  and normalization over the clipped 7x7 kernel; source coordinate offset
  sign matters (`i - x0` in `fun_gauss`).
- **I/O formats**: `NetCDF` dimension order `(time,k,i)` / `(k,i)` and
  global attributes; original C writes with classic NetCDF calls while Python
  reads via `netCDF4`; ensure values and attrs/dtypes match for user tools.
- **Performance**: C++ loops are single-threaded CPU for Phase 1; reserve
  OpenMP/threading for later; avoid Python per-step overhead by doing the
  entire time loop inside one C++ `run()` call.

## 7. Modification Log

| Date | Stage | Changes | Verification |
|---|---|---|---|
| 2026-12-20 | Planning | Created `REFACTOR_PLAN.md` with architecture, scope, milestones, verification plan | Documentation only; no code changes yet |
| 2026-12-20 | M0 Scaffold | Added `setup.py`, `pyproject.toml`, `cgfd2d` package skeleton, CLI, pybind11 extension module scaffold, `.gitignore` | `python3 setup.py build_ext --inplace` builds `cgfd2d_cpu` |
| 2026-12-20 | M1 Grid & Metric | Added `Grid` C++ class: Cartesian/import coordinates, geometric symmetry, min/max, centered DRP metric, coordinate lookup (`coord_to_local_indx`, 100x100 sampling), depth-to-axis, NetCDF export | Unit tests in `tests/test_grid_medium.py`; b01/b03 exported coord & metric bitwise identical to C reference |
| 2026-12-20 | M2 Medium | Added `Medium` C++ class: code/import/layer/grid elastic_iso, `loc` interpolation, rho-to-slowness, dtmax estimate; Python `.md2lay`/`.md2grd` parsers | b01/b06/b07/b08 media bitwise identical; uniform layer/grid tests match code medium; dtmax=0.003064 matches C |
| 2026-12-20 | M3 Source | Added source parser + C++ source builder: analytic wavelets, discrete STF with piecewise Lagrange order-3, Gaussian 7x7 spatial kernel, source RHS | Source location (`(403,303)`, `(403,296)` inc `-0.160004`) matches C logs; b01/b05/b09 traces bitwise identical |
| 2026-12-20 | M4 Boundaries & Solver | Added DRP/MacCormack FD tables, RK4 driver, free-surface `timg`/`vlow`, CFSPML (incl. free-surface correction), ABLEXP, receiver/line/snapshot sampling, strain conversion | b01 and smoke tests pass; all outputs bitwise identical to C reference |
| 2026-12-20 | M5 Baselines & Tests | Added all 9 baseline fixtures/configs under `benchmark/` and `example/grid_import`, comparison tool `tests/compare_baselines.py`, 21 unit/smoke tests; updated README | All 9 baselines: NetCDF values/attrs/dims and all 228 SAC headers/traces per case bitwise identical to original C outputs (`/tmp/cgtest_*` vs `CGFD2D-elastic/benchmark/output/*`); `python3 -m unittest discover -s tests -v`: 21 tests OK |
| 2026-12-20 | Acceptance Report | Extended `tests/compare_baselines.py` with relative L2 error and `--all` batch mode; reran all 9 cases into `benchmark/output/<case>/`; generated `benchmark/COMPARISON.md` | 9/9 cases PASS; all 26 components/case have `max_abs/max|ref| = 0` and `rel_L2 = 0` (target <= 5e-5, limit <= 1e-4); structural checks (dims/vars/attrs/file sets/SAC headers) PASS |
| 2026-12-20 | M6 Post-processing | Added `cgfd2d/post` package: `netcdf_io` gather helpers, `draw_grid_coord`, `draw_media`, `draw_metric`, `draw_snap`, `draw_seismo_recv`, `draw_seismo_line`; added `sac.read_sac`; added `tests/test_post.py` | All 26 tests pass; plotting helpers generate PNG/GIF/MAT outputs on smoke case |
| 2026-12-20 | Performance Diagnosis & Fix | Diagnosed 2.45x slowdown vs original C on b01 (refactored 94.03 s wall / 101.34 s user vs C 38.33 s wall / 38.20 s user, idle serial runs). No perf tool available; used `-fopt-info-vec-all`, objdump, and source inspection. Root cause: inner RHS loop (`RunContext::onestage`, ~1.03e9 point-stages) was scalar in C++ while the original C loop was SSE 4-wide vectorized. Two blockers: (1) `lam2mu = lam_l + 2.0 * mu_l` used a double literal, making GCC reject vectorization (`unsupported data-type double`); (2) after changing to `2.0f`, alias run-time versioning exceeded GCC's limit (`vect-max-version-for-alias-checks`). Fix: use `2.0f * mu_l` (bitwise identical arithmetic) and add `#pragma GCC ivdep` to the independent inner i loop. GCC now vectorizes with 16-byte vectors. Re-timed idle b01: 38.86 s wall (1.01x C); all 9 baselines rerun serially and `benchmark/COMPARISON.md` regenerated: 9/9 PASS, all metrics 0.0. Also set BLAS thread env vars to 1 in `cgfd2d/__init__.py` (numpy import otherwise spawns 64 idle OpenBLAS threads, explaining >100% CPU accounting). | b01 wall 38.86 s vs 38.33 s C; 9/9 baselines PASS with exact 0 error; 26 tests OK |



| 2026-12-21 | Phase 2 — Infrastructure & Media Discretization | Generalized `Medium` (all components/kinds/visco, generic component import/export, `cal_gmb_coeffs`), added `media_discretize.cpp` with all layer/grid media formats and `loc`/`har`/`ari`/`tti` methods, generic layer/grid Python parsers (`media_io.py`), generic media NetCDF I/O, config support for all media/visco config keys, generalized `Boundary`/`RunContext`/`run_simulation` for variable wavefield `ncmp`/names (acoustic 3 comps, VTI/aniso/Graves 5, GMB `5+3*nmaxwell`), acoustic free-surface/CFSPML/source/snapshot, VTI/aniso inner/free/CFSPML, GMB attenuation memory + free matrix, Graves end-step Qs attenuation, pybind API updates, and dynamic SAC component discovery in `compare_baselines.py`. Replicated original media `isEqual` behavior (integer `abs` tolerance effectively `<1.0`) and original float division before `sqrt` in conversions/dtmax. | Build OK; all Phase-2 media/solver reference cases below match original C outputs bitwise (all errors 0.0) |
| 2026-12-21 | Phase 2 — `acoustic_iso` | Implemented acoustic solver (3 components `Vx,Vz,P`), pressure free surface `timg_z2`, lower-order `vlow_z2`, acoustic CFSPML 3-component aux vars, acoustic source (force + `Mxx` pressure moment), `Tii` snapshot and `Eii` variable creation (left unwritten like original `io_snap_nc_put_ac`), SAC names `Vx,Vz,P`; code/import/layer/grid input and `loc/har/ari` methods. Added 9 reference cases (`p2_acoustic_code`, `_force`, `_snapshot_strain`, `_import`, `_layer_{loc,har,ari}`, `_grid_{loc,har,ari}`). | 9/9 acoustic cases PASS, all components `max_abs/max|ref|=0`, `rel_L2=0` |
| 2026-12-21 | Phase 2 — `elastic_vti` | Implemented VTI solver (`c11,c13,c33,c55` inner/vlow/CFSPML + free-surface matrix `vecVx2Vz=-AB`), code/import/layer/grid inputs, PREM/Thomsen/CIJ conversions, `loc/har/ari` methods. Added 21 reference cases (`p2_vti_code`, `_import`, 9 layer + 9 grid format/method combinations covering PREM/Thomsen/CIJ × loc/har/ari). | 21/21 VTI cases PASS, all errors 0.0 |
| 2026-12-21 | Phase 2 — `elastic_aniso` / TTI | Implemented anisotropic solver (`c11,c13,c15,c33,c35,c55` inner/vlow/CFSPML + free matrix `vecVx2Vz=-AB`), `para2tti`/`BondTransform2d`, direct TTI/aniso layer/grid formats (Thomsen/Bond/CIJ), `loc/har/ari`, and `tti` equivalent methods for isotropic/VTI inputs (layer `iso_tti`/`vti_tti`, grid `iso_tti`/`vti_tti`). Added 23 reference cases (`p2_aniso_code`, `_import`, 18 direct format/method combos, layer/grid iso+tti, layer/grid vti+tti). Original C grid VTI+tti branch had a wiring bug calling `el_iso_tti` (segfault); reference for `p2_aniso_grid_vti_tti` generated after minimal one-line fix to call existing `parametrization_grid_el_vti_tti` in `CGFD2D-elastic/src/media/media_grid2model.cpp`. | 23/23 anisotropic/TTI cases PASS, all errors 0.0 |
| 2026-12-21 | Phase 2 — `elastic_viscoelastic_iso` (GMB + Graves Qs) | Implemented GMB coefficient fitting (`cal_gmb_coeffs`, LS solve, unrelaxed moduli, `Ylam/Ymu/wl`), wave memory variables `Jxx/Jzz/Jxz` order `5+3*nmaxwell`, attenuation RHS, free surface matrix with `vecA`, component names through SAC; implemented Graves background elastic isotropic with end-of-final-RK-stage `expf(-pi*Qs_freq*dt/Qs)` scaling. Added reference cases `p2_visco_gmb_code`, `_import`, `_ablexp`, `p2_visco_graves_code`. Reference enablement patches applied to uncommitted `CGFD2D-elastic` worktree (documented in §9.5): media type string mapping in `par_t.c`, complete Graves `rho,lambda,mu,Qs` layout in `md_t.c`, elastic background initialization in `main_curv_col_2d.c`, free matrix + active Qs attenuation in `drv_rk_curv_col.c`. GMB reference configs use explicit `dt` with `check_stability=0` because original `blk_dt_esti_curv` leaves `Vp` uninitialized for `CONST_MEDIUM_VISCOELASTIC_ISO`; refactor implements intended Ymax-based estimate for GMB but matches all reference outputs. | 4/4 viscoelastic cases PASS, all errors 0.0 |
| 2026-12-21 | Phase 2 — `elastic_iso` layer/grid `har/ari` | Added reference cases `p2_eliso_layer_{har,ari}` and `p2_eliso_grid_{har,ari}` using the same geometry/assets to cover isotropic `har/ari` explicitly (also exercised via aniso iso+tti earlier). Added unit tests for VTI/TTI media parsers and medium component APIs. | 4/4 PASS, all errors 0.0 |
| 2026-12-21 | Phase 2 — Final Verification & Report | Copied all 62 original-C reference outputs into `benchmark/reference_output/`; updated `tests/compare_baselines.py` (dynamic SAC components including `P` and GMB `J*`, `--pattern`, local reference fallback), READMEs, and regenerated `benchmark/COMPARISON.md` for all 71 cases (9 Phase-1 + 62 Phase-2). Serially reran all 9 Phase-1 baselines and all 62 Phase-2 cases with final binary; all 30 unit tests pass. | 71/71 cases PASS; every component has `max_abs/max|ref| = 0.0` and `rel_L2 = 0.0`; 30 tests OK; no failed items |

## 8. Follow-up Three-Stage Task Plan (Recorded; Only Task 1 Active Now)

Source: `/data/lihl/code/CGFD2D_三阶段任务计划.md` (recorded 2026-12-20).

### Global rules for all three tasks

- Full FP32 single precision throughout.
- Error metrics: `max_abs / max|ref|` and relative L2 `||err||_2 / ||ref||_2`;
  target `<= 5e-5`, acceptance upper limit `<= 1e-4`; anything above `1e-4`
  fails and must be reported with case/component/error/cause without relaxing
  the threshold.
- Strict serial execution: every run (benchmarks, tests, timing, diagnostics)
  must run one at a time, no `&`/`wait`/`xargs -P`/multiprocessing/threads;
  performance timing must be measured serially with the machine idle.
- Task 1 is a single-core CPU program: no CUDA and no MPI.
- After each stage is complete and verified, commit and push to the
  corresponding remote repository.
- Do not stop for confirmation; proceed in order Task 1 -> Task 2 -> Task 3.

### Task 1 (current, in progress): CPU refactor

- Repository: `/data/lihl/code/cgfd2d-cpu` (remote `hpc-lee/cgfd2d-cpu`)
- Reference C code/outputs: `/data/lihl/code/CGFD2D-elastic`.
- Content:
  1. `elastic_iso`: completed; b01-b09 match C bitwise.
  2. All remaining medium types/features: `acoustic_iso`, `elastic_vti`,
     `elastic_aniso` (including TTI), `elastic_viscoelastic_iso`
     (GMB / Graves Qs), all corresponding layer/grid media input formats,
     and `har`/`ari` equivalent-medium methods. Feature list follows the
     actual capabilities of the original C source.
  3. Performance diagnosis and fix (completed in this stage; see log above).
- Acceptance: generate reference cases for each medium with the original C
  solver and compare the refactored result against them using the global
  FP32 error criteria.

### Task 2 (future, not started): GPU setup scripts to Python + GPU baselines

- Repository: `/data/lihl/code/gpu-CGFD2D-elastic`
  (remote `hpc-lee/gpu-CGFD2D-elastic`; currently 49 `.m` scripts,
  23 `.cu/.cuh`, 6 `.c/.cpp`).
- Convert all MATLAB scripts to Python scripts; do not modify the CUDA
  solver code (refer to `CGFD2D-elastic` commit `c1924a2`
  "Migrate MATLAB scripts to Python").
- Run the same benchmark cases b01-b09 on the GPU and store outputs as the
  GPU baseline under that repository's `benchmark/`.
- Acceptance: Python scripts cover all original MATLAB functionality; all
  9 GPU baseline cases run and are compared with CPU baselines under the
  unified error criteria (GPU/CPU arithmetic order may differ, so bitwise
  equality is not required; use the 5e-5 / 1e-4 thresholds).

### Task 3 (future, not started): GPU version refactor

- Repository: `/data/lihl/code/cgfd2d-cuda`
  (remote `hpc-lee/cgfd2d-cuda`, currently empty).
- Refactor the GPU version in the same way as `cgfd2d-cpu`: first write the
  refactoring plan, then implement.
- Acceptance: compare against the GPU baselines from Task 2 and the CPU
  baselines from Task 1 under the unified error criteria.

## 9. Task-1 Phase-2 Feature Inventory (from original `CGFD2D-elastic/src`)

This checklist is derived from the actual source under
`/data/lihl/code/CGFD2D-elastic/src` and is the implementation/acceptance
list for all remaining medium types and features. No CUDA or MPI is in scope;
the program remains a single-core CPU solver. All tests/runs/timings are
executed serially (one at a time).

### 9.1 Solver medium types (`par_t.c` / `main_curv_col_2d.c` / `wav_t.c`)

| Solver `medium.type` | C constant | Wavefield components (`wav_t`) | Solver file |
|---|---|---|---|
| `acoustic_iso` | `CONST_MEDIUM_ACOUSTIC_ISO=1` | 3: `Vx, Vz, P` (P stored at `Txx_pos`) | `sv_curv_col_ac_iso.c` |
| `elastic_iso` | `CONST_MEDIUM_ELASTIC_ISO=2` | 5: `Vx, Vz, Txx, Tzz, Txz` | `sv_curv_col_el_iso.c` |
| `elastic_vti` | `CONST_MEDIUM_ELASTIC_VTI=3` | 5 | `sv_curv_col_el_vti.c` |
| `elastic_aniso` | `CONST_MEDIUM_ELASTIC_ANISO=4` | 5 | `sv_curv_col_el_aniso.c` |
| `elastic_viscoelastic_iso` (GMB / Graves Qs) | `CONST_MEDIUM_VISCOELASTIC_ISO=5` | GMB: `5+3*nmaxwell` (`Vx,Vz,Txx,Tzz,Txz,Jxx1,Jzz1,Jxz1,...`); Graves: 5 | `sv_curv_col_vis_iso.c` (+ `sv_curv_col_el_iso.c`, `sv_curv_graves_Qs` in `sv_curv_col_el.c`) |

Config parsing notes found in original C:
- `par_t.c` currently maps only the four strings `acoustic_iso`, `elastic_iso`,
  `elastic_vti`, `elastic_aniso`; `visco_config` maps `visco_type`
  (`graves_Qs`, `gmb`), `Qs_freq`, `number_of_maxwell`, `max_freq`,
  `min_freq`, `refer_freq`. The old example uses `type` instead of
  `visco_type` (support both).
- The current HEAD viscoelastic commit is marked "add 2d viscoelastic, not
  finish": `md_init` for `CONST_MEDIUM_VISCOELASTIC_ISO` leaves Graves
  `lambda/mu` pointers unset, and `par_t` has no media-type string for it;
  the older commit before `6135a4f` had complete `lambda/mu/Qs` layout and
  applied `sv_curv_graves_Qs` at the final RK stage. The refactor will
  complete this wiring consistently and will document the minimal reference
  enablement used to generate C reference cases.
- GMB driver/coefficient code exists in HEAD: `md_vis_GMB_cal_Y`,
  `md_visco_LS`, `md_visco_LS_mat_inv`, `sv_curv_col_vis_iso_onestage`,
  `sv_curv_col_vis_iso_atten`, `sv_curv_col_vis_iso_dvh2dvz`,
  `sv_curv_col_vis_iso_free` (empty no-op).
- Acoustic snapshot output uses variable `Tii` (pressure) instead of
  `Txx/Tzz/Txz`; acoustic SAC components are `Vx,Vz,P`; no strain output.
- Elastic-isotropic strain output (`Exx,Ezz,Exz`) is only produced when
  `medium_type == CONST_MEDIUM_ELASTIC_ISO` (not VTI/aniso/visco).

### 9.2 Media input ways and formats

`main_curv_col_2d.c` dispatch:
- `code`: acoustic_iso, elastic_iso, elastic_vti, elastic_aniso,
  viscoelastic_iso (GMB via `md_gen_test_vis_iso`, Graves via
  `md_gen_test_Qs`).
- `import`: `media_px0_pz0.nc`; variable names follow `md_init`:
  - acoustic_iso: `rho, kappa`
  - elastic_iso: `rho, lambda, mu`
  - elastic_vti: `rho, c11, c13, c33, c55`
  - elastic_aniso: `rho, c11, c13, c15, c33, c35, c55`
  - visco GMB: `rho, lambda, mu, Qp, Qs, Ylam1, Ymu1, ...`
  - visco Graves: `rho, Qs` in current C (needs completion to include
    `lambda, mu`; background elastic iso properties).
- `infile_layer` (`.md2lay`): original `main` dispatches only
  `elastic_iso`, `elastic_vti`, `elastic_aniso`, `acoustic_iso`
  (no visco layer parser exists in original C).
- `infile_grid` (`.md2grd`): same four media types.
- `main` always passes `MEDIA_USE_CURV (=GRID_CURV=3)` to layer/grid
  discretization, even for Cartesian computational grids.

Layer file formats (`media_read_file.cpp::read_interface_file`), header
`media_type`, `NI`; per interface `npoint`, then rows in increasing `x`:
- `acoustic_isotropic`: `xloc elev rho rho_grad rho_pow vp vp_grad vp_pow`
  -> `kappa = vp*vp*rho`.
- `elastic_isotropic`: `xloc elev rho.. vp.. vs..` (11 values)
  -> `mu = vs*vs*rho`, `lambda = vp*vp*rho - 2*mu`.
- `elastic_vti_prem`: `xloc elev rho.. vph.. vpv.. vsv.. eta..` (17)
  -> `c11=vph^2*rho`, `c33=vpv^2*rho`, `c55=vsv^2*rho`,
  `c13=eta*(c11-2*c55)`.
- `elastic_vti_thomsen`: `rho.. vp0.. vs0.. epsilon.. delta..` (17)
  -> `c33=vp0^2*rho`, `c55=vs0^2*rho`, `c11=2*epsilon*c33+c33`,
  `c13=sqrt(2*delta*c33*(c33-c55)+(c33-c55)^2)-c55`.
- `elastic_vti_cij`: `rho.. c11.. c33.. c55.. c13..` (17) direct.
- `elastic_tti_thomsen`: `rho.. vp0.. vs0.. epsilon.. delta.. dip..` (20)
  -> Thomsen cijs then `BondTransform2d(..., dip*(PI/180))`.
- `elastic_tti_bond`: `rho.. c11.. c33.. c55.. c13.. dip..` (20)
  -> `BondTransform2d`.
- `elastic_aniso_cij`: `rho.. c11.. c13.. c15.. c33.. c35.. c55..` (23)
  direct.
- `one_component` exists in reader (`ONE_COMPONENT=0`) but no solver media
  type uses it; kept only if needed by internal utilities.

Grid file formats (`media_read_file.cpp::read_grid_file`), header
`media_type`, `NL`, `NGz[0..NL-1]` (sum `NI`), `NX MINX DX`, then
`NI * NX` rows; reader extracts `[Xmin,Xmax]` window using
`ix0=(Xmin-MINX)/DX`, `ix1=ceil((Xmax-MINX)/DX)`, `nx=ix1-ix0+1`,
`new MINX=ix0*DX+MINX`:
- `acoustic_isotropic`: `elev rho vp` (3)
- `elastic_isotropic`: `elev rho vp vs` (4)
- `elastic_vti_prem`: `elev rho vph vpv vsv eta` (6)
- `elastic_vti_thomsen`: `elev rho vp0 vs0 epsilon delta` (6)
- `elastic_vti_cij`: `elev rho c11 c33 c55 c13` (6)
- `elastic_tti_thomsen`: `elev rho vp0 vs0 epsilon delta dip` (7)
- `elastic_tti_bond`: `elev rho c11 c33 c55 c13 dip` (7)
- `elastic_aniso_cij`: `elev rho c11 c13 c15 c33 c35 c55` (8)
- `one_component`: `elev var` (2)
Adjacent layer boundary elevations are checked for exact equality.

### 9.3 Equivalent-medium methods (`har` / `ari` / `tti`)

- `loc`: point-local linear interpolation in x + power-law depth variation
  (`value = base + pow(elevation-z, pow)*grad`), with interface-boundary
  averaging when `|dz| < FLT_EPSILON` (elastic/valid media).
- `har`: volume harmonic averaging on the half-grid sub-mesh (`NG=8`,
  `9x9=81` sub-points), skipping sub-points on interfaces; implementation
  in `parametrization_{layer,grid}_<media>_har`:
  - acoustic: arithmetic mean `rho`, harmonic mean `kappa=vp^2*rho`;
  - elastic_iso: arithmetic `rho`, harmonic `(lambda+mu)` and `mu` ->
    `lambda = har_kappa - har_mu`;
  - vti: harmonic each of `c11,c13,c33,c55`, arithmetic `rho`;
  - aniso: harmonic each of `c11,c13,c15,c33,c35,c55` (including possibly
    zero `c15/c35` for polarization; see original code), arithmetic `rho`.
- `ari`: same sub-mesh volume arithmetic averaging of all parameters.
- `tti` equivalent method:
  - available in `media_{layer,grid}2model_el_aniso` for isotropic input
    (iso -> tilted TTI via `parametrization_*_el_iso_tti`) and VTI input
    (vti -> tilted TTI via `parametrization_*_el_vti_tti`);
  - only applies where half-grid cell contains exactly 2 materials; finds
    interface intersections (via `getInterfaceIntersection_*`), computes
    interface dip, averages isotropic/VTI parameters over sub-mesh, then
    applies 2D Bond transform `BondTransform2d`;
  - for direct anisotropic input formats the `tti` method is a TODO no-op
    in original C; grid `el_aniso` VTI branch calls `el_iso_tti` in
    original C (source quirk to replicate or resolve as documented).
- Grid equivalent methods have early return using `loc` when `NL < 2`
  (no layer interface to average).

### 9.4 Implementation & acceptance order

1. Solver generalization + output/SAC/snapshot handling for variable
   `ncmp`/names and acoustic variable names.
2. `acoustic_iso`: solver, code/import/layer/grid formats, loc/har/ari.
3. `elastic_vti`: solver, code/import/layer/grid (PREM/Thomsen/CIJ),
   loc/har/ari.
4. `elastic_aniso`: solver, code/import/layer/grid (iso/vti/tti/aniso
   formats), loc/har/ari/tti.
5. `elastic_viscoelastic_iso`: GMB (Qp/Qs/Ylam/Ymu coefficient fitting,
   memory variables, attenuation in RHS, free surface matrix) and Graves Qs
   (attenuation at step end, background elastic iso), code/import input.
6. For each medium: generate reference case with original C solver in
   `CGFD2D-elastic`, add config + reference outputs under
   `cgfd2d-cpu/benchmark/`, run refactored solver serially, compare with
   the unified FP32 error criteria, update `benchmark/COMPARISON.md`
   (per-medium sections), update this Modification Log, and keep all unit
   tests passing.

### 9.5 Phase-2 Reference Generation Notes, Original-C Bugs, and Limitations

All 62 `p2_*` reference cases were generated with the original C solver in
`/data/lihl/code/CGFD2D-elastic` using the same config and asset files that
are committed under `cgfd2d-cpu/benchmark/{cases,assets/phase2}`. The
reference outputs are stored under `cgfd2d-cpu/benchmark/reference_output/`.

Minimal reference-enablement changes were made to the **uncommitted**
`CGFD2D-elastic` working tree (solver algorithms unchanged except fixes
below); the original repository history was not modified:
- `src/forward/par_t.c`: added media-type string mapping for
  `elastic_viscoelastic_iso` (and alias `viscoelastic_iso`) to
  `CONST_MEDIUM_VISCOELASTIC_ISO`; HEAD only mapped elastic_iso/vti/aniso/
  acoustic_iso even though visco solver code existed.
- `src/forward/md_t.c`: completed Graves `md_init` component layout as
  `rho, lambda, mu, Qs` (`ncmp=4`); HEAD allocated `ncmp=4` but only set
  `Qs`, leaving `lambda/mu` pointers null. Refactor uses the completed
  layout.
- `src/forward/main_curv_col_2d.c`: For Graves code media, call
  `md_gen_test_el_iso(md)` before `md_gen_test_Qs(md, par->visco_Qs_freq)`
  so background elastic properties are initialized.
- `src/forward/drv_rk_curv_col.c`: For Graves free surface compute the
  elastic-isotropic conversion matrix (`sv_curv_col_el_iso_dvh2dvz`), and
  enable the existing final-RK-stage `sv_curv_graves_Qs(w_end, ...)`
  attenuation call (was commented out with an obsolete
  `CONST_VISCO_GRAVES_QS` identifier).
- `src/media/media_grid2model.cpp`: fixed the VTI-branch `tti` dispatch
  (was calling `parametrization_grid_el_iso_tti`, which segfaulted for VTI
  input) to call the existing `parametrization_grid_el_vti_tti`.

Implementation quirks replicated deliberately to match the reference:
- `isEqual(float,float)` in original `media_utility.cpp` calls unqualified
  `abs(a-b)` with `<cmath>` included; this resolves to the integer overload
  so it is effectively `|a-b| < 1.0`. This drives interface snapping and
  `isPointOnInter`/submesh skipping. `media_discretize.cpp` implements
  `fabs(a-b) < 1.0f` to reproduce it exactly.
- Thomsen `c13 = sqrt(...) - c55` performs the subtraction in double before
  float assignment; all format/arithmetic ordering was matched. VTI/aniso
  `dtmax` uses float division before `sqrt`, matching C.
- Acoustic snapshot `Eii` is created by original C when
  `save_strain=1` but never written; refactor also creates `Eii` and leaves
  it unwritten (`p2_acoustic_snapshot_strain` checks structure/time).
- Snapshots for VTI/aniso with `save_strain=1` are not supported by
  original C (`md->lambda/mu` are null for those media); refactor raises a
  clear error instead of crashing. All reference cases use
  `save_strain=0` for VTI/aniso.
- Direct anisotropic formats with `equivalent_medium_method="tti"` are a
  TODO no-op in original C (arrays remain zero); refactor keeps this no-op
  behavior. Solver reference cases therefore cover `tti` for isotropic and
  VTI layer/grid inputs, which are the implemented original paths.
- Original `blk_dt_esti_curv` has no active branch for
  `CONST_MEDIUM_VISCOELASTIC_ISO` (Vp uninitialized); GMB reference configs
  use explicit `dt` with `check_stability=0`. Refactor's `estimate_dtmax`
  implements the intended elastic/Ymax GMB velocity formula (as present in
  the elastic_iso branch of original C) but GMB `dtmax` is not compared by
  those reference cases; explicit stable dt is used.
- Viscoelastic layer/grid media formats do not exist in original C (only
  code/import); refactor raises an error for those input ways.
