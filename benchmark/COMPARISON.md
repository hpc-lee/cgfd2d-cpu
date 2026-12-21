# Numerical Comparison (cgfd2d vs Reference Solution)

- Generated: 2026-12-21 02:18:11 UTC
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
| p2_acoustic_code | 19 | 0.000000e+00 | 0.000000e+00 | PASS | PASS |
| p2_acoustic_force | 19 | 0.000000e+00 | 0.000000e+00 | PASS | PASS |
| p2_acoustic_grid_ari | 19 | 0.000000e+00 | 0.000000e+00 | PASS | PASS |
| p2_acoustic_grid_har | 19 | 0.000000e+00 | 0.000000e+00 | PASS | PASS |
| p2_acoustic_grid_loc | 19 | 0.000000e+00 | 0.000000e+00 | PASS | PASS |
| p2_acoustic_import | 19 | 0.000000e+00 | 0.000000e+00 | PASS | PASS |
| p2_acoustic_layer_ari | 19 | 0.000000e+00 | 0.000000e+00 | PASS | PASS |
| p2_acoustic_layer_har | 19 | 0.000000e+00 | 0.000000e+00 | PASS | PASS |
| p2_acoustic_layer_loc | 19 | 0.000000e+00 | 0.000000e+00 | PASS | PASS |
| p2_acoustic_snapshot_strain | 17 | 0.000000e+00 | 0.000000e+00 | PASS | PASS |
| p2_aniso_code | 30 | 0.000000e+00 | 0.000000e+00 | PASS | PASS |
| p2_aniso_grid_cij_ari | 30 | 0.000000e+00 | 0.000000e+00 | PASS | PASS |
| p2_aniso_grid_cij_har | 30 | 0.000000e+00 | 0.000000e+00 | PASS | PASS |
| p2_aniso_grid_cij_loc | 30 | 0.000000e+00 | 0.000000e+00 | PASS | PASS |
| p2_aniso_grid_iso_tti | 30 | 0.000000e+00 | 0.000000e+00 | PASS | PASS |
| p2_aniso_grid_tti_bond_ari | 30 | 0.000000e+00 | 0.000000e+00 | PASS | PASS |
| p2_aniso_grid_tti_bond_har | 30 | 0.000000e+00 | 0.000000e+00 | PASS | PASS |
| p2_aniso_grid_tti_bond_loc | 30 | 0.000000e+00 | 0.000000e+00 | PASS | PASS |
| p2_aniso_grid_tti_thomsen_ari | 30 | 0.000000e+00 | 0.000000e+00 | PASS | PASS |
| p2_aniso_grid_tti_thomsen_har | 30 | 0.000000e+00 | 0.000000e+00 | PASS | PASS |
| p2_aniso_grid_tti_thomsen_loc | 30 | 0.000000e+00 | 0.000000e+00 | PASS | PASS |
| p2_aniso_grid_vti_tti | 30 | 0.000000e+00 | 0.000000e+00 | PASS | PASS |
| p2_aniso_import | 30 | 0.000000e+00 | 0.000000e+00 | PASS | PASS |
| p2_aniso_layer_cij_ari | 30 | 0.000000e+00 | 0.000000e+00 | PASS | PASS |
| p2_aniso_layer_cij_har | 30 | 0.000000e+00 | 0.000000e+00 | PASS | PASS |
| p2_aniso_layer_cij_loc | 30 | 0.000000e+00 | 0.000000e+00 | PASS | PASS |
| p2_aniso_layer_iso_tti | 30 | 0.000000e+00 | 0.000000e+00 | PASS | PASS |
| p2_aniso_layer_tti_bond_ari | 30 | 0.000000e+00 | 0.000000e+00 | PASS | PASS |
| p2_aniso_layer_tti_bond_har | 30 | 0.000000e+00 | 0.000000e+00 | PASS | PASS |
| p2_aniso_layer_tti_bond_loc | 30 | 0.000000e+00 | 0.000000e+00 | PASS | PASS |
| p2_aniso_layer_tti_thomsen_ari | 30 | 0.000000e+00 | 0.000000e+00 | PASS | PASS |
| p2_aniso_layer_tti_thomsen_har | 30 | 0.000000e+00 | 0.000000e+00 | PASS | PASS |
| p2_aniso_layer_tti_thomsen_loc | 30 | 0.000000e+00 | 0.000000e+00 | PASS | PASS |
| p2_aniso_layer_vti_tti | 30 | 0.000000e+00 | 0.000000e+00 | PASS | PASS |
| p2_eliso_grid_ari | 29 | 0.000000e+00 | 0.000000e+00 | PASS | PASS |
| p2_eliso_grid_har | 29 | 0.000000e+00 | 0.000000e+00 | PASS | PASS |
| p2_eliso_layer_ari | 29 | 0.000000e+00 | 0.000000e+00 | PASS | PASS |
| p2_eliso_layer_har | 29 | 0.000000e+00 | 0.000000e+00 | PASS | PASS |
| p2_visco_gmb_ablexp | 44 | 0.000000e+00 | 0.000000e+00 | PASS | PASS |
| p2_visco_gmb_code | 44 | 0.000000e+00 | 0.000000e+00 | PASS | PASS |
| p2_visco_gmb_import | 44 | 0.000000e+00 | 0.000000e+00 | PASS | PASS |
| p2_visco_graves_code | 27 | 0.000000e+00 | 0.000000e+00 | PASS | PASS |
| p2_vti_code | 28 | 0.000000e+00 | 0.000000e+00 | PASS | PASS |
| p2_vti_grid_cij_ari | 28 | 0.000000e+00 | 0.000000e+00 | PASS | PASS |
| p2_vti_grid_cij_har | 28 | 0.000000e+00 | 0.000000e+00 | PASS | PASS |
| p2_vti_grid_cij_loc | 28 | 0.000000e+00 | 0.000000e+00 | PASS | PASS |
| p2_vti_grid_prem_ari | 28 | 0.000000e+00 | 0.000000e+00 | PASS | PASS |
| p2_vti_grid_prem_har | 28 | 0.000000e+00 | 0.000000e+00 | PASS | PASS |
| p2_vti_grid_prem_loc | 28 | 0.000000e+00 | 0.000000e+00 | PASS | PASS |
| p2_vti_grid_thomsen_ari | 28 | 0.000000e+00 | 0.000000e+00 | PASS | PASS |
| p2_vti_grid_thomsen_har | 28 | 0.000000e+00 | 0.000000e+00 | PASS | PASS |
| p2_vti_grid_thomsen_loc | 28 | 0.000000e+00 | 0.000000e+00 | PASS | PASS |
| p2_vti_import | 28 | 0.000000e+00 | 0.000000e+00 | PASS | PASS |
| p2_vti_layer_cij_ari | 28 | 0.000000e+00 | 0.000000e+00 | PASS | PASS |
| p2_vti_layer_cij_har | 28 | 0.000000e+00 | 0.000000e+00 | PASS | PASS |
| p2_vti_layer_cij_loc | 28 | 0.000000e+00 | 0.000000e+00 | PASS | PASS |
| p2_vti_layer_prem_ari | 28 | 0.000000e+00 | 0.000000e+00 | PASS | PASS |
| p2_vti_layer_prem_har | 28 | 0.000000e+00 | 0.000000e+00 | PASS | PASS |
| p2_vti_layer_prem_loc | 28 | 0.000000e+00 | 0.000000e+00 | PASS | PASS |
| p2_vti_layer_thomsen_ari | 28 | 0.000000e+00 | 0.000000e+00 | PASS | PASS |
| p2_vti_layer_thomsen_har | 28 | 0.000000e+00 | 0.000000e+00 | PASS | PASS |
| p2_vti_layer_thomsen_loc | 28 | 0.000000e+00 | 0.000000e+00 | PASS | PASS |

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
| SAC station: Exx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Exz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Ezz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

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
| SAC station: Exx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Exz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Ezz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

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
| SAC station: Exx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Exz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Ezz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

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
| SAC station: Exx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Exz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Ezz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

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
| SAC station: Exx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Exz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Ezz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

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
| SAC station: Exx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Exz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Ezz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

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
| SAC station: Exx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Exz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Ezz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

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
| SAC station: Exx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Exz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Ezz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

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
| SAC station: Exx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Exz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Ezz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_acoustic_code

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_acoustic_code`  
Candidate: `benchmark/output/p2_acoustic_code`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: kappa | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Tii | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: P | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: P | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_acoustic_force

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_acoustic_force`  
Candidate: `benchmark/output/p2_acoustic_force`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: kappa | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Tii | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: P | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: P | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_acoustic_grid_ari

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_acoustic_grid_ari`  
Candidate: `benchmark/output/p2_acoustic_grid_ari`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: kappa | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Tii | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: P | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: P | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_acoustic_grid_har

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_acoustic_grid_har`  
Candidate: `benchmark/output/p2_acoustic_grid_har`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: kappa | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Tii | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: P | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: P | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_acoustic_grid_loc

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_acoustic_grid_loc`  
Candidate: `benchmark/output/p2_acoustic_grid_loc`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: kappa | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Tii | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: P | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: P | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_acoustic_import

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_acoustic_import`  
Candidate: `benchmark/output/p2_acoustic_import`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: kappa | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Tii | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: P | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: P | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_acoustic_layer_ari

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_acoustic_layer_ari`  
Candidate: `benchmark/output/p2_acoustic_layer_ari`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: kappa | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Tii | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: P | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: P | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_acoustic_layer_har

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_acoustic_layer_har`  
Candidate: `benchmark/output/p2_acoustic_layer_har`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: kappa | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Tii | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: P | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: P | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_acoustic_layer_loc

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_acoustic_layer_loc`  
Candidate: `benchmark/output/p2_acoustic_layer_loc`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: kappa | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Tii | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: P | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: P | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_acoustic_snapshot_strain

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_acoustic_snapshot_strain`  
Candidate: `benchmark/output/p2_acoustic_snapshot_strain`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: kappa | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Eii | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: P | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: P | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_aniso_code

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_aniso_code`  
Candidate: `benchmark/output/p2_aniso_code`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c11 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c13 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c15 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c33 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c35 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c55 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_aniso_grid_cij_ari

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_aniso_grid_cij_ari`  
Candidate: `benchmark/output/p2_aniso_grid_cij_ari`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c11 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c13 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c15 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c33 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c35 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c55 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_aniso_grid_cij_har

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_aniso_grid_cij_har`  
Candidate: `benchmark/output/p2_aniso_grid_cij_har`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c11 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c13 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c15 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c33 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c35 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c55 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_aniso_grid_cij_loc

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_aniso_grid_cij_loc`  
Candidate: `benchmark/output/p2_aniso_grid_cij_loc`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c11 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c13 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c15 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c33 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c35 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c55 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_aniso_grid_iso_tti

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_aniso_grid_iso_tti`  
Candidate: `benchmark/output/p2_aniso_grid_iso_tti`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c11 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c13 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c15 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c33 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c35 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c55 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_aniso_grid_tti_bond_ari

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_aniso_grid_tti_bond_ari`  
Candidate: `benchmark/output/p2_aniso_grid_tti_bond_ari`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c11 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c13 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c15 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c33 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c35 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c55 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_aniso_grid_tti_bond_har

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_aniso_grid_tti_bond_har`  
Candidate: `benchmark/output/p2_aniso_grid_tti_bond_har`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c11 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c13 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c15 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c33 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c35 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c55 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_aniso_grid_tti_bond_loc

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_aniso_grid_tti_bond_loc`  
Candidate: `benchmark/output/p2_aniso_grid_tti_bond_loc`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c11 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c13 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c15 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c33 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c35 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c55 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_aniso_grid_tti_thomsen_ari

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_aniso_grid_tti_thomsen_ari`  
Candidate: `benchmark/output/p2_aniso_grid_tti_thomsen_ari`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c11 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c13 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c15 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c33 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c35 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c55 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_aniso_grid_tti_thomsen_har

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_aniso_grid_tti_thomsen_har`  
Candidate: `benchmark/output/p2_aniso_grid_tti_thomsen_har`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c11 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c13 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c15 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c33 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c35 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c55 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_aniso_grid_tti_thomsen_loc

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_aniso_grid_tti_thomsen_loc`  
Candidate: `benchmark/output/p2_aniso_grid_tti_thomsen_loc`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c11 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c13 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c15 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c33 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c35 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c55 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_aniso_grid_vti_tti

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_aniso_grid_vti_tti`  
Candidate: `benchmark/output/p2_aniso_grid_vti_tti`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c11 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c13 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c15 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c33 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c35 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c55 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_aniso_import

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_aniso_import`  
Candidate: `benchmark/output/p2_aniso_import`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c11 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c13 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c15 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c33 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c35 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c55 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_aniso_layer_cij_ari

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_aniso_layer_cij_ari`  
Candidate: `benchmark/output/p2_aniso_layer_cij_ari`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c11 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c13 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c15 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c33 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c35 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c55 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_aniso_layer_cij_har

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_aniso_layer_cij_har`  
Candidate: `benchmark/output/p2_aniso_layer_cij_har`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c11 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c13 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c15 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c33 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c35 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c55 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_aniso_layer_cij_loc

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_aniso_layer_cij_loc`  
Candidate: `benchmark/output/p2_aniso_layer_cij_loc`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c11 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c13 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c15 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c33 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c35 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c55 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_aniso_layer_iso_tti

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_aniso_layer_iso_tti`  
Candidate: `benchmark/output/p2_aniso_layer_iso_tti`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c11 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c13 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c15 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c33 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c35 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c55 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_aniso_layer_tti_bond_ari

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_aniso_layer_tti_bond_ari`  
Candidate: `benchmark/output/p2_aniso_layer_tti_bond_ari`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c11 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c13 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c15 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c33 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c35 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c55 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_aniso_layer_tti_bond_har

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_aniso_layer_tti_bond_har`  
Candidate: `benchmark/output/p2_aniso_layer_tti_bond_har`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c11 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c13 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c15 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c33 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c35 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c55 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_aniso_layer_tti_bond_loc

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_aniso_layer_tti_bond_loc`  
Candidate: `benchmark/output/p2_aniso_layer_tti_bond_loc`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c11 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c13 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c15 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c33 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c35 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c55 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_aniso_layer_tti_thomsen_ari

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_aniso_layer_tti_thomsen_ari`  
Candidate: `benchmark/output/p2_aniso_layer_tti_thomsen_ari`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c11 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c13 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c15 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c33 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c35 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c55 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_aniso_layer_tti_thomsen_har

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_aniso_layer_tti_thomsen_har`  
Candidate: `benchmark/output/p2_aniso_layer_tti_thomsen_har`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c11 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c13 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c15 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c33 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c35 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c55 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_aniso_layer_tti_thomsen_loc

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_aniso_layer_tti_thomsen_loc`  
Candidate: `benchmark/output/p2_aniso_layer_tti_thomsen_loc`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c11 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c13 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c15 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c33 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c35 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c55 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_aniso_layer_vti_tti

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_aniso_layer_vti_tti`  
Candidate: `benchmark/output/p2_aniso_layer_vti_tti`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c11 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c13 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c15 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c33 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c35 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c55 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_eliso_grid_ari

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_eliso_grid_ari`  
Candidate: `benchmark/output/p2_eliso_grid_ari`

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
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Exx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Exz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Ezz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_eliso_grid_har

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_eliso_grid_har`  
Candidate: `benchmark/output/p2_eliso_grid_har`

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
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Exx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Exz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Ezz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_eliso_layer_ari

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_eliso_layer_ari`  
Candidate: `benchmark/output/p2_eliso_layer_ari`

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
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Exx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Exz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Ezz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_eliso_layer_har

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_eliso_layer_har`  
Candidate: `benchmark/output/p2_eliso_layer_har`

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
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Exx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Exz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Ezz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_visco_gmb_ablexp

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_visco_gmb_ablexp`  
Candidate: `benchmark/output/p2_visco_gmb_ablexp`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: lambda | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: mu | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: Qp | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: Qs | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: Ylam1 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: Ymu1 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: Ylam2 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: Ymu2 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Jxx1 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Jxx2 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Jxz1 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Jxz2 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Jzz1 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Jzz2 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Jxx1 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Jxx2 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Jxz1 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Jxz2 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Jzz1 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Jzz2 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_visco_gmb_code

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_visco_gmb_code`  
Candidate: `benchmark/output/p2_visco_gmb_code`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: lambda | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: mu | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: Qp | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: Qs | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: Ylam1 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: Ymu1 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: Ylam2 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: Ymu2 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Jxx1 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Jxx2 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Jxz1 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Jxz2 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Jzz1 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Jzz2 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Jxx1 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Jxx2 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Jxz1 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Jxz2 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Jzz1 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Jzz2 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_visco_gmb_import

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_visco_gmb_import`  
Candidate: `benchmark/output/p2_visco_gmb_import`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: lambda | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: mu | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: Qp | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: Qs | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: Ylam1 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: Ymu1 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: Ylam2 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: Ymu2 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Jxx1 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Jxx2 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Jxz1 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Jxz2 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Jzz1 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Jzz2 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Jxx1 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Jxx2 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Jxz1 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Jxz2 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Jzz1 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Jzz2 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_visco_graves_code

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_visco_graves_code`  
Candidate: `benchmark/output/p2_visco_graves_code`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: lambda | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: mu | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: Qs | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_vti_code

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_vti_code`  
Candidate: `benchmark/output/p2_vti_code`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c11 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c13 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c33 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c55 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_vti_grid_cij_ari

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_vti_grid_cij_ari`  
Candidate: `benchmark/output/p2_vti_grid_cij_ari`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c11 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c13 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c33 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c55 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_vti_grid_cij_har

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_vti_grid_cij_har`  
Candidate: `benchmark/output/p2_vti_grid_cij_har`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c11 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c13 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c33 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c55 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_vti_grid_cij_loc

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_vti_grid_cij_loc`  
Candidate: `benchmark/output/p2_vti_grid_cij_loc`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c11 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c13 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c33 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c55 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_vti_grid_prem_ari

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_vti_grid_prem_ari`  
Candidate: `benchmark/output/p2_vti_grid_prem_ari`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c11 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c13 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c33 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c55 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_vti_grid_prem_har

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_vti_grid_prem_har`  
Candidate: `benchmark/output/p2_vti_grid_prem_har`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c11 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c13 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c33 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c55 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_vti_grid_prem_loc

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_vti_grid_prem_loc`  
Candidate: `benchmark/output/p2_vti_grid_prem_loc`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c11 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c13 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c33 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c55 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_vti_grid_thomsen_ari

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_vti_grid_thomsen_ari`  
Candidate: `benchmark/output/p2_vti_grid_thomsen_ari`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c11 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c13 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c33 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c55 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_vti_grid_thomsen_har

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_vti_grid_thomsen_har`  
Candidate: `benchmark/output/p2_vti_grid_thomsen_har`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c11 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c13 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c33 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c55 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_vti_grid_thomsen_loc

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_vti_grid_thomsen_loc`  
Candidate: `benchmark/output/p2_vti_grid_thomsen_loc`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c11 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c13 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c33 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c55 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_vti_import

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_vti_import`  
Candidate: `benchmark/output/p2_vti_import`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c11 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c13 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c33 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c55 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_vti_layer_cij_ari

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_vti_layer_cij_ari`  
Candidate: `benchmark/output/p2_vti_layer_cij_ari`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c11 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c13 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c33 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c55 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_vti_layer_cij_har

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_vti_layer_cij_har`  
Candidate: `benchmark/output/p2_vti_layer_cij_har`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c11 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c13 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c33 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c55 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_vti_layer_cij_loc

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_vti_layer_cij_loc`  
Candidate: `benchmark/output/p2_vti_layer_cij_loc`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c11 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c13 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c33 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c55 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_vti_layer_prem_ari

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_vti_layer_prem_ari`  
Candidate: `benchmark/output/p2_vti_layer_prem_ari`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c11 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c13 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c33 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c55 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_vti_layer_prem_har

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_vti_layer_prem_har`  
Candidate: `benchmark/output/p2_vti_layer_prem_har`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c11 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c13 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c33 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c55 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_vti_layer_prem_loc

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_vti_layer_prem_loc`  
Candidate: `benchmark/output/p2_vti_layer_prem_loc`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c11 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c13 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c33 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c55 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_vti_layer_thomsen_ari

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_vti_layer_thomsen_ari`  
Candidate: `benchmark/output/p2_vti_layer_thomsen_ari`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c11 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c13 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c33 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c55 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_vti_layer_thomsen_har

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_vti_layer_thomsen_har`  
Candidate: `benchmark/output/p2_vti_layer_thomsen_har`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c11 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c13 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c33 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c55 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_vti_layer_thomsen_loc

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_vti_layer_thomsen_loc`  
Candidate: `benchmark/output/p2_vti_layer_thomsen_loc`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c11 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c13 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c33 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: c55 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| SAC line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

