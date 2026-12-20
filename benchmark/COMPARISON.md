# Baseline Numerical Comparison (cgfd2d vs CGFD2D-elastic C)

- Generated: 2026-12-20 15:42:54 UTC
- Reference root: `/data/lihl/code/CGFD2D-elastic/benchmark/output`
- Candidate root: `benchmark/output`
- Precision: FP32 single precision end-to-end
- Error measures per component: `max_abs/max|ref|` = max|new-ref| / max|ref|; `rel_L2` = ||new-ref||_2 / ||ref||_2
- Acceptance criteria: target <= 5e-05, upper limit <= 1e-04 (both measures). Values > upper limit are FAIL.
- SAC components are aggregated over all station files (`SAC station: <cmp>`) and all receiver-line files (`SAC line: <cmp>`) of the case; NetCDF rows are per variable.
- All numbers below are computed by `tests/compare_baselines.py` from the actual output files.

## Summary

| Case | Components checked | Worst max_abs/max|ref| | Worst rel_L2 | Structural check | Overall |
|---|---|---|---|---|---|
| b01_cart_cfspml_analytic_code | 26 | 0.000000e+00 | 0.000000e+00 | PASS | PASS |
| b02_cart_ablexp_analytic_code | 26 | 0.000000e+00 | 0.000000e+00 | PASS | PASS |
| b03_import_cfspml_analytic_code | 26 | 0.000000e+00 | 0.000000e+00 | PASS | PASS |
| b04_import_ablexp_analytic_code | 26 | 0.000000e+00 | 0.000000e+00 | PASS | PASS |
| b05_cart_cfspml_discrete_code | 26 | 0.000000e+00 | 0.000000e+00 | PASS | PASS |
| b06_cart_cfspml_analytic_import_media | 26 | 0.000000e+00 | 0.000000e+00 | PASS | PASS |
| b07_cart_cfspml_analytic_layer_media | 26 | 0.000000e+00 | 0.000000e+00 | PASS | PASS |
| b08_cart_cfspml_analytic_grid_media | 26 | 0.000000e+00 | 0.000000e+00 | PASS | PASS |
| b09_import_ablexp_discrete_layer_media | 26 | 0.000000e+00 | 0.000000e+00 | PASS | PASS |

## b01_cart_cfspml_analytic_code

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/b01_cart_cfspml_analytic_code`  
Candidate: `benchmark/output/b01_cart_cfspml_analytic_code`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: lambda | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: mu | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume_vel.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume_vel.nc: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume_vel.nc: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Exx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Ezz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Exz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## b02_cart_ablexp_analytic_code

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/b02_cart_ablexp_analytic_code`  
Candidate: `benchmark/output/b02_cart_ablexp_analytic_code`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: lambda | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: mu | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume_vel.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume_vel.nc: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume_vel.nc: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Exx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Ezz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Exz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## b03_import_cfspml_analytic_code

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/b03_import_cfspml_analytic_code`  
Candidate: `benchmark/output/b03_import_cfspml_analytic_code`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: lambda | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: mu | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume_vel.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume_vel.nc: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume_vel.nc: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Exx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Ezz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Exz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## b04_import_ablexp_analytic_code

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/b04_import_ablexp_analytic_code`  
Candidate: `benchmark/output/b04_import_ablexp_analytic_code`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: lambda | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: mu | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume_vel.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume_vel.nc: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume_vel.nc: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Exx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Ezz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Exz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## b05_cart_cfspml_discrete_code

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/b05_cart_cfspml_discrete_code`  
Candidate: `benchmark/output/b05_cart_cfspml_discrete_code`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: lambda | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: mu | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume_vel.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume_vel.nc: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume_vel.nc: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Exx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Ezz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Exz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## b06_cart_cfspml_analytic_import_media

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/b06_cart_cfspml_analytic_import_media`  
Candidate: `benchmark/output/b06_cart_cfspml_analytic_import_media`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: lambda | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: mu | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume_vel.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume_vel.nc: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume_vel.nc: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Exx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Ezz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Exz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## b07_cart_cfspml_analytic_layer_media

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/b07_cart_cfspml_analytic_layer_media`  
Candidate: `benchmark/output/b07_cart_cfspml_analytic_layer_media`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: lambda | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: mu | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume_vel.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume_vel.nc: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume_vel.nc: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Exx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Ezz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Exz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## b08_cart_cfspml_analytic_grid_media

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/b08_cart_cfspml_analytic_grid_media`  
Candidate: `benchmark/output/b08_cart_cfspml_analytic_grid_media`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: lambda | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: mu | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume_vel.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume_vel.nc: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume_vel.nc: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Exx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Ezz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Exz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## b09_import_ablexp_discrete_layer_media

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/b09_import_ablexp_discrete_layer_media`  
Candidate: `benchmark/output/b09_import_ablexp_discrete_layer_media`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: lambda | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: mu | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume_vel.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume_vel.nc: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume_vel.nc: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Exx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Ezz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Exz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

