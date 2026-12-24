# cgfd2d-cpu

`cgfd2d-cpu` is a CPU solver for 2D elastic, viscoelastic, and acoustic wave
propagation on Cartesian or curvilinear finite-difference grids.  The
repository is organized as three stages:

- `preprocess/`: example inputs and preparation tools (grids, media, sources,
  stations);
- `cgfd2d/`: Python runtime package (configuration, CLI, preprocessing,
  time-step orchestration, MPI helpers, NetCDF output);
- `post/`: post-processing and plotting helpers for NetCDF outputs;
- `src_cpp/`: pybind11 C++17 extension (`cgfd2d._core`) implementing the
  per-step CPU operators.

The full user manual (configuration reference, file formats, numerical
methods, viscoelastic media, MPI) is available as
[`docs/user_manual/manual_CGFD2D.pdf`](docs/user_manual/manual_CGFD2D.pdf);
its LaTeX sources and build script are in `docs/user_manual/`.  The manual
introduction also lists implementation notes and the current differences from
the CUDA version.

## Features

- First-order velocity-stress formulation with a 4-stage DRP/MacCormack
  Runge-Kutta scheme on Cartesian or curvilinear grids.
- Cartesian grids (`grid.type: "cartesian"`) and imported curvilinear grids
  (`grid.type: "import"`), with metric calculation or import.
- Boundaries: CFSPML, ABLEXP, and a free top surface.
- Media types: `acoustic_iso`, `elastic_iso`, `elastic_vti`, `elastic_aniso`
  (including TTI Bond rotation), and `viscoelastic_iso` (Graves Qs and GMB
  relaxation; CPU-only).
- Media input: `code`, `import` (NetCDF), `grid` (`.md2grd`), and `layer`
  (`.md2lay`), with equivalent-medium methods `loc`, `har`, and `ari`.
- All medium preparation runs in Python with CPU PyTorch (formula media,
  imported components, `.md2grd`/`.md2lay` interpolation and averaging,
  and GMB relaxation coefficients); the C++ extension consumes the prepared
  arrays in the time-step operators.
- Sources: analytic wavelets (Ricker, Ricker derivative, Gaussian, Gaussian
  derivative) and discrete source-time functions; mechanisms `force`,
  `moment`, or `both`.  Isotropic explosions are moment tensors with
  `Mxx = Mzz`, `Mxz = 0`.
- Outputs: NetCDF coordinates, metric, media, snapshots, station traces, and
  receiver-line traces.
- Optional 2D MPI execution over an x/z process grid using Python `mpi4py`
  for halo exchange and output gathering.
- Single precision (FP32) arithmetic throughout; post-processing and
  plotting tools in `post/`.

Not supported: the `tti` equivalent-medium method, viscoelastic `grid` or
`layer` media input (use `code` or `import`), and snapshot `save_strain` for
VTI/anisotropic media (these fail with explicit errors); acoustic `Eii`
snapshot strain is not populated.

## Requirements and build

- Python >= 3.8 with `numpy`, `torch`, `netCDF4`, and `pybind11` (build);
  `matplotlib` and `Pillow` for `post/`; `mpi4py` for MPI runs.
- A C++17 compiler (`g++` or `clang++`).
- For MPI runs: an MPI installation with `mpi4py`.
- For curvilinear grid generation, the companion repository
  [`hpc-lee/2d_grid_generate_python`](https://github.com/hpc-lee/2d_grid_generate_python)
  is recommended.

Build the extension from the repository root:

```bash
python3 setup.py build_ext --inplace
```

The default portable build uses `-std=c++17 -O3 -fno-math-errno -flto`.
Set `CGFD2D_NATIVE=1` to add `-march=native -ffp-contract=off`.  This
produces `cgfd2d/_core*.so`.  Package dependencies are also listed in
`pyproject.toml`.

## Quick start

```bash
python3 preprocess/prep_medium/gen_eliso_lay.py
python3 preprocess/prep_source/gen_source.py
python3 preprocess/prep_station/gen_station.py
python3 -m cgfd2d preprocess/config.json
python3 post/plot_example.py
```

The example `preprocess/config.json` is a 61 x 41 Cartesian elastic-isotropic
model with CFSPML sides, a free top surface, a layered medium, an analytic
moment source, stations, receiver lines, and one snapshot.  Outputs are
written to `output.directory` (`output/` in the example).

## Preparing inputs

### Grid

For a Cartesian grid, set `grid.shape`, `grid.origin`, and `grid.spacing` in
the configuration JSON with `"metric": {"type": "calculate"}`:

```json
"grid": {
  "shape": [61, 41],
  "type": "cartesian",
  "origin": [0.0, -400.0],
  "spacing": [10.0, 10.0]
},
"metric": {"type": "calculate"}
```

For an imported curvilinear grid, `grid.directory` must contain
`coord_px0_pz0.nc` with variables `x` and `z` of shape `(nk, ni)`:

```bash
python3 preprocess/prep_grid/gen_grid.py --output-dir preprocess/prep_grid
```

```json
"grid": {
  "shape": [801, 401],
  "type": "import",
  "directory": "preprocess/prep_grid"
},
"metric": {"type": "calculate"}
```

`metric.type` may instead be `"import"` with a directory containing
`metric_px0_pz0.nc` (`jac`, `xi_x`, `xi_z`, `zeta_x`, `zeta_z`).
Production curvilinear grids can be generated with
[`2d_grid_generate_python`](https://github.com/hpc-lee/2d_grid_generate_python),
which produces the same `coord_px0_pz0.nc` format.

### Medium

Choose `medium.type` (`acoustic_iso`, `elastic_iso`, `elastic_vti`,
`elastic_aniso`, or CPU-only `viscoelastic_iso`) and `medium.input`:

- `code`: built-in synthetic medium, no file;
- `import`: NetCDF `media_px0_pz0.nc` in `medium.directory`;
- `layer`: C-compatible `.md2lay` file (`medium.layer_file`);
- `grid`: C-compatible `.md2grd` file (`medium.grid_file`);

`grid` and `layer` accept optional `equivalent_method`: `loc` (default),
`har`, or `ari`.  Example:

```json
"medium": {
  "type": "elastic_iso",
  "input": "layer",
  "layer_file": "preprocess/prep_medium/basin_el_iso.md2lay",
  "equivalent_method": "loc"
}
```

Example generators:

```bash
python3 preprocess/prep_medium/gen_eliso_lay.py    # basin_el_iso.md2lay
python3 preprocess/prep_medium/gen_eliso_grid.py   # topolay_el_iso.md2grd
```

Generators for acoustic, VTI, anisotropic, TTI-Bond, and viscoelastic
models are listed in `preprocess/README.md`.

### Viscoelastic media (CPU-only)

`viscoelastic_iso` supports Graves and GMB attenuation with `medium.input`
set to `code` or `import`:

```json
"medium": {
  "type": "viscoelastic_iso",
  "input": "import",
  "directory": "preprocess/prep_medium/visco_gmb_import",
  "viscoelastic": {
    "type": "gmb",
    "Qs_freq": 1.0,
    "number_of_maxwell": 2,
    "reference_frequency": 5.0,
    "min_frequency": 1.0,
    "max_frequency": 15.0
  }
}
```

For Graves attenuation use `"type": "graves", "Qs_freq": 1.0` without the
other frequency fields.  The GMB relaxation arrays (`Ylam`/`Ymu`) and
frequency list (`wl`) are computed once in Python from the material arrays
and quality factors before time stepping; imported files include `Qp`/`Qs`.
Generate example imported viscoelastic media with:

```bash
python3 preprocess/prep_medium/gen_visco_gmb_import.py
python3 preprocess/prep_medium/gen_visco_graves_import.py
```

### Source, stations, and receiver lines

Generate example JSON files:

```bash
python3 preprocess/prep_source/gen_source.py --output preprocess/source.json
python3 preprocess/prep_station/gen_station.py --output preprocess/station.json
```

Set `"source": {"file": "preprocess/source.json"}` and
`"stations": {"file": "preprocess/station.json"}` in the configuration.
Source JSON supports `coordinate_type` (`physical` or `index`), `mechanism`
(`force`, `moment`, `both`), `stf` (`analytic` with `length` or `discrete`
with `dt`/`nt`), and a list of source records with `x`, `z`, `tstart`,
`wavelet` (analytic), or `samples` (discrete).  Force weights are
`"force": {"x": ..., "z": ...}`; moment weights are
`"moment": {"xx": ..., "zz": ..., "xz": ...}`.  Station records use
`"name"`, `"x"`, `"z"`.  Receiver lines are configured directly in the
simulation JSON under `receiver_lines` (`name`, `start`, `increment`,
`count`, with 0-based physical grid indices).  See the user manual for the
complete schema and wavelet coefficient conventions.

### Converting depth points and checking points against the grid

`preprocess/prepare_physical_coordinates.py` converts depth below the grid
top surface to absolute physical `z` and checks that station/source points
lie inside the computation grid.  It reads a text file with one point per
line:

```text
x z flag
```

where `flag=1` means `z` is depth below the top surface and `flag=0` means
`z` is already an absolute physical coordinate.  The script converts depth
points using the same FP32 surface-row interpolation as the solver, reports
any points outside the grid, writes converted depth points as
`point_index x z` to `--converted-out`, and writes a complete log including
out-of-grid diagnostics to `--log-out`.  `--grid` accepts either a full
simulation configuration JSON or a grid-only JSON; the point-file argument
may be omitted or `-` to read stdin:

```bash
python3 -m preprocess.prepare_physical_coordinates \
  --grid preprocess/config.json points.txt \
  --converted-out converted_points.dat \
  --log-out prepare_physical_coordinates.log
```

## Running simulations

```bash
python3 -m cgfd2d preprocess/config.json
python3 -m cgfd2d config.json --verbose 101
```

`output.chunk_steps` (default 10) controls how many time steps are buffered
per NetCDF write.  Sampling occurs after each completed RK step and boundary
damping; output times start at `t0 + dt` (no `t=0` frame).

Measured b01 timings on a 96-logical-CPU node with OpenMPI 4.1.5 and the
Python `mpi4py` transport:

| Grid | MPI processes | wall time (s) | solve time (s) |
|---|---:|---:|---:|
| 801 x 401 | 1 (serial) | 42.4 | 40.0 |
| 801 x 401 | 2 | 23.8 | 21.3 |
| 801 x 401 | 4 | 15.6 | 13.0 |
| 801 x 401 | 8 | 13.6 | 10.9 |
| 2000 x 1000 | 4 | 66.6 | 63.6 |

### MPI runs

Set `parallel.process_grid = [npx, npz]` in the JSON configuration (the
product must equal the MPI process count), then launch with MPI:

```bash
mpirun -np 2 python3 -m cgfd2d config.json
```

The partitioning, 3-cell ghost layers, source/station ownership, and
x-then-z non-blocking halo exchange use `mpi4py`.  Output layout is the same
as serial runs; for b01 and b03, 1/2/4/8-process outputs are bitwise
identical to serial outputs.  Under MPI each rank prepares only its local
grid block; when coordinate/metric/medium export is enabled, rank 0
gathers the blocks to write the serial-format NetCDF files.  Serial runs
never initialize MPI.

## Post-processing

`post/plot_example.py` plots the final `Vx` snapshot and writes
`post/example_figure.png`:

```bash
python3 post/plot_example.py
```

The `post/` package also provides helpers for grid coordinates, metric
fields, media properties, snapshots (including GIF output), station
seismograms, and receiver-line seismograms (`draw_grid_coord`, `draw_media`,
`draw_metric`, `draw_snap`, `draw_seismo_recv`, `draw_seismo_line`; NetCDF
readers in `post/netcdf_io.py`).  See Chapter 7 of the user manual for API
examples and output conventions.

## Repository layout

```text
cgfd2d/                    Python runtime package
src_cpp/                   CPU C++17 pybind11 extension
preprocess/                example inputs and preparation tools
post/                      post-processing and plotting helpers
docs/user_manual/          LaTeX source, build script, PDF manual
dev/                       development benchmark and validation tools
tests/                     unit tests
setup.py, pyproject.toml   build configuration
```
