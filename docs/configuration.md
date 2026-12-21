# Configuration Reference

The solver is normally run as:

```bash
python3 -m cgfd2d path/to/config.json [--quiet]
```

The JSON configuration contains all model, grid, boundary, medium, source,
station, receiver-line, snapshot, and output settings. Any object key starting
with `#` is treated as a comment and ignored recursively (for example
`"#time_window_length": 0.2`). Grid indices in CPU configurations are
**0-based** unless stated otherwise.

## Required top-level keys

| Key | Type | Description |
|---|---|---|
| `number_of_total_grid_points_x` | int | Physical grid points in x, `ni` (required). |
| `number_of_total_grid_points_z` | int | Physical grid points in z, `nk` (required). |

## Time parameters

| Key | Type | Default | Description |
|---|---|---|---|
| `size_of_time_step` | float (s) | `-1.0` | Time step `dt`. If `< 0` and `check_stability=1`, `dt` is estimated from the grid/media stability limit and rounded to three significant digits. |
| `number_of_time_steps` | int | `-1` | Number of time steps. The solver samples `nt_total = number_of_time_steps + 1` states. If `< 0` and `size_of_time_step > 0`, it is derived from `time_window_length / dt` rounded to nearest integer. |
| `time_window_length` | float (s) | `-1.0` | Time window. Used to derive `number_of_time_steps` when omitted, or to derive `dt` when `size_of_time_step < 0`. If omitted with negative values, one of `size_of_time_step` or `time_window_length` must be positive. |
| `time_start` | float (s) | `0.0` | Initial time `t0`. |
| `check_stability` | int (`0`/`1`) | `1` | If `1`, estimates the maximum stable `dt` from the grid and media and validates `dt <= dtmax`. Set to `0` when using fixed `dt` with media that do not support the estimate. |

When `size_of_time_step > 0` and `number_of_time_steps >= 0`,
`time_window_length` is normalized to `size_of_time_step * number_of_time_steps`.

## Boundary conditions

The four boundary blocks are `boundary_x_left`, `boundary_x_right`,
`boundary_z_bottom`, and `boundary_z_top`. Each block is an object selecting
one of the following:

- **CFSPML**:

  ```json
  "cfspml": {
    "number_of_layers": 10,
    "alpha_max": 3.14,
    "beta_max": 2.0,
    "ref_vel": 5000.0
  }
  ```

  `number_of_layers`: PML thickness in grid points; `alpha_max`,
  `beta_max`: damping coefficients; `ref_vel`: reference velocity (m/s).

- **ABLEXP**:

  ```json
  "ablexp": {
    "number_of_layers": 8,
    "ref_vel": 5000.0
  }
  ```

  `number_of_layers`: absorbing-layer thickness in grid points;
  `ref_vel`: reference velocity (m/s).

- **Free surface** (only valid for `boundary_z_top`):

  ```json
  "boundary_z_top": {"free": "timg"}
  ```

  Any other side using `free` raises an error. Sides not configured in the
  JSON default to no boundary condition; typical examples set CFSPML or
  ABLEXP on x-left, x-right, and z-bottom, and `free` on z-top.

## Grid generation and metric

`grid_generation_method` is required and must contain either `cartesian` or
`import`.

### Cartesian grid

```json
"grid_generation_method": {
  "cartesian": {
    "origin": [0.0, -400.0],
    "inteval": [10.0, 10.0]
  }
}
```

| Key | Description |
|---|---|
| `origin` | `[x0, z0]` physical origin (m). |
| `inteval` | `[dx, dz]` grid spacing (m). The alias `interval` is also accepted. |

### Imported grid

```json
"grid_generation_method": {"import": "path/to/grid_dir"}
```

`grid_dir` must contain `coord_px0_pz0.nc` with variables `x` and `z` of
shape `(nk, ni)` (rows = z/k, columns = x/i), matching the physical grid
dimensions. 
| Key | Type | Default | Description |
|---|---|---|---|
| `is_export_grid` | int (`0`/`1`) | `1` | Write `coord_px0_pz0.nc` into `grid_export_dir`. |
| `grid_export_dir` | string | `""` | Directory for exported coordinate and metric files. |

`metric_calculation_method` selects metric computation or import:

- `{"calculate": 1}` (default): computes curvilinear metric terms from the
  grid coordinates.
- `{"import": "path/to/metric_dir"}`: reads `metric_px0_pz0.nc` with
  variables `jac`, `xi_x`, `xi_z`, `zeta_x`, `zeta_z` of shape `(nk, ni)`.

| Key | Type | Default | Description |
|---|---|---|---|
| `is_export_metric` | int (`0`/`1`) | `1` | Write `metric_px0_pz0.nc` into `grid_export_dir`. |

## Medium

The `medium` object selects the material type and how it is supplied:

```json
"medium": {
  "type": "elastic_vti",
  "input_way": "infile_layer",
  "infile_layer": "path/to/model.md2lay",
  "equivalent_medium_method": "har"
}
```

### Medium coefficient storage

The C++ `Medium` object keeps physical density in `Medium::density` and the
derived `1/rho` field in `Medium::slowness`. Before each time-stepping run,
`Medium::prepare_for_time_stepping()` rebuilds `slowness` from `density`
without mutating the physical density; the velocity update kernels read
`Medium::slowness`. The Python property name and exported medium component
remain `rho` (physical density).

### `medium.type`

| Value | Meaning |
|---|---|
| `acoustic_iso` | Acoustic isotropic: components `Vx, Vz, P`; material `rho`, `kappa` (or `rho`, `vp` for layer/grid). |
| `elastic_iso` | Elastic isotropic: components `Vx, Vz, Txx, Tzz, Txz`; `rho`, `lambda`, `mu` (or `rho`, `vp`, `vs`). |
| `elastic_vti` | Elastic vertical transverse isotropy; `rho`, `c11`, `c13`, `c33`, `c55` or VTI parameter formats. |
| `elastic_aniso` | Elastic anisotropic (including TTI); `rho`, `c11`, `c13`, `c15`, `c33`, `c35`, `c55` or TTI input formats. |
| `elastic_viscoelastic_iso` (alias `viscoelastic_iso`) | Elastic isotropic with attenuation; requires `visco_config`. |

### `medium.input_way`

| Value | Required keys | Description |
|---|---|---|
| `code` | none (optional `code` text) | Generate a built-in test medium from code. |
| `import` | `import`: directory | Read discrete components from `media_px0_pz0.nc` in the directory. Components depend on `medium.type`; each array has shape `(nk, ni)`. |
| `infile_layer` | `infile_layer`: file path | Read an ASCII layer media file (`.md2lay`). |
| `infile_grid` | `infile_grid`: file path | Read an ASCII grid media file (`.md2grd`). |

`input_way` defaults to `""` and must be one of the four values above.

### Equivalent-medium method

For `infile_layer` and `infile_grid`, `equivalent_medium_method` must be one
of `loc`, `har`, `ari`, or `tti` (default `loc`):

- `loc`: local value at each grid point.
- `har`: harmonic averaging across layer/grid interfaces.
- `ari`: arithmetic averaging across layer/grid interfaces.
- `tti`: TTI/equivalent rotation for supported anisotropic inputs.

Not every method/input combination is supported for every medium type; the
solver raises a clear error for unsupported combinations.

### Export

| Key | Type | Default | Description |
|---|---|---|---|
| `is_export_media` | int (`0`/`1`) | `1` | Write `media_px0_pz0.nc` into `media_export_dir`. |
| `media_export_dir` | string | `""` | Directory for exported media components. |

### Viscoelasticity

When `medium.type` is `elastic_viscoelastic_iso` / `viscoelastic_iso`, add:

```json
"visco_config": {
  "visco_type": "gmb",
  "Qs_freq": 1.0,
  "number_of_maxwell": 2,
  "refer_freq": 5.0,
  "min_freq": 1.0,
  "max_freq": 15.0
}
```

| Key | Description |
|---|---|
| `visco_type` (alias `type`) | `gmb` (generalized Maxwell body) or `graves_Qs`. Required for viscoelastic media. |
| `Qs_freq` | Reference frequency for Qs. |
| `number_of_maxwell` | Number of Maxwell mechanisms for GMB. |
| `refer_freq`, `min_freq`, `max_freq` | GMB fitting frequency range. |

## Source

| Key | Type | Description |
|---|---|---|
| `in_source_file` | string | Required path to the `.src` source file. |
| `is_export_source`, `source_export_dir`, `check_nan_every_nummber_of_steps`, `output_all` | various | Recognized for input-file compatibility but not used by the CPU solver. |

### Source file (`.src`) format

Lines starting with `#` or blank lines are skipped. The file contains:

1. Event name (one token on a line).
2. Number of sources.
3. Source-time-function mode:
   - `0 <stf_length>` for an analytic wavelet; or
   - `1 <stf_dt> <stf_nt>` for a discrete time function.
4. Component/mechanism flags: `cmp_type mechanism_type`, where
   `cmp_type=1` is force, `2` is moment, `3` is force+moment.
5. Coordinate/depth flags: `is_coord is_depth`.
6. For each source:
   - `x z` position;
   - analytic mode: `<tstart> <wavelet_name> <coefs...>` then
     `Fx Fz` (force), `Mxx Mzz Mxz` (moment), or all five (force+moment);
     supported wavelets include `ricker`, `ricker_deriv`, `gauss`,
     `gauss_deriv`;
   - discrete mode: `<tstart>` followed by `stf_nt` lines of force/moment
     samples (`f1 f3` or `m11 m33 m13` or all five depending on
     `cmp_type`).

## Stations, receiver lines, and snapshots

| Key | Type | Description |
|---|---|---|
| `in_station_file` | string | Optional path to a station list. |
| `receiver_line` | list | Receiver-line definitions (see below). |
| `snapshot` | list | Snapshot definitions (see below). |

### Station list

First non-comment line: number of stations. Each station line contains:

```text
name is_coord is_depth x z
```

`is_coord=1` means `x,z` are physical coordinates; `is_depth=1` means `z` is
positive depth below the top surface. `is_coord=0` means local grid indices.

### Receiver lines

Each item of `receiver_line`:

```json
{
  "name": "line_x_1",
  "grid_index_start": [10, 30],
  "grid_index_incre": [10, 0],
  "grid_index_count": 5
}
```

`grid_index_start` is `[start_i, start_k]` in 0-based physical grid indices
(CPU convention); `grid_index_incre` is `[inc_i, inc_k]`; `grid_index_count`
is the number of receivers. A line is recorded only for points inside the
physical grid.

### Snapshots

Each item of `snapshot`:

```json
{
  "name": "volume",
  "grid_index_start": [0, 0],
  "grid_index_count": [61, 41],
  "grid_index_incre": [1, 1],
  "time_index_start": 0,
  "time_index_incre": 25,
  "save_velocity": 1,
  "save_stress": 1,
  "save_strain": 0
}
```

| Key | Description |
|---|---|
| `name` | Output file base name (`<name>.nc`). |
| `grid_index_start` | `[start_i, start_k]` in 0-based physical grid indices. |
| `grid_index_count` | `[count_i, count_k]` sampled grid points. |
| `grid_index_incre` | `[inc_i, inc_k]` grid stride. |
| `time_index_start` | First time-loop index to save (0-based). |
| `time_index_incre` | Time-loop interval between saved frames. |
| `save_velocity` | `1` to save `Vx`, `Vz`. |
| `save_stress` | `1` to save stress components (`Tii` for acoustic; `Txx`, `Tzz`, `Txz` for elastic). |
| `save_strain` | `1` to save elastic-isotropic snapshot strain (`Exx`, `Ezz`, `Exz`); acoustic `Eii` is created but not populated. |

## Output directory and files

| Key | Type | Description |
|---|---|---|
| `output_dir` | string | Directory for snapshots and station/line SAC files; created if needed. |

The solver writes:

- `<output_dir>/<snapshot.name>.nc`: NetCDF3 classic with dimensions
  `(time, k, i)`, variable `time` (actual saved times, starting at `dt`), and
  the requested velocity/stress/strain variables.
- `<output_dir>/<evt>.<station>.<component>.sac`: station traces; for
  elastic isotropic stations, strain traces `Exx/Ezz/Exz` are also written.
- `<output_dir>/<evt>.<line>.no<seq>.<component>.sac`: receiver-line traces.
- `coord_px0_pz0.nc`, `metric_px0_pz0.nc`, `media_px0_pz0.nc` in the
  corresponding export directories when export flags are enabled.

Output convention: the solver samples after each RK step and boundary damping.
No `t=0` state is saved. SAC traces contain `nt_total = number_of_time_steps
+ 1` samples corresponding to states after time steps `1..nt_total`; sample
index 0 is the state after the first time step. SAC headers use
`delta=dt`, `b=0`, `e=delta*(npts-1)`.

## Input file formats

### Layer media (`.md2lay`)

Text tokens (comment/blank lines skipped):

1. `media_type` (e.g. `acoustic_isotropic`, `elastic_isotropic`,
   `elastic_vti_thomsen`, `elastic_vti_prem`, `elastic_vti_cij`,
   `elastic_tti_thomsen`, `elastic_tti_bond`, `elastic_aniso_cij`).
2. Number of interfaces `NI`.
3. For each interface: `npoint`, then `npoint` rows containing
   `x elevation prop prop_grad prop_pow ...` for each base property of that
   media type (for example `rho` and `vp` for acoustic).

### Grid media (`.md2grd`)

1. `media_type`.
2. Number of layers `NL`.
3. `NGz` for each layer (`NL` integers).
4. `NX MINX DX`.
5. For each layer and each of `NX` x positions: rows of
   `elevation prop ...` with fields for the selected media type.

### NetCDF inputs

- `coord_px0_pz0.nc`: variables `x`, `z`, dimensions `(k, i)` with
  `count_of_physical_points = [ni, nk]`.
- `metric_px0_pz0.nc`: `jac`, `xi_x`, `xi_z`, `zeta_x`, `zeta_z`.
- `media_px0_pz0.nc`: component variables for the selected media type:
  - acoustic: `rho`, `kappa` (or layer/grid `rho`, `vp`);
  - elastic isotropic: `rho`, `lambda`, `mu` (or layer/grid `rho`, `vp`,
    `vs`);
  - VTI: `rho`, `c11`, `c13`, `c33`, `c55` (or format-specific fields);
  - anisotropic: `rho`, `c11`, `c13`, `c15`, `c33`, `c35`, `c55` (or
    format-specific fields);
  - viscoelastic GMB import: `rho`, `lambda`, `mu`, `Qp`, `Qs`, `Ylam1`,
    `Ymu1`, ... for each Maxwell mechanism.

## Common configuration variations

The example `example/elastic_iso_cfspml_code_analytic/config.json` can be
adapted to all supported media, boundary, source, media-input, and
equivalent-medium choices by editing the corresponding blocks. Allowed
values and writing forms are listed below.

### Boundary choices

CFSPML on x-left, x-right, and z-bottom with free top (as in the example):

```json
"boundary_x_left":   {"cfspml": {"number_of_layers": 10, "alpha_max": 3.14, "beta_max": 2.0, "ref_vel": 5000.0}},
"boundary_x_right":  {"cfspml": {"number_of_layers": 10, "alpha_max": 3.14, "beta_max": 2.0, "ref_vel": 5000.0}},
"boundary_z_bottom": {"cfspml": {"number_of_layers": 10, "alpha_max": 3.14, "beta_max": 2.0, "ref_vel": 5000.0}},
"boundary_z_top":    {"free": "timg"}
```

ABLEXP instead (replace the CFSPML blocks):

```json
"boundary_x_left":   {"ablexp": {"number_of_layers": 8, "ref_vel": 5000.0}},
"boundary_x_right":  {"ablexp": {"number_of_layers": 8, "ref_vel": 5000.0}},
"boundary_z_bottom": {"ablexp": {"number_of_layers": 8, "ref_vel": 5000.0}},
"boundary_z_top":    {"free": "timg"}
```

Use `{}` for an open/no-condition side; `free` is only valid on
`boundary_z_top`.

### Medium type and input method

Code-generated media:

```json
"medium": {"type": "elastic_iso", "input_way": "code"}
"medium": {"type": "acoustic_iso", "input_way": "code"}
"medium": {"type": "elastic_vti", "input_way": "code"}
"medium": {"type": "elastic_aniso", "input_way": "code"}
"medium": {"type": "elastic_viscoelastic_iso", "input_way": "code"}
```

Viscoelastic media also require a `visco_config` block:

```json
"visco_config": {
  "visco_type": "gmb",
  "Qs_freq": 1.0,
  "number_of_maxwell": 2,
  "refer_freq": 5.0,
  "min_freq": 1.0,
  "max_freq": 15.0
}
```

or `{"visco_type": "graves_Qs", "Qs_freq": 1.0}`.

Imported NetCDF media (`media_px0_pz0.nc` in `medium.import`):

```json
"medium": {
  "type": "elastic_vti",
  "input_way": "import",
  "import": "path/to/import_media_dir"
}
```

Layer file (`.md2lay`) with an equivalent-medium method:

```json
"medium": {
  "type": "elastic_vti",
  "input_way": "infile_layer",
  "infile_layer": "path/to/model.md2lay",
  "equivalent_medium_method": "har"
}
```

Grid file (`.md2grd`) with an equivalent-medium method:

```json
"medium": {
  "type": "elastic_aniso",
  "input_way": "infile_grid",
  "infile_grid": "path/to/model.md2grd",
  "equivalent_medium_method": "ari"
}
```

Allowed `equivalent_medium_method` values are `loc`, `har`, `ari`, and `tti`
(where supported by the selected medium/input format).

### Grid and metric choices

Cartesian grid:

```json
"grid_generation_method": {
  "cartesian": {"origin": [0.0, -400.0], "inteval": [10.0, 10.0]}
}
```

Imported curvilinear grid:

```json
"grid_generation_method": {"import": "example/my_model/inputs/grid"}
```

Metric calculation or import:

```json
"metric_calculation_method": {"calculate": 1}
"metric_calculation_method": {"import": "path/to/metric_dir"}
```

### Source choices

Analytic moment source (`source.src`):

```text
event_example
1
0 1.2
2 0
1 0
300 -100
0.0 ricker 5 0.08 0 0 0 0 0 0 0 0
1e10 1e10 0
```

Analytic force source:

```text
event_force
1
0 1.2
1 0
1 0
300 -100
0.0 ricker 5 0.08 0 0 0 0 0 0 0 0
1e10 0.5e10
```

Discrete moment source (`1 0.002 31` means `stf_given=1`, `stf_dt=0.002`,
`stf_nt=31`; the following 31 lines contain `m11 m33 m13`):

```text
event_discrete
1
1 0.002 31
2 0
1 0
300 -100
0.0
1.0e8 1.0e8 0.0
...
```

### Stations, receiver lines, and snapshots

Station list (`in_station_file`) uses `name is_coord is_depth x z`; set
`is_coord=1, is_depth=0` for physical `x,z`, or `is_coord=0` for grid
indices. Receiver lines use 0-based physical grid indices:

```json
"receiver_line": [
  {"name": "line_x_1", "grid_index_start": [10, 30],
   "grid_index_incre": [10, 0], "grid_index_count": 5}
]
```

Snapshots specify the saved grid window, frame interval, and fields:

```json
"snapshot": [
  {"name": "volume", "grid_index_start": [0, 0],
   "grid_index_count": [61, 41], "grid_index_incre": [1, 1],
   "time_index_start": 0, "time_index_incre": 25,
   "save_velocity": 1, "save_stress": 1, "save_strain": 0}
]
```

`save_velocity` writes `Vx,Vz`; `save_stress` writes `Tii` for acoustic or
`Txx,Tzz,Txz` for elastic; `save_strain` is supported for elastic isotropic
snapshots (`Exx,Ezz,Exz`).

## How to add a new medium

The time loop and boundary code are templated on a compile-time media
policy. Adding a new elastic medium (for example, an orthorhombic medium using
the existing `c11,c13,c15,c33,c35,c55` stiffness components) does **not**
require editing `kernels.cpp`, `simulation.cpp`, or `boundary.cpp`:

1. **Add the medium identity**: add the enum value in
   `src_cpp/include/cgfd2d/medium_types.hpp` and add its accepted name/code to
   `cgfd2d/config/schema.py` (`MEDIUM_KINDS`). If the medium needs new
   stiffness fields, add storage in `Medium` (`medium.hpp`) and populate them
   in the medium input/discretization code under `src_cpp/medium/`; add the
   corresponding pointer fields to `PolicyPoint`/`RunContext`
   (`src_cpp/solver/run_context.hpp`).
2. **Define one policy in `src_cpp/solver/media_policy.hpp`**: implement the
   static compile-time methods required by the shared kernels:
   - `stress_rates(mat, iptr, xix, xiz, ztx, ztz, DxVx, DzVx, DxVz, DzVz, hTxx, hTzz, hTxz)` — full constitutive stress-rate formula;
   - `directional_stress_rates(mat, iptr, m1, m2, D1Vx, D1Vz, hTxx, hTzz, hTxz)` — the same relation for x/z PML directions;
   - `free_surface_matrix(md, iptr, e11, e12, e21, e22, A, B, sign, store_A)` — free-surface 2x2 face-velocity matrix;
   - `source_force`, `source_moment`, `ncmp`, `component_names`,
     `snapshot_strain_supported`, `receiver_stiffness`.
   A scalar acoustic-like medium instead provides `kIsAcoustic = true` and
   the acoustic update methods (`acoustic_update`,
   `acoustic_directional`, `acoustic_free_surface_pressure`,
   `source_force`, `source_moment`, `ncmp`, `component_names`).
3. **Register once**: add one entry to `CG_MEDIUM_POLICY_LIST(X)` in
   `media_policy.hpp`, for example
   `X(Orthorhombic, OrthorhombicPolicy)`. The policy visitor and all
   templated interior/free-surface/CFSPML kernels then instantiate the new
   medium automatically.
4. **Add a configuration/input path if needed**: map the new
   `MediumKind`/file format in the Python config/media parser and, when
   applicable, add a media discretization/import branch under
   `src_cpp/medium/`. No changes are required in the solver kernels or
   boundary code.

For verification, add pointwise cases to
`tests/test_media_policy_consistency.py` and include the new medium in the
parameterized medium x boundary x source matrix; degenerate limits (for
example, setting anisotropy terms to the isotropic values) should match the
corresponding lower-symmetry medium.
