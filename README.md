# cgfd2d-cpu

`cgfd2d-cpu` is a single-core CPU simulator for 2D elastic/acoustic wave
propagation on Cartesian or curvilinear finite-difference grids. It combines
a Python package (`cgfd2d`) for configuration, I/O, orchestration, and
post-processing with a pybind11 C++17 extension (`cgfd2d_cpu`) for grid and
media setup and time stepping.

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
- Media input methods: code-generated, NetCDF import, layer files
  (`.md2lay`), and grid files (`.md2grd`).
- Equivalent-medium methods for layer/grid media: `loc`, `har`, `ari`, and
  `tti` where applicable.
- Sources: analytic wavelets (Ricker, Ricker derivative, Gaussian, Gaussian
  derivative) and discrete source time functions, with force and moment
  mechanisms.
- Outputs: NetCDF coordinate/metric/media/snapshots and SAC seismograms for
  stations and receiver lines.
- Post-processing helpers in `cgfd2d.post` for gathering and plotting
  grids, media, metrics, snapshots, and seismograms.

## Requirements and installation

- Python >= 3.8
- `numpy`, `netCDF4`, `pybind11`; `matplotlib`, `Pillow`, `scipy` for
  example and post-processing plotting
- A C++17 compiler (extension compiled with `-std=c++17 -O3`)

Build the extension in place from the repository root:

```bash
python3 setup.py build_ext --inplace
```

The default portable build uses `-std=c++17 -O3 -fno-math-errno -flto`.
To enable host-specific SIMD instructions, build with
`CGFD2D_NATIVE=1 python3 setup.py build_ext --inplace --force`; this adds
`-march=native -ffp-contract=off` (contraction is disabled to preserve the
FP32 reference results).

Threading note: the solver is single-threaded. The `cgfd2d`/`python -m
cgfd2d` entry point calls `cgfd2d.configure_single_thread()` before importing
numerical libraries to set `OMP_NUM_THREADS`, `OPENBLAS_NUM_THREADS`, and the
related variables to `1`. When embedding the Python API (`cgfd2d.solver`) in
another program, call `cgfd2d.configure_single_thread()` before importing
NumPy or SciPy, or set those environment variables yourself.

## Quick start: run and modify an example

A complete runnable example is provided in
`example/elastic_iso_cfspml_code_analytic/`; see `example/README.md` for the
example overview and `docs/configuration.md` for all supported media,
boundaries, sources, media input methods, and equivalent-medium settings.
The example is the recommended starting point for building a model:

1. Generate inputs (or edit the existing files under `inputs/`):

   ```bash
   python3 example/elastic_iso_cfspml_code_analytic/generate_inputs.py
   ```

2. Run the model from the repository root:

   ```bash
   python3 -m cgfd2d example/elastic_iso_cfspml_code_analytic/config.json --quiet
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
# edit example/my_model/config.json (grid, time step, boundaries, medium,
# source, stations, receiver lines, snapshots, output_dir)
python3 -m cgfd2d example/my_model/config.json
```

The complete configuration parameter reference and snippets for switching
medium, boundary, source, media input, and equivalent-medium settings are in
[`docs/configuration.md`](docs/configuration.md). The example's `README.md`
documents its files and exact command sequence.

CLI usage (after `pip install .`, the `cgfd2d` command is also available):

```bash
python3 -m cgfd2d <config.json> [--quiet]
cgfd2d <config.json> [--quiet]
cgfd2d --check <config.json>
cgfd2d --version
```

`--check` validates the configuration and prints the medium, grid size,
time step, and step count without running. A normal run prints the same
summary before solving. `--quiet` suppresses progress messages. Errors
return a non-zero exit status with a message on stderr. Outputs are written
to the `output_dir` specified in the configuration.

## Input and output formats

### Inputs

- **Source `.src`**: event name, source count, analytic or discrete
  source-time-function mode, force/moment mechanism, coordinate/depth flags,
  source positions, wavelet/coeffs or discrete samples, and force/moment
  values. See `docs/configuration.md` for the full line format.
- **Station list**: number of stations followed by
  `name is_coord is_depth x z` entries.
- **Layer media `.md2lay`**: media type, interface count, and per-interface
  point data `x elevation prop prop_grad prop_pow ...`.
- **Grid media `.md2grd`**: media type, layer count, vertical counts,
  `NX MINX DX`, and per-surface grid rows with `elevation` and properties.
- **NetCDF import**: `coord_px0_pz0.nc` (`x`, `z`),
  `metric_px0_pz0.nc` (`jac`, `xi_x`, `xi_z`, `zeta_x`, `zeta_z`), and
  `media_px0_pz0.nc` (component variables for the selected media type).

### Outputs

- `coord_px0_pz0.nc` and `metric_px0_pz0.nc` when export flags are enabled.
- `media_px0_pz0.nc` when media export is enabled.
- `<snapshot.name>.nc` with dimensions `(time, k, i)`, variable `time`
  (actual saved times starting at `dt`), and requested velocity/stress/
  snapshot-strain variables.
- Station SAC files `<evt>.<station>.<component>.sac` and receiver-line SAC
  files `<evt>.<line>.no<record>.<component>.sac` (components include `Vx`,
  `Vz`, stress components or `P`; `Exx/Ezz/Exz` are written for elastic
  isotropic station traces).

Snapshots are buffered in memory until the run completes and files are
written; a warning is emitted when the estimated snapshot storage exceeds
256 MiB.

Output time convention: the solver samples after each RK step and boundary
damping; no `t=0` state is written. Snapshot times start at `dt` (saved time
`t_end = (it + 1)*dt + t0`), and SAC traces contain `nt_total =
number_of_time_steps + 1` samples corresponding to states after time steps
`1..nt_total`; sample index 0 is the state after the first time step. SAC
headers follow `delta = dt`, `b = 0`, `e = delta*(npts - 1)`.

## Post-processing

`cgfd2d.post` provides gather/plot helpers for the output files:

- `gather_coord`, `gather_media`, `gather_metric`, `gather_snap`
- `draw_grid_coord`, `draw_media`, `draw_metric`, `draw_snap`
- `draw_seismo_recv`, `draw_seismo_line`
- `cgfd2d.io.sac.read_sac` for reading station/line SAC files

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

The 49 tests cover configuration validation and unknown-key warnings, CLI
options and a small end-to-end run, grid/time refinement convergence, PML
reflection energy, acoustic free-surface pressure, media preparation/state
invariance, FP32 strain conversion, grid/metric/media setup, media file
parsers, source I/O, SAC I/O, media policy consistency, end-to-end solver
runs, and plotting/gather helpers. Tests use temporary synthetic fixtures and do not depend on any
external benchmark data.

Numerical comparisons against stored reference outputs are maintained by
developers under `dev/benchmark/` (development-only; not required to install,
run examples, or use the CLI). See `dev/benchmark/README.md` for the
validation commands and the latest script-generated report.

## Repository layout

```text
cgfd2d/                 Python package
  config/               configuration schema, section parsers, orchestration
  io/                   text, NetCDF, media, source, station, SAC I/O
  solver/               solver orchestration, setup, time resolution, outputs
  post/                 gather/plot helpers
  numeric.py            shared float32 conversion helper
src_cpp/                C++17 extension sources
  include/cgfd2d/       public headers
  core/                 finite-difference operators and grid
  medium/               media storage, GBM coefficients, media discretization
  source/               source wavelets and source construction
  boundary/             CFSPML/ABLEXP/free-surface boundary implementation
  solver/               driver context, numerical kernels, simulation loop
  bindings/             pybind11 converters and module bindings
example/                runnable example (main usage entry point)
  README.md             example overview and instructions
  elastic_iso_cfspml_code_analytic/
                        config.json, inputs/, generate_inputs.py, plot.py,
                        README.md, figure.png, output/ (generated)
docs/
  configuration.md      complete configuration and input/output reference
  numerical_methods.md  discretization, time stepping, stability, boundaries, media
tests/                  self-contained unit tests (no external data)
dev/                    development-only assets and validation tools
  benchmark/            cases, reference outputs, comparison script/report
setup.py                extension build script
pyproject.toml          package metadata
```
