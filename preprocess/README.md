# Preprocessing tools

`preprocess/` contains example inputs and tools for preparing grids, media,
sources, and stations for `cgfd2d-cpu`.  Full input formats and configuration
details are documented in
[`../docs/user_manual/manual_CGFD2D.pdf`](../docs/user_manual/manual_CGFD2D.pdf).

## Contents

- `config.json`: self-consistent default example: imported 5001 x 3001
  curvilinear grid (flat free surface), homogeneous elastic isotropic medium
  (`rho=1500`, `vp=3000`, `vs=1700`), 40-layer CFSPML (400 m; inside the 5001 x 3001 grid, effective x interior 4921 points) on left/right/bottom
  plus a free top, an explosion moment source at `(25000, -15000) m` with a
  5 Hz Ricker wavelet, 17 surface and 7 vertical stations, 6000 steps at
  `dt = 0.002 s`, and full-grid snapshots every 100 steps.
- `source.json`, `station.json`: source and station definitions used by
  `config.json`.
- `prep_grid/config.json`, `prep_grid/gen_grid.py`: configuration-driven
  curvilinear grid generator (5001 x 3001 points, 10 m spacing, flat bottom
  boundary).  `flag_topo` is 0 for the flat example top and 1 to enable the
  retained two-Gaussian topography (`x0=15000`, `x1=35000`, `a=3000`,
  `h=4000`); the generator writes `coord_px0_pz0.nc` and `grid.png` to
  `grid_export_dir`.
- `prep_source/gen_source.py`: generates `source.json` (default: 5 Hz
  explosion source at `(25000, -15000) m`).
- `prep_station/gen_station.py`: generates `station.json` (default: 17
  surface stations `h00..h16` and 7 vertical stations `v00..v06`).
- `prep_medium/`: `.md2lay` / `.md2grd` medium generators and `media_io.py`
  for all supported media types, plus viscoelastic import-media generators.
- `prepare_physical_coordinates.py`: converts depth-based points to physical
  `z` and checks them against the computation grid.

## Quick start

From the repository root, generate the grid and inputs, run, and plot:

```bash
python3 preprocess/prep_grid/gen_grid.py
python3 preprocess/prep_source/gen_source.py
python3 preprocess/prep_station/gen_station.py
mpirun -np 32 python3 -m cgfd2d preprocess/config.json
python3 post/plot_example.py
```

The default example uses physical coordinates only:

| Item | Default value |
|---|---|
| Grid | imported curvilinear `5001 x 3001`, spacing 10 m, `x = 0..50000 m`, `z = -30000..0 m` (flat free surface `z = 0`); 40-layer CFSPML (400 m) is inside these points, leaving an effective x interior of 4921 points (5001 - 80) |
| Source | `(25000, -15000) m`, `Mxx = Mzz = 1e10`, Ricker `f0 = 5 Hz`, delay `0.2 s` |
| Stations | 17 surface stations `h00..h16` at `z = 0`, `x = 5000..45000 m` (step 2500 m); 7 vertical stations `v00..v06` at `x = 25000 m`, `z = -2000..-14000 m` (step -2000 m) |
| Medium | homogeneous `elastic_iso`, `rho = 1500`, `vp = 3000`, `vs = 1700` |
| Time and snapshot | `dt = 0.002 s`, 6000 steps (12 s); full-grid `5001 x 3001` sampled every 5 grid points (`1001 x 601` points), velocity only (`Vx`, `Vz`) every 100 steps (0.2 s), 60 frames, about 0.3 GB |
| Runtime | about 8-12 minutes on 32 MPI processes (4x8 process grid; 6000 steps plus about 0.3 GB snapshot I/O) |

The generated grid files (`preprocess/prep_grid/coord_px0_pz0.nc`,
`preprocess/prep_grid/grid.png`) and the `output/` directory are ignored by
git.  The solver writes `coord_px0_pz0.nc`, `metric_px0_pz0.nc`,
`media_px0_pz0.nc`, `volume.nc`, and `event_example.stations.nc` to
`output/`; `post/plot_example.py` writes `post/example_figure.png`.

Snapshot output is controlled by `snapshots[0].time_increment` and the
spatial `increment`: the default saves velocity only (`save_velocity: true`,
`save_stress: false`, `save_strain: false`) every 100 steps (0.2 s) with
`time_start = 99` and `increment = [5, 5]`, producing 60 frames through
12 s.  Each frame samples `1001 x 601 = 601,601` points; with `Vx` and `Vz`
this is about 4.8 MB per frame, about 0.29 GB (`0.27 GiB`) total.  Increase
the time or spatial interval to save less; set `save_stress: true` if stress
is also needed.  The 5 Hz source has a shear wavelength of 1700/5 = 340 m,
about 34 grid points per wavelength at `dx = 10 m` (about 17 points at
10 Hz).

Set `flag_topo: 0` for a horizontal top (default example) or `flag_topo: 1`
for the retained two-Gaussian topography, then rerun
`python3 preprocess/prep_grid/gen_grid.py` to regenerate the grid.

Simulation output is written to the directory selected by
`output.directory` in the configuration JSON, not inside `preprocess/`.

## Common preparation commands

```bash
python3 preprocess/prep_grid/gen_grid.py
python3 preprocess/prep_medium/gen_eliso_grid.py
python3 preprocess/prep_medium/gen_visco_gmb_import.py
python3 preprocess/prep_medium/gen_visco_graves_import.py
python3 -m preprocess.prepare_physical_coordinates \
  --grid preprocess/config.json points.dat
```

See the user manual for the complete list of medium generators, file formats,
and configuration options.
