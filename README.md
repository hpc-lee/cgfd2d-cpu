# cgfd2d-cpu

`cgfd2d-cpu` is a CPU finite-difference solver for 2D elastic, viscoelastic,
and acoustic wave propagation on curvilinear grids.  It uses a first-order
velocity-stress formulation advanced by a four-stage DRP/MacCormack
Runge-Kutta scheme in single precision (FP32), with CFSPML/ABLEXP/free-surface
boundaries, multiple medium formats, and MPI domain decomposition.

Detailed configuration, input formats, medium types, boundary notes, MPI
details, and the post-processing API are in the user manual
[`docs/user_manual/manual_CGFD2D.pdf`](docs/user_manual/manual_CGFD2D.pdf).

## Repository layout

| Path | Description |
|---|---|
| `cgfd2d/` | Python package: configuration, CLI, preprocessing, time stepping |
| `src_cpp/` | C++ extension with the CPU operators |
| `preprocess/` | Example inputs and input generators |
| `post/` | Plotting helpers |
| `docs/` | User manual and usage details |
| `setup.py`, `pyproject.toml` | Build configuration |

## Quick start

Requirements: Python >= 3.8 with `numpy`, `torch`, `netCDF4`, `pybind11`,
`mpi4py` and an MPI installation for parallel runs, `matplotlib`/`Pillow` for
post-processing, and a C++17 compiler (`g++` or `clang++`).

Build the extension from the repository root:

```bash
python3 setup.py build_ext --inplace
```

Generate the example grid and inputs, run the solver with 32 MPI processes,
and plot the final snapshot:

```bash
python3 preprocess/prep_grid/gen_grid.py
python3 preprocess/prep_source/gen_source.py
python3 preprocess/prep_station/gen_station.py
mpirun -np 32 python3 -m cgfd2d preprocess/config.json
python3 post/plot_example.py
```

The default build uses `-std=c++17 -O3 -fno-math-errno -flto`; set
`CGFD2D_NATIVE=1` to add `-march=native -ffp-contract=off`.  The generated grid
(`preprocess/prep_grid/coord_px0_pz0.nc`, `grid.png`) and `output/` are ignored
by git.  `post/plot_example.py` writes `post/example_figure.png`.

### Multi-node runs

Hostfile lines use `node slots=8`; use the same Python, MPI, and shared
filesystem on every node.  Set `parallel.process_grid` for the total process
count (`[4, 6]` for 24 processes):

```bash
mpirun --hostfile hosts hostname
mpirun --hostfile hosts -np 24 python3 -m cgfd2d preprocess/config.json
mpirun --hostfile hosts --map-by node:8 -np 24 python3 -m cgfd2d preprocess/config.json
```

Details: [`docs/user_manual/manual_CGFD2D.pdf`](docs/user_manual/manual_CGFD2D.pdf),
"Running Simulations" -> "Multi-node runs".

## Default example

| Item | Value |
|---|---|
| Grid | Imported curvilinear `5001 x 3001`, spacing 10 m, `x = 0..50000 m`, `z = -30000..0 m`, flat free surface at `z = 0` |
| Medium | Homogeneous elastic isotropic: `rho = 1500 kg/m^3`, `vp = 3000 m/s`, `vs = 1700 m/s` |
| Boundaries | Free top; 40-layer CFSPML (400 m) on left, right, and bottom (`alpha_max = 3.14`, `beta_max = 2.0`, `ref_vel = 5000 m/s`); effective interior 4921 points in x |
| Source | Explosion moment at `(x, z) = (25000, -15000) m`, `Mxx = Mzz = 1e10`, 5 Hz Ricker wavelet, delay `0.2 s` |
| Stations | 17 surface stations `h00..h16` (`z = 0`, `x = 5000..45000 m`) and 7 vertical stations `v00..v06` (`x = 25000 m`, `z = -2000..-14000 m`) |
| Time and snapshot | `dt = 0.002 s`, 6000 steps (12 s); velocity only (`Vx`, `Vz`) every 100 steps, full grid sampled every 5 points (`1001 x 601`), 60 frames, about 0.29 GB |
| Parallelism | 32 MPI processes, `parallel.process_grid = [4, 8]` |

## Performance

Single-step solve time for the default example configuration:

| Device | MPI processes | Grid | PML layers | Snapshot output | Time per step |
|---|---|---|---|---|---|
| Intel Xeon Gold 5220R @ 2.20 GHz | 32 (`4 x 8` process grid) | `5001 x 3001` | 40-layer CFSPML (left, right, bottom) | Default enabled | 77.0 ms |

Test conditions: default example geometry, homogeneous medium, `dt = 0.002 s`,
32 MPI processes with `mpirun -np 32`; the time per step is the wall-time
difference between a 1200-step run and a 600-step run (46.19 s / 600 steps),
divided by 600.

## Algorithm references

The numerical algorithms implemented in this code are based on the following publications:

1. W. Zhang and X. Chen, "Traction image method for irregular free surface boundaries in finite difference seismic wave simulation," *Geophysical Journal International*, 167, 337-353, 2006 (traction-image free-surface treatment).
2. W. Zhang and Y. Shen, "Unsplit complex frequency-shifted PML implementation using auxiliary differential equations for seismic wave modeling," *Geophysics*, 75(4), T141-T154, 2010 (unsplit CFS-PML).
3. W. Zhang, Z. Zhang, and X. Chen, "Three-dimensional elastic wave numerical modelling in the presence of surface topography by a collocated-grid finite-difference method on curvilinear grids," *Geophysical Journal International*, 190(1), 358-378, 2012 (3-D collocated-grid curvilinear finite-difference formulation).
4. H. Li, "Structured Grid Generation under Complex Topography Conditions and Heterogeneous Computing for Seismic Wave Simulation," PhD thesis, Southern University of Science and Technology, Shenzhen, China, 2025 (structured grid generation and heterogeneous-computing implementation).

## Documentation

See the [user manual](docs/user_manual/manual_CGFD2D.pdf) for configuration, formats, numerical methods, and post-processing.
