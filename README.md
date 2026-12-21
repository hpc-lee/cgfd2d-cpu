# cgfd2d-cpu

`cgfd2d-cpu` is a single-core CPU simulator for 2D elastic/acoustic wave
propagation on Cartesian or curvilinear finite-difference grids. It combines
a Python package (`cgfd2d`) for configuration, I/O, orchestration, and
post-processing with a pybind11 C++17 extension (`cgfd2d_cpu`) for grid and
media setup and the time-stepping solver.

## Features

- First-order velocity-stress formulation using a DRP/MacCormack 4-stage RK
  scheme on curvilinear grids.
- Curvilinear metric calculation from Cartesian or imported coordinates,
  with imported metrics supported.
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
- Outputs: NetCDF coordinates/metric/media/snapshots and SAC seismograms for
  stations and receiver lines.
- Post-processing helpers in `cgfd2d.post` for gathering and plotting
  grids, media, metrics, snapshots, and seismograms.

## Requirements and installation

- Python >= 3.8
- `numpy`, `netCDF4`, `pybind11`; `matplotlib`, `Pillow`, `scipy` for
  post-processing/plotting
- A C++17 compiler (the extension is built with `-std=c++17 -O3`)

Build the extension in place from the repository root:

```bash
python3 setup.py build_ext --inplace
```

For an editable/development setup, install in place with pip after building
or install dependencies in your preferred Python environment.

## Quick start

Run a benchmark configuration:

```bash
python3 -m cgfd2d benchmark/cases/b01_cart_cfspml_analytic_code/config.json --quiet
```

Outputs are written to the directory specified by `output_dir` in the JSON
configuration (for benchmark cases, `benchmark/output/<case>/`). A small
synthetic end-to-end example is also available through the unit tests.

Plot a snapshot or media field:

```python
from cgfd2d.post import draw_media, draw_snap
draw_media("benchmark/output/b01_cart_cfspml_analytic_code",
           varnm="Vs", flag_print=1, output_path="Vs.png")
draw_snap("benchmark/cases/b01_cart_cfspml_analytic_code/config.json",
          "benchmark/output/b01_cart_cfspml_analytic_code",
          varnm="Vx", ns=1, ne=5, savegif=1, save_dir=".")
```

Read a SAC trace:

```python
from cgfd2d.sac import read_sac
tr = read_sac("benchmark/output/b01_cart_cfspml_analytic_code/event_bench.sta_1.Vx.sac")
```

## Configuration reference

The solver reads a JSON configuration. Keys beginning with `#` are treated
as comments and ignored at any nesting level. The main sections are:

| Key | Meaning |
|---|---|
| `number_of_total_grid_points_x/z` | Physical grid dimensions `ni`, `nk` (required). |
| `size_of_time_step` | Time step `dt` in seconds; use a negative value to estimate `dt` when `check_stability=1`. |
| `number_of_time_steps` | Number of time steps; total sampled states are `number_of_time_steps + 1`. |
| `time_window_length` | Time window used to derive `number_of_time_steps` or `dt` when a negative placeholder is used. |
| `time_start` | Initial time `t0` (default 0). |
| `check_stability` | 1 to estimate maximum stable `dt` and validate the chosen step. |
| `boundary_x_left`, `boundary_x_right`, `boundary_z_bottom`, `boundary_z_top` | Boundary blocks: `cfspml` (`number_of_layers`, `alpha_max`, `beta_max`, `ref_vel`), `ablexp` (`number_of_layers`, `ref_vel`), or `free` (top only). |
| `grid_generation_method` | `{"cartesian": {"origin": [x, z], "inteval": [dx, dz]}}` or `{"import": "dir"}`, where `dir` contains `coord_px0_pz0.nc`. |
| `metric_calculation_method` | `{"calculate": 1}` or `{"import": "dir"}`. |
| `is_export_grid`, `grid_export_dir` | Export coordinate/metric files when enabled. |
| `is_export_metric` | Export metric file when enabled. |
| `medium` | `type` (`acoustic_iso`, `elastic_iso`, `elastic_vti`, `elastic_aniso`, `elastic_viscoelastic_iso`/`viscoelastic_iso`), `input_way` (`code`, `import`, `infile_layer`, `infile_grid`), `import`, `infile_layer`, `infile_grid`, and `equivalent_medium_method` (`loc`, `har`, `ari`, `tti`). |
| `visco_config` | For viscoelastic media: `visco_type` or `type` (`gmb` or `graves_Qs`), `Qs_freq`, `number_of_maxwell`, `refer_freq`, `min_freq`, `max_freq`. |
| `is_export_media`, `media_export_dir` | Export discrete media components when enabled. |
| `in_source_file` | Path to source file (`.src`). |
| `in_station_file` | Path to station list (optional). |
| `output_dir` | Output directory for snapshots and SAC files. |
| `receiver_line` | List of line definitions with `name`, `grid_index_start: [i, k]`, `grid_index_incre: [di, dk]`, `grid_index_count`. |
| `snapshot` | List of snapshot definitions with `name`, `grid_index_start`, `grid_index_count`, `grid_index_incre`, `time_index_start`, `time_index_incre`, `save_velocity`, `save_stress`, `save_strain`. |

Grid indices in CPU configurations are 0-based. Boundary and metric options
are validated when the configuration is parsed.

## Input and output formats

### Inputs

- **Source `.src`**: event name, number of sources, source-time-function
  mode (`0` analytic or `1` discrete), component/mechanism type, coordinate/
  depth flags, source positions, wavelet/coeffs or discrete samples, and
  force/moment values.
- **Station list**: number of stations followed by
  `name is_coord is_depth x z` entries.
- **Layer media `.md2lay`**: media type name, number of interfaces `NI`, and
  per-interface point data `x elevation prop prop_grad prop_pow ...` for the
  fields of that media type.
- **Grid media `.md2grd`**: media type name, number of layers `NL`, layer
  vertical counts `NGz`, `NX MINX DX`, and per-surface grid rows with
  `elevation` followed by media fields.
- **NetCDF import**: `coord_px0_pz0.nc` (`x`, `z`),
  `metric_px0_pz0.nc` (`jac`, `xi_x`, `xi_z`, `zeta_x`, `zeta_z`), and
  `media_px0_pz0.nc` (component variables for the selected media type).
- **Grid import**: coordinates for curvilinear grids are supplied as
  `coord_px0_pz0.nc` (dimensions `(k, i)` with attribute
  `count_of_physical_points = [ni, nk]`); an example is provided under
  `example/grid_import/`.

### Outputs

Each run writes to `output_dir`:

- `coord_px0_pz0.nc` and `metric_px0_pz0.nc` when export flags are enabled.
- `media_px0_pz0.nc` when media export is enabled.
- `<snapshot.name>.nc` with dimensions `(time, k, i)`, variable `time`
  (actual saved times in seconds), and requested velocity/stress/snapshot
  strain variables.
- Station SAC files `<evt>.<station>.<component>.sac` and receiver-line SAC
  files `<evt>.<line>.no<record>.<component>.sac` (components include `Vx`,
  `Vz`, stress components or `P`, and `Exx/Ezz/Exz` for elastic isotropic
  station traces).

Output time convention: the solver samples after each RK step and boundary
damping. No `t=0` state is written. Snapshot times start at `dt` (saved time
`t_end = (it + 1)*dt + t0`), and SAC traces contain `nt_total =
number_of_time_steps + 1` samples corresponding to states after time steps
`1..nt_total`; sample index 0 is the state after the first time step. SAC
headers follow `delta = dt`, `b = 0`, `e = delta*(npts - 1)`.

## Tests and validation

Run unit tests serially:

```bash
MPLBACKEND=Agg python3 -m unittest discover -s tests -v
```

The test suite contains 30 unit, smoke, and post-processing tests covering
configuration parsing, grid/metric/media setup, media file parsers, source
I/O, SAC I/O, end-to-end solver runs, and plotting/gather helpers.

Benchmark verification compares output directories using
`tests/compare_baselines.py`, which reports per-component
`max_abs / max|ref|` and relative L2 `||err||_2 / ||ref||_2` with target
`<= 5e-5` and upper limit `<= 1e-4`:

```bash
python3 tests/compare_baselines.py --all \
    --ref-root /path/to/reference_output \
    --new-root benchmark/output \
    --report benchmark/COMPARISON.md
```

The repository contains 71 benchmark cases (9 elastic isotropic `b01`-`b09`
cases and 62 media `p2_*` cases) with configs in `benchmark/cases/`, assets in
`benchmark/assets/`, and local reference outputs for the `p2_*` cases in
`benchmark/reference_output/`. All 71 cases pass structural checks and the
FP32 error criteria; on the verification machine every component reports
`max_abs/max|ref| = 0.0` and `rel_L2 = 0.0` against the reference outputs.
See `benchmark/COMPARISON.md` and `benchmark/README.md` for details.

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
tests/                  unit tests and comparison tool
benchmark/              cases, assets, reference outputs, comparison report
example/                example grid/config files for grid import
```
