# Numerical Comparison (cgfd2d vs Reference Solution)

- Generated: 2026-12-25 00:43:44 UTC
- Reference root: `dev/benchmark/reference_output`
- Candidate root: `dev/benchmark/output`
- Precision: FP32 single precision end-to-end
- Error measures per component: `max_abs/max|ref|` = max|new-ref| / max|ref|; `rel_L2` = ||new-ref||_2 / ||ref||_2
- Acceptance criteria: target <= 5e-05, upper limit <= 1e-04 (both measures). Values > upper limit are FAIL.
- Station/line traces are compared component-wise (`Station: <cmp>`, `Line: <cmp>`); snapshot/geometry NetCDF rows are per variable.
- All numbers below are computed by `dev/benchmark/compare_baselines.py` from the actual output files.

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
| p2_aniso_grid_tti_bond_ari | 30 | 0.000000e+00 | 0.000000e+00 | PASS | PASS |
| p2_aniso_grid_tti_bond_har | 30 | 0.000000e+00 | 0.000000e+00 | PASS | PASS |
| p2_aniso_grid_tti_bond_loc | 30 | 0.000000e+00 | 0.000000e+00 | PASS | PASS |
| p2_aniso_grid_tti_thomsen_ari | 30 | 0.000000e+00 | 0.000000e+00 | PASS | PASS |
| p2_aniso_grid_tti_thomsen_har | 30 | 0.000000e+00 | 0.000000e+00 | PASS | PASS |
| p2_aniso_grid_tti_thomsen_loc | 30 | 0.000000e+00 | 0.000000e+00 | PASS | PASS |
| p2_aniso_import | 30 | 0.000000e+00 | 0.000000e+00 | PASS | PASS |
| p2_aniso_layer_cij_ari | 30 | 0.000000e+00 | 0.000000e+00 | PASS | PASS |
| p2_aniso_layer_cij_har | 30 | 0.000000e+00 | 0.000000e+00 | PASS | PASS |
| p2_aniso_layer_cij_loc | 30 | 0.000000e+00 | 0.000000e+00 | PASS | PASS |
| p2_aniso_layer_tti_bond_ari | 30 | 0.000000e+00 | 0.000000e+00 | PASS | PASS |
| p2_aniso_layer_tti_bond_har | 30 | 0.000000e+00 | 0.000000e+00 | PASS | PASS |
| p2_aniso_layer_tti_bond_loc | 30 | 0.000000e+00 | 0.000000e+00 | PASS | PASS |
| p2_aniso_layer_tti_thomsen_ari | 30 | 0.000000e+00 | 0.000000e+00 | PASS | PASS |
| p2_aniso_layer_tti_thomsen_har | 30 | 0.000000e+00 | 0.000000e+00 | PASS | PASS |
| p2_aniso_layer_tti_thomsen_loc | 30 | 0.000000e+00 | 0.000000e+00 | PASS | PASS |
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

Reference: `dev/benchmark/reference_output/b01_cart_cfspml_analytic_code`  
Candidate: `dev/benchmark/output/b01_cart_cfspml_analytic_code`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets): PASS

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
| Station: Exx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Exz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Ezz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## b02_cart_ablexp_analytic_code

Reference: `dev/benchmark/reference_output/b02_cart_ablexp_analytic_code`  
Candidate: `dev/benchmark/output/b02_cart_ablexp_analytic_code`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets): PASS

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
| Station: Exx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Exz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Ezz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## b03_import_cfspml_analytic_code

Reference: `dev/benchmark/reference_output/b03_import_cfspml_analytic_code`  
Candidate: `dev/benchmark/output/b03_import_cfspml_analytic_code`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets): PASS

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
| Station: Exx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Exz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Ezz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## b04_import_ablexp_analytic_code

Reference: `dev/benchmark/reference_output/b04_import_ablexp_analytic_code`  
Candidate: `dev/benchmark/output/b04_import_ablexp_analytic_code`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets): PASS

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
| Station: Exx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Exz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Ezz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## b05_cart_cfspml_discrete_code

Reference: `dev/benchmark/reference_output/b05_cart_cfspml_discrete_code`  
Candidate: `dev/benchmark/output/b05_cart_cfspml_discrete_code`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets): PASS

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
| Station: Exx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Exz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Ezz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## b06_cart_cfspml_analytic_import_media

Reference: `dev/benchmark/reference_output/b06_cart_cfspml_analytic_import_media`  
Candidate: `dev/benchmark/output/b06_cart_cfspml_analytic_import_media`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets): PASS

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
| Station: Exx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Exz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Ezz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## b07_cart_cfspml_analytic_layer_media

Reference: `dev/benchmark/reference_output/b07_cart_cfspml_analytic_layer_media`  
Candidate: `dev/benchmark/output/b07_cart_cfspml_analytic_layer_media`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets): PASS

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
| Station: Exx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Exz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Ezz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## b08_cart_cfspml_analytic_grid_media

Reference: `dev/benchmark/reference_output/b08_cart_cfspml_analytic_grid_media`  
Candidate: `dev/benchmark/output/b08_cart_cfspml_analytic_grid_media`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets): PASS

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
| Station: Exx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Exz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Ezz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## b09_import_ablexp_discrete_layer_media

Reference: `dev/benchmark/reference_output/b09_import_ablexp_discrete_layer_media`  
Candidate: `dev/benchmark/output/b09_import_ablexp_discrete_layer_media`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets): PASS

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
| Station: Exx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Exz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Ezz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_acoustic_code

Reference: `dev/benchmark/reference_output/p2_acoustic_code`  
Candidate: `dev/benchmark/output/p2_acoustic_code`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets): PASS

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
| Station: P | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: P | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_acoustic_force

Reference: `dev/benchmark/reference_output/p2_acoustic_force`  
Candidate: `dev/benchmark/output/p2_acoustic_force`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets): PASS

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
| Station: P | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: P | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_acoustic_grid_ari

Reference: `dev/benchmark/reference_output/p2_acoustic_grid_ari`  
Candidate: `dev/benchmark/output/p2_acoustic_grid_ari`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets): PASS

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
| Station: P | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: P | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_acoustic_grid_har

Reference: `dev/benchmark/reference_output/p2_acoustic_grid_har`  
Candidate: `dev/benchmark/output/p2_acoustic_grid_har`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets): PASS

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
| Station: P | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: P | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_acoustic_grid_loc

Reference: `dev/benchmark/reference_output/p2_acoustic_grid_loc`  
Candidate: `dev/benchmark/output/p2_acoustic_grid_loc`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets): PASS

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
| Station: P | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: P | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_acoustic_import

Reference: `dev/benchmark/reference_output/p2_acoustic_import`  
Candidate: `dev/benchmark/output/p2_acoustic_import`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets): PASS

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
| Station: P | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: P | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_acoustic_layer_ari

Reference: `dev/benchmark/reference_output/p2_acoustic_layer_ari`  
Candidate: `dev/benchmark/output/p2_acoustic_layer_ari`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets): PASS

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
| Station: P | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: P | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_acoustic_layer_har

Reference: `dev/benchmark/reference_output/p2_acoustic_layer_har`  
Candidate: `dev/benchmark/output/p2_acoustic_layer_har`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets): PASS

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
| Station: P | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: P | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_acoustic_layer_loc

Reference: `dev/benchmark/reference_output/p2_acoustic_layer_loc`  
Candidate: `dev/benchmark/output/p2_acoustic_layer_loc`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets): PASS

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
| Station: P | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: P | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_acoustic_snapshot_strain

Reference: `dev/benchmark/reference_output/p2_acoustic_snapshot_strain`  
Candidate: `dev/benchmark/output/p2_acoustic_snapshot_strain`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets): PASS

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
| Station: P | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: P | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_aniso_code

Reference: `dev/benchmark/reference_output/p2_aniso_code`  
Candidate: `dev/benchmark/output/p2_aniso_code`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets): PASS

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
| Station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_aniso_grid_cij_ari

Reference: `dev/benchmark/reference_output/p2_aniso_grid_cij_ari`  
Candidate: `dev/benchmark/output/p2_aniso_grid_cij_ari`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets): PASS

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
| Station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_aniso_grid_cij_har

Reference: `dev/benchmark/reference_output/p2_aniso_grid_cij_har`  
Candidate: `dev/benchmark/output/p2_aniso_grid_cij_har`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets): PASS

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
| Station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_aniso_grid_cij_loc

Reference: `dev/benchmark/reference_output/p2_aniso_grid_cij_loc`  
Candidate: `dev/benchmark/output/p2_aniso_grid_cij_loc`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets): PASS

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
| Station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_aniso_grid_tti_bond_ari

Reference: `dev/benchmark/reference_output/p2_aniso_grid_tti_bond_ari`  
Candidate: `dev/benchmark/output/p2_aniso_grid_tti_bond_ari`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets): PASS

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
| Station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_aniso_grid_tti_bond_har

Reference: `dev/benchmark/reference_output/p2_aniso_grid_tti_bond_har`  
Candidate: `dev/benchmark/output/p2_aniso_grid_tti_bond_har`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets): PASS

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
| Station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_aniso_grid_tti_bond_loc

Reference: `dev/benchmark/reference_output/p2_aniso_grid_tti_bond_loc`  
Candidate: `dev/benchmark/output/p2_aniso_grid_tti_bond_loc`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets): PASS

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
| Station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_aniso_grid_tti_thomsen_ari

Reference: `dev/benchmark/reference_output/p2_aniso_grid_tti_thomsen_ari`  
Candidate: `dev/benchmark/output/p2_aniso_grid_tti_thomsen_ari`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets): PASS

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
| Station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_aniso_grid_tti_thomsen_har

Reference: `dev/benchmark/reference_output/p2_aniso_grid_tti_thomsen_har`  
Candidate: `dev/benchmark/output/p2_aniso_grid_tti_thomsen_har`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets): PASS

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
| Station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_aniso_grid_tti_thomsen_loc

Reference: `dev/benchmark/reference_output/p2_aniso_grid_tti_thomsen_loc`  
Candidate: `dev/benchmark/output/p2_aniso_grid_tti_thomsen_loc`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets): PASS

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
| Station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_aniso_import

Reference: `dev/benchmark/reference_output/p2_aniso_import`  
Candidate: `dev/benchmark/output/p2_aniso_import`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets): PASS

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
| Station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_aniso_layer_cij_ari

Reference: `dev/benchmark/reference_output/p2_aniso_layer_cij_ari`  
Candidate: `dev/benchmark/output/p2_aniso_layer_cij_ari`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets): PASS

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
| Station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_aniso_layer_cij_har

Reference: `dev/benchmark/reference_output/p2_aniso_layer_cij_har`  
Candidate: `dev/benchmark/output/p2_aniso_layer_cij_har`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets): PASS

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
| Station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_aniso_layer_cij_loc

Reference: `dev/benchmark/reference_output/p2_aniso_layer_cij_loc`  
Candidate: `dev/benchmark/output/p2_aniso_layer_cij_loc`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets): PASS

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
| Station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_aniso_layer_tti_bond_ari

Reference: `dev/benchmark/reference_output/p2_aniso_layer_tti_bond_ari`  
Candidate: `dev/benchmark/output/p2_aniso_layer_tti_bond_ari`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets): PASS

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
| Station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_aniso_layer_tti_bond_har

Reference: `dev/benchmark/reference_output/p2_aniso_layer_tti_bond_har`  
Candidate: `dev/benchmark/output/p2_aniso_layer_tti_bond_har`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets): PASS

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
| Station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_aniso_layer_tti_bond_loc

Reference: `dev/benchmark/reference_output/p2_aniso_layer_tti_bond_loc`  
Candidate: `dev/benchmark/output/p2_aniso_layer_tti_bond_loc`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets): PASS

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
| Station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_aniso_layer_tti_thomsen_ari

Reference: `dev/benchmark/reference_output/p2_aniso_layer_tti_thomsen_ari`  
Candidate: `dev/benchmark/output/p2_aniso_layer_tti_thomsen_ari`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets): PASS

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
| Station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_aniso_layer_tti_thomsen_har

Reference: `dev/benchmark/reference_output/p2_aniso_layer_tti_thomsen_har`  
Candidate: `dev/benchmark/output/p2_aniso_layer_tti_thomsen_har`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets): PASS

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
| Station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_aniso_layer_tti_thomsen_loc

Reference: `dev/benchmark/reference_output/p2_aniso_layer_tti_thomsen_loc`  
Candidate: `dev/benchmark/output/p2_aniso_layer_tti_thomsen_loc`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets): PASS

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
| Station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_eliso_grid_ari

Reference: `dev/benchmark/reference_output/p2_eliso_grid_ari`  
Candidate: `dev/benchmark/output/p2_eliso_grid_ari`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets): PASS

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
| Station: Exx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Exz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Ezz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_eliso_grid_har

Reference: `dev/benchmark/reference_output/p2_eliso_grid_har`  
Candidate: `dev/benchmark/output/p2_eliso_grid_har`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets): PASS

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
| Station: Exx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Exz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Ezz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_eliso_layer_ari

Reference: `dev/benchmark/reference_output/p2_eliso_layer_ari`  
Candidate: `dev/benchmark/output/p2_eliso_layer_ari`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets): PASS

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
| Station: Exx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Exz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Ezz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_eliso_layer_har

Reference: `dev/benchmark/reference_output/p2_eliso_layer_har`  
Candidate: `dev/benchmark/output/p2_eliso_layer_har`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets): PASS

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
| Station: Exx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Exz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Ezz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_visco_gmb_ablexp

Reference: `dev/benchmark/reference_output/p2_visco_gmb_ablexp`  
Candidate: `dev/benchmark/output/p2_visco_gmb_ablexp`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets): PASS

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
| Station: Jxx1 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Jxx2 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Jxz1 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Jxz2 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Jzz1 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Jzz2 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Jxx1 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Jxx2 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Jxz1 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Jxz2 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Jzz1 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Jzz2 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_visco_gmb_code

Reference: `dev/benchmark/reference_output/p2_visco_gmb_code`  
Candidate: `dev/benchmark/output/p2_visco_gmb_code`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets): PASS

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
| Station: Jxx1 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Jxx2 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Jxz1 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Jxz2 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Jzz1 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Jzz2 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Jxx1 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Jxx2 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Jxz1 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Jxz2 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Jzz1 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Jzz2 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_visco_gmb_import

Reference: `dev/benchmark/reference_output/p2_visco_gmb_import`  
Candidate: `dev/benchmark/output/p2_visco_gmb_import`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets): PASS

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
| Station: Jxx1 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Jxx2 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Jxz1 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Jxz2 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Jzz1 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Jzz2 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Jxx1 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Jxx2 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Jxz1 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Jxz2 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Jzz1 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Jzz2 | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_visco_graves_code

Reference: `dev/benchmark/reference_output/p2_visco_graves_code`  
Candidate: `dev/benchmark/output/p2_visco_graves_code`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets): PASS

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
| Station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_vti_code

Reference: `dev/benchmark/reference_output/p2_vti_code`  
Candidate: `dev/benchmark/output/p2_vti_code`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets): PASS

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
| Station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_vti_grid_cij_ari

Reference: `dev/benchmark/reference_output/p2_vti_grid_cij_ari`  
Candidate: `dev/benchmark/output/p2_vti_grid_cij_ari`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets): PASS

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
| Station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_vti_grid_cij_har

Reference: `dev/benchmark/reference_output/p2_vti_grid_cij_har`  
Candidate: `dev/benchmark/output/p2_vti_grid_cij_har`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets): PASS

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
| Station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_vti_grid_cij_loc

Reference: `dev/benchmark/reference_output/p2_vti_grid_cij_loc`  
Candidate: `dev/benchmark/output/p2_vti_grid_cij_loc`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets): PASS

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
| Station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_vti_grid_prem_ari

Reference: `dev/benchmark/reference_output/p2_vti_grid_prem_ari`  
Candidate: `dev/benchmark/output/p2_vti_grid_prem_ari`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets): PASS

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
| Station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_vti_grid_prem_har

Reference: `dev/benchmark/reference_output/p2_vti_grid_prem_har`  
Candidate: `dev/benchmark/output/p2_vti_grid_prem_har`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets): PASS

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
| Station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_vti_grid_prem_loc

Reference: `dev/benchmark/reference_output/p2_vti_grid_prem_loc`  
Candidate: `dev/benchmark/output/p2_vti_grid_prem_loc`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets): PASS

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
| Station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_vti_grid_thomsen_ari

Reference: `dev/benchmark/reference_output/p2_vti_grid_thomsen_ari`  
Candidate: `dev/benchmark/output/p2_vti_grid_thomsen_ari`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets): PASS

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
| Station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_vti_grid_thomsen_har

Reference: `dev/benchmark/reference_output/p2_vti_grid_thomsen_har`  
Candidate: `dev/benchmark/output/p2_vti_grid_thomsen_har`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets): PASS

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
| Station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_vti_grid_thomsen_loc

Reference: `dev/benchmark/reference_output/p2_vti_grid_thomsen_loc`  
Candidate: `dev/benchmark/output/p2_vti_grid_thomsen_loc`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets): PASS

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
| Station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_vti_import

Reference: `dev/benchmark/reference_output/p2_vti_import`  
Candidate: `dev/benchmark/output/p2_vti_import`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets): PASS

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
| Station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_vti_layer_cij_ari

Reference: `dev/benchmark/reference_output/p2_vti_layer_cij_ari`  
Candidate: `dev/benchmark/output/p2_vti_layer_cij_ari`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets): PASS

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
| Station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_vti_layer_cij_har

Reference: `dev/benchmark/reference_output/p2_vti_layer_cij_har`  
Candidate: `dev/benchmark/output/p2_vti_layer_cij_har`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets): PASS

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
| Station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_vti_layer_cij_loc

Reference: `dev/benchmark/reference_output/p2_vti_layer_cij_loc`  
Candidate: `dev/benchmark/output/p2_vti_layer_cij_loc`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets): PASS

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
| Station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_vti_layer_prem_ari

Reference: `dev/benchmark/reference_output/p2_vti_layer_prem_ari`  
Candidate: `dev/benchmark/output/p2_vti_layer_prem_ari`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets): PASS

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
| Station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_vti_layer_prem_har

Reference: `dev/benchmark/reference_output/p2_vti_layer_prem_har`  
Candidate: `dev/benchmark/output/p2_vti_layer_prem_har`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets): PASS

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
| Station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_vti_layer_prem_loc

Reference: `dev/benchmark/reference_output/p2_vti_layer_prem_loc`  
Candidate: `dev/benchmark/output/p2_vti_layer_prem_loc`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets): PASS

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
| Station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_vti_layer_thomsen_ari

Reference: `dev/benchmark/reference_output/p2_vti_layer_thomsen_ari`  
Candidate: `dev/benchmark/output/p2_vti_layer_thomsen_ari`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets): PASS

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
| Station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_vti_layer_thomsen_har

Reference: `dev/benchmark/reference_output/p2_vti_layer_thomsen_har`  
Candidate: `dev/benchmark/output/p2_vti_layer_thomsen_har`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets): PASS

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
| Station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

## p2_vti_layer_thomsen_loc

Reference: `dev/benchmark/reference_output/p2_vti_layer_thomsen_loc`  
Candidate: `dev/benchmark/output/p2_vti_layer_thomsen_loc`

- Overall: **PASS**; worst `max_abs/max|ref|` = 0.000000e+00; worst `rel_L2` = 0.000000e+00; structural check (dims/vars/attrs/file sets): PASS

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
| Station: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Station: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Txz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Tzz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vx | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| Line: Vz | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |

