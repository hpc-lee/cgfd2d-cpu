# Numerical Methods

This document summarizes the discretization and time-stepping scheme used by
`cgfd2d`, together with practical guidance for stability, absorbing
boundaries, and adding a new medium.

## Spatial discretization

The solver advances the velocity-stress system on a 2D curvilinear grid
(`x(ξ, ζ)`, `z(ξ, ζ)`). Grid generation/import, ghost-cell geometric
symmetry, and metric derivatives (`xi_x`, `xi_z`, `zeta_x`, `zeta_z`) and
the Jacobian are implemented with vectorized FP32 PyTorch operations in
`cgfd2d/grid.py` (or metrics can be imported from a NetCDF file). The
finite-difference operator tables are generated in `cgfd2d/fd.py` and
passed to C++ through `SolverInputs`.

The interior spatial derivative uses a five-point DRP (dispersion-relation-
preserving) stencil in both directions, evaluated in the reference
coordinates and transformed by the metric terms. Near the top free surface,
the vertical operator switches to the shorter boundary stencils:

| Vertical layer (from free surface) | Stencil width |
|---|---|
| Surface row | 2-point one-sided |
| Second row | 2-point one-sided |
| Third row | 3-point one-sided |
| Interior | 5-point DRP |

The maximum supported stencil length is `kMaxStencil = 5`; the scheme
constructor checks the configured operators against this bound.

For an elastic medium with stiffness components `C_ij`, the constitutive
rate at a point is

```
T_xx = C_11 * (xi_x*Vx_xi + zeta_x*Vx_zeta)
     + C_13 * (xi_z*Vz_xi + zeta_z*Vz_zeta)      (isotropic/VTI form)
...
```

The actual formulas are implemented once per medium policy in
`src_cpp/solver/media_policy.hpp`:

- `ElasticIsoPolicy` (`elastic_iso`): `lambda`, `mu`
- `ElasticVtiPolicy` (`elastic_vti`): `c11`, `c13`, `c33`, `c55`
- `ElasticAnisoPolicy` (`elastic_aniso`): `c11`, `c13`, `c15`, `c33`, `c35`, `c55`
- `AcousticIsoPolicy` (`acoustic_iso`): scalar pressure update with `kappa`, `slowness`

The shared interior, free-surface, CFSPML, and source kernels are templated
on the medium policy so the time-loop code exists once and has no runtime
virtual dispatch.

## Floating-point precision

The time-stepping path, wavefield storage, snapshots, station/line traces,
source wavelets, and station strain conversion use FP32 (`float` /
`torch.float32`) arithmetic. Geometry and metric setup, media
conversion/discretization, GMB fitting, and PML/ABLEXP profile initialization
compute analytic intermediate quantities in double precision before storing
their results as FP32 coefficients; those setup routines do not execute
inside the time loop. This distinction is intentional and keeps setup
expressions close to their mathematical definitions while preserving an FP32
stepping path. Station strain in Python follows the same FP32 formula/order
as the C++ snapshot strain conversion.

## Time stepping

Time integration uses a four-stage Runge-Kutta scheme with the coefficients

```
a = (0.5, 0.5, 1.0),    b = (1/6, 1/3, 1/3, 1/6)
```

and stage times `(0, 0.5, 0.5, 1) * dt`. The MacCormack forward/backward
pairing alternates the sign of the one-sided difference operators across
stages and pairs (`num_of_pairs = 4`). Each RK stage computes the
velocity-stress right-hand side, updates the intermediate level, and the
end-of-step level is formed from the weighted combination of stage rates.
Receiver, line, and snapshot samples are recorded after the complete step
and boundary damping, so no `t = 0` state is written.

## Stability and time-step selection

With `check_stability = 1`, the code estimates the maximum stable time step
from the local maximum wave speed (`Vp`) and the smallest grid spacing
measured along the two curvilinear coordinate directions, using a CFL
factor of `1.3`:

```
dt_max = CFL * d_min / Vp
```

If `time.dt` is omitted, the solver chooses `dt` from the first three
significant digits of `dt_max` and derives the number of steps from
`time.duration`; `time.check_stability` must be true in this mode. If
`time.dt` is positive, it must not exceed `dt_max`; otherwise the run stops
with an error. For anisotropic media, `dt` estimation is not implemented, so
an explicit positive `time.dt` is required.

## Absorbing boundaries

### CFSPML

Each side can be configured independently as `cfspml`:

```json
"boundaries": {
  "x_left": {
    "type": "cfspml",
    "number_of_layers": 10,
    "alpha_max": 3.14,
    "beta_max": 2.0,
    "ref_vel": 5000.0
  }
}
```

Parameters:

- `number_of_layers`: thickness of the absorbing layer in grid cells. A
  typical value is 8-20 layers; the layer width should be several times the
  dominant wavelength.
- `ref_vel`: reference velocity used to scale the damping profile. It should
  approximate the fastest wave speed near that boundary.
- `beta_max`: damping profile coefficient; `2.0` is the usual starting value
  for a quadratic profile.
- `alpha_max`: frequency-shift coefficient; `3.14` (pi) is a common default.

The reflection coefficient is computed from the number of layers using the
standard polynomial profile; the damping coefficient `D`, frequency shift
`A`, and scaling `B` are evaluated at initialization and normalized by the
local geometric length. `D` increases with the profile power while `A`
decreases toward the inner boundary.

### ABLEXP

`ablexp` is a simple exponential damping sponge controlled by
`number_of_layers` and `ref_vel`. It is cheaper than CFSPML and is useful as
a quick absorbing layer, but CFSPML generally gives lower reflections. The
damping mask is applied to the end-of-step wavefield.

### Free surface

`boundaries.z_top` may be configured as `{"type": "free"}`. The free surface is
implemented by mirroring/zeroing the normal pressure component for acoustic
media and by solving the 2x2 face-velocity matrix for elastic media. For
elastic isotropic media, the local stiffness at the surface is also
evaluated at station locations to output `Exx/Ezz/Exz` strain traces.

## Adding a new medium

The time loop is templated on a compile-time policy and does not need to be
modified when a medium is added:

1. Add the medium identity in `src_cpp/include/cgfd2d/medium_types.hpp`
   and its accepted name/code in `cgfd2d/config/schema.py`.
2. If the medium uses new stiffness fields, add storage to `Medium`
   (`src_cpp/include/cgfd2d/medium.hpp`), populate them in
   `src_cpp/medium/`, and expose pointers through `PolicyPoint` in
   `src_cpp/solver/run_context.hpp`.
3. Define one policy struct in `src_cpp/solver/media_policy.hpp` providing
   `stress_rates`, `directional_stress_rates`, `free_surface_matrix`,
   `source_force`, `source_moment`, and the component/trait methods (or the
   acoustic update methods for a scalar medium).
4. Register the policy once in `CG_MEDIUM_POLICY_LIST(X)`, for example
   `X(Orthorhombic, OrthorhombicPolicy)`.
5. Add pointwise constitutive and degenerate-limit tests to
   `tests/test_media_policy_consistency.py` and, if needed, update the
   configuration/input parser.

The complete configuration reference is in
[`docs/configuration.md`](configuration.md).


## Parallel execution (MPI)

Serial execution without `mpirun` is the default and initializes no MPI.
With `mpirun -np N python3 -m cgfd2d config.json`, each process runs
single-threaded on a 2D Cartesian process grid of `npx x npz = N` processes.
The factorization is chosen among valid decompositions to minimize the halo
seam length `(npx-1)*nk + (npz-1)*ni` (ties prefer a more square process
grid).

Each axis is partitioned by the reference `gd_info_set` rule: the effective
count `total + pml_low + pml_high` is divided by the process count, the
remainder goes to lower process coordinates, physical boundary processes
subtract their PML layers, and every local block must have at least
`2*nghosts = 6` points and at least its PML layer count. The local solver
arrays are sized `(local_ni + 6) x (local_nk + 6)`, with 3 ghost layers on
each side. Physical outer sides use geometric symmetry; split-side ghosts
hold neighbor values.

Preparation and localization are local:

- Grid coordinates, metric terms, and media are generated/read and evaluated
  only on the local block (with a temporary padded margin for metric
  stencils and metric-split ghosts); the temporary padded coordinates are
  released before time stepping.
- If source/station input uses physical coordinates with
  `depth_from_surface: true`, rank 0 converts depth to absolute z using only
  the top surface row and broadcasts the converted coordinates; all ranks
  rebuild the input records as absolute physical coordinates without depth.
  The same conversion is available offline as `cgfd2d.prepare_depth`, which
  needs only the grid description and the source/station JSON files.
  Absolute-coordinate points are located with `coord_to_local_index` on each
  local block and claimed only once. Station claiming resolves the containing
  cell's lower-left node by shifting a negative fractional offset and claims
  the station when that lower-left node is inside the local interior; source
  claiming (`localize_sources_local`) uses the same containing-cell
  lower-left rule based on the sign of the fractional nearest-node offset.
  Full/serial grids keep the legacy nearest-node-interior rule. Grid-index
  input supports absolute indices only; index+depth is rejected.
- Boundary profiles (CFSPML/ABLEXP) use geometry sums reduced across the
  global physical boundary extent, so curvilinear boundary coefficients match
  serial. Only physical boundary processes enable those sides; only top-row
  processes enable the free surface.

Time stepping is orchestrated in Python (`cgfd2d/solver/runner.py`) while the
C++ `Simulation` object owns the wavefield arrays and exposes non-looping
operators.  The operator call order is part of the interface contract:

1. Python `HaloExchange.begin()` posts x-face receives with `mpi4py` before
   the stage kernel;
2. `onestage(it, istage)` computes the right-hand side;
3. `rk_combine(coef_a, coef_b, stage_kind)` updates intermediate/end levels
   and PML auxiliary levels (`stage_kind`: 0=first, 1=middle, 2=final);
4. Python `HaloExchange.send(stage_kind)` packs x slabs with C++
   `halo_pack_x` and posts `mpi4py` sends (the final stage calls
   `apply_ablexp()` before this send);
5. Python `HaloExchange.finish(stage_kind)` waits/unpacks x faces with C++
   `halo_unpack_x`, then packs, exchanges, and unpacks z faces through
   `halo_pack_z` / `halo_unpack_z`;
6. after the last RK stage: `sample_step(it)`, `zero_edge()`,
   `rotate_levels()`; `finish_chunk()` gathers and returns the output chunk.

`run_rk_stage` / `run_time_step` in `runner.py` are the reference Python
helpers implementing this order; `Simulation.run_chunk(n)` is the optional
batch wrapper using the same operators for serial grids.  Under MPI both
`--mode stepped` and `--mode batch` use the Python loop with
`HaloExchange`; all paths produce bitwise identical outputs.

Time stepping exchanges all wavefield components after each RK stage using
nonblocking `mpi4py` calls; the C++ extension has no MPI dependency and only
packs/unpacks preallocated Python/torch buffers. The x-face exchange is
registered before the stage kernel and full z rows are sent after the
wavefield update; end-level/PML work runs while x messages are in flight,
then `Request.Waitall` + x-ghost unpacking completes the x phase. The z-face
exchange follows sequentially: full x columns are packed (including the
just-updated x ghost columns), exchanged, and unpacked into the z ghost
rows. This sequential order populates all four diagonal corner ghost blocks,
which are read by bilinear station interpolation for stations in an interior
process corner cell; finite-difference operators themselves are axis-aligned
and do not use corner ghosts. PML auxiliary arrays remain local because they
depend only on local point updates. The final-level exchange is posted after
ABLEXP damping and overlapped with the final PML update.

Stations, receiver lines, and snapshots are sampled on local owned
blocks/points. Receiver stiffness and line coordinates are combined across
ranks with an `mpi4py` allgather; each output chunk is gathered to rank 0
with `mpi4py`, using buffer-based `Gatherv` for snapshot fields so large
grids avoid Python pickling overhead. Rank 0 writes output files identical
in format and content to serial runs. Interpolation weights are computed
directly from the cell-local fractional sample offsets
(`frac_i/frac_k = sample_index / 100`) rather than by subtracting large
absolute grid indices, so the weights are independent of the local block
origin. With identical point-update arithmetic on every local block, all
multi-process output files are bitwise identical to serial outputs, including
station interpolation weights. Exported coordinates,
metrics, and media are gathered to rank 0 with `_gather_blocks` only for
writing files in serial format; this is an output-only exception to local
storage, uses temporary full arrays on rank 0 (approximately
`4 * nfields * global_ni * global_nk` bytes plus staged blocks), and is never
used by computation. The stability timestep
is reduced as the minimum local `dtmax` over all processes (equivalently the
worst local stability check); only rank 0 prints progress logs. The C++
extension has no MPI dependency and registers no MPI communicator; Python
passes only grid/partition metadata to `Simulation(inputs, medium, params)`.

## Python/C++ data exchange

Prepared solver inputs live in `cgfd2d/solver/inputs.py` (`SolverInputs`):
torch tensors (`x`, `z`, `jac`, `xi_x`, `xi_z`, `zeta_x`, `zeta_z`) covering
the full grid in serial or the local block (including ghosts) under MPI,
finite-difference tables (`cgfd2d/fd.py`), source injection arrays
(`cgfd2d/source.py`, built from wavelets/localization in Python), and MPI
partition/layout metadata. C++ borrows pointers to these buffers through
pybind11's array interface without copying; all arrays must be CPU,
contiguous, float32 (or int32 for index tables). The C++ module exposes
`build_medium`, `Medium.export`, `Medium.estimate_dtmax`,
`Simulation(inputs, medium, params)`, its stepping operators
(`onestage`, `rk_combine`, `apply_ablexp`, `zero_edge`, `rotate_levels`,
`sample_step`, `finish_chunk`), the halo accessors (`halo_plan`,
`halo_pack_x/unpack_x/pack_z/unpack_z`), `Simulation.run_chunk` (serial
batch wrapper), and `metadata`,
plus `Medium.raw_component/set_gmb_coeffs/nmaxwell` for Python GMB setup and
the test-only helpers `_debug_wavefield`, `_policy_rates`, and `_media_tables`. `_policy_rates` exists only for
`tests/test_media_policy_consistency.py`: keeping it in the production
extension lets the tests call the compiled policy formulas directly instead
of duplicating them in Python. `_media_tables` exists only for
`tests/test_media_io.py`, which checks the C++ media type codes and field
lists against the metadata used by the standalone converter. Neither helper
is used by the simulation or CLI or is part of the user-facing simulation
interface.

Grid-media `.md2grd` text reading, format checking and FP32 x-range selection
are implemented in Python (`cgfd2d/io/media.py`), as is imported medium
NetCDF reading (`cgfd2d/io/netcdf.py`, including MPI local slicing and
physical ghost symmetry).  Boundary coefficients (CFSPML profiles, ABLEXP
masks, free-surface matrices) are computed once in `cgfd2d/boundary.py`
(using torch and mpi4py geometry reductions), and GMB viscoelastic
coefficients are computed once in `cgfd2d/gmb.py`.  The C++ side keeps the
medium container and the per-point grid evaluation (`loc`), harmonic/
arithmetic cell averaging (`har`/`ari`), parameter-to-stiffness conversion,
and all time-step kernels; `har`/`ari` subdivide cells crossing an interface
between the repeated-elevation boundary rows into 81 subpoints and average
the non-interface values. The `tti` equivalent method was removed; TTI media
types remain supported as parameter formats. Layer descriptions are converted
externally to `.md2grd` by `cgfd2d/prepare_medium.py`.
