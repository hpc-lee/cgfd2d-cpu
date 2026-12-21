# Configuration Reference

`cgfd2d` is configured with a single standard JSON file. The file has the
following top-level sections:

```text
grid            required  grid size and coordinate source
metric          required  metric calculation or import
time            required  time step and duration
boundaries      required  boundary treatment for the four sides
medium          required  material type and input method
source          required  source input file
stations        optional  station JSON file
receiver_lines  optional  receiver-line sample definitions
snapshots       optional  snapshot output definitions
output          required  output directory and export switches
```

Unknown keys produce a warning listing the recognized keys for that object.
JSON comments are not supported; keep configuration files valid JSON.

## `grid`

| Key | Type | Description |
|---|---|---|
| `shape` | `[int, int]` | Physical interior grid points `[ni, nk]`, both `> 0` (ghost points are added internally). |
| `type` | string | `"cartesian"` or `"import"`. |

For `"cartesian"`:

| Key | Type | Description |
|---|---|---|
| `origin` | `[float, float]` | Physical coordinates of the first interior point `[x0, z0]` (m), default `[0, 0]`. |
| `spacing` | `[float, float]` | Grid spacing `[dx, dz]` (m), both `> 0`. |

For `"import"`:

| Key | Type | Description |
|---|---|---|
| `directory` | string | Directory containing `coord_px0_pz0.nc` with variables `x`, `z` of shape `(nk, ni)`. |

## `metric`

| Key | Type | Description |
|---|---|---|
| `type` | string | `"calculate"` or `"import"`. |
| `directory` | string | Required for `"import"`: directory containing `metric_px0_pz0.nc` with `jac`, `xi_x`, `xi_z`, `zeta_x`, `zeta_z`. |

## `time`

| Key | Type | Description |
|---|---|---|
| `dt` | float or omitted/null | Time step (s). If positive, it must not exceed the stability estimate when `check_stability` is true. If omitted or `null`, `dt` is estimated from stability and rounded to three significant digits. |
| `steps` | int | Number of time steps. Specify either `steps` or `duration` when `dt` is given. |
| `duration` | float | Physical duration (s). If `steps` is omitted, `steps = round(duration / dt)` when `dt` is given; required when `dt` is omitted. |
| `start` | float | Start time `t0` (s), default `0.0`, must be `>= 0`. |
| `check_stability` | bool | Default `true`. Enables the CFL stability estimate; required to be `true` when `dt` is omitted. |

The solver runs exactly `steps` time steps and writes one post-step sample
per step, starting at `t0 + dt` and ending at `t0 + steps * dt`. When `dt` is
omitted, the solver chooses `dt` from the stability limit and sets
`steps = round(duration / dt)`.

## `boundaries`

`boundaries` has four side entries: `x_left`, `x_right`, `z_bottom`, and
`z_top`. A missing side defaults to `{"type": "none"}`. Each side has a
`type` of:

- `"none"`: no boundary condition;
- `"cfspml"`: complex-frequency-shift PML;
- `"ablexp"`: exponential absorbing layer;
- `"free"`: free surface, valid only on `z_top`.

Fields for `cfspml`:

| Key | Type | Description |
|---|---|---|
| `number_of_layers` | int | PML thickness in grid cells, `> 0`. |
| `alpha_max` | float | Frequency-shift coefficient, `>= 0`. |
| `beta_max` | float | Damping profile exponent/coefficient, `> 0`. |
| `ref_vel` | float | Reference wave speed (m/s), `> 0`. |

Fields for `ablexp`:

| Key | Type | Description |
|---|---|---|
| `number_of_layers` | int | Layer thickness in grid cells, `> 0`. |
| `ref_vel` | float | Reference wave speed (m/s), `> 0`. |

`free` and `none` take only the `type` field.

## `medium`

| Key | Type | Description |
|---|---|---|
| `type` | string | `acoustic_iso`, `elastic_iso`, `elastic_vti`, `elastic_aniso`, or `viscoelastic_iso`. |
| `input` | string | `code`, `import`, `layer`, or `grid`. |

Input-specific fields:

- `input: "code"` uses the built-in synthetic medium definitions.
- `input: "import"` requires `directory` containing `media_px0_pz0.nc`.
- `input: "layer"` requires `layer_file` (a `.md2lay` file) and accepts
  optional `equivalent_method` (default `"loc"`).
- `input: "grid"` requires `grid_file` (a `.md2grd` file) and accepts
  optional `equivalent_method` (default `"loc"`).

`equivalent_method` is one of `loc`, `har`, `ari`, or `tti` (supported
combinations depend on the medium/input format).

For `type: "viscoelastic_iso"`, a `viscoelastic` object is required:

| Key | Type | Description |
|---|---|---|
| `type` | string | `gmb` or `graves`. |
| `Qs_freq` | float | Reference frequency for Qs scaling, `> 0`. |
| `number_of_maxwell` | int | Required for `gmb`, `> 0`. |
| `reference_frequency` | float | Required for `gmb`, center frequency (Hz), `> 0`. |
| `min_frequency` | float | Required for `gmb`, lower band edge (Hz), `> 0`. |
| `max_frequency` | float | Required for `gmb`, upper band edge (Hz), `min_frequency <= max_frequency`. |

Medium coefficient storage: the C++ `Medium` object keeps physical density in
`Medium::density`; before time stepping, `prepare_for_time_stepping()` builds
`Medium::slowness = 1/density`, which is read by the velocity update kernels.

## `source` and `stations`

| Section | Key | Type | Description |
|---|---|---|---|
| `source` | `file` | string | Required path to the JSON source file. |
| `stations` | `file` | string | Optional path to the station JSON file; omit the section for no stations. |

## `receiver_lines` and `snapshots`

Each `receiver_lines` item:

```json
{"name": "line_x_1", "start": [10, 30],
 "increment": [10, 0], "count": 5}
```

`start` and `increment` are 0-based physical grid `[i, k]` values; `count` is
non-negative. Indices in `start` must be `>= 0`. Points outside the grid are
skipped with a warning before the solver starts.

Each `snapshots` item:

```json
{
  "name": "volume",
  "start": [0, 0],
  "count": [61, 41],
  "increment": [1, 1],
  "time_start": 0,
  "time_increment": 25,
  "save_velocity": true,
  "save_stress": true,
  "save_strain": false
}
```

| Key | Type | Description |
|---|---|---|
| `name` | string | Output file base name (`<name>.nc`). |
| `start` | `[int, int]` | Starting physical grid index, `>= 0`. |
| `count` | `[int, int]` | Number of sampled points, `>= 0`. |
| `increment` | `[int, int]` | Grid stride, elements `> 0`. |
| `time_start` | int | First time-loop index to save, `>= 0`. |
| `time_increment` | int | Save interval in time-loop iterations, `> 0`. |
| `save_velocity` | bool | Save `Vx`, `Vz`. |
| `save_stress` | bool | Save stress (`Tii` for acoustic; `Txx`, `Tzz`, `Txz` for elastic). |
| `save_strain` | bool | Save elastic-isotropic strain (`Exx`, `Ezz`, `Exz`); acoustic creates an unpopulated `Eii` variable. |

At least one `save_*` field must be `true`.

## `output`

| Key | Type | Default | Description |
|---|---|---|---|
| `directory` | string | required | Directory for snapshot and station/line NetCDF files. |
| `grid_directory` | string | `directory` | Directory for exported coordinate/metric files. |
| `medium_directory` | string | `directory` | Directory for exported medium files. |
| `export_grid` | bool | `true` | Write `coord_px0_pz0.nc`. |
| `export_metric` | bool | `true` | Write `metric_px0_pz0.nc`. |
| `export_medium` | bool | `true` | Write `media_px0_pz0.nc`. |
| `chunk_steps` | int | `10` | Number of time steps buffered in memory before appending outputs to NetCDF; must be `>= 1`. |

## Output files and time convention

The solver writes:

- `<output.directory>/<snapshot.name>.nc`: NetCDF3 classic with dimensions
  `(time, k, i)`; `time` stores the actual saved time `t_end`, and requested
  variables are included.
- `<output.directory>/<evt>.stations.nc`: station traces with dimensions
  `time`, `station`, `name_len`; variables `time(time)`,
  `station_name(station, name_len)`, `x(station)`, `z(station)`, and each
  component as `(time, station)`. Elastic isotropic media also include
  `Exx/Ezz/Exz`.
- `<output.directory>/<evt>.<line>.nc`: receiver-line traces with dimensions
  `time`, `record`; variables `time(time)`, `seq(record)`, `x(record)`,
  `z(record)`, and each component as `(time, record)`.
- `coord_px0_pz0.nc` and `metric_px0_pz0.nc` in `grid_directory`, and
  `media_px0_pz0.nc` in `medium_directory`, when their export flags are set.

Output files are created before time stepping and appended every
`output.chunk_steps` steps (default `10`), so simulation memory does not grow
with the number of saved frames or trace samples.

No `t=0` state is written. Snapshot and station/line `time` entries are
`t_end = (it + 1)*dt + t0`, starting at `t0 + dt` and ending at
`t0 + steps * dt`. In post-processing, snapshot layer `0` (or
`include_t0=True` for station/line plots) returns an all-zero field at `t0`,
while stored entries start from the first post-step sample.

## Input file formats

### Source `.json`

The 2D source file is a JSON object with the following fields:

| Key | Type | Description |
|---|---|---|
| `event` | string | Event name used in output NetCDF filenames. |
| `coordinate_type` | string | `physical` for physical `x,z` or `index` for grid indices. |
| `depth_from_surface` | bool | Default `false`. For `coordinate_type: "physical"`, true means `z` is depth below the surface (positive downward) and false means `z` is the physical z coordinate. For `coordinate_type: "index"`, true means `z` is a grid index counted downward from the top row (`0` = top), and false means `z` is the bottom-based grid index (`0` = bottom). |
| `mechanism` | string | `force`, `moment`, or `both`. |
| `stf` | object | Source-time function mode: `{"type":"analytic","length":...}` or `{"type":"discrete","dt":...,"nt":...}`. |
| `sources` | list | One object per source. |

Analytic source item:

```json
{
  "x": 300.0,
  "z": -100.0,
  "tstart": 0.0,
  "wavelet": {"type": "ricker", "coefficients": [5.0, 0.08]},
  "moment": {"xx": 1.0e10, "zz": 1.0e10, "xz": 0.0}
}
```

- `wavelet.type` is the wavelet name (`ricker`, `ricker_deriv`, etc.);
  `wavelet.coefficients` is a list of at most 10 numbers, padded with zeros.
- For `mechanism: "force"`, provide `"force": {"x": ..., "z": ...}`.
- For `mechanism: "moment"`, provide `"moment": {"xx": ..., "zz": ...,
  "xz": ...}`.
- For `mechanism: "both"`, provide both objects.

Discrete source item:

```json
{
  "x": 300.0,
  "z": -100.0,
  "tstart": 0.0,
  "samples": {
    "moment_xx": [ ... nt values ... ],
    "moment_zz": [ ... nt values ... ],
    "moment_xz": [ ... nt values ... ]
  }
}
```

For force sources use `force_x`/`force_z`; for `both` provide all five sample
arrays. Each sample array must have exactly `stf.nt` values.

### Station JSON

```json
{
  "coordinate_type": "physical",
  "depth_from_surface": true,
  "stations": [
    {"name": "recv01", "x": 340.0, "z": 100.0},
    {"name": "recv02", "x": 370.0, "z": 100.0}
  ]
}
```

| Key | Type | Description |
|---|---|---|
| `coordinate_type` | string | `physical` for physical `x,z` or `index` for grid indices. |
| `depth_from_surface` | bool | Default `false`. Same semantics as in the source JSON (`physical`: `z` is depth below surface; `index`: `z` counts downward from top row when true). |
| `stations` | list | Non-empty list of `{"name", "x", "z"}` station entries. Station names must be unique. |

`is_coord` and `is_depth` are derived from `coordinate_type` and
`depth_from_surface`.

### Layer media `.md2lay`

Tokens (blank/comment lines skipped):

1. Media type (`acoustic_isotropic`, `elastic_isotropic`,
   `elastic_vti_thomsen`, `elastic_vti_prem`, `elastic_vti_cij`,
   `elastic_tti_thomsen`, `elastic_tti_bond`, `elastic_aniso_cij`).
2. Number of interfaces `NI`.
3. For each interface: `npoint`, then `npoint` rows containing
   `x elevation prop prop_grad prop_pow ...` for every base property.

### Grid media `.md2grd`

Media type, layer count `NL`, `NGz` for each layer, `NX MINX DX`, then layer
rows containing `elevation` and property columns.

### NetCDF inputs

- `coord_px0_pz0.nc`: `x`, `z` with shape `(k, i)` and
  `count_of_physical_points = [ni, nk]`.
- `metric_px0_pz0.nc`: `jac`, `xi_x`, `xi_z`, `zeta_x`, `zeta_z`.
- `media_px0_pz0.nc` component names by medium:
  - acoustic: `rho`, `kappa`;
  - elastic isotropic: `rho`, `lambda`, `mu`;
  - VTI: `rho`, `c11`, `c13`, `c33`, `c55`;
  - anisotropic: `rho`, `c11`, `c13`, `c15`, `c33`, `c35`, `c55`;
  - viscoelastic GMB import: `rho`, `lambda`, `mu`, `Qp`, `Qs`, `Ylam1`,
    `Ymu1`, ... per Maxwell mechanism.

## Configuration examples

### Boundary blocks

CFSPML on three sides with a free top:

```json
"boundaries": {
  "x_left":   {"type": "cfspml", "number_of_layers": 10, "alpha_max": 3.14, "beta_max": 2.0, "ref_vel": 5000.0},
  "x_right":  {"type": "cfspml", "number_of_layers": 10, "alpha_max": 3.14, "beta_max": 2.0, "ref_vel": 5000.0},
  "z_bottom": {"type": "cfspml", "number_of_layers": 10, "alpha_max": 3.14, "beta_max": 2.0, "ref_vel": 5000.0},
  "z_top":    {"type": "free"}
}
```

ABLEXP instead:

```json
"boundaries": {
  "x_left":   {"type": "ablexp", "number_of_layers": 8, "ref_vel": 5000.0},
  "x_right":  {"type": "ablexp", "number_of_layers": 8, "ref_vel": 5000.0},
  "z_bottom": {"type": "ablexp", "number_of_layers": 8, "ref_vel": 5000.0},
  "z_top":    {"type": "free"}
}
```

Use `{"type": "none"}` for a side without a boundary condition.

### Medium choices

```json
"medium": {"type": "elastic_iso",  "input": "code"}
"medium": {"type": "acoustic_iso", "input": "code"}
"medium": {"type": "elastic_vti",  "input": "code"}
"medium": {"type": "elastic_aniso","input": "code"}
```

Viscoelastic medium:

```json
"medium": {
  "type": "viscoelastic_iso",
  "input": "code",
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

or `{"type": "graves", "Qs_freq": 1.0}`.

Imported NetCDF medium:

```json
"medium": {
  "type": "elastic_vti",
  "input": "import",
  "directory": "path/to/import_media_dir"
}
```

Layer or grid file with equivalent method:

```json
"medium": {
  "type": "elastic_vti",
  "input": "layer",
  "layer_file": "path/to/model.md2lay",
  "equivalent_method": "har"
}
```

```json
"medium": {
  "type": "elastic_aniso",
  "input": "grid",
  "grid_file": "path/to/model.md2grd",
  "equivalent_method": "ari"
}
```

### Grid and metric choices

```json
"grid": {
  "shape": [61, 41],
  "type": "cartesian",
  "origin": [0.0, -400.0],
  "spacing": [10.0, 10.0]
}
```

```json
"grid": {
  "shape": [61, 41],
  "type": "import",
  "directory": "example/my_model/inputs/grid"
}
```

```json
"metric": {"type": "calculate"}
"metric": {"type": "import", "directory": "path/to/metric_dir"}
```

## How to add a new medium

The time loop and boundary code are templated on a compile-time media policy.
Adding a new elastic medium (for example, an orthorhombic medium using the
existing `c11,c13,c15,c33,c35,c55` stiffness components) does not require
editing `kernels.cpp`, `simulation.cpp`, or `boundary.cpp`:

1. Add the medium identity in `src_cpp/include/cgfd2d/medium_types.hpp` and
   add its accepted name/code to `cgfd2d/config/schema.py` (`MEDIUM_KINDS`)
   and `cgfd2d/config/sections.py` (input-specific fields and validation).
2. If the medium needs new stiffness fields, add storage to `Medium`
   (`src_cpp/include/cgfd2d/medium.hpp`), populate it in `src_cpp/medium/`,
   and expose pointers through `PolicyPoint` in
   `src_cpp/solver/run_context.hpp`.
3. Define one policy struct in `src_cpp/solver/media_policy.hpp` providing
   `stress_rates`, `directional_stress_rates`, `free_surface_matrix`,
   `source_force`, `source_moment`, and the component/trait methods (or the
   acoustic update methods for a scalar medium).
4. Register the policy once in `CG_MEDIUM_POLICY_LIST(X)`, for example
   `X(Orthorhombic, OrthorhombicPolicy)`.
5. Add pointwise constitutive and degenerate-limit tests to
   `tests/test_media_policy_consistency.py` and update configuration tests.

See also [`docs/numerical_methods.md`](numerical_methods.md) for the spatial
and temporal discretization and precision notes.
