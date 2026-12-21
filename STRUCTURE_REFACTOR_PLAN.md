# cgfd2d-cpu Code Structure Refactoring Plan

Date: 2026-12-21
Status: Approved by user (with updated acceptance constraints); implementation
in progress. The original bitwise-identity requirement was relaxed by the
user: correctness is judged against the original C reference outputs under
the unified FP32 error criteria (target 5e-5, upper limit 1e-4).

## 1. Scope, Hard Constraints, and Acceptance

This task is a **structural reorganization** of `/data/lihl/code/cgfd2d-cpu`
after the completed CPU accuracy work (71 benchmark cases against the
original C solver: `b01`-`b09` plus 62 `p2_*` media cases).

### User-approved acceptance criteria (updated 2026-12-21)

The earlier structure-only rule requiring bitwise-identical results and
verbatim movement of numerical code has been **relaxed** by the user.
Acceptance is now correctness-based:

1. **Numerical correctness**: results are validated against the original C
   reference outputs, FP32 end-to-end, using the unified metrics
   `max_abs / max|ref|` and `rel_L2 = ||err||_2 / ||ref||_2`.
   Target `<= 5e-5`; upper limit `<= 1e-4`. Thresholds are never relaxed.
   Phase-1 references: `/data/lihl/code/CGFD2D-elastic/benchmark/output`
   for `b01`-`b09`; phase-2 references:
   `benchmark/reference_output/p2_*` in this repository; tool:
   `tests/compare_baselines.py`.
   Refactoring may simplify or reorganize arithmetic, loops, data flow, and
   module boundaries as long as every case remains within the criteria.
2. **All unit tests pass** (`30` tests currently:
   `MPLBACKEND=Agg python3 -m unittest discover -s tests -v`, run serially).
3. **All runs are serial** (benchmark, tests, timing, diagnostics): no `&`,
   `wait`, `xargs -P`, multiprocessing, or multithreaded task execution.
4. **Every implementation step is an independent commit and push**. After
   each step: rebuild, run all unit tests, and serially rerun and compare
   all 71 baseline cases; record the maximum error per case in the step log
   or documentation. If any component exceeds `1e-4`, fix it; at most two
   fix rounds are attempted for a step; if still failing, record the case,
   component, error, and cause truthfully instead of relaxing thresholds.
5. **Architecture quality goals**: clearer layering, single-responsibility
   modules, explicit interfaces, removal of duplicated/redundant code, and
   consistent naming. The target structure may be refined from the original
   proposal to serve these goals.
6. **External compatibility as far as possible**:
   - CLI `python3 -m cgfd2d <config.json> [--quiet]` unchanged;
   - JSON config format and accepted keys unchanged;
   - input formats (`.src`, `.md2lay`, `.md2grd`, station list) unchanged;
   - output file names, NetCDF layout/attributes and SAC layout unchanged;
   - package name `cgfd2d`, extension name `cgfd2d_cpu`, public
     `cgfd2d.post` API and existing top-level Python module names preserved
     through facades where possible.
   Intentional internal-path changes are listed in section 6.

## 2. Current System Analysis

### 2.1 Inventory

Python layer (`cgfd2d/`):

| File | Lines | Current responsibility |
|---|---:|---|
| `cgfd2d/__init__.py` | 16 | package version and BLAS thread environment defaults |
| `cgfd2d/__main__.py` | 26 | CLI wrapper around `solver.run_from_config_file` |
| `cgfd2d/config.py` | 325 | JSON comment removal, boundary/time/grid/metric/medium/visco/source/receiver/snapshot parsing and validation |
| `cgfd2d/solver.py` | 386 | station parsing, time-step resolution, grid/metric/media/source setup, `cgfd2d_cpu` invocation, output writing, elastic strain conversion |
| `cgfd2d/io_netcdf.py` | 173 | NetCDF coordinate/metric/media read/write and snapshot write |
| `cgfd2d/media_io.py` | 260 | `.md2lay` / `.md2grd` text parsers and media type/field tables |
| `cgfd2d/source_io.py` | 153 | `.src` text parser |
| `cgfd2d/sac.py` | 183 | SAC writer/reader and header layout |
| `cgfd2d/post/__init__.py` | 27 | re-exports post-processing API |
| `cgfd2d/post/netcdf_io.py` | 110 | output NetCDF gather helpers and 1-based subsampling |
| `cgfd2d/post/draw_*.py` (6 files) | 46-100 each | plotting wrappers (grid, media, metric, snapshot, station/line seismograms) |

C++ extension (`src_cpp/`):

| File | Lines | Current responsibility |
|---|---:|---|
| `src_cpp/include/constants.hpp` | 16 | global dimensions/constants |
| `src_cpp/include/fd_operators.hpp` | 54 | `FdOp`, `FdScheme` |
| `src_cpp/include/grid.hpp` | 93 | `Grid` data and methods |
| `src_cpp/include/medium.hpp` | 166 | media type enums, layer/grid input models, `Medium` data and methods |
| `src_cpp/include/boundary.hpp` | 82 | boundary configuration/state structs, `Boundary` |
| `src_cpp/include/source.hpp` | 85 | source input/built source models and wavelet declarations |
| `src_cpp/include/solver.hpp` | 107 | receiver/line/snapshot input/result DTOs and `run_simulation` |
| `src_cpp/fd_operators.cpp` | 90 | DRP/MacCormack RK operator construction |
| `src_cpp/grid.cpp` | 406 | grid generation/import, symmetry, metric, coordinate lookup |
| `src_cpp/medium.cpp` | 665 | medium storage/components/code/import/export, GMB coefficient fitting, `dtmax` estimate, rho->slowness conversion |
| `src_cpp/media_discretize.cpp` | 2070 | media geometry helpers, interpolation, layer/grid evaluation, TTI/Bond conversion, 18 layer/grid discretization routines and dispatch |
| `src_cpp/source.cpp` | 380 | wavelet functions, 1-D Lagrange interpolation, source localization/smoothing/time arrays and console output |
| `src_cpp/boundary.cpp` | 460 | PML/ABLEXP/free-surface setup, free-surface matrix calculation, ABLEXP application |
| `src_cpp/solver.cpp` | 2162 | `RunContext` and all RHS kernels, CFSPML/vlow/free/source kernels, `run_simulation` setup/time loop/output sampling |
| `src_cpp/pybind_module.cpp` | 539 | Python dict/numpy conversion, parameter parsing, result serialization, pybind11 class/function bindings |

Build, tests, benchmark, docs:

- `setup.py` compiles the single extension `cgfd2d_cpu` from the eight
  `src_cpp/*.cpp` files with `-std=c++17 -O3`; include directory is
  `src_cpp/include` plus pybind11.
- `tests/` contains 7 unit/smoke/post test files (30 tests) and
  `tests/compare_baselines.py`.
- `benchmark/` contains 71 case configs/assets/references (`b01`-`b09`,
  62 `p2_*`) and generated `COMPARISON.md`.
- `REFACTOR_PLAN.md`, `README.md`, `benchmark/README.md` document history
  and usage.

### 2.2 Current dependency graph

Python:

```
__main__.py
    -> solver.py
         -> config.py
         -> io_netcdf.py
         -> media_io.py
         -> source_io.py
         -> sac.py
         -> cgfd2d_cpu (extension)

post/draw_*.py
    -> post/netcdf_io.py -> config.remove_comment_keys
    -> config.remove_comment_keys (draw_snap / draw_seismo_*)
    -> sac.read_sac (draw_seismo_*)
```

C++ public-header graph:

```
pybind_module.cpp
    -> boundary.hpp -> grid.hpp -> fd_operators.hpp -> constants.hpp
                    -> medium.hpp -> grid.hpp
    -> source.hpp -> grid.hpp
    -> solver.hpp -> boundary.hpp, constants.hpp, fd_operators.hpp,
                     grid.hpp, medium.hpp, source.hpp
    -> fd_operators.hpp, grid.hpp, medium.hpp
```

`grid.hpp` includes `fd_operators.hpp` only because `Grid::calc_metric`
takes an `FdScheme`; `solver.hpp` is both the public declaration and the
aggregate include point for every subsystem; `solver.cpp` directly accesses
`Boundary::pml` internals (e.g. `solver.cpp:533,720,902,1094,1912,1930,1951,
1969,2005,2148`) and `Medium` public vectors.

### 2.3 Concrete findings and evidence

Each finding below is a structural issue, not a request to change numerical
behavior. Line numbers refer to the current commit `ccbf420`.

#### P1. `solver.py` is a high-coupling orchestration monolith

Evidence: `cgfd2d/solver.py:16-138` (logging, station parsing, time-step
resolution, elastic strain trace math) and `cgfd2d/solver.py:141-381`
(`run_config` performs grid setup, metric setup/export, medium setup/import/
discretization/export, time resolution, source build, solver call, snapshot
write, station SAC write + strain write, line SAC write).

Problems:
- File/format parsing (`parse_station_file`, lines 21-56), numerical time-step
  logic (`_resolve_time`, lines 67-111), strain math (lines 114-138), and
  output writing (lines 312-379) all live in the solver module.
- `medium_kind`/`visco_kind` numeric constants are interpreted in the runner
  (`solver.py:217-263` and magic `medium_type == 2` at line 340), coupling
  orchestration to C++ enum numbering.
- CFL `1.3` is duplicated as a Python literal at `solver.py:76` while the
  canonical value lives in `FdScheme::CFL` (`fd_operators.hpp:25`).

Target response: split into `solver/{runner,setup,time,outputs}.py`,
move station parsing to `io/station.py`, strain conversion to
`solver/outputs.py` (or `solver/strain.py`), and keep `solver/__init__.py`
as the public facade.

#### P2. `config.py` is a 250-line all-in-one normalizer with duplicate state

Evidence: `cgfd2d/config.py:11-21` (`remove_comment_keys`),
`28-67` (`_parse_boundary`), `70-319` (`parse_config` handling time, grid,
metric, medium, viscoelasticity, source, output, receiver lines, snapshots),
and `322-325` (`load_config`).

Problems:
- One function owns validation and normalization for every config section;
  changes to one section require navigating a ~250-line function.
- Returned structure duplicates visco data: `medium_cfg["visco_kind"]`,
  `medium_cfg["nmaxwell"]`, `medium_cfg["visco"]` at
  `config.py:225-238`, plus a separate top-level `visco_config` at
  `config.py:305`.
- Parsed-but-unused output controls are stored at `config.py:309-318`
  (`is_export_source`, `source_export_dir`,
  `check_nan_every_nummber_of_steps`, `output_all`) even though
  `solver.py` never consumes them.
- Raw input is kept alongside normalized fields (`config.py:290`), making
  consumers choose between two representations.

Target response: `config/` package with `schema.py` (constants/defaults),
`sections.py` (per-section parsers), `parser.py` (`parse_config`/`load_config`),
while keeping the returned normalized dict shape and `remove_comment_keys`
API unchanged for compatibility.

#### P3. Repeated text/float helpers across Python modules

Evidence:
- `_f32` is defined three times: `cgfd2d/config.py:24-25`,
  `cgfd2d/media_io.py:55-56`, `cgfd2d/source_io.py:10-11`.
- Config loading is reimplemented in five places:
  `cgfd2d/post/netcdf_io.py:14-16`,
  `cgfd2d/post/draw_snap.py:17-19`,
  `cgfd2d/post/draw_seismo_line.py:15-17`,
  `cgfd2d/post/draw_seismo_recv.py:15-17`.
- "skip comment/blank lines" is implemented with slightly different
  routines: `config.py` uses generic `remove_comment_keys`;
  `solver.py:21-30` uses `_next_station_line`; `source_io.py:14-35` uses
  `_LineReader`; `media_io.py:59-65` uses `_tokens`; `post/draw_seismo_*.py`
  each define `_first_non_comment_line` (`draw_seismo_line.py:20-27`,
  `draw_seismo_recv.py:20-27`).
- Colormap mapping is duplicated in `post/draw_media.py:11-14` and
  `post/draw_metric.py:10-13`.

Target response: `io/numeric`/`io/text` shared helpers (preserving each
parser's exact skip rule and float conversion), and `post/_shared.py` for
config loading, event-name lookup, and colormap mapping.

#### P4. Two parallel NetCDF layers and dead I/O code

Evidence:
- Writer/readers in `cgfd2d/io_netcdf.py` (full 173 lines) are separate from
  post-processing readers in `cgfd2d/post/netcdf_io.py` (110 lines).
- `post/netcdf_io.py:32-44` (`_read_2d_var`) and `99-107` (`gather_snap`)
  duplicate the same 1-based slice arithmetic (`x0/z0/x1/z1`).
- `io_netcdf.read_media_file` (`io_netcdf.py:44-50`) has no caller in the
  repository (only `read_media_components` is used by `solver.py:230-232`).
- `post/netcdf_io.py` and `post/draw_snap.py` open raw JSON through
  `remove_comment_keys` instead of using the canonical config loader/parsed
  config, so config semantics are duplicated between solver and post.

Target response: one low-level `io/netcdf.py`; `post/netcdf_io.py` keeps its
public `gather_*` names but calls shared low-level helpers; remove unused
`read_media_file` (or retain a thin compatibility stub if needed); post
config access goes through `config` API without changing index semantics.

#### P5. Cross-language duplicated type/field registries

Evidence:
- Python media type string/code tables: `media_io.py:10-52`
  (`MEDIA_TYPE_CODES`, `LAYER_FIELDS`, `GRID_FIELDS`) and
  `config.py:160-170` (`medium_kinds` with a second, solver-kind numbering).
- C++ matching enums/registries: `medium.hpp:15-35`
  (`MediaFileType`, `MediumKind`, `ViscoKind`), and string-to-field
  dispatch in `medium.cpp:92-202` (`component_names`,
  `export_component`, `set_component_physical`).
- Python passes dictionaries whose keys are mirrored in C++ parsing in
  `pybind_module.cpp:54-145,153-219` and result dict keys in
  `pybind_module.cpp:221-312`.

Risk: adding or renaming a media type/component requires edits in Python
config, Python media parser, C++ enums, C++ export/import dispatch, pybind
parsing/serialization, and tests; drift is easy.

Target response: keep one explicit Python schema module and one explicit C++
enum/type header; document the mapping and add a focused consistency test
for Python-side tables. Do not introduce code generation this round (would
change the build/risk surface); keep numeric kind values unchanged.

#### P6. `solver.cpp` mixes kernels, time loop, setup, sampling, and result DTOs

Evidence:
- `src_cpp/solver.cpp:35-140` defines `RunContext` with references and 20+
  pointers to `Grid`, `Medium`, `Boundary`, wavefield levels, and metric
  arrays.
- Media-specific kernels are repeated as large separate methods:
  `rhs_vlow_z2` variants at `247-507`, `rhs_cfspml` variants at
  `509-1192`, `rhs_source`/`rhs_source_ac` at `1194-1282`,
  `rhs_vis_atten` at `1284-1333`.
- Media dispatch branches are spread through `onestage` (`1335-1616`) and
  `run_simulation` (`1651-2160`), including repeated PML/auxiliary RK
  updates (`1908-2016`), ABLEXP (`2018-2020`), receiver/line sampling
  (`2023-2055`), snapshot packing/strain (`2057-2135`), edge zeroing
  (`2138`), and pointer/level swaps (`2140-2156`).
- There is a dead local `const bool has_strain_sac` at `solver.cpp:1693`,
  silenced by `(void)has_strain_sac;` at `2158`.
- Result DTOs live in the same header as the solver declaration
  (`solver.hpp:17-105`), and `pybind_module.cpp:221-312` hand-serializes
  every field.

Target response: split public types (`simulation.hpp`) from solver
declaration (`solver.hpp`); keep hot numerical kernels in
`solver/kernels.cpp` as one translation unit; move orchestration/time
loop/output sampling to `solver/simulation.cpp` and (if exact bitwise
verification passes) `solver/sampling.cpp`. Keep all kernel expression and
loop bodies verbatim.

#### P7. `media_discretize.cpp` is a 2070-line mixed-concern file

Evidence:
- Anonymous-namespace geometry and interpolation helpers at
  `media_discretize.cpp:17-206` (`Point2`, `Vector2`, `Mesh2`, segment
  intersection, `isEqual`, interpolation, half-grid generation).
- Conversion/tensor helpers at `206-365` (`para2vti`, `matmul3`,
  `BondTransform2d`, `para2tti`).
- Layer/grid point evaluation and submesh machinery at `366-879`.
- Separate, largely parallel layer and grid `loc/har/ari/tti` routines at
  `880-1890` (e.g. layer `loc/har/ari` at `880-1161`, TTI at `1166-1358`,
  grid `loc/har/ari` at `1359-1686`, grid TTI at `1687-1889`).
- Large dispatch in `Medium::set_layer` (`1894-1980`) and
  `Medium::set_grid` (`1982-2068`) repeats the same kind/format condition
  chains.

Target response: split by concern under `src_cpp/medium/`:
`media_geometry.*`, `media_convert.cpp`, `media_layer.cpp`,
`media_grid.cpp`, `media_dispatch.cpp`, with an internal header for shared
anonymous helpers. Functions move verbatim; no change to loops/expressions.

#### P8. `medium.cpp` mixes storage, generators, component dispatch, GMB fitting, and dtmax

Evidence:
- Constructor allocates kind-specific vectors at `medium.cpp:47-90`.
- Component registry logic is duplicated three ways in `component_names`
  (`92-127`), `export_component` (`136-161`), and
  `set_component_physical` (`176-202`), including string parsing of
  `Ylam*/Ymu*` indices (`152,195`).
- Code generators occupy `211-335`; `rho_to_slow` mutates `rho` in place at
  `337-345` (header comment at `medium.hpp:103-104` warns that the meaning of
  `rho` changes during a run); GMB LS fitting occupies `350-562`; `dtmax`
  estimation (`564-663`) is a separate numerical algorithm in the same file.
- Many magic layout offsets (`nx - 6`, `nx - 3`, `i - 3`) appear in
  `medium.cpp:14-23,37-38` instead of using the existing ghost constant
  (`NGHOST = 3`, `constants.hpp:9`).

Target response: `medium/medium.cpp` for core storage/components/code/
import/export/dtmax, `medium/medium_gmb.cpp` for GMB fitting; keep existing
names and `rho` semantics unchanged, document the slowness mutation clearly,
and replace only exact integer layout literals with named constants after
bitwise checks (or defer to a separate mechanical cleanup).

#### P9. `pybind_module.cpp` mixes conversion, parsing, result serialization, and bindings

Evidence: `pybind_module.cpp:22-52` (array conversions/checks),
`54-145` (dict -> `LayerModel`/`GridModel`/`ParsedSource`),
`147-219` (source/param parsing), `221-312` (result dict serialization),
`316-539` (module/class/function bindings). Repeated magic
`ni = md.nx - 6, nk = md.nz - 6` appears at `435,484,489,494`; legacy wrappers (`set_layer_el_iso`,
`set_grid_el_iso`, `export_rho`, `export_lambda`, `export_mu`, `import_el_iso`)
are bound alongside the generic API (`445-496`).

Target response: `bindings/converters.hpp/.cpp` holds all Python<->C++
conversion; `bindings/module.cpp` only defines the module and bindings. Keep
all exported names/signatures and extension module name `cgfd2d_cpu`.

#### P10. Boundary/medium encapsulation and headers

Evidence:
- `boundary.hpp` includes `medium.hpp` and exposes mutable public vectors
  `PmlSide`, `vecVx2Vz`, `vecA`, `ablexp_*` (`boundary.hpp:28-74`).
- `solver.cpp` directly indexes `bdry.pml[idim][iside]` and
  `boundary.cpp:376-426` branches directly on `MediumKind` and
  `ViscoKind` to build free-surface matrices.
- `grid.hpp:7` includes `fd_operators.hpp` solely for the metric operator
  parameter; `solver.hpp:8-13` includes every subsystem header.

Target response: keep data structures/names for compatibility but split
public data models from implementation headers; add narrow accessors only
if they do not alter arithmetic. Use `simulation.hpp` to reduce header
coupling; keep `solver.cpp` access to PML arrays as a deliberate
performance-oriented exception documented in the header (or add const/level
helpers without changing layout).

#### P11. Scattered indexing/ghost conventions and magic numbers

Evidence:
- `Grid` uses `fdx_nghosts = fdz_nghosts = 3` (`grid.hpp:16-17`), while
  physical-grid conversions hardcode `3` and `6` in
  `grid.cpp:165-166,274-275,294-295`, `medium.cpp:14-23,37-38`, and
  `pybind_module.cpp:435,484,489,494`.
- Python `post` uses 1-based `subs/subc/subt` conventions
  (`post/netcdf_io.py:19-44`) while solver/config uses 0-based grid indices;
  `post/draw_snap.py:34-35` manually reindexes snapshot starts.
- `tests/compare_baselines.py:464-466` hardcodes an absolute reference path.

Target response: introduce named Python/C++ layout constants where the value
is provably identical (`NGHOST=3`, `2*NGHOST=6`) and centralize post index
conversion helpers in `post/_shared.py`/`post/netcdf_io.py` without changing
slice results. Keep absolute defaults but allow CLI overrides (already
present); document them.

#### P12. `source.cpp` mixes math, localization, and console I/O

Evidence: wavelet functions `source.cpp:9-50`; Lagrange interpolation
`52-113`; `build_source` (`115-380`) performs grid lookup, Gaussian spatial
smoothing (`268-305`), time-table generation, and prints progress/warnings
directly to stdout (`150-228`). Python `source_io.py` separately encodes the
`.src` grammar (`38-153`), while `source.hpp:12-70` mirrors the same fields
as C++ structs.

Target response: `source/wavelets.cpp` (wavelet + interpolation) and
`source/source_build.cpp` (localization/time table) with an optional
verbosity parameter in a later behavior-preserving change; keep the exact
numeric expressions and input parsing grammar. Keep output messages if tests
or users rely on them (do not change in the structural phase unless
explicitly approved).

#### P13. Tests/docs drift and duplicated fixtures

Evidence:
- Synthetic configs are rebuilt independently in
  `tests/test_config.py:8-41`, `tests/test_solver_smoke.py:13-91`, and
  `tests/test_post.py:28-97`.
- `tests/compare_baselines.py` is a 530-line monolith mixing NetCDF/SAC
  comparison, statistics, Markdown reporting, and CLI
  (`36-457`), with hardcoded phase-1 reference root at `464-466`.
- `README.md:80` states the comparison default is `1e-5`, while
  `tests/compare_baselines.py:30-32` uses target `5e-5` and limit `1e-4`;
  `README.md:95-97` still says follow-up Tasks 2/3 "have not been started".
  `README.md:42` states 30 tests (matches current count).

Target response: add a small shared test fixture helper if useful (without
changing test paths or reducing coverage), optionally split
`compare_baselines.py` into `tests/tools/` with a compatibility wrapper at
the same path; update README/plan status and tolerance text. Test file paths
and commands remain unchanged.

### 2.4 Summary of structural causes

The main causes are:

1. Feature growth appended to `config.py`, `solver.py`, `solver.cpp`,
   `media_discretize.cpp`, and `medium.cpp` instead of splitting by concern.
2. Python and C++ each carry their own serialization/type maps, with
   hand-written dict conversion in `pybind_module.cpp`.
3. I/O layers (`io_netcdf` vs `post/netcdf_io`) and text helpers are
   duplicated rather than layered.
4. Hot compute kernels, orchestration, input models, and result
   serialization are in the same C++ files; headers expose internal state.
5. Magic layout constants/index conventions are repeated across files.

## 3. Target Structure

### 3.1 Design principles

- Separate **input/config**, **low-level I/O**, **solver compute**, and
  **post-processing**, with one-way dependencies.
- Keep all numerical code in clearly identifiable solver/medium modules;
  structural reorganization and code simplification are allowed, with
  correctness checked against the FP32 baseline criteria after every step.
- Keep public module/extension/API names compatible via packages and thin
  compat shims. Do not introduce new dependencies or change build flags
  unless required and documented.
- Make ownership obvious: one file per cohesive concern; avoid monolithic
  multi-thousand-line files and remove duplicated helpers while preserving
  behavior.

### 3.2 Target Python tree

```
cgfd2d/
  __init__.py              # unchanged behavior: __version__, BLAS env defaults
  __main__.py              # CLI unchanged
  numeric.py               # float32 token/value conversion helpers (single definition)

  config/
    __init__.py            # public: load_config, parse_config, remove_comment_keys
    schema.py              # medium-kind/input-way/method/boundary-side constants/defaults
    sections.py            # pure functions: parse_boundary, parse_grid, parse_metric,
                           #   parse_medium (+visco), parse_time, parse_outputs
    parser.py              # parse_config orchestration + load_config

  io/
    __init__.py
    text.py                # exact comment/blank-line readers; no semantic change
    netcdf.py              # coord/metric/media/snapshot read + write (from io_netcdf.py)
    media.py               # .md2lay/.md2grd parser (from media_io.py)
    source.py              # .src parser (from source_io.py)
    station.py             # station list parser (from solver.py)
    sac.py                 # SAC writer/reader (from sac.py)

  solver/
    __init__.py            # public: run_config, run_from_config_file and
                           #   compatibility aliases (_keep_three_digits, parse_station_file)
    runner.py              # high-level orchestration only
    setup.py               # build Grid/metric/Medium/Source via cgfd2d_cpu
    time.py                # _keep_three_digits / resolve_time (CFL named constant = 1.3f)
    outputs.py             # snapshot NetCDF + station/line SAC writing
    strain.py              # elastic-isotropic station strain trace conversion (optional split)

  post/
    __init__.py            # unchanged public exports
    _shared.py             # load raw config, event-name from .src, colormap alias
    netcdf_io.py           # public gather_*; shared slicing helper, reuses io/netcdf
    draw_grid_coord.py     # unchanged public functions/behavior
    draw_media.py
    draw_metric.py
    draw_snap.py
    draw_seismo_recv.py
    draw_seismo_line.py

  # Compatibility facades (old import paths keep working):
  io_netcdf.py             # re-export io.netcdf
  media_io.py              # re-export io.media
  source_io.py             # re-export io.source
  sac.py                   # re-export io.sac
```

Notes:
- `config/` and `solver/` remain import-compatible with
  `from cgfd2d import config, solver` and `from cgfd2d.config import ...`
  because packages export the same public symbols from `__init__.py`.
- Return organization remains dict-based in this task; introducing
  dataclasses for config/result is deferred to a later behavior change to
  avoid changing public dict shapes.
- `post/_shared.py` centralizes only duplicated helpers; drawing output
  paths/styles remain unchanged.
- `numeric.py`/`io/text.py` preserve exact `np.float32()` conversion and
  comment/blank-line rules per current parser; no parser semantics change.

### 3.3 Target C++ tree

```
src_cpp/
  include/cgfd2d/
    constants.hpp          # existing constants; NGHOST etc.
    fd_operators.hpp
    grid.hpp
    medium_types.hpp       # MediaFileType, MediumKind, ViscoKind, Layer/Grid models, DtEstimate
    medium.hpp             # Medium data/methods (includes medium_types.hpp)
    boundary.hpp
    source.hpp
    simulation.hpp         # StationInput/LineInput/SnapshotInput/SimulationParams/results
    solver.hpp             # run_simulation declaration only

  core/
    fd_operators.cpp
    grid.cpp

  medium/
    medium.cpp             # storage/components/code/import/export/dtmax/rho_to_slow
    medium_gmb.cpp         # GMB LS helpers + Medium::cal_gmb_coeffs
    media_internal.hpp     # internal declarations shared by media_*.cpp
    media_geometry.cpp     # Point2/Vector2/Mesh2, intersections, half-grid helpers
    media_convert.cpp      # para2vti, matmul3, BondTransform2d, para2tti
    media_layer.cpp        # layer eval + loc/har/ari/tti functions
    media_grid.cpp         # grid eval + loc/har/ari/tti functions
    media_dispatch.cpp     # Medium::set_layer / Medium::set_grid dispatch

  boundary/
    boundary.cpp           # PML/ABLEXP/free-surface setup, apply, matrices

  source/
    wavelets.cpp           # fun_ricky/gauss, src_cal_wavelet, LagInterp_Piecewise_1d
    source_build.cpp       # Source build_source (localization/time tables)

  solver/
    run_context.hpp        # internal RunContext declaration (if split; otherwise stays in kernels.cpp)
    kernels.cpp            # RunContext RHS methods, onestage, zero_edge (single hot TU)
    simulation.cpp         # run_simulation setup + time loop
    sampling.cpp           # optional split of receiver/line/snapshot sampling helpers;
                           #   may remain in simulation.cpp if exact-codegen guard requires

  bindings/
    converters.hpp
    converters.cpp         # vec_to_array/array_to_vec/parse_*/result_to_dict
    module.cpp             # PYBIND11_MODULE(cgfd2d_cpu, m) and bindings only
```

Build invariants:
- Extension target remains `cgfd2d_cpu`; `setup.py` compile flags remain
  `-std=c++17 -O3`; no LTO/fast-math/new flags.
- Public namespace `cgfd2d`, class/struct names, field names, and bound
  method signatures remain unchanged.
- Hot solver kernel functions remain grouped in `solver/kernels.cpp`;
  sampling helpers may be factored into `solver/sampling.cpp` when that
  improves structure, with numerical correctness verified by the baseline
  comparison (bitwise identity is no longer required).

### 3.4 Target dependency rules

Python:

```
numeric.py            <- (stdlib/numpy only)
io/*                  -> numeric.py, stdlib, numpy, netCDF4 (no config/solver/post)
config/*              -> numeric.py, config.schema (no io/solver/post)
solver/*              -> cgfd2d_cpu, config, io, numeric (no post)
post/*                -> io.netcdf, io.sac, post._shared, config (no solver/cgfd2d_cpu)
__main__.py           -> solver
compat facades        -> one corresponding new package/module
```

C++:

```
constants.hpp -> fd_operators.hpp -> grid.hpp -> medium_types.hpp -> medium.hpp
                                                    boundary.hpp -> grid.hpp/medium.hpp
                                                    source.hpp -> grid.hpp
solver.hpp -> simulation.hpp + grid/medium/source/boundary/fd_operators
medium/media_*.cpp -> media_internal.hpp -> medium.hpp
solver/kernels.cpp -> internal RunContext + public headers
solver/simulation.cpp -> solver.hpp + internal kernels declaration
bindings/converters.cpp -> public headers (serialization only)
bindings/module.cpp -> converters.hpp + public headers
```

No reverse dependency from compute to Python bindings, and no `post` import
of the solver extension.

## 4. File Migration Map

### 4.1 Python files

| Current file | Target | Action |
|---|---|---|
| `cgfd2d/__init__.py` | unchanged | keep version/thread-env behavior |
| `cgfd2d/__main__.py` | unchanged | keep CLI options `--quiet`, positional config |
| `cgfd2d/config.py` | `config/{__init__,schema,sections,parser}.py` | split sections; preserve returned dict keys/values and `remove_comment_keys`/`parse_config`/`load_config` |
| `cgfd2d/io_netcdf.py` | `io/netcdf.py` + `io_netcdf.py` facade | move functions verbatim; drop unused `read_media_file` (or leave facade alias if external use is found) |
| `cgfd2d/media_io.py` | `io/media.py` + `media_io.py` facade | move parser/tables verbatim |
| `cgfd2d/source_io.py` | `io/source.py` + `source_io.py` facade | move parser/`_LineReader` verbatim |
| `cgfd2d/sac.py` | `io/sac.py` + `sac.py` facade | move writer/reader verbatim; remove unused `struct`/`Dict` imports |
| `cgfd2d/solver.py` | `solver/{__init__,runner,setup,time,outputs,strain}.py`; station parser -> `io/station.py` | split by responsibility; keep `run_config`, `run_from_config_file`, `_keep_three_digits`, `parse_station_file` aliases in `solver/__init__.py` |
| `cgfd2d/post/__init__.py` | unchanged | keep public exports/list |
| `cgfd2d/post/netcdf_io.py` | `post/netcdf_io.py` | keep `gather_*`; share slicing helper; use `io/netcdf` and `io/source` helpers |
| `cgfd2d/post/draw_grid_coord.py` | unchanged path/API | use shared post helper if needed |
| `cgfd2d/post/draw_media.py` | unchanged path/API | move `_colormap` to `post/_shared.py` |
| `cgfd2d/post/draw_metric.py` | unchanged path/API | move `_colormap` to `post/_shared.py` |
| `cgfd2d/post/draw_snap.py` | unchanged path/API | move `_load_raw_config` to `_shared.py`; preserve 1-based slicing |
| `cgfd2d/post/draw_seismo_recv.py` | unchanged path/API | move duplicated config/event helpers to `_shared.py` |
| `cgfd2d/post/draw_seismo_line.py` | unchanged path/API | move duplicated config/event helpers to `_shared.py` |
| new `cgfd2d/numeric.py` | new | shared `f32` helper (exact `np.float32` semantics) |
| new `cgfd2d/io/{text,station}.py` | new | shared text reader and station parser |
| new `cgfd2d/post/_shared.py` | new | shared config/event/colormap helpers |

### 4.2 C++ files

| Current file | Target | Action |
|---|---|---|
| `src_cpp/include/constants.hpp` | `include/cgfd2d/constants.hpp` | move; keep constants/values unchanged |
| `src_cpp/include/fd_operators.hpp` | `include/cgfd2d/fd_operators.hpp` | move; update include paths |
| `src_cpp/include/grid.hpp` | `include/cgfd2d/grid.hpp` | move; optionally forward-declare/reduce `fd_operators.hpp` dependency only if no behavior change |
| `src_cpp/include/medium.hpp` | `include/cgfd2d/medium_types.hpp` + `include/cgfd2d/medium.hpp` | split enums/models from `Medium` class; keep names/fields/API |
| `src_cpp/include/boundary.hpp` | `include/cgfd2d/boundary.hpp` | move; preserve public members/layout |
| `src_cpp/include/source.hpp` | `include/cgfd2d/source.hpp` | move; preserve API |
| `src_cpp/include/solver.hpp` | `include/cgfd2d/simulation.hpp` + `include/cgfd2d/solver.hpp` | move DTOs to simulation.hpp; solver.hpp declares `run_simulation` only |
| `src_cpp/fd_operators.cpp` | `core/fd_operators.cpp` | move verbatim |
| `src_cpp/grid.cpp` | `core/grid.cpp` | move verbatim; later replace exact literal `3/6` with `NGHOST` only after bitwise check |
| `src_cpp/medium.cpp` | `medium/medium.cpp` + `medium/medium_gmb.cpp` | move core methods and GMB fitting; preserve expressions/order |
| `src_cpp/media_discretize.cpp` | `medium/{media_internal.hpp,media_geometry.cpp,media_convert.cpp,media_layer.cpp,media_grid.cpp,media_dispatch.cpp}` | move helpers/functions verbatim; update internal declarations |
| `src_cpp/source.cpp` | `source/{wavelets.cpp,source_build.cpp}` | move wavelet/interp and source build separately; preserve expressions and printed messages |
| `src_cpp/boundary.cpp` | `boundary/boundary.cpp` | move; keep helper functions and order verbatim |
| `src_cpp/solver.cpp` | `solver/{run_context.hpp,kernels.cpp,simulation.cpp,sampling.cpp}` | move `RunContext`/RHS/onestage/zero_edge to `kernels.cpp`, setup/time loop to `simulation.cpp`, sampling optionally to `sampling.cpp`; keep exact code/order |
| `src_cpp/pybind_module.cpp` | `bindings/{converters.hpp,converters.cpp,module.cpp}` | move conversion/serialization to converters; module bindings only; preserve module/method names |
| `setup.py` | update source/include lists | keep `-std=c++17 -O3`, extension name `cgfd2d_cpu` |
| `pyproject.toml` | unchanged (or package metadata only) | no dependency/build-system change |

### 4.3 Tests, benchmark, docs

| Current file/path | Target | Action |
|---|---|---|
| `tests/test_*.py` | unchanged paths/names | keep 30 tests; update imports only if private symbols moved; public facades should make most unchanged |
| `tests/compare_baselines.py` | unchanged path and CLI | keep all comparison/report behavior; optionally split helpers into `tests/tools/` with wrapper; default paths unchanged |
| `benchmark/cases/`, `benchmark/assets/`, `benchmark/reference_output/` | unchanged | never modify reference data during structure refactor |
| `benchmark/COMPARISON.md` | unchanged content or regenerated identically | preserve final report |
| `benchmark/README.md`, `benchmark/.gitignore` | unchanged paths | update wording only if implementation changes documented commands (not planned) |
| `example/grid_import/` | unchanged | do not touch |
| `README.md` | unchanged path | update structure paths, stale task status, tolerance statement |
| `REFACTOR_PLAN.md` | unchanged path | append structure refactor log/section; keep historical content |
| `.gitignore` | unchanged | keep ignoring build/so/output cache |

## 5. Step-by-Step Implementation Order and Verification

Each step is committed and pushed separately. All verification runs are
serial. After each step, rebuild the extension, run all unit tests, rerun all
71 benchmark cases into `benchmark/output/`, and compare with
`tests/compare_baselines.py` using the original target `5e-5` and upper limit
`1e-4`. Record per-step maximum `max_abs/max|ref|` and `rel_L2` (and the
worst case/component) in the implementation log (and refresh
`benchmark/COMPARISON.md` when the solver changes). If a component exceeds
`1e-4`, attempt at most two fix rounds; if still failing, record the case,
component, error, and cause truthfully without relaxing thresholds.

### Step 0 -- Baseline snapshot and guardrails

- Record the approved base commit (`ccbf420`) and current working tree.
- Verify the baseline suite and reference outputs before refactoring:
  build extension, run 30 unit tests, and run/compare all 71 cases serially
  (or confirm the existing baseline report; the first changed step must run
  all 71). Never modify `benchmark/reference_output/`, case configs, assets,
  or the original C reference tree.
- Keep rollback base hash `ccbf420`.

Verification: baseline commands pass and reference files are unmodified.

### Step 1 -- Python package refactor: shared helpers, I/O, config, solver, post

- Add `cgfd2d/numeric.py` (shared `f32` helper) and `cgfd2d/io/` package:
  `text.py` (shared exact comment/blank-line readers),
  `netcdf.py` (move from `io_netcdf.py`; remove provably unused
  `read_media_file`), `media.py`, `source.py`, `station.py` (from
  `solver.py`), `sac.py` (remove unused imports).
- Add compatibility facades at old paths
  (`io_netcdf.py`, `media_io.py`, `source_io.py`, `sac.py`) re-exporting the
  public API.
- Split `config.py` into `cgfd2d/config/{__init__,schema,sections,parser}.py`
  preserving validation order, float32 conversions, dict shape and
  `remove_comment_keys`/`parse_config`/`load_config`.
- Split `solver.py` into `cgfd2d/solver/{__init__,runner,setup,time,outputs,
  strain}.py`; move output writing and strain math out of the runner; preserve
  public aliases `run_config`, `run_from_config_file`,
  `parse_station_file`, `_keep_three_digits`.
- Add `cgfd2d/post/_shared.py` for raw config load, first non-comment event
  line, and colormap alias; deduplicate `post/netcdf_io.py` and
  `draw_*.py`, and share 1-based slice arithmetic with `io/netcdf.py`.
- Verify old import paths and CLI; run unit tests and all 71 cases; record
  maximum errors.

### Step 2 -- C++ headers, core/medium/source/boundary modules, and bindings

- Move public headers under `src_cpp/include/cgfd2d/`; split `medium.hpp`
  into `medium_types.hpp` + `medium.hpp` and `solver.hpp` into
  `simulation.hpp` + `solver.hpp`.
- Reorganize sources: `core/{fd_operators,grid}.cpp`,
  `medium/{medium,medium_gmb}.cpp` and media discretization split into
  `media_internal.hpp`, `media_geometry.cpp`, `media_convert.cpp`,
  `media_eval.cpp`, `media_layer.cpp`, `media_grid.cpp`,
  `media_dispatch.cpp`; `boundary/boundary.cpp`;
  `source/{wavelets,source_build}.cpp`; move pybind conversion/serialization to
  `bindings/{converters.hpp,converters.cpp}` and keep
  `bindings/module.cpp` for bindings only.
- Update `setup.py` source/include lists; keep `-std=c++17 -O3` and module
  name `cgfd2d_cpu`.
- Verify clean rebuild, 30 unit tests, all 71 cases; record maximum errors.

### Step 3 -- Solver split and final code cleanup

- Split `solver.cpp` into `solver/run_context.hpp` (internal driver state and
  helper declarations), `solver/kernels.cpp` (RHS/onestage/zero_edge), and
  `solver/simulation.cpp` (setup, time loop, output sampling); optionally
  extract sampling helpers into `solver/sampling.cpp` for clarity.
- Remove dead variables such as `has_strain_sac`; replace exact repeated
  layout literals (`3`/`6`) with named constants where it improves clarity.
- Verify clean rebuild, 30 unit tests, all 71 cases; record maximum errors.

### Step 4 -- Documentation, final verification, and completion

- Update `README.md` (new layout, stale task status/tolerance statements),
  `benchmark/README.md` if needed, and append the structure-refactor log
  with per-step maximum error records to `REFACTOR_PLAN.md`.
- Final serial run: unit tests and all 71 cases; regenerate/verify
  `benchmark/COMPARISON.md` and inspect `git diff` for structural/doc scope.
- Commit and push the final step.

## 6. Compatibility Notes and Intentional Non-Compatible Details

Preserved by design:

- `python3 -m cgfd2d <config.json> [--quiet]`;
- all JSON config keys and semantics (including accepted typo `inteval` and
  legacy `elastic_viscoelastic_iso` spelling);
- input formats and station/source/media parsing behavior and error text
  where practical;
- output file names, NetCDF dimensions/variables/attributes, SAC 632-byte
  header/data layout;
- package name `cgfd2d`, extension name `cgfd2d_cpu`, namespace `cgfd2d`,
  public class/method names and legacy C++/pybind wrappers;
- top-level Python imports `cgfd2d.config`, `cgfd2d.solver`,
  `cgfd2d.io_netcdf`, `cgfd2d.media_io`, `cgfd2d.source_io`, `cgfd2d.sac`,
  `cgfd2d.post` and public re-exports;
- `tests/` file names, test command, and `tests/compare_baselines.py` CLI;
- benchmark case/asset/reference paths.

Intentional internal-only changes/limits:

- Physical source paths of Python modules and C++ files change as listed in
  section 4; external code reaching into private helpers or old C++ header
  paths is not guaranteed. Public compatibility facades cover documented and
  test-used names.
- `config.py`/`solver.py` become packages; public imports/attributes are
  kept, but internal module paths and `__file__` differ.
- Unused `io_netcdf.read_media_file` and unused imports are removed; a thin
  facade alias can be kept if external use requires it.
- C++ object files/compile paths change; users rebuild with
  `python3 setup.py build_ext --inplace`. No ABI promise across old layout.
- Numerical implementation may be simplified/reorganized under the relaxed
  criteria; outputs are expected to remain within target `5e-5` / limit
  `1e-4` against the original C references, but bitwise identity is no
  longer a requirement.

## 7. Risks and Rollback Strategy

| Risk | Mitigation | Rollback |
|---|---|---|
| Numerical behavior changes when reorganizing C++ or Python | Keep numerical logic encapsulated in solver/medium modules; verify all 71 cases after each step with target 5e-5/limit 1e-4; inspect largest-error cases and fix up to two rounds | Revert the offending step commit or selectively restore the affected module from `git`; rerun tests and all 71 cases |
| Python float/rounding/parser behavior changes | Move parser/config logic with exact semantics; test config normalization and unit suite; compare baselines | Revert the step; restore modules from git; rerun |
| Output layout/bytes changes | Keep output writers unchanged except file organization; structural checks in compare script | Revert output step; restore writer code |
| Import/CLI breakage from package moves | Keep public facades/aliases and extension name; test from clean build/import | Revert module split; restore top-level files |
| Circular imports in Python packages | Enforce dependency direction in section 3.4; test imports directly | Revert offending import move |
| Header/include or link mistakes break build | Update `setup.py` and all includes in one commit; clean rebuild | Revert build/header step |
| Hidden behavior in `post` 1-based indexing | Preserve slicing formulas; test post unit suite and gathered arrays | Revert post step |
| Tests/references accidentally modified | Never touch `benchmark/reference_output/`, assets, case configs; check git status/diff | Restore from git; rerun baselines |
| Performance regression from extra indirection | Keep hot kernels grouped; run one serial timing sanity check on b01 if needed | Revert or inline affected code; rerun |

Rollback safety net: each implementation step is a separate commit on a
working branch; pre-refactor commit `ccbf420` is the ultimate rollback point.
Reference outputs are never modified during the refactor.

## 8. Definition of Done

- Target Python/C++ modular structure implemented (or refined equivalently)
  with clear responsibilities, explicit interfaces, deduplicated helpers,
  and consistent naming.
- Clean build succeeds with `-std=c++17 -O3` and extension name `cgfd2d_cpu`.
- All 30 unit tests pass serially.
- All 71 baseline cases (b01-b09 and 62 p2_*) pass `tests/compare_baselines.py`
  with structural PASS and both metrics within the FP32 target `5e-5`
  (upper limit `1e-4`; thresholds unchanged). Per-step maximum errors are
  recorded; any unresolved `>1e-4` failures would be documented truthfully.
- CLI/config/input/output compatibility preserved; facades verified.
- `README.md`, `REFACTOR_PLAN.md`, `benchmark/README.md` updated; reference
  files untouched; each step committed and pushed.

## 9. Structure Refactor Implementation Log

### Step 1 -- Python package refactor (completed)

- Added `cgfd2d/numeric.py` (`f32`), `cgfd2d/io/` (`text`, `netcdf`,
  `media`, `source`, `station`, `sac`), and compatibility facades at the
  old module paths (`io_netcdf.py`, `media_io.py`, `source_io.py`,
  `sac.py`).
- Split `config.py` into `cgfd2d/config/{schema,sections,parser,__init__}.py`
  and `solver.py` into
  `cgfd2d/solver/{runner,setup,time,outputs,strain,__init__}.py`; moved
  station parsing to `io/station.py` and unified post helpers in
  `cgfd2d/post/_shared.py`.
- Verification: `MPLBACKEND=Agg python3 -m unittest discover -s tests -v`
  -> 30 tests OK; all 71 benchmark cases rerun serially and compared with
  `tests/compare_baselines.py` -> 71/71 PASS, all components
  `max_abs/max|ref| = 0.0` and `rel_L2 = 0.0` (worst `0.0`; 0 failures).

### Step 2 -- C++ headers/modules and bindings refactor (completed)

- Moved public headers to `src_cpp/include/cgfd2d/`; split `medium.hpp`
  into `medium_types.hpp` + `medium.hpp` and `solver.hpp` into
  `simulation.hpp` + `solver.hpp`; reduced `grid.hpp` coupling via a
  forward declaration of `FdScheme`.
- Reorganized sources into `core/` (`fd_operators.cpp`, `grid.cpp`),
  `medium/` (`medium.cpp`, `medium_gmb.cpp`, `media_internal.hpp`,
  `media_geometry.cpp`, `media_convert.cpp`, `media_eval.cpp`,
  `media_layer.cpp`, `media_grid.cpp`, `media_dispatch.cpp`),
  `source/` (`wavelets.cpp`, `source_build.cpp`), `boundary/`, and
  `bindings/` (`converters.hpp/.cpp`, `module.cpp`).
- Verification: clean rebuild with `-std=c++17 -O3` succeeded; 30 tests
  OK; all 71 cases rerun serially and compared -> 71/71 PASS, all
  components `max_abs/max|ref| = 0.0` and `rel_L2 = 0.0` (worst `0.0`;
  0 failures).

### Step 3 -- Solver split and cleanup (completed)

- Split `solver.cpp` into `solver/run_context.hpp` (helper functions and
  internal `RunContext` declaration), `solver/kernels.cpp` (RHS/onestage and
  edge zeroing), and `solver/simulation.cpp` (`run_simulation` setup, time
  loop, and output sampling).
- Removed the dead `has_strain_sac` variable.
- Verification: clean rebuild succeeded; 30 tests OK; all 71 cases rerun
  serially and compared -> 71/71 PASS, all components
  `max_abs/max|ref| = 0.0` and `rel_L2 = 0.0` (worst `0.0`; 0 failures).
