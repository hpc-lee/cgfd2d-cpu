# cgfd2d-cpu

`cgfd2d-cpu` is a CPU simulator for 2D elastic/acoustic wave propagation on
Cartesian or curvilinear finite-difference grids, with optional MPI
parallelism (each process runs single-threaded). It combines
a Python package (`cgfd2d`) for configuration, I/O, torch-based grid/metric/
operator/source/station preprocessing, orchestration, and post-processing,
with a pybind11 C++17 extension (`cgfd2d._core`) providing the time-critical
per-point/time-step operators (spatial stencil, PML/viscoelastic kernels,
boundary damping, halo exchange, and sampling); configuration, input
reading, one-time coefficient setup, the time-step/output orchestration, and
post-processing live in Python.

The project is configured through JSON files and is intended to be used
through runnable examples under `example/`.

## Features

- First-order velocity-stress formulation using a DRP/MacCormack 4-stage RK
  scheme on curvilinear grids.
- Cartesian grids and imported curvilinear grids; metric calculation or
  import.
- Boundaries: CFSPML, ABLEXP, and free surface (`free: "timg"` on the top
  boundary).
- Media types:
  - `acoustic_iso`
  - `elastic_iso`
  - `elastic_vti`
  - `elastic_aniso` (including TTI Bond rotation)
  - `elastic_viscoelastic_iso` (GMB and Graves Qs attenuation)
- Media input methods: `code` (built-in), `import` (NetCDF on the
  computation grid), and `grid` (`.md2grd` layered regular-grid table).
  Layered `.md2lay` files are converted to `.md2grd` before a run with the
  standalone `cgfd2d-prepare-medium` torch tool; the simulation itself
  accepts only `code`, `import`, or `grid`.
- Grid-media equivalent methods: `loc` (pointwise interpolation), `har`
  (harmonic averaging), and `ari` (arithmetic averaging), implemented in
  C++. `har`/`ari` subdivide computation cells crossing an interface between
  layers into 81 subpoints and average the non-interface values. The `tti`
  equivalent method has been removed; TTI media types remain supported as
  parameter formats.
- Sources: analytic wavelets (Ricker, Ricker derivative, Gaussian, Gaussian
  derivative) and discrete source time functions, with force and moment
  mechanisms.
- Outputs: NetCDF coordinate/metric/media/snapshots and station/line traces,
  written incrementally during time stepping.
- Post-processing helpers in `cgfd2d.post` for gathering and plotting
  grids, media, metrics, snapshots, and seismograms.
- Optional 2D MPI parallel execution over an x/z Cartesian process grid,
  producing the same output files as serial runs.

## Requirements and installation

- Python >= 3.8
- `torch`, `netCDF4`, and `pybind11`; `matplotlib` and `Pillow` for example
  and post-processing plotting. The C++ extension no longer links a system
  NetCDF library, so serial installation needs no system science library
  beyond the Python wheels.
- `numpy` only for the unit tests (declared as the optional `test`
  dependency in `pyproject.toml`; not imported by the package)
- A C++17 compiler (extension compiled with `-std=c++17 -O3`)
- Optional for MPI runs: an MPI runtime (OpenMPI 4.1.5 is available at
  `/data/apps/openmpi/4.1.5-cuda-aware`) and the Python package `mpi4py`.
  The C++ extension does not link MPI and needs neither `mpicc` nor MPI
  headers; all MPI calls are made from Python with `mpi4py`. Serial runs
  never initialize MPI.

Build the extension in place from the repository root:

```bash
python3 setup.py build_ext --inplace
```

The default portable build uses `-std=c++17 -O3 -fno-math-errno -flto`.
To enable host-specific SIMD instructions, build with
`CGFD2D_NATIVE=1 python3 setup.py build_ext --inplace --force`; this adds
`-march=native -ffp-contract=off` (contraction is disabled to preserve the
FP32 reference results).

## Architecture: what runs in Python and what runs in C++

The design principle is structure first: control flow and one-time setup
live in Python; only compute-intensive per-point/per-step operators are
implemented in C++.  The split is:

| Component | Language | Location | Why |
|---|---|---|---|
| Configuration, CLI, progress, output writers/post-processing | Python | `cgfd2d/config`, `__main__.py`, `solver/outputs.py`, `post/` | Control/I/O logic, low cost |
| Grid/metric generation and import, coordinate export | Python (torch FP32) | `grid.py` | One-time setup and flexible orchestration |
| Station/source coordinate localization, depth conversion, FD tables, source wavelets/injection | Python (torch FP32) | `locate.py`, `fd.py`, `source.py` | One-time setup and flexible orchestration |
| Standalone point preprocessing and physical-domain check | Python | `prepare_physical_coordinates.py` | Offline tool for mixed depth/physical points; simulation JSON has no depth field |
| Source/station JSON, `.md2grd` text reading and format validation | Python | `io/source.py`, `io/station.py`, `io/media.py` | One-time file parsing; no runtime cost |
| Imported medium NetCDF reading (MPI local slice + ghost symmetry) | Python (`netCDF4`, torch) | `io/netcdf.py` | One-time I/O; serial installs need no system NetCDF C library |
| Boundary coefficients (CFSPML profiles, ABLEXP masks, free-surface matrices) | Python (torch, mpi4py geometry reductions) | `boundary.py` | One-time setup; MPI reductions use the existing communicator |
| GMB viscoelastic relaxation coefficients (`lambda`, `mu`, `Ylam/Ymu`, `wl`) | Python | `gmb.py` | One-time material setup; no time-step coupling |
| Time-step / RK-stage / output-loop orchestration | Python | `solver/runner.py` (`run_rk_stage`, `run_time_step`) | Keeps control flow easy to inspect and modify |
| MPI halo transport and output gathering (`Irecv/Isend/Gatherv`) | Python (`mpi4py`) | `solver/distributed.py` | All MPI communication is issued from Python; preallocated torch buffers avoid extra copies |
| Wavefield halo slab pack/unpack | C++ | `solver/simulation.cpp` | Zero-copy access to the C++-owned wavefield called by the Python halo helper |
| Medium container; per-point `loc`/`har`/`ari` grid evaluation; Thomsen/Bond parameter-to-stiffness conversion; formula media | C++ | `medium/` | Evaluated per grid point; large loops belong in C++ |
| Spatial stencils, free surface, CFSPML kernels, viscoelastic attenuation, source injection, RK/PML updates, ABLEXP damping, sampling | C++ | `solver/kernels.cpp`, `solver/simulation.cpp`, `boundary/boundary.cpp` | Called every RK stage/time step |

Prepared grid/metric/source inputs are assembled into `SolverInputs`
(`cgfd2d/solver/inputs.py`) and passed to C++ once.  Python computes
boundary and GMB coefficient arrays and passes them in the simulation
parameters; C++ installs them into its persistent `Medium`/`Boundary` state.
Serial runs use the full grid; MPI runs prepare only each process's local
block (plus its 3-cell halo).  Torch tensors cross the pybind11 boundary
through pybind11's array/buffer interface without copying; C++ verifies
float32 CPU contiguous tensors and returns torch tensors through the same
interface.

The C++ public interface has these callables/constructors:

- `build_medium(inputs, params)` (accepts Python-read `grid_model` or
  `components`/`region` data for grid/import media), `Medium.export()`,
  `Medium.raw_component(name)`, `Medium.set_gmb_coeffs(data)`,
  `Medium.nmaxwell`, and `Medium.estimate_dtmax(inputs, cfl)`
- `Simulation(inputs, medium, params)` with `.metadata()` and non-looping
  time-stepping operators: `.onestage(it, istage)`,
  `.rk_combine(coef_a, coef_b, stage_kind)`, `.apply_ablexp()`,
  `.zero_edge()`, `.rotate_levels()`, `.sample_step(it)`, `.finish_chunk()`;
  halo access is provided by `.halo_plan()` and the zero-copy pack/unpack
  methods `.halo_pack_x/unpack_x/pack_z/unpack_z(stage_kind, buffers)`
  (time stepping always uses the Python orchestration loop)
- `_debug_wavefield(...)` (test-only copy of one internal wavefield level)
- `_policy_rates(...)` (test-only pointwise constitutive-consistency helper;
  retained in the compiled extension so tests exercise the same policy code as
  the solver; not called by the simulation or CLI)
- `_media_tables()` (test-only helper returning C++ media type codes and
  field-name lists so tests can check them against the standalone converter's
  metadata)

## Standalone physical-coordinate preprocessing

Simulation station/source JSON files have no `depth_from_surface` field;
they contain absolute physical `z` coordinates or absolute grid indices.

The standalone script `cgfd2d.prepare_physical_coordinates` reads one
grid-point file containing combined station/source points.  Each line has
`x z flag`, where `flag = 1` means `z` is depth below the grid top surface
and `flag = 0` means `z` is already a physical coordinate:

```bash
cat > points.txt <<'EOF'
3000 10 1
4000 -500 0
EOF
python3 -m cgfd2d.prepare_physical_coordinates \
  --grid config.json points.txt \
  --converted-out converted_points.dat \
  --log-out prepare_physical_coordinates.log
```

The script converts every depth point to absolute physical `z` using the
same FP32 surface-row algorithm as the solver, keeps physical points as-is,
and checks every resulting physical point against the grid domain.  It
writes the converted depth points to `converted_points.dat` (or
`--converted-out`) as `point_index x z` lines and also prints them to
stdout.  The log file `prepare_physical_coordinates.log` (or `--log-out`)
contains both the converted depth-point records and all out-of-grid
diagnostics (point ordinal, source line number, and resolved physical
`(x, z)` coordinates); out-of-grid messages are also printed to stderr.
`point_index` counts actual input points only, ignoring comments and blank
lines.  No separate bad-points data file is saved.  Input
comments start with `#`, blank lines are ignored, and omitting the points
argument or using `-` reads stdin.  `--grid` accepts either a full
simulation configuration JSON (using its `grid` section) or a grid-only JSON
object (with `shape`, `type`, and `origin`/`spacing` or `directory`).  The
tool handles physical points only; it does not process grid-index points or
source/station JSON files.

The Python package does not import NumPy; netCDF4 arrays are converted
immediately to torch tensors at the I/O boundary.  Grid-media `loc`/`har`/`ari`
evaluation remains in C++ because it computes values at every grid point;
`.md2grd`/NetCDF file parsing and format checks are done once in Python.
`cgfd2d/prepare_medium.py` remains the separate standalone torch converter
for `.md2lay`/`.bin` to `.md2grd`.

## Quick start: run and modify an example

A complete runnable example is provided in
`example/elastic_iso_cfspml_code_analytic/`; see `example/README.md` for the
example overview and `docs/configuration.md` for all supported media,
boundaries, sources, and media input methods.
The example is the recommended starting point for building a model:

1. Edit `example/elastic_iso_cfspml_code_analytic/config.json` and the input
   files `inputs/source.json` and `inputs/station.json` directly. These input
   files are maintained by hand, not generated by code.

2. Run the model from the repository root:

   ```bash
   python3 -m cgfd2d example/elastic_iso_cfspml_code_analytic/config.json
   ```

3. Plot the output snapshot:

   ```bash
   python3 example/elastic_iso_cfspml_code_analytic/plot.py
   ```

The example produces `example/elastic_iso_cfspml_code_analytic/figure.png`
and writes solver outputs to `example/elastic_iso_cfspml_code_analytic/output/`.

To build your own model, copy an example directory and edit its
`config.json`:

```bash
cp -r example/elastic_iso_cfspml_code_analytic example/my_model
# edit example/my_model/config.json (grid, metric, time, boundaries, medium,
# source, stations, receiver lines, snapshots, output)
python3 -m cgfd2d example/my_model/config.json
```

The complete configuration parameter reference and snippets for switching
medium, boundary, source, and media input settings are in
[`docs/configuration.md`](docs/configuration.md). The example's `README.md`
documents its files and exact command sequence.

CLI usage (after `pip install .`, the `cgfd2d` command is also available):

```bash
python3 -m cgfd2d <config.json> [--verbose LEVEL]
cgfd2d <config.json> [--verbose LEVEL]
```

A run prints a one-line summary before solving and progress messages during
setup and solving. `--verbose LEVEL` / `-v LEVEL` controls progress output:
the default `LEVEL=1` prints normal progress, values greater than `100` add
detailed setup diagnostics (grid, metric, medium, timing, source/output
counts), and values greater than `1000` add extra export/stability/result
diagnostics. Errors return a non-zero exit status with a message on stderr.
Outputs are written to the directory specified by `output.directory` in the configuration.

## MPI parallel runs

Run the same JSON configuration with an MPI launcher (for example
OpenMPI 4.1.5):

```bash
mpirun -np 4 python3 -m cgfd2d config.json
```

Each process still runs single-threaded. Without `mpirun`, behavior is
unchanged (serial path, no MPI initialization). Under `mpirun`, the x/z
process split is configured explicitly in the JSON file via
`parallel.process_grid = [npx, npz]` (for example `[2, 2]` with
`mpirun -np 4`); there is no automatic factorization selection and the
product must equal the MPI process count. The partition follows the
reference `gd_info_set` rule: the effective point count includes both PML
sides, the average and remainder (lower process coordinates receive the
remainder) are formed, physical boundary processes subtract their PML
layers, each local block has at least 6 points and at least its PML layer
count, and each block carries 3 ghost layers on every side.

Localization and I/O in parallel runs:

- Source/station JSON files use absolute physical coordinates or absolute
  grid indices and have no depth field. Convert depth points beforehand with
  the standalone `cgfd2d.prepare_physical_coordinates` script if needed.
- Absolute physical-coordinate points are located on each local block with
  `coord_to_local_index` and claimed only by one block. Stations first find
  the nearest node and containing cell, shift negative fractional offsets to
  the containing cell's lower-left node, and are claimed when that
  lower-left node lies in the local interior. Sources are claimed by the
  same containing-cell lower-left rule (using the nearest-node offset sign)
  in `localize_sources_local`. Full/serial grids preserve the legacy
  nearest-node-interior check. Each point is therefore claimed exactly once.
- Grid-index input supports absolute indices only.
- Each RK stage exchanges the full wavefield halo, all wavefield components,
  using nonblocking `mpi4py` calls from `solver/distributed.py:HaloExchange`.
  C++ exposes zero-copy pack/unpack operators on its wavefield; the x-face
  phase (full z rows) posts receives before the stage kernel and overlaps
  them with wavefield update/boundary work; after wait/unpack, the z-face
  phase exchanges full x columns including the updated x ghost columns.
  This populates the four diagonal corner ghost blocks, which are required
  by bilinear station interpolation in a process corner cell
  (finite-difference stencils themselves are axis-aligned). PML/ABLEXP
  profile geometry is reduced over global side extents so curvilinear
  boundaries match serial.
- Stations, receiver lines, and snapshots are sampled on the owning blocks
  and gathered to rank 0 with `mpi4py` (snapshot fields use buffer-based
  `Gatherv`); output files have the same names, dimensions, variables,
  attributes, and values as serial runs. Receiver stiffness and line
  coordinates are combined across ranks with a metadata allgather.
- The global maximum stable time step is the minimum over processes; the
  stability check uses this global value; only rank 0 prints progress logs.
- `export_grid`, `export_metric`, and `export_medium` are an output-only
  exception to "no process stores the full grid": when enabled, rank 0
  gathers local blocks with `_gather_blocks` and assembles full global
  arrays solely to write the coordinate, metric, or medium NetCDF files in
  serial format. These arrays are never used for computation. The extra
  peak memory on rank 0 is approximately `4 * nfields * global_ni *
  global_nk` bytes for the assembled arrays plus the staged local blocks
  received by `mpi4py` allgather (for example, 2 fields for coordinates, 5 for
  metrics, or all medium components; about 12.8 MB per field for an
  801 x 401 grid). Computation arrays remain local to each process.

Measured b01 timings on this machine (OpenMPI 4.1.5, 96 logical CPUs)
with the Python `mpi4py` transport:

| Grid | MPI processes | wall time (s) | solve time (s) |
|---|---:|---:|---:|
| 801 x 401 | 1 (serial) | 42.4 | 40.0 |
| 801 x 401 | 2 | 23.8 | 21.3 |
| 801 x 401 | 4 | 15.6 | 13.0 |
| 801 x 401 | 8 | 13.6 | 10.9 |
| 2000 x 1000 | 4 | 66.6 | 63.6 |

At 2000 x 1000 with 4 processes, the previous C++ MPI C API build measured
65.9 s wall / 62.9 s solve, so the Python `mpi4py` transport adds about
1.1% wall time and 1.3% solve time there (the per-stage Python call overhead
is roughly fixed, so it is proportionally smaller as the local grid grows).

For b01 (801 x 401), 1/2/4/8-process outputs and for b03 (curvilinear
imported grid) 2/4/8-process outputs are bitwise identical to serial outputs
in all output files (verified with `diff -rq` and `cmp`; maximum absolute
difference 0, acceptance threshold 1e-6), including station interpolation
weights. The 2000 x 1000, 4-process b01 output was also bitwise identical to
the previous version. They satisfy the reference comparison target `5e-5` /
limit `1e-4`.

### Small-grid serial overhead

A small 121 x 81 Cartesian `elastic_iso` case (1000 steps, dt = 0.001 s,
CFSPML sides with a free top surface, one source and two stations inside
the grid) was timed serially as the median of three runs:

| Build | wall time (s) | preprocess (s) | solve (s) |
|---|---:|---:|---:|
| Pre-orchestration C++ time loop (`7ce3a7b`) | 2.84 | 0.118 | 1.084 |
| Current Python orchestration | 2.94 | 0.139 | 1.145 |

The current solve time is 0.061 s longer over 1000 steps: about 61 us per
step, or 15 us per RK stage, of fixed Python/pybind11 call overhead that
does not depend on grid size. (Wall time also includes about 1.7 s of
Python/torch startup outside the solver's own timing.) This grid has about
3% of the grid points of b01, and its serial solve time is about 2.9% of
b01's serial solve time, so the fixed overhead is proportionally more
visible on small grids. Small cases are therefore best run serially or
with few processes: every extra MPI rank pays the same fixed per-stage
Python call overhead plus halo-exchange latency, which partitioning a small
grid cannot amortize.

## Input and output formats

### Inputs

- **Source `.json`**: event name, coordinate type, force/moment
  mechanism, analytic or discrete source-time function, source positions,
  wavelet coefficients, and force/moment weights or sample arrays. See
  `docs/configuration.md` for the schema.
- **Station `.json`**: `coordinate_type` and a
  `stations` list of `{"name", "x", "z"}` entries. See
  `docs/configuration.md` for the schema.
- **Grid media `.md2grd`**: layered regular-grid table with header
  `media_type`, layer count `NL`, `NGz` per layer, `NX MINX DX`, followed by
  `NI * NX` entries of `elevation` and properties ordered by layer/row (top
  to bottom) then column; adjacent layers repeat the interface elevation
  row. Rows and columns are linearly interpolated; `har`/`ari` use the
  layer interface rows. A layer in the file is a writing convention, not a
  geological classification. See `docs/configuration.md` for the full format
  and interpolation rules.
- **Layer media `.md2lay` (converter input only)**: legacy interface
  description with `x elevation prop prop_grad prop_pow ...`; it is converted
  to `.md2grd` by the standalone script described below and is not read by
  the simulation.
- **NetCDF import**: `coord_px0_pz0.nc` (`x`, `z`),
  `metric_px0_pz0.nc` (`jac`, `xi_x`, `xi_z`, `zeta_x`, `zeta_z`), and
  `media_px0_pz0.nc` (component variables for the selected media type).

### Preparing media files with the standalone converter

The simulation does not read `.md2lay` files. To prepare a regular-grid table:

```bash
# Convert a layer description to .md2grd.  Interfaces are sampled exactly;
# increase sampling density with a smaller --vertical-spacing or use
# --samples-per-layer N.  Last-layer extent can be set with --bottom-elevation.
python3 -m cgfd2d.prepare_medium layer model.md2lay model.md2grd \
    --vertical-spacing 10

# Convert a raw regular Cartesian-grid binary (.bin) to .md2grd.  The input
# layout is a permutation of z, x, f (default zxf); format parameters such
# as layout, field order, dtype, byte order, origin, and spacing are given on
# the command line.
python3 -m cgfd2d.prepare_medium regular model.bin model.md2grd \
    --media-type elastic_isotropic --nx 201 --nz 101 \
    --x0 0 --dx 10 --z0 0 --dz 10 --z-order descending \
    --fields rho,vp,vs --layout zxf --dtype float32 --byte-order little
```

After installation the same tool is available as
`cgfd2d-prepare-medium`. The output keeps the layered `.md2grd` table
(`media_type`, `NL`, `NGz` list, `NX MINX DX`, then `NI * NX` `elevation` +
property entries). Layer input produces one grid layer per `.md2lay` layer
with exact interface rows; regular-grid input writes each adjacent pair of
vertical sample heights as one two-row layer, so every input height becomes
an interface row for `har`/`ari`.
Use `python3 -m cgfd2d.prepare_medium --help` or the subcommand help for all
options. Full details of the format, sampling-density choice, and output
mapping are in [`docs/configuration.md`](docs/configuration.md).

### Outputs

- `coord_px0_pz0.nc` and `metric_px0_pz0.nc` when export flags are enabled.
- `media_px0_pz0.nc` when media export is enabled.
- `<snapshots[].name>.nc` with dimensions `(time, k, i)`, variable `time`
  (actual saved times starting at `dt`), and requested velocity/stress/
  snapshot-strain variables.
- Station traces `<evt>.stations.nc` with dimensions `time`, `station`,
  `name_len`; variables `time`, `station_name`, `x`, `z`, and components
  `(time, station)` (plus `Exx/Ezz/Exz` for elastic isotropic).
- Receiver-line traces `<evt>.<line>.nc` with dimensions `time`, `record`;
  variables `time`, `seq`, `x`, `z`, and components `(time, record)`.

Output files are written incrementally every `output.chunk_steps` steps
(default `10`) while the solver runs, so memory stays bounded when snapshots
or traces are large. The
estimated snapshot output size is printed at startup.

Output time convention: the solver samples after each RK step and boundary
damping; no `t=0` state is written. Snapshot and station/line NetCDF `time`
variables store the actual sample times starting at `t0 + dt` and ending at
`t0 + time.steps * dt`. Post-processing can synthesize the zero `t=0` state
(snapshot layer 0 or `include_t0=True` for station/line plots).

## Post-processing

`cgfd2d.post` provides gather/plot helpers for the output files:

- `gather_coord`, `gather_media`, `gather_metric`, `gather_snap`
- `draw_grid_coord`, `draw_media`, `draw_metric`, `draw_snap`
- `draw_seismo_recv`, `draw_seismo_line` (read station/line NetCDF files)

Example:

```python
from cgfd2d.post import draw_media, draw_snap
draw_media("example/elastic_iso_cfspml_code_analytic/output",
           varnm="Vs", flag_print=1, output_path="Vs.png")
draw_snap("example/elastic_iso_cfspml_code_analytic/config.json",
          "example/elastic_iso_cfspml_code_analytic/output",
          varnm="Vx", ns=1, ne=5, savegif=1, save_dir=".")
```

## Tests and validation

Run unit tests serially:

```bash
MPLBACKEND=Agg python3 -m unittest discover -s tests -v
```

The 99 tests cover configuration validation and unknown-key warnings, CLI
options and a small end-to-end run, grid/time refinement convergence, PML
reflection energy, acoustic free-surface pressure, media preparation/state
invariance, FP32 strain conversion, grid/metric/media setup, media file
parsers and the standalone media converter, source/station I/O, station/line
NetCDF output, media policy consistency, end-to-end solver runs, MPI
partition/local-preparation/localization tests, operator interface and
operator-order/chunk and Python/C++ interface-contract tests, manual
process-grid validation, Python
boundary/GMB coefficient tests, a
6-process MPI corner-cell station regression test on the 801x401 grid
(skipped when `mpirun`/mpi4py are unavailable), compiled-extension freshness
checking, and plotting/gather helpers. Tests use
temporary synthetic fixtures and do not depend on any external benchmark data.

Numerical comparisons against stored reference outputs are maintained by
developers under `dev/benchmark/` (development-only; not required to install,
run examples, or use the CLI). See `dev/benchmark/README.md` for the
validation commands and the latest script-generated report.

## Repository layout

```text
cgfd2d/                 Python package
  config/               configuration schema, section parsers, orchestration
  io/                   text, NetCDF, media, source, station I/O
  solver/               solver orchestration, setup, SolverInputs, outputs
  post/                 gather/plot helpers
  numeric.py            shared float32 conversion helper
  grid.py               torch grid generation, metric calculation, coordinate export
  locate.py             torch coordinate/station localization and depth conversion
  fd.py                 torch finite-difference operator tables
  source.py             torch source wavelets and injection arrays
  parallel.py           MPI domain partition, process grid, runtime context
  boundary.py           Python CFSPML/ABLEXP/free-surface coefficient setup
  gmb.py                Python GMB viscoelastic coefficient setup
  prepare_medium.py     standalone torch converter for .md2lay/.bin -> .md2grd
  prepare_physical_coordinates.py      point-file depth conversion + grid check
src_cpp/                C++17 extension sources
  include/cgfd2d/       public headers
  medium/               media container, pointwise grid evaluation, parameter conversion
  boundary/             boundary coefficient loader and ABLEXP per-step kernel
  solver/               numerical kernels, operator interface, halo pack/unpack
  bindings/             pybind11 tensor bridge and compact module bindings
example/                runnable example (main usage entry point)
  README.md             example overview and instructions
  elastic_iso_cfspml_code_analytic/
                        config.json, inputs/, plot.py, README.md,
                        figure.png, output/ (generated)
docs/
  configuration.md      complete configuration and input/output reference
  numerical_methods.md  discretization, time stepping, stability, boundaries, media
tests/                  self-contained unit tests (no external data)
dev/                    development-only assets and validation tools
  benchmark/            cases, reference outputs, comparison script/report
setup.py                extension build script
pyproject.toml          package metadata
```
