# Numerical Comparison (cgfd2d vs Reference Solution)

- Generated: 2026-12-22 04:16:55 UTC
- Reference root: `/data/lihl/code/CGFD2D-elastic/benchmark/output`
- Candidate root: `dev/benchmark/output`
- Precision: FP32 single precision end-to-end
- Error measures per component: `max_abs/max|ref|` = max|new-ref| / max|ref|; `rel_L2` = ||new-ref||_2 / ||ref||_2
- Acceptance criteria: target <= 5e-05, upper limit <= 1e-04 (both measures). Values > upper limit are FAIL.
- Station/line traces are compared against reference SAC traces and aggregated per component (`Station: <cmp>`, `Line: <cmp>`); snapshot/geometry NetCDF rows are per variable.
- All numbers below are computed by `dev/benchmark/compare_baselines.py` from the actual output files.

## Summary

| Case | Components checked | Worst max_abs/max|ref| | Worst rel_L2 | Structural check | Overall |
|---|---|---|---|---|---|
| b01_cart_cfspml_analytic_code | 26 | 1.766115e-05 | 7.377303e-06 | PASS | PASS |
| b02_cart_ablexp_analytic_code | 26 | 1.766115e-05 | 7.333648e-06 | PASS | PASS |
| b03_import_cfspml_analytic_code | 26 | 8.027734e-06 | 7.006541e-06 | PASS | PASS |
| b04_import_ablexp_analytic_code | 26 | 8.027734e-06 | 6.955693e-06 | PASS | PASS |
| b05_cart_cfspml_discrete_code | 26 | 2.764779e-05 | 2.182836e-05 | PASS | PASS |
| b06_cart_cfspml_analytic_import_media | 26 | 1.674932e-05 | 7.661883e-06 | PASS | PASS |
| b07_cart_cfspml_analytic_layer_media | 26 | 1.766115e-05 | 7.377303e-06 | PASS | PASS |
| b08_cart_cfspml_analytic_grid_media | 26 | 1.766115e-05 | 7.377303e-06 | PASS | PASS |
| b09_import_ablexp_discrete_layer_media | 26 | 1.187315e-05 | 9.360664e-06 | PASS | PASS |
| p2_acoustic_code | 19 | 8.163774e-07 | 5.473063e-07 | PASS | PASS |
| p2_acoustic_force | 19 | 1.943816e-06 | 1.140369e-06 | PASS | PASS |
| p2_acoustic_grid_ari | 19 | 8.007976e-07 | 6.062963e-07 | PASS | PASS |
| p2_acoustic_grid_har | 19 | 7.899238e-07 | 5.839460e-07 | PASS | PASS |
| p2_acoustic_grid_loc | 19 | 6.804570e-07 | 5.333160e-07 | PASS | PASS |
| p2_acoustic_import | 19 | 7.588455e-07 | 6.498114e-07 | PASS | PASS |
| p2_acoustic_layer_ari | 19 | 5.631120e-02 | 7.088551e-03 | PASS | FAIL |
| p2_acoustic_layer_har | 19 | 2.837573e-02 | 4.880746e-03 | PASS | FAIL |
| p2_acoustic_layer_loc | 19 | 2.529400e-01 | 1.233103e-02 | PASS | FAIL |
| p2_acoustic_snapshot_strain | 17 | 8.163774e-07 | 5.473063e-07 | PASS | PASS |
| p2_aniso_code | 30 | 5.674748e-06 | 3.217609e-06 | PASS | PASS |
| p2_aniso_grid_cij_ari | 30 | 3.808373e-02 | 4.292296e-03 | PASS | FAIL |
| p2_aniso_grid_cij_har | 30 | 2.612351e-02 | 3.941971e-03 | PASS | FAIL |
| p2_aniso_grid_cij_loc | 30 | 2.183209e-01 | 7.349937e-03 | PASS | FAIL |
| p2_aniso_grid_tti_bond_ari | 30 | 7.622285e-02 | 1.053145e-02 | PASS | FAIL |
| p2_aniso_grid_tti_bond_har | 30 | 1.324483e+00 | 2.253175e-01 | PASS | FAIL |
| p2_aniso_grid_tti_bond_loc | 30 | 2.329766e-01 | 9.539082e-03 | PASS | FAIL |
| p2_aniso_grid_tti_thomsen_ari | 30 | 8.585738e-02 | 1.078427e-02 | PASS | FAIL |
| p2_aniso_grid_tti_thomsen_har | 30 | 2.762605e-02 | 5.344355e-03 | PASS | FAIL |
| p2_aniso_grid_tti_thomsen_loc | 30 | 2.799986e-01 | 1.056307e-02 | PASS | FAIL |
| p2_aniso_import | 30 | 3.999450e-06 | 2.063105e-06 | PASS | PASS |
| p2_aniso_layer_cij_ari | 30 | 3.311004e-02 | 4.775578e-03 | PASS | FAIL |
| p2_aniso_layer_cij_har | 30 | 2.612351e-02 | 4.501039e-03 | PASS | FAIL |
| p2_aniso_layer_cij_loc | 30 | 2.217841e-01 | 1.000548e-02 | PASS | FAIL |
| p2_aniso_layer_tti_bond_ari | 30 | 7.622285e-02 | 9.749280e-03 | PASS | FAIL |
| p2_aniso_layer_tti_bond_har | 30 | 2.530368e+00 | 2.739729e-01 | PASS | FAIL |
| p2_aniso_layer_tti_bond_loc | 30 | 2.890071e-01 | 1.295430e-02 | PASS | FAIL |
| p2_aniso_layer_tti_thomsen_ari | 30 | 8.585738e-02 | 9.756022e-03 | PASS | FAIL |
| p2_aniso_layer_tti_thomsen_har | 30 | 2.762605e-02 | 5.693302e-03 | PASS | FAIL |
| p2_aniso_layer_tti_thomsen_loc | 30 | 3.163969e-01 | 1.482645e-02 | PASS | FAIL |
| p2_eliso_grid_ari | 29 | 5.513479e-02 | 1.006836e-02 | PASS | FAIL |
| p2_eliso_grid_har | 29 | 2.779118e-02 | 7.580470e-03 | PASS | FAIL |
| p2_eliso_layer_ari | 29 | 5.513479e-02 | 1.256419e-02 | PASS | FAIL |
| p2_eliso_layer_har | 29 | 2.720711e-02 | 9.731114e-03 | PASS | FAIL |
| p2_visco_gmb_ablexp | 44 | 9.563726e-06 | 6.014867e-06 | PASS | PASS |
| p2_visco_gmb_code | 44 | 7.075673e-06 | 5.808195e-06 | PASS | PASS |
| p2_visco_gmb_import | 44 | 7.333252e-06 | 5.979117e-06 | PASS | PASS |
| p2_visco_graves_code | 27 | 5.310520e-06 | 3.195408e-06 | PASS | PASS |
| p2_vti_code | 28 | 5.674748e-06 | 3.217609e-06 | PASS | PASS |
| p2_vti_grid_cij_ari | 28 | 3.879322e-02 | 6.906780e-03 | PASS | FAIL |
| p2_vti_grid_cij_har | 28 | 2.998657e-02 | 6.178154e-03 | PASS | FAIL |
| p2_vti_grid_cij_loc | 28 | 1.655013e-01 | 7.711956e-03 | PASS | FAIL |
| p2_vti_grid_prem_ari | 28 | 4.563348e-02 | 9.720216e-03 | PASS | FAIL |
| p2_vti_grid_prem_har | 28 | 2.750068e-02 | 7.340104e-03 | PASS | FAIL |
| p2_vti_grid_prem_loc | 28 | 2.205711e-01 | 8.878943e-03 | PASS | FAIL |
| p2_vti_grid_thomsen_ari | 28 | 5.285377e-02 | 9.399992e-03 | PASS | FAIL |
| p2_vti_grid_thomsen_har | 28 | 2.799260e-02 | 6.918444e-03 | PASS | FAIL |
| p2_vti_grid_thomsen_loc | 28 | 2.574163e-01 | 8.663884e-03 | PASS | FAIL |
| p2_vti_import | 28 | 4.018416e-06 | 2.710978e-06 | PASS | PASS |
| p2_vti_layer_cij_ari | 28 | 3.879322e-02 | 7.927925e-03 | PASS | FAIL |
| p2_vti_layer_cij_har | 28 | 2.998657e-02 | 7.121807e-03 | PASS | FAIL |
| p2_vti_layer_cij_loc | 28 | 1.717506e-01 | 1.395946e-02 | PASS | FAIL |
| p2_vti_layer_prem_ari | 28 | 4.563348e-02 | 1.076399e-02 | PASS | FAIL |
| p2_vti_layer_prem_har | 28 | 2.750068e-02 | 8.813779e-03 | PASS | FAIL |
| p2_vti_layer_prem_loc | 28 | 2.449488e-01 | 1.750183e-02 | PASS | FAIL |
| p2_vti_layer_thomsen_ari | 28 | 5.285377e-02 | 1.117107e-02 | PASS | FAIL |
| p2_vti_layer_thomsen_har | 28 | 2.799260e-02 | 8.776929e-03 | PASS | FAIL |
| p2_vti_layer_thomsen_loc | 28 | 3.041347e-01 | 1.671892e-02 | PASS | FAIL |

## b01_cart_cfspml_analytic_code

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/b01_cart_cfspml_analytic_code`  
Candidate: `dev/benchmark/output/b01_cart_cfspml_analytic_code`

- Overall: **PASS**; worst `max_abs/max|ref|` = 1.766115e-05; worst `rel_L2` = 7.377303e-06; structural check (dims/vars/attrs/file sets): PASS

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
| volume_vel.nc: Vx | 8.491012e-07 | 5.468209e-07 | PASS (<=5e-5) |
| volume_vel.nc: Vz | 9.904892e-07 | 6.086990e-07 | PASS (<=5e-5) |
| Station: Exx | 6.078172e-07 | 8.031888e-07 | PASS (<=5e-5) |
| Station: Exz | 4.400517e-06 | 2.981043e-06 | PASS (<=5e-5) |
| Station: Ezz | 2.172451e-06 | 2.054807e-06 | PASS (<=5e-5) |
| Station: Txx | 6.238289e-07 | 7.937469e-07 | PASS (<=5e-5) |
| Station: Txz | 4.400516e-06 | 2.979913e-06 | PASS (<=5e-5) |
| Station: Tzz | 2.133033e-06 | 2.034485e-06 | PASS (<=5e-5) |
| Station: Vx | 5.001115e-07 | 5.264872e-07 | PASS (<=5e-5) |
| Station: Vz | 4.148989e-07 | 3.495213e-07 | PASS (<=5e-5) |
| Line: Txx | 1.310984e-07 | 1.911180e-07 | PASS (<=5e-5) |
| Line: Txz | 1.766115e-05 | 7.377303e-06 | PASS (<=5e-5) |
| Line: Tzz | 1.562124e-07 | 9.820675e-08 | PASS (<=5e-5) |
| Line: Vx | 3.754961e-06 | 6.271527e-07 | PASS (<=5e-5) |
| Line: Vz | 8.994478e-07 | 4.416845e-07 | PASS (<=5e-5) |

## b02_cart_ablexp_analytic_code

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/b02_cart_ablexp_analytic_code`  
Candidate: `dev/benchmark/output/b02_cart_ablexp_analytic_code`

- Overall: **PASS**; worst `max_abs/max|ref|` = 1.766115e-05; worst `rel_L2` = 7.333648e-06; structural check (dims/vars/attrs/file sets): PASS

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
| volume_vel.nc: Vx | 8.491012e-07 | 5.499523e-07 | PASS (<=5e-5) |
| volume_vel.nc: Vz | 9.904892e-07 | 6.088105e-07 | PASS (<=5e-5) |
| Station: Exx | 6.078172e-07 | 8.025500e-07 | PASS (<=5e-5) |
| Station: Exz | 4.400517e-06 | 2.994683e-06 | PASS (<=5e-5) |
| Station: Ezz | 2.172451e-06 | 2.068870e-06 | PASS (<=5e-5) |
| Station: Txx | 6.238289e-07 | 7.927993e-07 | PASS (<=5e-5) |
| Station: Txz | 4.400516e-06 | 2.993558e-06 | PASS (<=5e-5) |
| Station: Tzz | 2.133033e-06 | 2.047924e-06 | PASS (<=5e-5) |
| Station: Vx | 5.001115e-07 | 5.234035e-07 | PASS (<=5e-5) |
| Station: Vz | 4.148989e-07 | 3.538471e-07 | PASS (<=5e-5) |
| Line: Txx | 1.310984e-07 | 1.895332e-07 | PASS (<=5e-5) |
| Line: Txz | 1.766115e-05 | 7.333648e-06 | PASS (<=5e-5) |
| Line: Tzz | 1.562124e-07 | 9.924813e-08 | PASS (<=5e-5) |
| Line: Vx | 3.754961e-06 | 6.287896e-07 | PASS (<=5e-5) |
| Line: Vz | 8.994478e-07 | 4.429931e-07 | PASS (<=5e-5) |

## b03_import_cfspml_analytic_code

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/b03_import_cfspml_analytic_code`  
Candidate: `dev/benchmark/output/b03_import_cfspml_analytic_code`

- Overall: **PASS**; worst `max_abs/max|ref|` = 8.027734e-06; worst `rel_L2` = 7.006541e-06; structural check (dims/vars/attrs/file sets): PASS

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
| volume_vel.nc: Vx | 8.995107e-07 | 5.540970e-07 | PASS (<=5e-5) |
| volume_vel.nc: Vz | 8.145517e-07 | 5.883014e-07 | PASS (<=5e-5) |
| Station: Exx | 7.609733e-07 | 1.032803e-06 | PASS (<=5e-5) |
| Station: Exz | 4.019593e-06 | 3.001731e-06 | PASS (<=5e-5) |
| Station: Ezz | 2.061827e-06 | 2.092804e-06 | PASS (<=5e-5) |
| Station: Txx | 7.583970e-07 | 1.013175e-06 | PASS (<=5e-5) |
| Station: Txz | 4.019568e-06 | 3.001602e-06 | PASS (<=5e-5) |
| Station: Tzz | 1.902576e-06 | 2.016002e-06 | PASS (<=5e-5) |
| Station: Vx | 5.127517e-07 | 5.656765e-07 | PASS (<=5e-5) |
| Station: Vz | 3.813979e-07 | 3.468546e-07 | PASS (<=5e-5) |
| Line: Txx | 3.282258e-07 | 4.825287e-07 | PASS (<=5e-5) |
| Line: Txz | 8.027734e-06 | 7.006541e-06 | PASS (<=5e-5) |
| Line: Tzz | 4.857796e-07 | 5.473374e-07 | PASS (<=5e-5) |
| Line: Vx | 9.559203e-07 | 5.102050e-07 | PASS (<=5e-5) |
| Line: Vz | 6.086611e-07 | 3.751148e-07 | PASS (<=5e-5) |

## b04_import_ablexp_analytic_code

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/b04_import_ablexp_analytic_code`  
Candidate: `dev/benchmark/output/b04_import_ablexp_analytic_code`

- Overall: **PASS**; worst `max_abs/max|ref|` = 8.027734e-06; worst `rel_L2` = 6.955693e-06; structural check (dims/vars/attrs/file sets): PASS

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
| volume_vel.nc: Vx | 8.995107e-07 | 5.558250e-07 | PASS (<=5e-5) |
| volume_vel.nc: Vz | 8.145517e-07 | 5.864542e-07 | PASS (<=5e-5) |
| Station: Exx | 7.609733e-07 | 1.031351e-06 | PASS (<=5e-5) |
| Station: Exz | 4.019593e-06 | 3.016738e-06 | PASS (<=5e-5) |
| Station: Ezz | 2.061827e-06 | 2.120976e-06 | PASS (<=5e-5) |
| Station: Txx | 7.583970e-07 | 1.011051e-06 | PASS (<=5e-5) |
| Station: Txz | 4.019568e-06 | 3.016609e-06 | PASS (<=5e-5) |
| Station: Tzz | 1.902576e-06 | 2.042200e-06 | PASS (<=5e-5) |
| Station: Vx | 5.127517e-07 | 5.623279e-07 | PASS (<=5e-5) |
| Station: Vz | 3.813979e-07 | 3.468094e-07 | PASS (<=5e-5) |
| Line: Txx | 3.282258e-07 | 4.946198e-07 | PASS (<=5e-5) |
| Line: Txz | 8.027734e-06 | 6.955693e-06 | PASS (<=5e-5) |
| Line: Tzz | 4.857796e-07 | 5.589232e-07 | PASS (<=5e-5) |
| Line: Vx | 9.559203e-07 | 5.107072e-07 | PASS (<=5e-5) |
| Line: Vz | 6.086611e-07 | 3.742780e-07 | PASS (<=5e-5) |

## b05_cart_cfspml_discrete_code

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/b05_cart_cfspml_discrete_code`  
Candidate: `dev/benchmark/output/b05_cart_cfspml_discrete_code`

- Overall: **PASS**; worst `max_abs/max|ref|` = 2.764779e-05; worst `rel_L2` = 2.182836e-05; structural check (dims/vars/attrs/file sets): PASS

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
| volume_vel.nc: Vx | 9.820923e-07 | 5.450649e-07 | PASS (<=5e-5) |
| volume_vel.nc: Vz | 1.182656e-06 | 6.083586e-07 | PASS (<=5e-5) |
| Station: Exx | 6.630733e-07 | 8.012184e-07 | PASS (<=5e-5) |
| Station: Exz | 3.294447e-06 | 3.001030e-06 | PASS (<=5e-5) |
| Station: Ezz | 2.312342e-06 | 2.183936e-06 | PASS (<=5e-5) |
| Station: Txx | 6.718157e-07 | 7.864937e-07 | PASS (<=5e-5) |
| Station: Txz | 3.294504e-06 | 3.000134e-06 | PASS (<=5e-5) |
| Station: Tzz | 2.123773e-06 | 2.154867e-06 | PASS (<=5e-5) |
| Station: Vx | 4.822503e-07 | 5.591968e-07 | PASS (<=5e-5) |
| Station: Vz | 3.630365e-07 | 3.597296e-07 | PASS (<=5e-5) |
| Line: Txx | 1.747978e-07 | 2.113851e-07 | PASS (<=5e-5) |
| Line: Txz | 2.764779e-05 | 2.182836e-05 | PASS (<=5e-5) |
| Line: Tzz | 2.082832e-07 | 1.505335e-07 | PASS (<=5e-5) |
| Line: Vx | 2.512876e-06 | 6.282150e-07 | PASS (<=5e-5) |
| Line: Vz | 7.804029e-07 | 4.101880e-07 | PASS (<=5e-5) |

## b06_cart_cfspml_analytic_import_media

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/b06_cart_cfspml_analytic_import_media`  
Candidate: `dev/benchmark/output/b06_cart_cfspml_analytic_import_media`

- Overall: **PASS**; worst `max_abs/max|ref|` = 1.674932e-05; worst `rel_L2` = 7.661883e-06; structural check (dims/vars/attrs/file sets): PASS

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
| volume_vel.nc: Vx | 9.820933e-07 | 5.353668e-07 | PASS (<=5e-5) |
| volume_vel.nc: Vz | 1.048526e-06 | 6.081781e-07 | PASS (<=5e-5) |
| Station: Exx | 6.999109e-07 | 8.915801e-07 | PASS (<=5e-5) |
| Station: Exz | 4.397649e-06 | 2.862765e-06 | PASS (<=5e-5) |
| Station: Ezz | 2.402863e-06 | 2.174972e-06 | PASS (<=5e-5) |
| Station: Txx | 6.718159e-07 | 8.799615e-07 | PASS (<=5e-5) |
| Station: Txz | 4.407144e-06 | 2.862874e-06 | PASS (<=5e-5) |
| Station: Tzz | 2.231785e-06 | 2.149874e-06 | PASS (<=5e-5) |
| Station: Vx | 5.001115e-07 | 5.371686e-07 | PASS (<=5e-5) |
| Station: Vz | 3.630366e-07 | 3.608733e-07 | PASS (<=5e-5) |
| Line: Txx | 1.747978e-07 | 4.089687e-07 | PASS (<=5e-5) |
| Line: Txz | 1.674932e-05 | 7.661883e-06 | PASS (<=5e-5) |
| Line: Tzz | 2.603540e-07 | 5.114108e-07 | PASS (<=5e-5) |
| Line: Vx | 3.480045e-06 | 6.583923e-07 | PASS (<=5e-5) |
| Line: Vz | 1.375626e-06 | 5.764984e-07 | PASS (<=5e-5) |

## b07_cart_cfspml_analytic_layer_media

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/b07_cart_cfspml_analytic_layer_media`  
Candidate: `dev/benchmark/output/b07_cart_cfspml_analytic_layer_media`

- Overall: **PASS**; worst `max_abs/max|ref|` = 1.766115e-05; worst `rel_L2` = 7.377303e-06; structural check (dims/vars/attrs/file sets): PASS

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
| volume_vel.nc: Vx | 8.491012e-07 | 5.468209e-07 | PASS (<=5e-5) |
| volume_vel.nc: Vz | 9.904892e-07 | 6.086990e-07 | PASS (<=5e-5) |
| Station: Exx | 6.078172e-07 | 8.031888e-07 | PASS (<=5e-5) |
| Station: Exz | 4.400517e-06 | 2.981043e-06 | PASS (<=5e-5) |
| Station: Ezz | 2.172451e-06 | 2.054807e-06 | PASS (<=5e-5) |
| Station: Txx | 6.238289e-07 | 7.937469e-07 | PASS (<=5e-5) |
| Station: Txz | 4.400516e-06 | 2.979913e-06 | PASS (<=5e-5) |
| Station: Tzz | 2.133033e-06 | 2.034485e-06 | PASS (<=5e-5) |
| Station: Vx | 5.001115e-07 | 5.264872e-07 | PASS (<=5e-5) |
| Station: Vz | 4.148989e-07 | 3.495213e-07 | PASS (<=5e-5) |
| Line: Txx | 1.310984e-07 | 1.911180e-07 | PASS (<=5e-5) |
| Line: Txz | 1.766115e-05 | 7.377303e-06 | PASS (<=5e-5) |
| Line: Tzz | 1.562124e-07 | 9.820675e-08 | PASS (<=5e-5) |
| Line: Vx | 3.754961e-06 | 6.271527e-07 | PASS (<=5e-5) |
| Line: Vz | 8.994478e-07 | 4.416845e-07 | PASS (<=5e-5) |

## b08_cart_cfspml_analytic_grid_media

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/b08_cart_cfspml_analytic_grid_media`  
Candidate: `dev/benchmark/output/b08_cart_cfspml_analytic_grid_media`

- Overall: **PASS**; worst `max_abs/max|ref|` = 1.766115e-05; worst `rel_L2` = 7.377303e-06; structural check (dims/vars/attrs/file sets): PASS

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
| volume_vel.nc: Vx | 8.491012e-07 | 5.468209e-07 | PASS (<=5e-5) |
| volume_vel.nc: Vz | 9.904892e-07 | 6.086990e-07 | PASS (<=5e-5) |
| Station: Exx | 6.078172e-07 | 8.031888e-07 | PASS (<=5e-5) |
| Station: Exz | 4.400517e-06 | 2.981043e-06 | PASS (<=5e-5) |
| Station: Ezz | 2.172451e-06 | 2.054807e-06 | PASS (<=5e-5) |
| Station: Txx | 6.238289e-07 | 7.937469e-07 | PASS (<=5e-5) |
| Station: Txz | 4.400516e-06 | 2.979913e-06 | PASS (<=5e-5) |
| Station: Tzz | 2.133033e-06 | 2.034485e-06 | PASS (<=5e-5) |
| Station: Vx | 5.001115e-07 | 5.264872e-07 | PASS (<=5e-5) |
| Station: Vz | 4.148989e-07 | 3.495213e-07 | PASS (<=5e-5) |
| Line: Txx | 1.310984e-07 | 1.911180e-07 | PASS (<=5e-5) |
| Line: Txz | 1.766115e-05 | 7.377303e-06 | PASS (<=5e-5) |
| Line: Tzz | 1.562124e-07 | 9.820675e-08 | PASS (<=5e-5) |
| Line: Vx | 3.754961e-06 | 6.271527e-07 | PASS (<=5e-5) |
| Line: Vz | 8.994478e-07 | 4.416845e-07 | PASS (<=5e-5) |

## b09_import_ablexp_discrete_layer_media

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/b09_import_ablexp_discrete_layer_media`  
Candidate: `dev/benchmark/output/b09_import_ablexp_discrete_layer_media`

- Overall: **PASS**; worst `max_abs/max|ref|` = 1.187315e-05; worst `rel_L2` = 9.360664e-06; structural check (dims/vars/attrs/file sets): PASS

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
| volume_vel.nc: Vx | 7.768501e-07 | 5.583006e-07 | PASS (<=5e-5) |
| volume_vel.nc: Vz | 1.113564e-06 | 6.028514e-07 | PASS (<=5e-5) |
| Station: Exx | 8.065662e-07 | 9.195394e-07 | PASS (<=5e-5) |
| Station: Exz | 3.160963e-06 | 2.834470e-06 | PASS (<=5e-5) |
| Station: Ezz | 2.128337e-06 | 2.381234e-06 | PASS (<=5e-5) |
| Station: Txx | 7.660836e-07 | 8.915760e-07 | PASS (<=5e-5) |
| Station: Txz | 3.132977e-06 | 2.833606e-06 | PASS (<=5e-5) |
| Station: Tzz | 2.064496e-06 | 2.292636e-06 | PASS (<=5e-5) |
| Station: Vx | 4.543803e-07 | 5.430544e-07 | PASS (<=5e-5) |
| Station: Vz | 3.813980e-07 | 3.931209e-07 | PASS (<=5e-5) |
| Line: Txx | 3.938708e-07 | 1.095552e-06 | PASS (<=5e-5) |
| Line: Txz | 1.187315e-05 | 9.360664e-06 | PASS (<=5e-5) |
| Line: Tzz | 8.414399e-07 | 1.224062e-06 | PASS (<=5e-5) |
| Line: Vx | 9.182868e-07 | 5.260337e-07 | PASS (<=5e-5) |
| Line: Vz | 5.150209e-07 | 4.059351e-07 | PASS (<=5e-5) |

## p2_acoustic_code

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_acoustic_code`  
Candidate: `dev/benchmark/output/p2_acoustic_code`

- Overall: **PASS**; worst `max_abs/max|ref|` = 8.163774e-07; worst `rel_L2` = 5.473063e-07; structural check (dims/vars/attrs/file sets): PASS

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
| volume.nc: Vx | 2.979499e-07 | 3.392607e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 3.525891e-07 | 2.697514e-07 | PASS (<=5e-5) |
| volume.nc: Tii | 3.617244e-07 | 2.234546e-07 | PASS (<=5e-5) |
| Station: P | 3.948425e-07 | 2.097257e-07 | PASS (<=5e-5) |
| Station: Vx | 2.360739e-07 | 2.211064e-07 | PASS (<=5e-5) |
| Station: Vz | 8.163774e-07 | 5.473063e-07 | PASS (<=5e-5) |
| Line: P | 3.356884e-07 | 1.824913e-07 | PASS (<=5e-5) |
| Line: Vx | 5.487776e-07 | 4.811156e-07 | PASS (<=5e-5) |
| Line: Vz | 3.527423e-07 | 2.655299e-07 | PASS (<=5e-5) |

## p2_acoustic_force

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_acoustic_force`  
Candidate: `dev/benchmark/output/p2_acoustic_force`

- Overall: **PASS**; worst `max_abs/max|ref|` = 1.943816e-06; worst `rel_L2` = 1.140369e-06; structural check (dims/vars/attrs/file sets): PASS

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
| volume.nc: Vx | 2.783262e-07 | 2.802594e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 3.341733e-07 | 4.679823e-07 | PASS (<=5e-5) |
| volume.nc: Tii | 1.239481e-06 | 7.908193e-07 | PASS (<=5e-5) |
| Station: P | 6.287676e-07 | 4.194974e-07 | PASS (<=5e-5) |
| Station: Vx | 4.502579e-07 | 2.216827e-07 | PASS (<=5e-5) |
| Station: Vz | 4.932446e-07 | 3.065461e-07 | PASS (<=5e-5) |
| Line: P | 1.943816e-06 | 1.140369e-06 | PASS (<=5e-5) |
| Line: Vx | 1.960951e-07 | 1.249430e-07 | PASS (<=5e-5) |
| Line: Vz | 2.317476e-07 | 1.804100e-07 | PASS (<=5e-5) |

## p2_acoustic_grid_ari

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_acoustic_grid_ari`  
Candidate: `dev/benchmark/output/p2_acoustic_grid_ari`

- Overall: **PASS**; worst `max_abs/max|ref|` = 8.007976e-07; worst `rel_L2` = 6.062963e-07; structural check (dims/vars/attrs/file sets): PASS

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
| volume.nc: Vx | 3.563649e-07 | 3.141258e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 4.469436e-07 | 2.693284e-07 | PASS (<=5e-5) |
| volume.nc: Tii | 4.488525e-07 | 2.213398e-07 | PASS (<=5e-5) |
| Station: P | 4.206542e-07 | 2.071266e-07 | PASS (<=5e-5) |
| Station: Vx | 2.360391e-07 | 2.075272e-07 | PASS (<=5e-5) |
| Station: Vz | 7.968504e-07 | 4.717822e-07 | PASS (<=5e-5) |
| Line: P | 3.356884e-07 | 1.901067e-07 | PASS (<=5e-5) |
| Line: Vx | 8.007976e-07 | 6.062963e-07 | PASS (<=5e-5) |
| Line: Vz | 4.272175e-07 | 4.725730e-07 | PASS (<=5e-5) |

## p2_acoustic_grid_har

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_acoustic_grid_har`  
Candidate: `dev/benchmark/output/p2_acoustic_grid_har`

- Overall: **PASS**; worst `max_abs/max|ref|` = 7.899238e-07; worst `rel_L2` = 5.839460e-07; structural check (dims/vars/attrs/file sets): PASS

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
| volume.nc: Vx | 4.159112e-07 | 3.206484e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 2.797645e-07 | 2.650582e-07 | PASS (<=5e-5) |
| volume.nc: Tii | 4.702265e-07 | 2.336055e-07 | PASS (<=5e-5) |
| Station: P | 2.950153e-07 | 1.875394e-07 | PASS (<=5e-5) |
| Station: Vx | 3.372653e-07 | 2.403809e-07 | PASS (<=5e-5) |
| Station: Vz | 7.899238e-07 | 4.262074e-07 | PASS (<=5e-5) |
| Line: P | 2.517663e-07 | 1.837398e-07 | PASS (<=5e-5) |
| Line: Vx | 7.748497e-07 | 5.839460e-07 | PASS (<=5e-5) |
| Line: Vz | 2.716506e-07 | 2.831268e-07 | PASS (<=5e-5) |

## p2_acoustic_grid_loc

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_acoustic_grid_loc`  
Candidate: `dev/benchmark/output/p2_acoustic_grid_loc`

- Overall: **PASS**; worst `max_abs/max|ref|` = 6.804570e-07; worst `rel_L2` = 5.333160e-07; structural check (dims/vars/attrs/file sets): PASS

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
| volume.nc: Vx | 3.267061e-07 | 2.997316e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 3.477771e-07 | 2.701233e-07 | PASS (<=5e-5) |
| volume.nc: Tii | 4.274786e-07 | 2.296312e-07 | PASS (<=5e-5) |
| Station: P | 3.999698e-07 | 2.163333e-07 | PASS (<=5e-5) |
| Station: Vx | 3.372188e-07 | 2.265986e-07 | PASS (<=5e-5) |
| Station: Vz | 5.309415e-07 | 3.201086e-07 | PASS (<=5e-5) |
| Line: P | 3.916365e-07 | 1.874039e-07 | PASS (<=5e-5) |
| Line: Vx | 6.804570e-07 | 5.333160e-07 | PASS (<=5e-5) |
| Line: Vz | 2.630497e-07 | 2.537226e-07 | PASS (<=5e-5) |

## p2_acoustic_import

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_acoustic_import`  
Candidate: `dev/benchmark/output/p2_acoustic_import`

- Overall: **PASS**; worst `max_abs/max|ref|` = 7.588455e-07; worst `rel_L2` = 6.498114e-07; structural check (dims/vars/attrs/file sets): PASS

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
| volume.nc: Vx | 3.401830e-07 | 3.395559e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 3.515002e-07 | 2.614174e-07 | PASS (<=5e-5) |
| volume.nc: Tii | 4.274805e-07 | 2.400446e-07 | PASS (<=5e-5) |
| Station: P | 3.341727e-07 | 2.108952e-07 | PASS (<=5e-5) |
| Station: Vx | 2.858774e-07 | 2.201160e-07 | PASS (<=5e-5) |
| Station: Vz | 6.635633e-07 | 4.213105e-07 | PASS (<=5e-5) |
| Line: P | 3.327947e-07 | 1.866121e-07 | PASS (<=5e-5) |
| Line: Vx | 7.588455e-07 | 6.498114e-07 | PASS (<=5e-5) |
| Line: Vz | 4.112556e-07 | 3.702367e-07 | PASS (<=5e-5) |

## p2_acoustic_layer_ari

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_acoustic_layer_ari`  
Candidate: `dev/benchmark/output/p2_acoustic_layer_ari`

- Overall: **FAIL**; worst `max_abs/max|ref|` = 5.631120e-02; worst `rel_L2` = 7.088551e-03; structural check (dims/vars/attrs/file sets): PASS

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 2.612351e-02 | 2.347249e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: kappa | 5.631120e-02 | 5.357518e-03 | FAIL (>1e-4) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 8.414357e-03 | 4.573047e-03 | FAIL (>1e-4) |
| volume.nc: Vz | 4.189623e-03 | 4.525372e-03 | FAIL (>1e-4) |
| volume.nc: Tii | 1.056403e-02 | 3.873287e-03 | FAIL (>1e-4) |
| Station: P | 6.780493e-03 | 5.957621e-03 | FAIL (>1e-4) |
| Station: Vx | 2.033686e-03 | 2.427234e-03 | FAIL (>1e-4) |
| Station: Vz | 1.221788e-02 | 7.088551e-03 | FAIL (>1e-4) |
| Line: P | 4.766859e-03 | 3.218805e-03 | FAIL (>1e-4) |
| Line: Vx | 6.315905e-03 | 5.310312e-03 | FAIL (>1e-4) |
| Line: Vz | 4.088320e-03 | 3.334505e-03 | FAIL (>1e-4) |

## p2_acoustic_layer_har

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_acoustic_layer_har`  
Candidate: `dev/benchmark/output/p2_acoustic_layer_har`

- Overall: **FAIL**; worst `max_abs/max|ref|` = 2.837573e-02; worst `rel_L2` = 4.880746e-03; structural check (dims/vars/attrs/file sets): PASS

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 2.612351e-02 | 2.347249e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: kappa | 2.837573e-02 | 3.583210e-03 | FAIL (>1e-4) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 7.825425e-03 | 3.797960e-03 | FAIL (>1e-4) |
| volume.nc: Vz | 2.861748e-03 | 3.257708e-03 | FAIL (>1e-4) |
| volume.nc: Tii | 5.548790e-03 | 2.682394e-03 | FAIL (>1e-4) |
| Station: P | 4.701244e-03 | 4.504182e-03 | FAIL (>1e-4) |
| Station: Vx | 1.614433e-03 | 1.923635e-03 | FAIL (>1e-4) |
| Station: Vz | 6.988157e-03 | 4.880746e-03 | FAIL (>1e-4) |
| Line: P | 2.962639e-03 | 2.514718e-03 | FAIL (>1e-4) |
| Line: Vx | 4.280301e-03 | 3.822928e-03 | FAIL (>1e-4) |
| Line: Vz | 2.746293e-03 | 2.543534e-03 | FAIL (>1e-4) |

## p2_acoustic_layer_loc

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_acoustic_layer_loc`  
Candidate: `dev/benchmark/output/p2_acoustic_layer_loc`

- Overall: **FAIL**; worst `max_abs/max|ref|` = 2.529400e-01; worst `rel_L2` = 1.233103e-02; structural check (dims/vars/attrs/file sets): PASS

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 1.399121e-01 | 5.526940e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: kappa | 2.529400e-01 | 1.233103e-02 | FAIL (>1e-4) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 1.431515e-02 | 4.681070e-03 | FAIL (>1e-4) |
| volume.nc: Vz | 1.342936e-02 | 3.776650e-03 | FAIL (>1e-4) |
| volume.nc: Tii | 9.733773e-03 | 3.380574e-03 | FAIL (>1e-4) |
| Station: P | 4.477854e-03 | 3.634167e-03 | FAIL (>1e-4) |
| Station: Vx | 2.782853e-03 | 2.704488e-03 | FAIL (>1e-4) |
| Station: Vz | 5.904964e-03 | 3.266585e-03 | FAIL (>1e-4) |
| Line: P | 4.606946e-03 | 3.045403e-03 | FAIL (>1e-4) |
| Line: Vx | 8.961155e-03 | 6.084571e-03 | FAIL (>1e-4) |
| Line: Vz | 4.335956e-03 | 2.904264e-03 | FAIL (>1e-4) |

## p2_acoustic_snapshot_strain

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_acoustic_snapshot_strain`  
Candidate: `dev/benchmark/output/p2_acoustic_snapshot_strain`

- Overall: **PASS**; worst `max_abs/max|ref|` = 8.163774e-07; worst `rel_L2` = 5.473063e-07; structural check (dims/vars/attrs/file sets): PASS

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
| Station: P | 3.948425e-07 | 2.097257e-07 | PASS (<=5e-5) |
| Station: Vx | 2.360739e-07 | 2.211064e-07 | PASS (<=5e-5) |
| Station: Vz | 8.163774e-07 | 5.473063e-07 | PASS (<=5e-5) |
| Line: P | 3.356884e-07 | 1.824913e-07 | PASS (<=5e-5) |
| Line: Vx | 5.487776e-07 | 4.811156e-07 | PASS (<=5e-5) |
| Line: Vz | 3.527423e-07 | 2.655299e-07 | PASS (<=5e-5) |

## p2_aniso_code

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_aniso_code`  
Candidate: `dev/benchmark/output/p2_aniso_code`

- Overall: **PASS**; worst `max_abs/max|ref|` = 5.674748e-06; worst `rel_L2` = 3.217609e-06; structural check (dims/vars/attrs/file sets): PASS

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
| volume.nc: Vx | 1.224337e-06 | 5.323673e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 6.391488e-07 | 3.937301e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 2.578589e-07 | 2.984330e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 1.540189e-07 | 2.369515e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 2.333883e-07 | 2.299865e-07 | PASS (<=5e-5) |
| Station: Txx | 7.581004e-07 | 4.910705e-07 | PASS (<=5e-5) |
| Station: Txz | 2.334762e-06 | 9.779128e-07 | PASS (<=5e-5) |
| Station: Tzz | 4.832043e-07 | 3.159604e-07 | PASS (<=5e-5) |
| Station: Vx | 7.950334e-07 | 5.448895e-07 | PASS (<=5e-5) |
| Station: Vz | 1.080585e-06 | 7.666379e-07 | PASS (<=5e-5) |
| Line: Txx | 2.525220e-07 | 1.666319e-07 | PASS (<=5e-5) |
| Line: Txz | 5.674748e-06 | 3.217609e-06 | PASS (<=5e-5) |
| Line: Tzz | 2.183088e-07 | 9.243797e-08 | PASS (<=5e-5) |
| Line: Vx | 3.752165e-06 | 2.172273e-06 | PASS (<=5e-5) |
| Line: Vz | 8.462079e-07 | 5.795615e-07 | PASS (<=5e-5) |

## p2_aniso_grid_cij_ari

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_aniso_grid_cij_ari`  
Candidate: `dev/benchmark/output/p2_aniso_grid_cij_ari`

- Overall: **FAIL**; worst `max_abs/max|ref|` = 3.808373e-02; worst `rel_L2` = 4.292296e-03; structural check (dims/vars/attrs/file sets): PASS

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 2.612351e-02 | 2.511149e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c11 | 2.323291e-02 | 1.867776e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c13 | 2.612334e-02 | 2.511146e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c15 | 3.780220e-02 | 3.364325e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c33 | 2.211005e-02 | 1.957636e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c35 | 3.808373e-02 | 3.594420e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c55 | 2.776611e-02 | 2.603636e-03 | FAIL (>1e-4) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 5.942570e-03 | 4.292296e-03 | FAIL (>1e-4) |
| volume.nc: Vz | 3.922548e-03 | 2.216465e-03 | FAIL (>1e-4) |
| volume.nc: Txx | 2.279970e-04 | 8.088341e-04 | FAIL (>1e-4) |
| volume.nc: Tzz | 3.406692e-04 | 8.006317e-04 | FAIL (>1e-4) |
| volume.nc: Txz | 5.747926e-04 | 1.633578e-03 | FAIL (>1e-4) |
| Station: Txx | 6.188502e-04 | 6.834305e-04 | FAIL (>1e-4) |
| Station: Txz | 3.466701e-03 | 3.023120e-03 | FAIL (>1e-4) |
| Station: Tzz | 8.061376e-04 | 8.832750e-04 | FAIL (>1e-4) |
| Station: Vx | 2.403453e-03 | 2.384518e-03 | FAIL (>1e-4) |
| Station: Vz | 2.206552e-03 | 2.297140e-03 | FAIL (>1e-4) |
| Line: Txx | 2.643488e-04 | 1.732846e-04 | FAIL (>1e-4) |
| Line: Txz | 1.973934e-03 | 1.771903e-03 | FAIL (>1e-4) |
| Line: Tzz | 1.872924e-04 | 1.822341e-04 | FAIL (>1e-4) |
| Line: Vx | 4.430431e-03 | 3.592891e-03 | FAIL (>1e-4) |
| Line: Vz | 1.544560e-03 | 1.402417e-03 | FAIL (>1e-4) |

## p2_aniso_grid_cij_har

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_aniso_grid_cij_har`  
Candidate: `dev/benchmark/output/p2_aniso_grid_cij_har`

- Overall: **FAIL**; worst `max_abs/max|ref|` = 2.612351e-02; worst `rel_L2` = 3.941971e-03; structural check (dims/vars/attrs/file sets): PASS

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 2.612351e-02 | 2.511149e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c11 | 1.878177e-02 | 1.628919e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c13 | 2.020998e-02 | 2.139755e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c15 | 2.452051e-02 | 2.742353e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c33 | 1.771904e-02 | 1.754791e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c35 | 2.413945e-02 | 2.942393e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c55 | 2.102158e-02 | 2.184431e-03 | FAIL (>1e-4) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 5.392817e-03 | 3.941971e-03 | FAIL (>1e-4) |
| volume.nc: Vz | 3.598622e-03 | 2.112755e-03 | FAIL (>1e-4) |
| volume.nc: Txx | 1.947958e-04 | 7.185175e-04 | FAIL (>1e-4) |
| volume.nc: Tzz | 3.207575e-04 | 7.681950e-04 | FAIL (>1e-4) |
| volume.nc: Txz | 5.115501e-04 | 1.480193e-03 | FAIL (>1e-4) |
| Station: Txx | 5.948345e-04 | 6.529899e-04 | FAIL (>1e-4) |
| Station: Txz | 3.300712e-03 | 2.840068e-03 | FAIL (>1e-4) |
| Station: Tzz | 7.712073e-04 | 8.573357e-04 | FAIL (>1e-4) |
| Station: Vx | 2.256186e-03 | 2.263317e-03 | FAIL (>1e-4) |
| Station: Vz | 2.111632e-03 | 2.196497e-03 | FAIL (>1e-4) |
| Line: Txx | 2.502679e-04 | 1.632296e-04 | FAIL (>1e-4) |
| Line: Txz | 1.859502e-03 | 1.617075e-03 | FAIL (>1e-4) |
| Line: Tzz | 1.788174e-04 | 1.768519e-04 | FAIL (>1e-4) |
| Line: Vx | 4.165703e-03 | 3.395874e-03 | FAIL (>1e-4) |
| Line: Vz | 1.481814e-03 | 1.353535e-03 | FAIL (>1e-4) |

## p2_aniso_grid_cij_loc

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_aniso_grid_cij_loc`  
Candidate: `dev/benchmark/output/p2_aniso_grid_cij_loc`

- Overall: **FAIL**; worst `max_abs/max|ref|` = 2.183209e-01; worst `rel_L2` = 7.349937e-03; structural check (dims/vars/attrs/file sets): PASS

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 1.342244e-01 | 3.939494e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c11 | 9.178405e-02 | 2.438013e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c13 | 1.342244e-01 | 3.939493e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c15 | 2.045969e-01 | 6.426500e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c33 | 1.237764e-01 | 3.788926e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c35 | 2.183209e-01 | 7.349937e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c55 | 1.295630e-01 | 3.722786e-03 | FAIL (>1e-4) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 2.384274e-03 | 1.923190e-03 | FAIL (>1e-4) |
| volume.nc: Vz | 2.750648e-03 | 1.695409e-03 | FAIL (>1e-4) |
| volume.nc: Txx | 3.409481e-04 | 7.025800e-04 | FAIL (>1e-4) |
| volume.nc: Tzz | 2.100340e-04 | 5.385490e-04 | FAIL (>1e-4) |
| volume.nc: Txz | 6.177684e-04 | 1.437029e-03 | FAIL (>1e-4) |
| Station: Txx | 7.142198e-04 | 5.881956e-04 | FAIL (>1e-4) |
| Station: Txz | 2.700331e-03 | 2.077612e-03 | FAIL (>1e-4) |
| Station: Tzz | 3.767465e-04 | 3.485267e-04 | FAIL (>1e-4) |
| Station: Vx | 1.517843e-03 | 1.349177e-03 | FAIL (>1e-4) |
| Station: Vz | 2.306249e-03 | 2.152195e-03 | FAIL (>1e-4) |
| Line: Txx | 1.425967e-04 | 1.115388e-04 | FAIL (>1e-4) |
| Line: Txz | 2.533779e-03 | 2.064793e-03 | FAIL (>1e-4) |
| Line: Tzz | 1.087533e-04 | 1.074868e-04 | FAIL (>1e-4) |
| Line: Vx | 3.042734e-03 | 3.288076e-03 | FAIL (>1e-4) |
| Line: Vz | 1.237998e-03 | 1.154021e-03 | FAIL (>1e-4) |

## p2_aniso_grid_tti_bond_ari

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_aniso_grid_tti_bond_ari`  
Candidate: `dev/benchmark/output/p2_aniso_grid_tti_bond_ari`

- Overall: **FAIL**; worst `max_abs/max|ref|` = 7.622285e-02; worst `rel_L2` = 1.053145e-02; structural check (dims/vars/attrs/file sets): PASS

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 2.612351e-02 | 2.511149e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c11 | 2.338928e-02 | 2.115313e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c13 | 3.016134e-02 | 2.673184e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c15 | 6.812175e-02 | 7.524366e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c33 | 2.470285e-02 | 2.266655e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c35 | 7.622285e-02 | 1.053145e-02 | FAIL (>1e-4) |
| media_px0_pz0.nc: c55 | 3.239240e-02 | 2.811045e-03 | FAIL (>1e-4) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 6.670171e-03 | 4.256957e-03 | FAIL (>1e-4) |
| volume.nc: Vz | 3.739948e-03 | 2.344981e-03 | FAIL (>1e-4) |
| volume.nc: Txx | 3.129197e-04 | 7.807787e-04 | FAIL (>1e-4) |
| volume.nc: Tzz | 3.774304e-04 | 1.114461e-03 | FAIL (>1e-4) |
| volume.nc: Txz | 7.115151e-04 | 1.843955e-03 | FAIL (>1e-4) |
| Station: Txx | 7.611958e-04 | 8.071790e-04 | FAIL (>1e-4) |
| Station: Txz | 4.928857e-03 | 4.069638e-03 | FAIL (>1e-4) |
| Station: Tzz | 7.919193e-04 | 9.576312e-04 | FAIL (>1e-4) |
| Station: Vx | 2.774272e-03 | 2.661362e-03 | FAIL (>1e-4) |
| Station: Vz | 2.584120e-03 | 2.498331e-03 | FAIL (>1e-4) |
| Line: Txx | 5.224936e-04 | 2.965497e-04 | FAIL (>1e-4) |
| Line: Txz | 2.905410e-03 | 2.318533e-03 | FAIL (>1e-4) |
| Line: Tzz | 1.811392e-04 | 1.921359e-04 | FAIL (>1e-4) |
| Line: Vx | 4.962091e-03 | 4.158109e-03 | FAIL (>1e-4) |
| Line: Vz | 1.644226e-03 | 1.472803e-03 | FAIL (>1e-4) |

## p2_aniso_grid_tti_bond_har

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_aniso_grid_tti_bond_har`  
Candidate: `dev/benchmark/output/p2_aniso_grid_tti_bond_har`

- Overall: **FAIL**; worst `max_abs/max|ref|` = 1.324483e+00; worst `rel_L2` = 2.253175e-01; structural check (dims/vars/attrs/file sets): PASS

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 2.612351e-02 | 2.511149e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c11 | 1.850674e-02 | 1.859562e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c13 | 2.265665e-02 | 2.222227e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c15 | 2.758104e-02 | 4.130885e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c33 | 1.960055e-02 | 1.965765e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c35 | 1.324483e+00 | 2.253175e-01 | FAIL (>1e-4) |
| media_px0_pz0.nc: c55 | 2.371567e-02 | 2.288544e-03 | FAIL (>1e-4) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 6.136472e-03 | 4.046657e-03 | FAIL (>1e-4) |
| volume.nc: Vz | 3.414823e-03 | 2.154406e-03 | FAIL (>1e-4) |
| volume.nc: Txx | 2.676385e-04 | 7.501985e-04 | FAIL (>1e-4) |
| volume.nc: Tzz | 3.286926e-04 | 1.069659e-03 | FAIL (>1e-4) |
| volume.nc: Txz | 6.516299e-04 | 1.776109e-03 | FAIL (>1e-4) |
| Station: Txx | 7.746063e-04 | 8.036721e-04 | FAIL (>1e-4) |
| Station: Txz | 5.005620e-03 | 4.087516e-03 | FAIL (>1e-4) |
| Station: Tzz | 7.736535e-04 | 9.669944e-04 | FAIL (>1e-4) |
| Station: Vx | 2.787353e-03 | 2.677736e-03 | FAIL (>1e-4) |
| Station: Vz | 2.517624e-03 | 2.510202e-03 | FAIL (>1e-4) |
| Line: Txx | 4.835750e-04 | 2.808786e-04 | FAIL (>1e-4) |
| Line: Txz | 5.013023e-03 | 2.920472e-03 | FAIL (>1e-4) |
| Line: Tzz | 2.162434e-04 | 2.018305e-04 | FAIL (>1e-4) |
| Line: Vx | 4.811493e-03 | 4.464136e-03 | FAIL (>1e-4) |
| Line: Vz | 1.888172e-03 | 1.549543e-03 | FAIL (>1e-4) |

## p2_aniso_grid_tti_bond_loc

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_aniso_grid_tti_bond_loc`  
Candidate: `dev/benchmark/output/p2_aniso_grid_tti_bond_loc`

- Overall: **FAIL**; worst `max_abs/max|ref|` = 2.329766e-01; worst `rel_L2` = 9.539082e-03; structural check (dims/vars/attrs/file sets): PASS

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 1.342244e-01 | 3.939494e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c11 | 1.252053e-01 | 3.724751e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c13 | 1.071102e-01 | 3.525786e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c15 | 2.329766e-01 | 7.885823e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c33 | 1.182293e-01 | 3.696378e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c35 | 2.000408e-01 | 9.539082e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c55 | 9.679702e-02 | 3.219685e-03 | FAIL (>1e-4) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 2.745578e-03 | 2.267001e-03 | FAIL (>1e-4) |
| volume.nc: Vz | 2.589027e-03 | 1.793529e-03 | FAIL (>1e-4) |
| volume.nc: Txx | 3.587537e-04 | 8.611118e-04 | FAIL (>1e-4) |
| volume.nc: Tzz | 1.983932e-04 | 5.581857e-04 | FAIL (>1e-4) |
| volume.nc: Txz | 7.262569e-04 | 1.654628e-03 | FAIL (>1e-4) |
| Station: Txx | 7.819944e-04 | 6.893891e-04 | FAIL (>1e-4) |
| Station: Txz | 2.666436e-03 | 2.041000e-03 | FAIL (>1e-4) |
| Station: Tzz | 4.306882e-04 | 3.558423e-04 | FAIL (>1e-4) |
| Station: Vx | 1.318415e-03 | 1.441340e-03 | FAIL (>1e-4) |
| Station: Vz | 1.921065e-03 | 1.778901e-03 | FAIL (>1e-4) |
| Line: Txx | 1.546999e-04 | 1.245461e-04 | FAIL (>1e-4) |
| Line: Txz | 3.080558e-03 | 2.365281e-03 | FAIL (>1e-4) |
| Line: Tzz | 1.145705e-04 | 1.158867e-04 | FAIL (>1e-4) |
| Line: Vx | 3.526108e-03 | 4.194472e-03 | FAIL (>1e-4) |
| Line: Vz | 1.280005e-03 | 1.174787e-03 | FAIL (>1e-4) |

## p2_aniso_grid_tti_thomsen_ari

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_aniso_grid_tti_thomsen_ari`  
Candidate: `dev/benchmark/output/p2_aniso_grid_tti_thomsen_ari`

- Overall: **FAIL**; worst `max_abs/max|ref|` = 8.585738e-02; worst `rel_L2` = 1.078427e-02; structural check (dims/vars/attrs/file sets): PASS

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 2.612351e-02 | 2.511149e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c11 | 3.895849e-02 | 3.927061e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c13 | 5.267932e-02 | 5.540103e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c15 | 5.063871e-02 | 6.189169e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c33 | 4.549136e-02 | 4.281917e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c35 | 8.585738e-02 | 1.078427e-02 | FAIL (>1e-4) |
| media_px0_pz0.nc: c55 | 3.721987e-02 | 3.933531e-03 | FAIL (>1e-4) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 8.388740e-03 | 6.449756e-03 | FAIL (>1e-4) |
| volume.nc: Vz | 5.968382e-03 | 3.241178e-03 | FAIL (>1e-4) |
| volume.nc: Txx | 5.085331e-04 | 1.370472e-03 | FAIL (>1e-4) |
| volume.nc: Tzz | 6.157941e-04 | 1.797795e-03 | FAIL (>1e-4) |
| volume.nc: Txz | 9.472425e-04 | 2.988242e-03 | FAIL (>1e-4) |
| Station: Txx | 1.154608e-03 | 1.214840e-03 | FAIL (>1e-4) |
| Station: Txz | 5.954725e-03 | 5.232840e-03 | FAIL (>1e-4) |
| Station: Tzz | 1.254553e-03 | 1.580329e-03 | FAIL (>1e-4) |
| Station: Vx | 4.070753e-03 | 3.762793e-03 | FAIL (>1e-4) |
| Station: Vz | 3.426778e-03 | 3.686203e-03 | FAIL (>1e-4) |
| Line: Txx | 9.680769e-04 | 5.503905e-04 | FAIL (>1e-4) |
| Line: Txz | 4.524296e-03 | 3.535294e-03 | FAIL (>1e-4) |
| Line: Tzz | 2.838483e-04 | 3.116715e-04 | FAIL (>1e-4) |
| Line: Vx | 7.361359e-03 | 5.813515e-03 | FAIL (>1e-4) |
| Line: Vz | 2.464139e-03 | 2.238680e-03 | FAIL (>1e-4) |

## p2_aniso_grid_tti_thomsen_har

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_aniso_grid_tti_thomsen_har`  
Candidate: `dev/benchmark/output/p2_aniso_grid_tti_thomsen_har`

- Overall: **FAIL**; worst `max_abs/max|ref|` = 2.762605e-02; worst `rel_L2` = 5.344355e-03; structural check (dims/vars/attrs/file sets): PASS

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 2.612351e-02 | 2.511149e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c11 | 2.548000e-02 | 3.044916e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c13 | 2.748677e-02 | 3.640121e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c15 | 2.512825e-02 | 4.064002e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c33 | 2.762605e-02 | 3.134797e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c35 | 2.103820e-02 | 4.269955e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c55 | 2.443888e-02 | 3.013699e-03 | FAIL (>1e-4) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 7.201700e-03 | 5.344355e-03 | FAIL (>1e-4) |
| volume.nc: Vz | 4.843480e-03 | 2.612524e-03 | FAIL (>1e-4) |
| volume.nc: Txx | 4.619247e-04 | 1.088431e-03 | FAIL (>1e-4) |
| volume.nc: Tzz | 4.501207e-04 | 1.544559e-03 | FAIL (>1e-4) |
| volume.nc: Txz | 7.709968e-04 | 2.349739e-03 | FAIL (>1e-4) |
| Station: Txx | 1.013176e-03 | 1.060864e-03 | FAIL (>1e-4) |
| Station: Txz | 5.477002e-03 | 4.750438e-03 | FAIL (>1e-4) |
| Station: Tzz | 1.117904e-03 | 1.386220e-03 | FAIL (>1e-4) |
| Station: Vx | 3.665270e-03 | 3.431001e-03 | FAIL (>1e-4) |
| Station: Vz | 2.834906e-03 | 3.172526e-03 | FAIL (>1e-4) |
| Line: Txx | 8.356472e-04 | 4.716829e-04 | FAIL (>1e-4) |
| Line: Txz | 3.572113e-03 | 2.925968e-03 | FAIL (>1e-4) |
| Line: Tzz | 2.535987e-04 | 2.787376e-04 | FAIL (>1e-4) |
| Line: Vx | 6.472027e-03 | 5.156264e-03 | FAIL (>1e-4) |
| Line: Vz | 2.237352e-03 | 1.996654e-03 | FAIL (>1e-4) |

## p2_aniso_grid_tti_thomsen_loc

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_aniso_grid_tti_thomsen_loc`  
Candidate: `dev/benchmark/output/p2_aniso_grid_tti_thomsen_loc`

- Overall: **FAIL**; worst `max_abs/max|ref|` = 2.799986e-01; worst `rel_L2` = 1.056307e-02; structural check (dims/vars/attrs/file sets): PASS

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 1.342244e-01 | 3.939494e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c11 | 2.134850e-01 | 7.003566e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c13 | 2.451881e-01 | 7.765591e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c15 | 2.799986e-01 | 1.056307e-02 | FAIL (>1e-4) |
| media_px0_pz0.nc: c33 | 1.547967e-01 | 5.470434e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c35 | 1.759250e-01 | 7.871086e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c55 | 1.867237e-01 | 5.784122e-03 | FAIL (>1e-4) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 4.368464e-03 | 3.116921e-03 | FAIL (>1e-4) |
| volume.nc: Vz | 3.137565e-03 | 2.258086e-03 | FAIL (>1e-4) |
| volume.nc: Txx | 7.002006e-04 | 1.177220e-03 | FAIL (>1e-4) |
| volume.nc: Tzz | 2.192258e-04 | 6.660884e-04 | FAIL (>1e-4) |
| volume.nc: Txz | 1.205879e-03 | 2.368270e-03 | FAIL (>1e-4) |
| Station: Txx | 9.046343e-04 | 9.015335e-04 | FAIL (>1e-4) |
| Station: Txz | 3.086199e-03 | 2.564287e-03 | FAIL (>1e-4) |
| Station: Tzz | 4.903514e-04 | 4.596585e-04 | FAIL (>1e-4) |
| Station: Vx | 1.918648e-03 | 1.861432e-03 | FAIL (>1e-4) |
| Station: Vz | 2.326821e-03 | 2.258925e-03 | FAIL (>1e-4) |
| Line: Txx | 2.037445e-04 | 1.565541e-04 | FAIL (>1e-4) |
| Line: Txz | 4.789948e-03 | 3.245078e-03 | FAIL (>1e-4) |
| Line: Tzz | 1.426680e-04 | 1.367599e-04 | FAIL (>1e-4) |
| Line: Vx | 4.357087e-03 | 5.053563e-03 | FAIL (>1e-4) |
| Line: Vz | 1.923141e-03 | 1.450129e-03 | FAIL (>1e-4) |

## p2_aniso_import

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_aniso_import`  
Candidate: `dev/benchmark/output/p2_aniso_import`

- Overall: **PASS**; worst `max_abs/max|ref|` = 3.999450e-06; worst `rel_L2` = 2.063105e-06; structural check (dims/vars/attrs/file sets): PASS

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
| volume.nc: Vx | 1.054332e-06 | 8.681274e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 9.164625e-07 | 5.332865e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 1.662345e-07 | 3.198167e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 1.276620e-07 | 3.061315e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 3.573189e-07 | 4.837193e-07 | PASS (<=5e-5) |
| Station: Txx | 3.656919e-07 | 2.173234e-07 | PASS (<=5e-5) |
| Station: Txz | 3.621739e-06 | 1.547897e-06 | PASS (<=5e-5) |
| Station: Tzz | 3.225218e-07 | 1.769166e-07 | PASS (<=5e-5) |
| Station: Vx | 8.892383e-07 | 4.832697e-07 | PASS (<=5e-5) |
| Station: Vz | 1.325534e-06 | 8.998332e-07 | PASS (<=5e-5) |
| Line: Txx | 1.870944e-07 | 9.362399e-08 | PASS (<=5e-5) |
| Line: Txz | 1.940298e-06 | 1.162651e-06 | PASS (<=5e-5) |
| Line: Tzz | 1.863768e-07 | 1.149666e-07 | PASS (<=5e-5) |
| Line: Vx | 3.999450e-06 | 2.063105e-06 | PASS (<=5e-5) |
| Line: Vz | 1.034045e-06 | 5.664337e-07 | PASS (<=5e-5) |

## p2_aniso_layer_cij_ari

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_aniso_layer_cij_ari`  
Candidate: `dev/benchmark/output/p2_aniso_layer_cij_ari`

- Overall: **FAIL**; worst `max_abs/max|ref|` = 3.311004e-02; worst `rel_L2` = 4.775578e-03; structural check (dims/vars/attrs/file sets): PASS

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 2.612351e-02 | 2.347249e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c11 | 2.323291e-02 | 1.744221e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c13 | 2.612334e-02 | 2.347248e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c15 | 3.105784e-02 | 3.166504e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c33 | 1.878052e-02 | 1.863658e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c35 | 3.311004e-02 | 3.398754e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c55 | 2.776611e-02 | 2.420367e-03 | FAIL (>1e-4) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 6.590601e-03 | 4.775578e-03 | FAIL (>1e-4) |
| volume.nc: Vz | 2.268640e-03 | 1.662253e-03 | FAIL (>1e-4) |
| volume.nc: Txx | 6.516464e-04 | 1.100484e-03 | FAIL (>1e-4) |
| volume.nc: Tzz | 2.624173e-04 | 7.575267e-04 | FAIL (>1e-4) |
| volume.nc: Txz | 5.586626e-04 | 1.557929e-03 | FAIL (>1e-4) |
| Station: Txx | 6.471669e-04 | 7.307542e-04 | FAIL (>1e-4) |
| Station: Txz | 3.174185e-03 | 3.035725e-03 | FAIL (>1e-4) |
| Station: Tzz | 7.155068e-04 | 8.155464e-04 | FAIL (>1e-4) |
| Station: Vx | 2.474957e-03 | 2.699054e-03 | FAIL (>1e-4) |
| Station: Vz | 2.044518e-03 | 2.367456e-03 | FAIL (>1e-4) |
| Line: Txx | 1.026614e-04 | 1.165111e-04 | FAIL (>1e-4) |
| Line: Txz | 2.485296e-03 | 2.185019e-03 | FAIL (>1e-4) |
| Line: Tzz | 1.852981e-04 | 1.775652e-04 | FAIL (>1e-4) |
| Line: Vx | 4.329730e-03 | 3.952605e-03 | FAIL (>1e-4) |
| Line: Vz | 1.643916e-03 | 1.383842e-03 | FAIL (>1e-4) |

## p2_aniso_layer_cij_har

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_aniso_layer_cij_har`  
Candidate: `dev/benchmark/output/p2_aniso_layer_cij_har`

- Overall: **FAIL**; worst `max_abs/max|ref|` = 2.612351e-02; worst `rel_L2` = 4.501039e-03; structural check (dims/vars/attrs/file sets): PASS

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 2.612351e-02 | 2.347249e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c11 | 1.878177e-02 | 1.528208e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c13 | 2.020998e-02 | 2.010577e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c15 | 2.209634e-02 | 2.595924e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c33 | 1.531259e-02 | 1.674992e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c35 | 2.325234e-02 | 2.790330e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c55 | 2.102158e-02 | 2.042041e-03 | FAIL (>1e-4) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 6.096492e-03 | 4.501039e-03 | FAIL (>1e-4) |
| volume.nc: Vz | 2.153997e-03 | 1.611785e-03 | FAIL (>1e-4) |
| volume.nc: Txx | 5.778760e-04 | 9.923071e-04 | FAIL (>1e-4) |
| volume.nc: Tzz | 2.430000e-04 | 7.353920e-04 | FAIL (>1e-4) |
| volume.nc: Txz | 5.070758e-04 | 1.396027e-03 | FAIL (>1e-4) |
| Station: Txx | 6.248255e-04 | 6.992242e-04 | FAIL (>1e-4) |
| Station: Txz | 2.901654e-03 | 2.827578e-03 | FAIL (>1e-4) |
| Station: Tzz | 6.837033e-04 | 7.926802e-04 | FAIL (>1e-4) |
| Station: Vx | 2.353607e-03 | 2.562823e-03 | FAIL (>1e-4) |
| Station: Vz | 1.965818e-03 | 2.290229e-03 | FAIL (>1e-4) |
| Line: Txx | 9.925500e-05 | 1.085567e-04 | FAIL (>1e-4) |
| Line: Txz | 2.344484e-03 | 2.022991e-03 | FAIL (>1e-4) |
| Line: Tzz | 1.758552e-04 | 1.717036e-04 | FAIL (>1e-4) |
| Line: Vx | 4.112964e-03 | 3.726865e-03 | FAIL (>1e-4) |
| Line: Vz | 1.581671e-03 | 1.331651e-03 | FAIL (>1e-4) |

## p2_aniso_layer_cij_loc

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_aniso_layer_cij_loc`  
Candidate: `dev/benchmark/output/p2_aniso_layer_cij_loc`

- Overall: **FAIL**; worst `max_abs/max|ref|` = 2.217841e-01; worst `rel_L2` = 1.000548e-02; structural check (dims/vars/attrs/file sets): PASS

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 1.399121e-01 | 5.526939e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c11 | 1.022260e-01 | 3.511634e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c13 | 1.399121e-01 | 5.526940e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c15 | 2.055601e-01 | 8.843288e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c33 | 1.248631e-01 | 5.239754e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c35 | 2.217841e-01 | 1.000548e-02 | FAIL (>1e-4) |
| media_px0_pz0.nc: c55 | 1.417348e-01 | 5.291480e-03 | FAIL (>1e-4) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 5.372435e-03 | 3.317869e-03 | FAIL (>1e-4) |
| volume.nc: Vz | 6.108203e-03 | 2.674398e-03 | FAIL (>1e-4) |
| volume.nc: Txx | 6.775700e-04 | 1.136128e-03 | FAIL (>1e-4) |
| volume.nc: Tzz | 1.350898e-03 | 1.625432e-03 | FAIL (>1e-4) |
| volume.nc: Txz | 1.350011e-03 | 2.589858e-03 | FAIL (>1e-4) |
| Station: Txx | 1.136252e-03 | 9.740475e-04 | FAIL (>1e-4) |
| Station: Txz | 4.182073e-03 | 3.467161e-03 | FAIL (>1e-4) |
| Station: Tzz | 6.037079e-04 | 5.947730e-04 | FAIL (>1e-4) |
| Station: Vx | 2.516884e-03 | 2.358908e-03 | FAIL (>1e-4) |
| Station: Vz | 3.264946e-03 | 3.053493e-03 | FAIL (>1e-4) |
| Line: Txx | 2.968065e-04 | 1.996885e-04 | FAIL (>1e-4) |
| Line: Txz | 3.864175e-03 | 3.620369e-03 | FAIL (>1e-4) |
| Line: Tzz | 1.962963e-04 | 2.079445e-04 | FAIL (>1e-4) |
| Line: Vx | 6.385786e-03 | 5.879448e-03 | FAIL (>1e-4) |
| Line: Vz | 1.914686e-03 | 1.955904e-03 | FAIL (>1e-4) |

## p2_aniso_layer_tti_bond_ari

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_aniso_layer_tti_bond_ari`  
Candidate: `dev/benchmark/output/p2_aniso_layer_tti_bond_ari`

- Overall: **FAIL**; worst `max_abs/max|ref|` = 7.622285e-02; worst `rel_L2` = 9.749280e-03; structural check (dims/vars/attrs/file sets): PASS

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 2.612351e-02 | 2.347249e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c11 | 2.166071e-02 | 1.991943e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c13 | 3.016134e-02 | 2.487438e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c15 | 6.812175e-02 | 6.870859e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c33 | 2.470285e-02 | 2.134499e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c35 | 7.622285e-02 | 9.749280e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c55 | 3.239240e-02 | 2.607029e-03 | FAIL (>1e-4) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 6.734044e-03 | 4.655854e-03 | FAIL (>1e-4) |
| volume.nc: Vz | 2.547881e-03 | 1.977042e-03 | FAIL (>1e-4) |
| volume.nc: Txx | 4.404409e-04 | 9.758874e-04 | FAIL (>1e-4) |
| volume.nc: Tzz | 2.527160e-04 | 8.609430e-04 | FAIL (>1e-4) |
| volume.nc: Txz | 7.366245e-04 | 1.598881e-03 | FAIL (>1e-4) |
| Station: Txx | 7.718759e-04 | 8.836963e-04 | FAIL (>1e-4) |
| Station: Txz | 4.798719e-03 | 4.010145e-03 | FAIL (>1e-4) |
| Station: Tzz | 7.344070e-04 | 9.018077e-04 | FAIL (>1e-4) |
| Station: Vx | 2.384225e-03 | 2.940152e-03 | FAIL (>1e-4) |
| Station: Vz | 2.651139e-03 | 2.671578e-03 | FAIL (>1e-4) |
| Line: Txx | 1.134654e-04 | 1.229350e-04 | FAIL (>1e-4) |
| Line: Txz | 3.102402e-03 | 2.564929e-03 | FAIL (>1e-4) |
| Line: Tzz | 1.806010e-04 | 1.841438e-04 | FAIL (>1e-4) |
| Line: Vx | 4.343608e-03 | 4.443738e-03 | FAIL (>1e-4) |
| Line: Vz | 1.685021e-03 | 1.503715e-03 | FAIL (>1e-4) |

## p2_aniso_layer_tti_bond_har

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_aniso_layer_tti_bond_har`  
Candidate: `dev/benchmark/output/p2_aniso_layer_tti_bond_har`

- Overall: **FAIL**; worst `max_abs/max|ref|` = 2.530368e+00; worst `rel_L2` = 2.739729e-01; structural check (dims/vars/attrs/file sets): PASS

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 2.612351e-02 | 2.347249e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c11 | 1.757569e-02 | 1.758462e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c13 | 2.265665e-02 | 2.080453e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c15 | 2.758104e-02 | 3.842283e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c33 | 1.960055e-02 | 1.860084e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c35 | 2.530368e+00 | 2.739729e-01 | FAIL (>1e-4) |
| media_px0_pz0.nc: c55 | 2.371567e-02 | 2.135833e-03 | FAIL (>1e-4) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 6.060750e-03 | 5.203596e-03 | FAIL (>1e-4) |
| volume.nc: Vz | 6.610643e-03 | 2.732052e-03 | FAIL (>1e-4) |
| volume.nc: Txx | 5.248284e-04 | 1.207689e-03 | FAIL (>1e-4) |
| volume.nc: Tzz | 2.741705e-04 | 9.000120e-04 | FAIL (>1e-4) |
| volume.nc: Txz | 1.015192e-03 | 2.259849e-03 | FAIL (>1e-4) |
| Station: Txx | 7.760328e-04 | 8.927201e-04 | FAIL (>1e-4) |
| Station: Txz | 4.598029e-03 | 4.057692e-03 | FAIL (>1e-4) |
| Station: Tzz | 7.181862e-04 | 9.000230e-04 | FAIL (>1e-4) |
| Station: Vx | 2.635944e-03 | 3.002777e-03 | FAIL (>1e-4) |
| Station: Vz | 2.611126e-03 | 2.694212e-03 | FAIL (>1e-4) |
| Line: Txx | 1.948648e-04 | 1.517442e-04 | FAIL (>1e-4) |
| Line: Txz | 8.094435e-03 | 3.522134e-03 | FAIL (>1e-4) |
| Line: Tzz | 4.127552e-04 | 2.598737e-04 | FAIL (>1e-4) |
| Line: Vx | 1.415821e-02 | 6.960528e-03 | FAIL (>1e-4) |
| Line: Vz | 3.103053e-03 | 2.041549e-03 | FAIL (>1e-4) |

## p2_aniso_layer_tti_bond_loc

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_aniso_layer_tti_bond_loc`  
Candidate: `dev/benchmark/output/p2_aniso_layer_tti_bond_loc`

- Overall: **FAIL**; worst `max_abs/max|ref|` = 2.890071e-01; worst `rel_L2` = 1.295430e-02; structural check (dims/vars/attrs/file sets): PASS

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 1.399121e-01 | 5.526939e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c11 | 1.254531e-01 | 5.202030e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c13 | 1.202367e-01 | 5.039300e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c15 | 2.890071e-01 | 1.149233e-02 | FAIL (>1e-4) |
| media_px0_pz0.nc: c33 | 1.203625e-01 | 5.151803e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c35 | 2.109721e-01 | 1.295430e-02 | FAIL (>1e-4) |
| media_px0_pz0.nc: c55 | 1.191758e-01 | 4.707027e-03 | FAIL (>1e-4) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 4.402307e-03 | 3.495199e-03 | FAIL (>1e-4) |
| volume.nc: Vz | 6.689275e-03 | 2.793130e-03 | FAIL (>1e-4) |
| volume.nc: Txx | 9.631033e-04 | 1.360911e-03 | FAIL (>1e-4) |
| volume.nc: Tzz | 1.764975e-03 | 1.816411e-03 | FAIL (>1e-4) |
| volume.nc: Txz | 1.615343e-03 | 2.579665e-03 | FAIL (>1e-4) |
| Station: Txx | 1.411079e-03 | 1.204304e-03 | FAIL (>1e-4) |
| Station: Txz | 4.308252e-03 | 3.706060e-03 | FAIL (>1e-4) |
| Station: Tzz | 6.603029e-04 | 6.465851e-04 | FAIL (>1e-4) |
| Station: Vx | 2.682155e-03 | 2.543234e-03 | FAIL (>1e-4) |
| Station: Vz | 2.969415e-03 | 2.985209e-03 | FAIL (>1e-4) |
| Line: Txx | 2.890724e-04 | 2.208368e-04 | FAIL (>1e-4) |
| Line: Txz | 5.556463e-03 | 4.598917e-03 | FAIL (>1e-4) |
| Line: Tzz | 1.863546e-04 | 2.221154e-04 | FAIL (>1e-4) |
| Line: Vx | 6.513747e-03 | 6.948350e-03 | FAIL (>1e-4) |
| Line: Vz | 2.248079e-03 | 2.059117e-03 | FAIL (>1e-4) |

## p2_aniso_layer_tti_thomsen_ari

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_aniso_layer_tti_thomsen_ari`  
Candidate: `dev/benchmark/output/p2_aniso_layer_tti_thomsen_ari`

- Overall: **FAIL**; worst `max_abs/max|ref|` = 8.585738e-02; worst `rel_L2` = 9.756022e-03; structural check (dims/vars/attrs/file sets): PASS

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 2.612351e-02 | 2.347249e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c11 | 3.895849e-02 | 3.657613e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c13 | 5.267932e-02 | 5.098916e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c15 | 4.937162e-02 | 5.668624e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c33 | 4.549136e-02 | 3.950279e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c35 | 8.585738e-02 | 9.756022e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c55 | 3.721987e-02 | 3.625519e-03 | FAIL (>1e-4) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 8.059969e-03 | 6.590130e-03 | FAIL (>1e-4) |
| volume.nc: Vz | 5.274342e-03 | 2.847847e-03 | FAIL (>1e-4) |
| volume.nc: Txx | 1.084476e-03 | 1.953882e-03 | FAIL (>1e-4) |
| volume.nc: Tzz | 5.085576e-04 | 1.292833e-03 | FAIL (>1e-4) |
| volume.nc: Txz | 9.858683e-04 | 2.637631e-03 | FAIL (>1e-4) |
| Station: Txx | 1.106947e-03 | 1.280755e-03 | FAIL (>1e-4) |
| Station: Txz | 5.857196e-03 | 5.406906e-03 | FAIL (>1e-4) |
| Station: Tzz | 1.200179e-03 | 1.469080e-03 | FAIL (>1e-4) |
| Station: Vx | 3.102335e-03 | 4.005437e-03 | FAIL (>1e-4) |
| Station: Vz | 3.193274e-03 | 3.610042e-03 | FAIL (>1e-4) |
| Line: Txx | 2.434018e-04 | 2.041096e-04 | FAIL (>1e-4) |
| Line: Txz | 6.349799e-03 | 4.587473e-03 | FAIL (>1e-4) |
| Line: Tzz | 3.070531e-04 | 3.021128e-04 | FAIL (>1e-4) |
| Line: Vx | 6.282959e-03 | 6.176789e-03 | FAIL (>1e-4) |
| Line: Vz | 2.700576e-03 | 2.476724e-03 | FAIL (>1e-4) |

## p2_aniso_layer_tti_thomsen_har

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_aniso_layer_tti_thomsen_har`  
Candidate: `dev/benchmark/output/p2_aniso_layer_tti_thomsen_har`

- Overall: **FAIL**; worst `max_abs/max|ref|` = 2.762605e-02; worst `rel_L2` = 5.693302e-03; structural check (dims/vars/attrs/file sets): PASS

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 2.612351e-02 | 2.347249e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c11 | 2.548000e-02 | 2.860998e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c13 | 2.748677e-02 | 3.398242e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c15 | 2.512825e-02 | 3.773620e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c33 | 2.762605e-02 | 2.921689e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c35 | 2.101638e-02 | 3.959677e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c55 | 2.443888e-02 | 2.800854e-03 | FAIL (>1e-4) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 7.005202e-03 | 5.693302e-03 | FAIL (>1e-4) |
| volume.nc: Vz | 4.287204e-03 | 2.455999e-03 | FAIL (>1e-4) |
| volume.nc: Txx | 6.648380e-04 | 1.422025e-03 | FAIL (>1e-4) |
| volume.nc: Tzz | 3.645629e-04 | 1.081528e-03 | FAIL (>1e-4) |
| volume.nc: Txz | 8.303305e-04 | 2.109827e-03 | FAIL (>1e-4) |
| Station: Txx | 9.562661e-04 | 1.109700e-03 | FAIL (>1e-4) |
| Station: Txz | 5.107191e-03 | 4.812988e-03 | FAIL (>1e-4) |
| Station: Tzz | 1.044544e-03 | 1.292036e-03 | FAIL (>1e-4) |
| Station: Vx | 2.851180e-03 | 3.622195e-03 | FAIL (>1e-4) |
| Station: Vz | 2.810374e-03 | 3.161239e-03 | FAIL (>1e-4) |
| Line: Txx | 2.026912e-04 | 1.695733e-04 | FAIL (>1e-4) |
| Line: Txz | 4.864757e-03 | 3.804280e-03 | FAIL (>1e-4) |
| Line: Tzz | 2.649151e-04 | 2.673685e-04 | FAIL (>1e-4) |
| Line: Vx | 5.445865e-03 | 5.438035e-03 | FAIL (>1e-4) |
| Line: Vz | 2.449421e-03 | 2.155368e-03 | FAIL (>1e-4) |

## p2_aniso_layer_tti_thomsen_loc

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_aniso_layer_tti_thomsen_loc`  
Candidate: `dev/benchmark/output/p2_aniso_layer_tti_thomsen_loc`

- Overall: **FAIL**; worst `max_abs/max|ref|` = 3.163969e-01; worst `rel_L2` = 1.482645e-02; structural check (dims/vars/attrs/file sets): PASS

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 1.399121e-01 | 5.526939e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c11 | 2.218872e-01 | 9.779533e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c13 | 2.840157e-01 | 1.108348e-02 | FAIL (>1e-4) |
| media_px0_pz0.nc: c15 | 3.163969e-01 | 1.482645e-02 | FAIL (>1e-4) |
| media_px0_pz0.nc: c33 | 1.744627e-01 | 7.888412e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c35 | 2.532376e-01 | 1.266795e-02 | FAIL (>1e-4) |
| media_px0_pz0.nc: c55 | 2.111779e-01 | 8.246845e-03 | FAIL (>1e-4) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 6.347259e-03 | 4.393709e-03 | FAIL (>1e-4) |
| volume.nc: Vz | 1.178016e-02 | 3.520517e-03 | FAIL (>1e-4) |
| volume.nc: Txx | 1.180650e-03 | 1.800050e-03 | FAIL (>1e-4) |
| volume.nc: Tzz | 2.871889e-03 | 2.699658e-03 | FAIL (>1e-4) |
| volume.nc: Txz | 2.159981e-03 | 3.611261e-03 | FAIL (>1e-4) |
| Station: Txx | 1.752136e-03 | 1.510534e-03 | FAIL (>1e-4) |
| Station: Txz | 5.518899e-03 | 4.412126e-03 | FAIL (>1e-4) |
| Station: Tzz | 8.289668e-04 | 7.956176e-04 | FAIL (>1e-4) |
| Station: Vx | 3.443521e-03 | 3.156356e-03 | FAIL (>1e-4) |
| Station: Vz | 3.593593e-03 | 3.581558e-03 | FAIL (>1e-4) |
| Line: Txx | 3.749862e-04 | 2.667569e-04 | FAIL (>1e-4) |
| Line: Txz | 8.376072e-03 | 6.517057e-03 | FAIL (>1e-4) |
| Line: Tzz | 2.521536e-04 | 2.909709e-04 | FAIL (>1e-4) |
| Line: Vx | 8.442970e-03 | 8.342442e-03 | FAIL (>1e-4) |
| Line: Vz | 3.001774e-03 | 2.555309e-03 | FAIL (>1e-4) |

## p2_eliso_grid_ari

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_eliso_grid_ari`  
Candidate: `dev/benchmark/output/p2_eliso_grid_ari`

- Overall: **FAIL**; worst `max_abs/max|ref|` = 5.513479e-02; worst `rel_L2` = 1.006836e-02; structural check (dims/vars/attrs/file sets): PASS

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 2.612351e-02 | 2.511149e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: lambda | 5.513479e-02 | 6.215562e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: mu | 4.118308e-02 | 4.465706e-03 | FAIL (>1e-4) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 9.009779e-03 | 8.470553e-03 | FAIL (>1e-4) |
| volume.nc: Vz | 7.775660e-03 | 4.257851e-03 | FAIL (>1e-4) |
| volume.nc: Txx | 5.030068e-04 | 1.782792e-03 | FAIL (>1e-4) |
| volume.nc: Tzz | 6.625076e-04 | 2.326608e-03 | FAIL (>1e-4) |
| volume.nc: Txz | 1.480787e-03 | 3.781485e-03 | FAIL (>1e-4) |
| Station: Exx | 7.716573e-04 | 7.433802e-04 | FAIL (>1e-4) |
| Station: Exz | 1.071792e-02 | 7.544226e-03 | FAIL (>1e-4) |
| Station: Ezz | 1.251443e-03 | 1.573048e-03 | FAIL (>1e-4) |
| Station: Txx | 1.086581e-03 | 1.162249e-03 | FAIL (>1e-4) |
| Station: Txz | 1.071793e-02 | 7.544227e-03 | FAIL (>1e-4) |
| Station: Tzz | 1.596981e-03 | 1.987262e-03 | FAIL (>1e-4) |
| Station: Vx | 4.142967e-03 | 3.942486e-03 | FAIL (>1e-4) |
| Station: Vz | 4.416390e-03 | 4.173023e-03 | FAIL (>1e-4) |
| Line: Txx | 1.096525e-03 | 6.293522e-04 | FAIL (>1e-4) |
| Line: Txz | 9.256022e-03 | 1.006836e-02 | FAIL (>1e-4) |
| Line: Tzz | 3.703294e-04 | 3.934839e-04 | FAIL (>1e-4) |
| Line: Vx | 7.021004e-03 | 6.279734e-03 | FAIL (>1e-4) |
| Line: Vz | 3.310131e-03 | 2.934879e-03 | FAIL (>1e-4) |

## p2_eliso_grid_har

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_eliso_grid_har`  
Candidate: `dev/benchmark/output/p2_eliso_grid_har`

- Overall: **FAIL**; worst `max_abs/max|ref|` = 2.779118e-02; worst `rel_L2` = 7.580470e-03; structural check (dims/vars/attrs/file sets): PASS

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 2.612351e-02 | 2.511149e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: lambda | 2.779118e-02 | 3.983241e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: mu | 2.487002e-02 | 3.294235e-03 | FAIL (>1e-4) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 7.242632e-03 | 6.348933e-03 | FAIL (>1e-4) |
| volume.nc: Vz | 5.787234e-03 | 3.160929e-03 | FAIL (>1e-4) |
| volume.nc: Txx | 4.210370e-04 | 1.153059e-03 | FAIL (>1e-4) |
| volume.nc: Tzz | 5.381889e-04 | 1.799595e-03 | FAIL (>1e-4) |
| volume.nc: Txz | 1.102640e-03 | 2.697636e-03 | FAIL (>1e-4) |
| Station: Exx | 6.356553e-04 | 5.978980e-04 | FAIL (>1e-4) |
| Station: Exz | 8.790248e-03 | 6.182983e-03 | FAIL (>1e-4) |
| Station: Ezz | 1.053140e-03 | 1.277084e-03 | FAIL (>1e-4) |
| Station: Txx | 8.647993e-04 | 9.263423e-04 | FAIL (>1e-4) |
| Station: Txz | 8.790207e-03 | 6.182983e-03 | FAIL (>1e-4) |
| Station: Tzz | 1.331169e-03 | 1.609147e-03 | FAIL (>1e-4) |
| Station: Vx | 3.319312e-03 | 3.271368e-03 | FAIL (>1e-4) |
| Station: Vz | 3.148940e-03 | 3.230660e-03 | FAIL (>1e-4) |
| Line: Txx | 9.047976e-04 | 5.135234e-04 | FAIL (>1e-4) |
| Line: Txz | 7.509863e-03 | 7.580470e-03 | FAIL (>1e-4) |
| Line: Tzz | 3.142990e-04 | 3.320390e-04 | FAIL (>1e-4) |
| Line: Vx | 5.519789e-03 | 5.091625e-03 | FAIL (>1e-4) |
| Line: Vz | 2.904040e-03 | 2.452686e-03 | FAIL (>1e-4) |

## p2_eliso_layer_ari

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_eliso_layer_ari`  
Candidate: `dev/benchmark/output/p2_eliso_layer_ari`

- Overall: **FAIL**; worst `max_abs/max|ref|` = 5.513479e-02; worst `rel_L2` = 1.256419e-02; structural check (dims/vars/attrs/file sets): PASS

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 2.612351e-02 | 2.347249e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: lambda | 5.513479e-02 | 5.716353e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: mu | 4.043508e-02 | 4.113329e-03 | FAIL (>1e-4) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 1.097539e-02 | 8.813585e-03 | FAIL (>1e-4) |
| volume.nc: Vz | 6.524201e-03 | 3.544731e-03 | FAIL (>1e-4) |
| volume.nc: Txx | 1.294940e-03 | 2.153137e-03 | FAIL (>1e-4) |
| volume.nc: Tzz | 7.434712e-04 | 1.763558e-03 | FAIL (>1e-4) |
| volume.nc: Txz | 1.599555e-03 | 3.600263e-03 | FAIL (>1e-4) |
| Station: Exx | 8.823153e-04 | 8.361592e-04 | FAIL (>1e-4) |
| Station: Exz | 1.035397e-02 | 7.589857e-03 | FAIL (>1e-4) |
| Station: Ezz | 1.307802e-03 | 1.488308e-03 | FAIL (>1e-4) |
| Station: Txx | 1.077980e-03 | 1.165820e-03 | FAIL (>1e-4) |
| Station: Txz | 1.035397e-02 | 7.589855e-03 | FAIL (>1e-4) |
| Station: Tzz | 1.578432e-03 | 1.840382e-03 | FAIL (>1e-4) |
| Station: Vx | 3.245988e-03 | 3.919562e-03 | FAIL (>1e-4) |
| Station: Vz | 4.589329e-03 | 4.177964e-03 | FAIL (>1e-4) |
| Line: Txx | 3.184612e-04 | 2.328939e-04 | FAIL (>1e-4) |
| Line: Txz | 1.126763e-02 | 1.256419e-02 | FAIL (>1e-4) |
| Line: Tzz | 3.966277e-04 | 3.848040e-04 | FAIL (>1e-4) |
| Line: Vx | 6.164411e-03 | 6.645280e-03 | FAIL (>1e-4) |
| Line: Vz | 3.716754e-03 | 3.211530e-03 | FAIL (>1e-4) |

## p2_eliso_layer_har

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_eliso_layer_har`  
Candidate: `dev/benchmark/output/p2_eliso_layer_har`

- Overall: **FAIL**; worst `max_abs/max|ref|` = 2.720711e-02; worst `rel_L2` = 9.731114e-03; structural check (dims/vars/attrs/file sets): PASS

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 2.612351e-02 | 2.347249e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: lambda | 2.720711e-02 | 3.723091e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: mu | 2.487002e-02 | 3.064939e-03 | FAIL (>1e-4) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 8.103635e-03 | 6.768187e-03 | FAIL (>1e-4) |
| volume.nc: Vz | 5.055215e-03 | 2.802341e-03 | FAIL (>1e-4) |
| volume.nc: Txx | 7.642364e-04 | 1.428341e-03 | FAIL (>1e-4) |
| volume.nc: Tzz | 3.818384e-04 | 1.299733e-03 | FAIL (>1e-4) |
| volume.nc: Txz | 1.183089e-03 | 2.645477e-03 | FAIL (>1e-4) |
| Station: Exx | 7.306693e-04 | 6.810197e-04 | FAIL (>1e-4) |
| Station: Exz | 8.407550e-03 | 6.146231e-03 | FAIL (>1e-4) |
| Station: Ezz | 1.094700e-03 | 1.218179e-03 | FAIL (>1e-4) |
| Station: Txx | 8.684720e-04 | 9.439716e-04 | FAIL (>1e-4) |
| Station: Txz | 8.407567e-03 | 6.146229e-03 | FAIL (>1e-4) |
| Station: Tzz | 1.309603e-03 | 1.503930e-03 | FAIL (>1e-4) |
| Station: Vx | 2.661408e-03 | 3.250726e-03 | FAIL (>1e-4) |
| Station: Vz | 3.510117e-03 | 3.284890e-03 | FAIL (>1e-4) |
| Line: Txx | 2.688374e-04 | 1.850092e-04 | FAIL (>1e-4) |
| Line: Txz | 8.094320e-03 | 9.731114e-03 | FAIL (>1e-4) |
| Line: Tzz | 3.248847e-04 | 3.182052e-04 | FAIL (>1e-4) |
| Line: Vx | 4.861422e-03 | 5.428045e-03 | FAIL (>1e-4) |
| Line: Vz | 3.242676e-03 | 2.630389e-03 | FAIL (>1e-4) |

## p2_visco_gmb_ablexp

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_visco_gmb_ablexp`  
Candidate: `dev/benchmark/output/p2_visco_gmb_ablexp`

- Overall: **PASS**; worst `max_abs/max|ref|` = 9.563726e-06; worst `rel_L2` = 6.014867e-06; structural check (dims/vars/attrs/file sets): PASS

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
| volume.nc: Vx | 6.913055e-07 | 5.643928e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 5.484701e-07 | 2.934866e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 7.795825e-07 | 7.639041e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 3.326219e-07 | 3.597806e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 1.246274e-06 | 8.266734e-07 | PASS (<=5e-5) |
| Station: Jxx1 | 6.244705e-07 | 2.841084e-07 | PASS (<=5e-5) |
| Station: Jxx2 | 1.263530e-06 | 6.745157e-07 | PASS (<=5e-5) |
| Station: Jxz1 | 2.211977e-06 | 1.135025e-06 | PASS (<=5e-5) |
| Station: Jxz2 | 6.274943e-06 | 2.888889e-06 | PASS (<=5e-5) |
| Station: Jzz1 | 1.841037e-07 | 1.817159e-07 | PASS (<=5e-5) |
| Station: Jzz2 | 5.165861e-07 | 3.059382e-07 | PASS (<=5e-5) |
| Station: Txx | 4.872160e-07 | 2.509875e-07 | PASS (<=5e-5) |
| Station: Txz | 2.000684e-06 | 9.780674e-07 | PASS (<=5e-5) |
| Station: Tzz | 2.379238e-07 | 9.725287e-08 | PASS (<=5e-5) |
| Station: Vx | 9.796998e-07 | 4.975852e-07 | PASS (<=5e-5) |
| Station: Vz | 1.269926e-06 | 5.675082e-07 | PASS (<=5e-5) |
| Line: Jxx1 | 3.494581e-07 | 3.010200e-07 | PASS (<=5e-5) |
| Line: Jxx2 | 4.892896e-07 | 3.000938e-07 | PASS (<=5e-5) |
| Line: Jxz1 | 7.648326e-06 | 3.057901e-06 | PASS (<=5e-5) |
| Line: Jxz2 | 9.563726e-06 | 6.014867e-06 | PASS (<=5e-5) |
| Line: Jzz1 | 2.071666e-07 | 1.254919e-07 | PASS (<=5e-5) |
| Line: Jzz2 | 4.856762e-07 | 3.021380e-07 | PASS (<=5e-5) |
| Line: Txx | 2.287956e-07 | 1.286174e-07 | PASS (<=5e-5) |
| Line: Txz | 7.200639e-06 | 2.860602e-06 | PASS (<=5e-5) |
| Line: Tzz | 1.542183e-07 | 8.480022e-08 | PASS (<=5e-5) |
| Line: Vx | 5.538642e-06 | 1.766874e-06 | PASS (<=5e-5) |
| Line: Vz | 1.134018e-06 | 6.656549e-07 | PASS (<=5e-5) |

## p2_visco_gmb_code

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_visco_gmb_code`  
Candidate: `dev/benchmark/output/p2_visco_gmb_code`

- Overall: **PASS**; worst `max_abs/max|ref|` = 7.075673e-06; worst `rel_L2` = 5.808195e-06; structural check (dims/vars/attrs/file sets): PASS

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
| volume.nc: Vx | 2.454758e-06 | 9.741703e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 8.395773e-07 | 3.914272e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 2.281766e-07 | 2.899254e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 8.392648e-08 | 2.455238e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 3.966887e-07 | 4.953146e-07 | PASS (<=5e-5) |
| Station: Jxx1 | 5.001671e-07 | 4.250518e-07 | PASS (<=5e-5) |
| Station: Jxx2 | 1.377767e-06 | 8.672196e-07 | PASS (<=5e-5) |
| Station: Jxz1 | 3.276405e-06 | 1.989817e-06 | PASS (<=5e-5) |
| Station: Jxz2 | 4.528059e-06 | 3.129931e-06 | PASS (<=5e-5) |
| Station: Jzz1 | 8.426294e-07 | 6.652380e-07 | PASS (<=5e-5) |
| Station: Jzz2 | 1.070190e-06 | 5.995112e-07 | PASS (<=5e-5) |
| Station: Txx | 5.336324e-07 | 3.225836e-07 | PASS (<=5e-5) |
| Station: Txz | 3.403410e-06 | 1.908329e-06 | PASS (<=5e-5) |
| Station: Tzz | 2.378358e-07 | 1.524547e-07 | PASS (<=5e-5) |
| Station: Vx | 7.077623e-07 | 4.902461e-07 | PASS (<=5e-5) |
| Station: Vz | 1.126424e-06 | 6.189377e-07 | PASS (<=5e-5) |
| Line: Jxx1 | 2.365475e-07 | 1.945683e-07 | PASS (<=5e-5) |
| Line: Jxx2 | 4.981612e-07 | 3.172180e-07 | PASS (<=5e-5) |
| Line: Jxz1 | 4.331758e-06 | 3.014015e-06 | PASS (<=5e-5) |
| Line: Jxz2 | 7.075673e-06 | 5.808195e-06 | PASS (<=5e-5) |
| Line: Jzz1 | 7.038035e-07 | 5.808173e-07 | PASS (<=5e-5) |
| Line: Jzz2 | 8.143195e-07 | 5.054979e-07 | PASS (<=5e-5) |
| Line: Txx | 1.822637e-07 | 9.456008e-08 | PASS (<=5e-5) |
| Line: Txz | 4.177131e-06 | 2.804935e-06 | PASS (<=5e-5) |
| Line: Tzz | 1.878849e-07 | 1.026012e-07 | PASS (<=5e-5) |
| Line: Vx | 2.833186e-06 | 1.704959e-06 | PASS (<=5e-5) |
| Line: Vz | 1.487512e-06 | 6.848264e-07 | PASS (<=5e-5) |

## p2_visco_gmb_import

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_visco_gmb_import`  
Candidate: `dev/benchmark/output/p2_visco_gmb_import`

- Overall: **PASS**; worst `max_abs/max|ref|` = 7.333252e-06; worst `rel_L2` = 5.979117e-06; structural check (dims/vars/attrs/file sets): PASS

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
| volume.nc: Vx | 1.142205e-06 | 7.342134e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 7.150493e-07 | 3.873914e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 3.171839e-07 | 4.045095e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 2.334668e-07 | 3.219955e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 3.031114e-07 | 4.964329e-07 | PASS (<=5e-5) |
| Station: Jxx1 | 6.142094e-07 | 4.476193e-07 | PASS (<=5e-5) |
| Station: Jxx2 | 1.072803e-06 | 6.886735e-07 | PASS (<=5e-5) |
| Station: Jxz1 | 4.261617e-06 | 2.162698e-06 | PASS (<=5e-5) |
| Station: Jxz2 | 4.383679e-06 | 2.995070e-06 | PASS (<=5e-5) |
| Station: Jzz1 | 5.581205e-07 | 5.027154e-07 | PASS (<=5e-5) |
| Station: Jzz2 | 1.240267e-06 | 6.563909e-07 | PASS (<=5e-5) |
| Station: Txx | 3.062318e-07 | 2.268587e-07 | PASS (<=5e-5) |
| Station: Txz | 5.135800e-06 | 2.193607e-06 | PASS (<=5e-5) |
| Station: Tzz | 2.471545e-07 | 1.813306e-07 | PASS (<=5e-5) |
| Station: Vx | 8.198023e-07 | 4.796741e-07 | PASS (<=5e-5) |
| Station: Vz | 1.269843e-06 | 6.872612e-07 | PASS (<=5e-5) |
| Line: Jxx1 | 4.395378e-07 | 4.014343e-07 | PASS (<=5e-5) |
| Line: Jxx2 | 6.549669e-07 | 3.816530e-07 | PASS (<=5e-5) |
| Line: Jxz1 | 7.333252e-06 | 3.347108e-06 | PASS (<=5e-5) |
| Line: Jxz2 | 6.543074e-06 | 5.979117e-06 | PASS (<=5e-5) |
| Line: Jzz1 | 5.471768e-07 | 5.092433e-07 | PASS (<=5e-5) |
| Line: Jzz2 | 4.209842e-07 | 3.001589e-07 | PASS (<=5e-5) |
| Line: Txx | 1.275783e-07 | 1.274429e-07 | PASS (<=5e-5) |
| Line: Txz | 6.036547e-06 | 3.081119e-06 | PASS (<=5e-5) |
| Line: Tzz | 1.976941e-07 | 1.078931e-07 | PASS (<=5e-5) |
| Line: Vx | 3.069460e-06 | 1.549986e-06 | PASS (<=5e-5) |
| Line: Vz | 2.002138e-06 | 7.999097e-07 | PASS (<=5e-5) |

## p2_visco_graves_code

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_visco_graves_code`  
Candidate: `dev/benchmark/output/p2_visco_graves_code`

- Overall: **PASS**; worst `max_abs/max|ref|` = 5.310520e-06; worst `rel_L2` = 3.195408e-06; structural check (dims/vars/attrs/file sets): PASS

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
| volume.nc: Vx | 1.130602e-06 | 8.990267e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 1.243845e-06 | 4.711693e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 1.148495e-07 | 2.184189e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 1.501157e-07 | 2.571964e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 2.454540e-07 | 4.249462e-07 | PASS (<=5e-5) |
| Station: Txx | 1.947724e-07 | 1.763456e-07 | PASS (<=5e-5) |
| Station: Txz | 3.021076e-06 | 1.363352e-06 | PASS (<=5e-5) |
| Station: Tzz | 2.375836e-07 | 1.507197e-07 | PASS (<=5e-5) |
| Station: Vx | 8.477631e-07 | 4.396126e-07 | PASS (<=5e-5) |
| Station: Vz | 1.286313e-06 | 6.788736e-07 | PASS (<=5e-5) |
| Line: Txx | 1.825048e-07 | 9.029001e-08 | PASS (<=5e-5) |
| Line: Txz | 5.310520e-06 | 3.195408e-06 | PASS (<=5e-5) |
| Line: Tzz | 1.254489e-07 | 8.456691e-08 | PASS (<=5e-5) |
| Line: Vx | 2.714995e-06 | 1.491478e-06 | PASS (<=5e-5) |
| Line: Vz | 1.432845e-06 | 7.457715e-07 | PASS (<=5e-5) |

## p2_vti_code

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_vti_code`  
Candidate: `dev/benchmark/output/p2_vti_code`

- Overall: **PASS**; worst `max_abs/max|ref|` = 5.674748e-06; worst `rel_L2` = 3.217609e-06; structural check (dims/vars/attrs/file sets): PASS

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
| volume.nc: Vx | 1.224337e-06 | 5.323673e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 6.391488e-07 | 3.937301e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 2.578589e-07 | 2.984330e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 1.540189e-07 | 2.369515e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 2.333883e-07 | 2.299865e-07 | PASS (<=5e-5) |
| Station: Txx | 7.581004e-07 | 4.910705e-07 | PASS (<=5e-5) |
| Station: Txz | 2.334762e-06 | 9.779128e-07 | PASS (<=5e-5) |
| Station: Tzz | 4.832043e-07 | 3.159604e-07 | PASS (<=5e-5) |
| Station: Vx | 7.950334e-07 | 5.448895e-07 | PASS (<=5e-5) |
| Station: Vz | 1.080585e-06 | 7.666379e-07 | PASS (<=5e-5) |
| Line: Txx | 2.525220e-07 | 1.666319e-07 | PASS (<=5e-5) |
| Line: Txz | 5.674748e-06 | 3.217609e-06 | PASS (<=5e-5) |
| Line: Tzz | 2.183088e-07 | 9.243797e-08 | PASS (<=5e-5) |
| Line: Vx | 3.752165e-06 | 2.172273e-06 | PASS (<=5e-5) |
| Line: Vz | 8.462079e-07 | 5.795615e-07 | PASS (<=5e-5) |

## p2_vti_grid_cij_ari

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_vti_grid_cij_ari`  
Candidate: `dev/benchmark/output/p2_vti_grid_cij_ari`

- Overall: **FAIL**; worst `max_abs/max|ref|` = 3.879322e-02; worst `rel_L2` = 6.906780e-03; structural check (dims/vars/attrs/file sets): PASS

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 2.998657e-02 | 2.929637e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c11 | 3.879322e-02 | 3.528116e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c13 | 3.047726e-02 | 3.020426e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c33 | 2.981937e-02 | 2.983446e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c55 | 2.776611e-02 | 2.603636e-03 | FAIL (>1e-4) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 6.894090e-03 | 4.571646e-03 | FAIL (>1e-4) |
| volume.nc: Vz | 5.081419e-03 | 2.781332e-03 | FAIL (>1e-4) |
| volume.nc: Txx | 3.852740e-04 | 1.006682e-03 | FAIL (>1e-4) |
| volume.nc: Tzz | 4.922481e-04 | 1.335116e-03 | FAIL (>1e-4) |
| volume.nc: Txz | 7.150247e-04 | 2.155354e-03 | FAIL (>1e-4) |
| Station: Txx | 9.261504e-04 | 9.945685e-04 | FAIL (>1e-4) |
| Station: Txz | 6.900346e-03 | 4.730094e-03 | FAIL (>1e-4) |
| Station: Tzz | 1.000603e-03 | 1.277869e-03 | FAIL (>1e-4) |
| Station: Vx | 3.407717e-03 | 3.225682e-03 | FAIL (>1e-4) |
| Station: Vz | 2.500624e-03 | 2.758089e-03 | FAIL (>1e-4) |
| Line: Txx | 7.193400e-04 | 4.042977e-04 | FAIL (>1e-4) |
| Line: Txz | 8.266819e-03 | 6.906780e-03 | FAIL (>1e-4) |
| Line: Tzz | 2.549340e-04 | 2.621439e-04 | FAIL (>1e-4) |
| Line: Vx | 6.119971e-03 | 4.964976e-03 | FAIL (>1e-4) |
| Line: Vz | 2.031904e-03 | 1.902923e-03 | FAIL (>1e-4) |

## p2_vti_grid_cij_har

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_vti_grid_cij_har`  
Candidate: `dev/benchmark/output/p2_vti_grid_cij_har`

- Overall: **FAIL**; worst `max_abs/max|ref|` = 2.998657e-02; worst `rel_L2` = 6.178154e-03; structural check (dims/vars/attrs/file sets): PASS

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 2.998657e-02 | 2.929637e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c11 | 2.616283e-02 | 2.754938e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c13 | 2.231558e-02 | 2.489007e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c33 | 2.166306e-02 | 2.500429e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c55 | 2.102158e-02 | 2.184431e-03 | FAIL (>1e-4) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 6.153754e-03 | 4.153649e-03 | FAIL (>1e-4) |
| volume.nc: Vz | 4.439430e-03 | 2.551213e-03 | FAIL (>1e-4) |
| volume.nc: Txx | 3.670056e-04 | 8.552600e-04 | FAIL (>1e-4) |
| volume.nc: Tzz | 4.072488e-04 | 1.220999e-03 | FAIL (>1e-4) |
| volume.nc: Txz | 6.478403e-04 | 1.907159e-03 | FAIL (>1e-4) |
| Station: Txx | 8.366347e-04 | 9.148524e-04 | FAIL (>1e-4) |
| Station: Txz | 6.503666e-03 | 4.399302e-03 | FAIL (>1e-4) |
| Station: Tzz | 9.420815e-04 | 1.193973e-03 | FAIL (>1e-4) |
| Station: Vx | 3.123176e-03 | 3.003605e-03 | FAIL (>1e-4) |
| Station: Vz | 2.290337e-03 | 2.535406e-03 | FAIL (>1e-4) |
| Line: Txx | 6.476811e-04 | 3.634986e-04 | FAIL (>1e-4) |
| Line: Txz | 7.098194e-03 | 6.178154e-03 | FAIL (>1e-4) |
| Line: Tzz | 2.354415e-04 | 2.461147e-04 | FAIL (>1e-4) |
| Line: Vx | 5.587603e-03 | 4.602358e-03 | FAIL (>1e-4) |
| Line: Vz | 1.915870e-03 | 1.785489e-03 | FAIL (>1e-4) |

## p2_vti_grid_cij_loc

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_vti_grid_cij_loc`  
Candidate: `dev/benchmark/output/p2_vti_grid_cij_loc`

- Overall: **FAIL**; worst `max_abs/max|ref|` = 1.655013e-01; worst `rel_L2` = 7.711956e-03; structural check (dims/vars/attrs/file sets): PASS

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 1.508506e-01 | 4.586173e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c11 | 1.590712e-01 | 4.858117e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c13 | 1.565951e-01 | 4.737968e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c33 | 1.655013e-01 | 5.388812e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c55 | 1.295630e-01 | 3.722786e-03 | FAIL (>1e-4) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 3.997897e-03 | 2.878462e-03 | FAIL (>1e-4) |
| volume.nc: Vz | 3.289480e-03 | 2.225977e-03 | FAIL (>1e-4) |
| volume.nc: Txx | 6.641332e-04 | 1.062500e-03 | FAIL (>1e-4) |
| volume.nc: Tzz | 3.227402e-04 | 6.832921e-04 | FAIL (>1e-4) |
| volume.nc: Txz | 9.471906e-04 | 2.102989e-03 | FAIL (>1e-4) |
| Station: Txx | 8.618658e-04 | 8.224922e-04 | FAIL (>1e-4) |
| Station: Txz | 4.508608e-03 | 3.015469e-03 | FAIL (>1e-4) |
| Station: Tzz | 4.600275e-04 | 4.218122e-04 | FAIL (>1e-4) |
| Station: Vx | 1.720275e-03 | 1.817073e-03 | FAIL (>1e-4) |
| Station: Vz | 2.534494e-03 | 2.255551e-03 | FAIL (>1e-4) |
| Line: Txx | 1.709132e-04 | 1.481038e-04 | FAIL (>1e-4) |
| Line: Txz | 9.239395e-03 | 7.711956e-03 | FAIL (>1e-4) |
| Line: Tzz | 1.382303e-04 | 1.352985e-04 | FAIL (>1e-4) |
| Line: Vx | 3.803616e-03 | 4.664199e-03 | FAIL (>1e-4) |
| Line: Vz | 1.635629e-03 | 1.444163e-03 | FAIL (>1e-4) |

## p2_vti_grid_prem_ari

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_vti_grid_prem_ari`  
Candidate: `dev/benchmark/output/p2_vti_grid_prem_ari`

- Overall: **FAIL**; worst `max_abs/max|ref|` = 4.563348e-02; worst `rel_L2` = 9.720216e-03; structural check (dims/vars/attrs/file sets): PASS

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 2.612351e-02 | 2.511149e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c11 | 4.563348e-02 | 4.382489e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c13 | 3.672476e-02 | 3.096729e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c33 | 3.224999e-02 | 3.259453e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c55 | 4.118308e-02 | 4.465706e-03 | FAIL (>1e-4) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 8.808335e-03 | 7.280242e-03 | FAIL (>1e-4) |
| volume.nc: Vz | 6.537274e-03 | 3.486249e-03 | FAIL (>1e-4) |
| volume.nc: Txx | 6.522985e-04 | 1.926373e-03 | FAIL (>1e-4) |
| volume.nc: Tzz | 6.181024e-04 | 1.932854e-03 | FAIL (>1e-4) |
| volume.nc: Txz | 1.203674e-03 | 3.335552e-03 | FAIL (>1e-4) |
| Station: Txx | 8.456077e-04 | 9.572675e-04 | FAIL (>1e-4) |
| Station: Txz | 7.425100e-03 | 5.748231e-03 | FAIL (>1e-4) |
| Station: Tzz | 1.226859e-03 | 1.326657e-03 | FAIL (>1e-4) |
| Station: Vx | 3.731975e-03 | 3.738200e-03 | FAIL (>1e-4) |
| Station: Vz | 3.076452e-03 | 2.981069e-03 | FAIL (>1e-4) |
| Line: Txx | 1.084634e-03 | 6.344391e-04 | FAIL (>1e-4) |
| Line: Txz | 1.151654e-02 | 9.720216e-03 | FAIL (>1e-4) |
| Line: Tzz | 3.169061e-04 | 3.146051e-04 | FAIL (>1e-4) |
| Line: Vx | 6.128782e-03 | 5.566016e-03 | FAIL (>1e-4) |
| Line: Vz | 2.502846e-03 | 2.342261e-03 | FAIL (>1e-4) |

## p2_vti_grid_prem_har

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_vti_grid_prem_har`  
Candidate: `dev/benchmark/output/p2_vti_grid_prem_har`

- Overall: **FAIL**; worst `max_abs/max|ref|` = 2.750068e-02; worst `rel_L2` = 7.340104e-03; structural check (dims/vars/attrs/file sets): PASS

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 2.612351e-02 | 2.511149e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c11 | 2.750068e-02 | 3.205475e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c13 | 2.509018e-02 | 2.408642e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c33 | 2.240012e-02 | 2.713977e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c55 | 2.487002e-02 | 3.294235e-03 | FAIL (>1e-4) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 7.013808e-03 | 5.597157e-03 | FAIL (>1e-4) |
| volume.nc: Vz | 5.114366e-03 | 2.710082e-03 | FAIL (>1e-4) |
| volume.nc: Txx | 5.950318e-04 | 1.319578e-03 | FAIL (>1e-4) |
| volume.nc: Tzz | 4.418085e-04 | 1.600533e-03 | FAIL (>1e-4) |
| volume.nc: Txz | 9.689340e-04 | 2.499035e-03 | FAIL (>1e-4) |
| Station: Txx | 7.291137e-04 | 8.309846e-04 | FAIL (>1e-4) |
| Station: Txz | 6.518193e-03 | 4.833980e-03 | FAIL (>1e-4) |
| Station: Tzz | 1.094345e-03 | 1.200018e-03 | FAIL (>1e-4) |
| Station: Vx | 3.118558e-03 | 3.169402e-03 | FAIL (>1e-4) |
| Station: Vz | 2.510533e-03 | 2.514219e-03 | FAIL (>1e-4) |
| Line: Txx | 9.183014e-04 | 5.321225e-04 | FAIL (>1e-4) |
| Line: Txz | 7.781769e-03 | 7.340104e-03 | FAIL (>1e-4) |
| Line: Tzz | 2.786347e-04 | 2.809772e-04 | FAIL (>1e-4) |
| Line: Vx | 5.293667e-03 | 4.789092e-03 | FAIL (>1e-4) |
| Line: Vz | 2.258224e-03 | 2.051982e-03 | FAIL (>1e-4) |

## p2_vti_grid_prem_loc

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_vti_grid_prem_loc`  
Candidate: `dev/benchmark/output/p2_vti_grid_prem_loc`

- Overall: **FAIL**; worst `max_abs/max|ref|` = 2.205711e-01; worst `rel_L2` = 8.878943e-03; structural check (dims/vars/attrs/file sets): PASS

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 1.342244e-01 | 3.939494e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c11 | 1.740645e-01 | 6.052792e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c13 | 1.191250e-01 | 3.272324e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c33 | 1.944012e-01 | 6.865136e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c55 | 2.205711e-01 | 7.073055e-03 | FAIL (>1e-4) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 5.195087e-03 | 3.767109e-03 | FAIL (>1e-4) |
| volume.nc: Vz | 3.961002e-03 | 2.506551e-03 | FAIL (>1e-4) |
| volume.nc: Txx | 9.252230e-04 | 1.226735e-03 | FAIL (>1e-4) |
| volume.nc: Tzz | 4.317788e-04 | 8.551307e-04 | FAIL (>1e-4) |
| volume.nc: Txz | 1.536113e-03 | 2.907287e-03 | FAIL (>1e-4) |
| Station: Txx | 9.511192e-04 | 8.469153e-04 | FAIL (>1e-4) |
| Station: Txz | 5.761262e-03 | 3.748633e-03 | FAIL (>1e-4) |
| Station: Tzz | 5.483621e-04 | 4.946788e-04 | FAIL (>1e-4) |
| Station: Vx | 1.893675e-03 | 1.872483e-03 | FAIL (>1e-4) |
| Station: Vz | 3.420786e-03 | 2.877263e-03 | FAIL (>1e-4) |
| Line: Txx | 1.770342e-04 | 1.542775e-04 | FAIL (>1e-4) |
| Line: Txz | 1.097184e-02 | 8.878943e-03 | FAIL (>1e-4) |
| Line: Tzz | 1.701495e-04 | 1.467817e-04 | FAIL (>1e-4) |
| Line: Vx | 4.131716e-03 | 4.646663e-03 | FAIL (>1e-4) |
| Line: Vz | 2.258724e-03 | 1.683086e-03 | FAIL (>1e-4) |

## p2_vti_grid_thomsen_ari

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_vti_grid_thomsen_ari`  
Candidate: `dev/benchmark/output/p2_vti_grid_thomsen_ari`

- Overall: **FAIL**; worst `max_abs/max|ref|` = 5.285377e-02; worst `rel_L2` = 9.399992e-03; structural check (dims/vars/attrs/file sets): PASS

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 2.612351e-02 | 2.511149e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c11 | 4.902332e-02 | 4.924210e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c13 | 5.285377e-02 | 5.787036e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c33 | 4.713327e-02 | 4.559675e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c55 | 4.118308e-02 | 4.465706e-03 | FAIL (>1e-4) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 9.092993e-03 | 7.692308e-03 | FAIL (>1e-4) |
| volume.nc: Vz | 6.898607e-03 | 3.705989e-03 | FAIL (>1e-4) |
| volume.nc: Txx | 7.584014e-04 | 2.094926e-03 | FAIL (>1e-4) |
| volume.nc: Tzz | 6.515820e-04 | 2.086998e-03 | FAIL (>1e-4) |
| volume.nc: Txz | 1.119999e-03 | 3.440360e-03 | FAIL (>1e-4) |
| Station: Txx | 1.055702e-03 | 1.215211e-03 | FAIL (>1e-4) |
| Station: Txz | 7.946760e-03 | 5.696880e-03 | FAIL (>1e-4) |
| Station: Tzz | 1.407483e-03 | 1.752289e-03 | FAIL (>1e-4) |
| Station: Vx | 4.418288e-03 | 4.117460e-03 | FAIL (>1e-4) |
| Station: Vz | 3.303353e-03 | 3.612669e-03 | FAIL (>1e-4) |
| Line: Txx | 1.240292e-03 | 7.225077e-04 | FAIL (>1e-4) |
| Line: Txz | 1.097389e-02 | 9.399992e-03 | FAIL (>1e-4) |
| Line: Tzz | 3.447504e-04 | 3.665230e-04 | FAIL (>1e-4) |
| Line: Vx | 8.191720e-03 | 6.185305e-03 | FAIL (>1e-4) |
| Line: Vz | 2.670129e-03 | 2.578250e-03 | FAIL (>1e-4) |

## p2_vti_grid_thomsen_har

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_vti_grid_thomsen_har`  
Candidate: `dev/benchmark/output/p2_vti_grid_thomsen_har`

- Overall: **FAIL**; worst `max_abs/max|ref|` = 2.799260e-02; worst `rel_L2` = 6.918444e-03; structural check (dims/vars/attrs/file sets): PASS

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 2.612351e-02 | 2.511149e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c11 | 2.799260e-02 | 3.505860e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c13 | 2.664149e-02 | 3.679493e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c33 | 2.774557e-02 | 3.286473e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c55 | 2.487002e-02 | 3.294235e-03 | FAIL (>1e-4) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 7.272904e-03 | 5.845491e-03 | FAIL (>1e-4) |
| volume.nc: Vz | 5.284965e-03 | 2.804645e-03 | FAIL (>1e-4) |
| volume.nc: Txx | 6.470315e-04 | 1.407289e-03 | FAIL (>1e-4) |
| volume.nc: Tzz | 4.927031e-04 | 1.678452e-03 | FAIL (>1e-4) |
| volume.nc: Txz | 9.163670e-04 | 2.509870e-03 | FAIL (>1e-4) |
| Station: Txx | 8.599069e-04 | 1.000401e-03 | FAIL (>1e-4) |
| Station: Txz | 6.540743e-03 | 4.738558e-03 | FAIL (>1e-4) |
| Station: Tzz | 1.233812e-03 | 1.471046e-03 | FAIL (>1e-4) |
| Station: Vx | 3.607977e-03 | 3.490172e-03 | FAIL (>1e-4) |
| Station: Vz | 2.621311e-03 | 2.914648e-03 | FAIL (>1e-4) |
| Line: Txx | 1.014177e-03 | 5.852634e-04 | FAIL (>1e-4) |
| Line: Txz | 7.675715e-03 | 6.918444e-03 | FAIL (>1e-4) |
| Line: Tzz | 2.971893e-04 | 3.143790e-04 | FAIL (>1e-4) |
| Line: Vx | 6.590084e-03 | 5.113210e-03 | FAIL (>1e-4) |
| Line: Vz | 2.377029e-03 | 2.204742e-03 | FAIL (>1e-4) |

## p2_vti_grid_thomsen_loc

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_vti_grid_thomsen_loc`  
Candidate: `dev/benchmark/output/p2_vti_grid_thomsen_loc`

- Overall: **FAIL**; worst `max_abs/max|ref|` = 2.574163e-01; worst `rel_L2` = 8.663884e-03; structural check (dims/vars/attrs/file sets): PASS

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 1.342244e-01 | 3.939494e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c11 | 2.359449e-01 | 7.918883e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c13 | 2.574163e-01 | 8.558066e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c33 | 1.801808e-01 | 6.264868e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c55 | 2.205711e-01 | 7.073055e-03 | FAIL (>1e-4) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 5.173329e-03 | 3.687535e-03 | FAIL (>1e-4) |
| volume.nc: Vz | 3.789832e-03 | 2.540731e-03 | FAIL (>1e-4) |
| volume.nc: Txx | 1.121409e-03 | 1.356927e-03 | FAIL (>1e-4) |
| volume.nc: Tzz | 4.588672e-04 | 8.726540e-04 | FAIL (>1e-4) |
| volume.nc: Txz | 1.390723e-03 | 2.806387e-03 | FAIL (>1e-4) |
| Station: Txx | 9.797384e-04 | 9.045312e-04 | FAIL (>1e-4) |
| Station: Txz | 5.105107e-03 | 3.519784e-03 | FAIL (>1e-4) |
| Station: Tzz | 4.967981e-04 | 4.626773e-04 | FAIL (>1e-4) |
| Station: Vx | 2.042650e-03 | 2.008191e-03 | FAIL (>1e-4) |
| Station: Vz | 2.957087e-03 | 2.720065e-03 | FAIL (>1e-4) |
| Line: Txx | 2.036836e-04 | 1.604760e-04 | FAIL (>1e-4) |
| Line: Txz | 1.055193e-02 | 8.663884e-03 | FAIL (>1e-4) |
| Line: Tzz | 1.408030e-04 | 1.433019e-04 | FAIL (>1e-4) |
| Line: Vx | 4.685125e-03 | 4.676008e-03 | FAIL (>1e-4) |
| Line: Vz | 2.088362e-03 | 1.615396e-03 | FAIL (>1e-4) |

## p2_vti_import

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_vti_import`  
Candidate: `dev/benchmark/output/p2_vti_import`

- Overall: **PASS**; worst `max_abs/max|ref|` = 4.018416e-06; worst `rel_L2` = 2.710978e-06; structural check (dims/vars/attrs/file sets): PASS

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
| volume.nc: Vx | 1.977070e-06 | 9.196447e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 9.924722e-07 | 5.023211e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 2.730232e-07 | 4.190839e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 2.031046e-07 | 3.465289e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 2.666741e-07 | 4.474953e-07 | PASS (<=5e-5) |
| Station: Txx | 5.748627e-07 | 3.257471e-07 | PASS (<=5e-5) |
| Station: Txz | 3.366661e-06 | 1.561569e-06 | PASS (<=5e-5) |
| Station: Tzz | 3.175071e-07 | 1.880138e-07 | PASS (<=5e-5) |
| Station: Vx | 9.193916e-07 | 5.088795e-07 | PASS (<=5e-5) |
| Station: Vz | 9.625877e-07 | 6.624910e-07 | PASS (<=5e-5) |
| Line: Txx | 1.844754e-07 | 1.217353e-07 | PASS (<=5e-5) |
| Line: Txz | 4.018416e-06 | 2.710978e-06 | PASS (<=5e-5) |
| Line: Tzz | 2.777923e-07 | 1.298655e-07 | PASS (<=5e-5) |
| Line: Vx | 2.759259e-06 | 2.098691e-06 | PASS (<=5e-5) |
| Line: Vz | 1.464578e-06 | 6.890025e-07 | PASS (<=5e-5) |

## p2_vti_layer_cij_ari

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_vti_layer_cij_ari`  
Candidate: `dev/benchmark/output/p2_vti_layer_cij_ari`

- Overall: **FAIL**; worst `max_abs/max|ref|` = 3.879322e-02; worst `rel_L2` = 7.927925e-03; structural check (dims/vars/attrs/file sets): PASS

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 2.998657e-02 | 2.733837e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c11 | 3.879322e-02 | 3.275489e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c13 | 3.047726e-02 | 2.816049e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c33 | 2.782023e-02 | 2.810144e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c55 | 2.776611e-02 | 2.420367e-03 | FAIL (>1e-4) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 6.978162e-03 | 5.291429e-03 | FAIL (>1e-4) |
| volume.nc: Vz | 3.205276e-03 | 2.178799e-03 | FAIL (>1e-4) |
| volume.nc: Txx | 1.330147e-03 | 1.910292e-03 | FAIL (>1e-4) |
| volume.nc: Tzz | 3.433177e-04 | 1.001766e-03 | FAIL (>1e-4) |
| volume.nc: Txz | 7.464977e-04 | 1.882654e-03 | FAIL (>1e-4) |
| Station: Txx | 9.167513e-04 | 1.074747e-03 | FAIL (>1e-4) |
| Station: Txz | 5.871247e-03 | 4.841748e-03 | FAIL (>1e-4) |
| Station: Tzz | 9.488480e-04 | 1.182029e-03 | FAIL (>1e-4) |
| Station: Vx | 2.906082e-03 | 3.509851e-03 | FAIL (>1e-4) |
| Station: Vz | 2.869490e-03 | 2.834768e-03 | FAIL (>1e-4) |
| Line: Txx | 1.704120e-04 | 1.564558e-04 | FAIL (>1e-4) |
| Line: Txz | 8.507191e-03 | 7.927925e-03 | FAIL (>1e-4) |
| Line: Tzz | 2.449052e-04 | 2.450997e-04 | FAIL (>1e-4) |
| Line: Vx | 5.197513e-03 | 5.343676e-03 | FAIL (>1e-4) |
| Line: Vz | 2.250225e-03 | 1.936928e-03 | FAIL (>1e-4) |

## p2_vti_layer_cij_har

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_vti_layer_cij_har`  
Candidate: `dev/benchmark/output/p2_vti_layer_cij_har`

- Overall: **FAIL**; worst `max_abs/max|ref|` = 2.998657e-02; worst `rel_L2` = 7.121807e-03; structural check (dims/vars/attrs/file sets): PASS

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 2.998657e-02 | 2.733837e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c11 | 2.616283e-02 | 2.579654e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c13 | 2.231558e-02 | 2.335379e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c33 | 2.085698e-02 | 2.367261e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c55 | 2.102158e-02 | 2.042041e-03 | FAIL (>1e-4) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 6.300490e-03 | 4.918922e-03 | FAIL (>1e-4) |
| volume.nc: Vz | 3.078091e-03 | 2.086277e-03 | FAIL (>1e-4) |
| volume.nc: Txx | 1.066770e-03 | 1.597350e-03 | FAIL (>1e-4) |
| volume.nc: Tzz | 3.151883e-04 | 9.330293e-04 | FAIL (>1e-4) |
| volume.nc: Txz | 6.727303e-04 | 1.668072e-03 | FAIL (>1e-4) |
| Station: Txx | 8.607030e-04 | 9.927596e-04 | FAIL (>1e-4) |
| Station: Txz | 5.451140e-03 | 4.462721e-03 | FAIL (>1e-4) |
| Station: Tzz | 8.796239e-04 | 1.106934e-03 | FAIL (>1e-4) |
| Station: Vx | 2.695334e-03 | 3.271859e-03 | FAIL (>1e-4) |
| Station: Vz | 2.683965e-03 | 2.625644e-03 | FAIL (>1e-4) |
| Line: Txx | 1.465821e-04 | 1.406751e-04 | FAIL (>1e-4) |
| Line: Txz | 7.309530e-03 | 7.121807e-03 | FAIL (>1e-4) |
| Line: Tzz | 2.254758e-04 | 2.308479e-04 | FAIL (>1e-4) |
| Line: Vx | 4.802828e-03 | 4.954706e-03 | FAIL (>1e-4) |
| Line: Vz | 2.129669e-03 | 1.809834e-03 | FAIL (>1e-4) |

## p2_vti_layer_cij_loc

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_vti_layer_cij_loc`  
Candidate: `dev/benchmark/output/p2_vti_layer_cij_loc`

- Overall: **FAIL**; worst `max_abs/max|ref|` = 1.717506e-01; worst `rel_L2` = 1.395946e-02; structural check (dims/vars/attrs/file sets): PASS

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 1.562797e-01 | 6.415158e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c11 | 1.717506e-01 | 6.879793e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c13 | 1.632307e-01 | 6.630312e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c33 | 1.665362e-01 | 7.436080e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c55 | 1.417348e-01 | 5.291480e-03 | FAIL (>1e-4) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 5.808970e-03 | 3.837743e-03 | FAIL (>1e-4) |
| volume.nc: Vz | 8.203415e-03 | 3.197149e-03 | FAIL (>1e-4) |
| volume.nc: Txx | 1.057781e-03 | 1.508822e-03 | FAIL (>1e-4) |
| volume.nc: Tzz | 2.363184e-03 | 2.248369e-03 | FAIL (>1e-4) |
| volume.nc: Txz | 1.868324e-03 | 3.158588e-03 | FAIL (>1e-4) |
| Station: Txx | 1.704522e-03 | 1.402868e-03 | FAIL (>1e-4) |
| Station: Txz | 6.286272e-03 | 5.122207e-03 | FAIL (>1e-4) |
| Station: Tzz | 7.672081e-04 | 7.525945e-04 | FAIL (>1e-4) |
| Station: Vx | 3.364018e-03 | 3.085137e-03 | FAIL (>1e-4) |
| Station: Vz | 3.697343e-03 | 3.329019e-03 | FAIL (>1e-4) |
| Line: Txx | 3.387326e-04 | 2.596586e-04 | FAIL (>1e-4) |
| Line: Txz | 1.458759e-02 | 1.395946e-02 | FAIL (>1e-4) |
| Line: Tzz | 2.481591e-04 | 2.744289e-04 | FAIL (>1e-4) |
| Line: Vx | 7.791133e-03 | 8.130004e-03 | FAIL (>1e-4) |
| Line: Vz | 2.647588e-03 | 2.462003e-03 | FAIL (>1e-4) |

## p2_vti_layer_prem_ari

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_vti_layer_prem_ari`  
Candidate: `dev/benchmark/output/p2_vti_layer_prem_ari`

- Overall: **FAIL**; worst `max_abs/max|ref|` = 4.563348e-02; worst `rel_L2` = 1.076399e-02; structural check (dims/vars/attrs/file sets): PASS

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 2.612351e-02 | 2.347249e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c11 | 4.563348e-02 | 4.044535e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c13 | 3.672476e-02 | 2.870976e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c33 | 2.791448e-02 | 3.080883e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c55 | 4.043508e-02 | 4.113329e-03 | FAIL (>1e-4) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 8.884660e-03 | 7.631669e-03 | FAIL (>1e-4) |
| volume.nc: Vz | 5.390337e-03 | 2.835555e-03 | FAIL (>1e-4) |
| volume.nc: Txx | 9.434716e-04 | 1.995748e-03 | FAIL (>1e-4) |
| volume.nc: Tzz | 4.526456e-04 | 1.361479e-03 | FAIL (>1e-4) |
| volume.nc: Txz | 1.207366e-03 | 3.351061e-03 | FAIL (>1e-4) |
| Station: Txx | 8.846044e-04 | 1.014095e-03 | FAIL (>1e-4) |
| Station: Txz | 7.069196e-03 | 6.129862e-03 | FAIL (>1e-4) |
| Station: Tzz | 1.168863e-03 | 1.256190e-03 | FAIL (>1e-4) |
| Station: Vx | 3.338236e-03 | 3.836674e-03 | FAIL (>1e-4) |
| Station: Vz | 2.752880e-03 | 3.208696e-03 | FAIL (>1e-4) |
| Line: Txx | 2.607677e-04 | 2.217168e-04 | FAIL (>1e-4) |
| Line: Txz | 9.788839e-03 | 1.076399e-02 | FAIL (>1e-4) |
| Line: Tzz | 3.331898e-04 | 3.108791e-04 | FAIL (>1e-4) |
| Line: Vx | 5.285230e-03 | 6.006390e-03 | FAIL (>1e-4) |
| Line: Vz | 2.859624e-03 | 2.589803e-03 | FAIL (>1e-4) |

## p2_vti_layer_prem_har

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_vti_layer_prem_har`  
Candidate: `dev/benchmark/output/p2_vti_layer_prem_har`

- Overall: **FAIL**; worst `max_abs/max|ref|` = 2.750068e-02; worst `rel_L2` = 8.813779e-03; structural check (dims/vars/attrs/file sets): PASS

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 2.612351e-02 | 2.347249e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c11 | 2.750068e-02 | 2.989624e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c13 | 2.509018e-02 | 2.252267e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c33 | 2.082057e-02 | 2.575152e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c55 | 2.487002e-02 | 3.064939e-03 | FAIL (>1e-4) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 6.803870e-03 | 6.031144e-03 | FAIL (>1e-4) |
| volume.nc: Vz | 4.457800e-03 | 2.377264e-03 | FAIL (>1e-4) |
| volume.nc: Txx | 7.483154e-04 | 1.598160e-03 | FAIL (>1e-4) |
| volume.nc: Tzz | 3.273589e-04 | 1.104960e-03 | FAIL (>1e-4) |
| volume.nc: Txz | 9.483058e-04 | 2.534345e-03 | FAIL (>1e-4) |
| Station: Txx | 7.547892e-04 | 8.888503e-04 | FAIL (>1e-4) |
| Station: Txz | 6.069013e-03 | 5.106613e-03 | FAIL (>1e-4) |
| Station: Tzz | 1.026551e-03 | 1.131008e-03 | FAIL (>1e-4) |
| Station: Vx | 2.777796e-03 | 3.264560e-03 | FAIL (>1e-4) |
| Station: Vz | 2.421743e-03 | 2.688609e-03 | FAIL (>1e-4) |
| Line: Txx | 2.147257e-04 | 1.789483e-04 | FAIL (>1e-4) |
| Line: Txz | 7.748326e-03 | 8.813779e-03 | FAIL (>1e-4) |
| Line: Tzz | 2.849691e-04 | 2.719482e-04 | FAIL (>1e-4) |
| Line: Vx | 4.617950e-03 | 5.186010e-03 | FAIL (>1e-4) |
| Line: Vz | 2.569156e-03 | 2.223267e-03 | FAIL (>1e-4) |

## p2_vti_layer_prem_loc

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_vti_layer_prem_loc`  
Candidate: `dev/benchmark/output/p2_vti_layer_prem_loc`

- Overall: **FAIL**; worst `max_abs/max|ref|` = 2.449488e-01; worst `rel_L2` = 1.750183e-02; structural check (dims/vars/attrs/file sets): PASS

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 1.399121e-01 | 5.526939e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c11 | 1.931822e-01 | 8.663941e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c13 | 1.472471e-01 | 4.805927e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c33 | 1.995356e-01 | 9.421018e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c55 | 2.449488e-01 | 9.985689e-03 | FAIL (>1e-4) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 6.698404e-03 | 4.568519e-03 | FAIL (>1e-4) |
| volume.nc: Vz | 1.251431e-02 | 3.598033e-03 | FAIL (>1e-4) |
| volume.nc: Txx | 1.083324e-03 | 1.719463e-03 | FAIL (>1e-4) |
| volume.nc: Tzz | 3.084765e-03 | 2.863120e-03 | FAIL (>1e-4) |
| volume.nc: Txz | 2.493649e-03 | 4.018336e-03 | FAIL (>1e-4) |
| Station: Txx | 1.774285e-03 | 1.477338e-03 | FAIL (>1e-4) |
| Station: Txz | 7.244867e-03 | 6.156145e-03 | FAIL (>1e-4) |
| Station: Tzz | 9.001090e-04 | 8.293473e-04 | FAIL (>1e-4) |
| Station: Vx | 3.650264e-03 | 3.252914e-03 | FAIL (>1e-4) |
| Station: Vz | 4.393217e-03 | 4.347302e-03 | FAIL (>1e-4) |
| Line: Txx | 3.762410e-04 | 2.853395e-04 | FAIL (>1e-4) |
| Line: Txz | 1.968817e-02 | 1.750183e-02 | FAIL (>1e-4) |
| Line: Tzz | 3.040066e-04 | 3.273812e-04 | FAIL (>1e-4) |
| Line: Vx | 8.178466e-03 | 8.548045e-03 | FAIL (>1e-4) |
| Line: Vz | 3.432254e-03 | 2.902604e-03 | FAIL (>1e-4) |

## p2_vti_layer_thomsen_ari

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_vti_layer_thomsen_ari`  
Candidate: `dev/benchmark/output/p2_vti_layer_thomsen_ari`

- Overall: **FAIL**; worst `max_abs/max|ref|` = 5.285377e-02; worst `rel_L2` = 1.117107e-02; structural check (dims/vars/attrs/file sets): PASS

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 2.612351e-02 | 2.347249e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c11 | 4.902332e-02 | 4.546973e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c13 | 5.285377e-02 | 5.329338e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c33 | 4.713327e-02 | 4.204456e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c55 | 4.043508e-02 | 4.113329e-03 | FAIL (>1e-4) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 9.249576e-03 | 8.025529e-03 | FAIL (>1e-4) |
| volume.nc: Vz | 6.118265e-03 | 3.154999e-03 | FAIL (>1e-4) |
| volume.nc: Txx | 1.093567e-03 | 2.304489e-03 | FAIL (>1e-4) |
| volume.nc: Tzz | 7.420380e-04 | 1.585670e-03 | FAIL (>1e-4) |
| volume.nc: Txz | 1.222922e-03 | 3.396002e-03 | FAIL (>1e-4) |
| Station: Txx | 1.132608e-03 | 1.269250e-03 | FAIL (>1e-4) |
| Station: Txz | 7.261185e-03 | 6.194454e-03 | FAIL (>1e-4) |
| Station: Tzz | 1.357599e-03 | 1.651277e-03 | FAIL (>1e-4) |
| Station: Vx | 3.753020e-03 | 4.258016e-03 | FAIL (>1e-4) |
| Station: Vz | 3.382518e-03 | 3.647105e-03 | FAIL (>1e-4) |
| Line: Txx | 2.971292e-04 | 2.515436e-04 | FAIL (>1e-4) |
| Line: Txz | 1.272063e-02 | 1.117107e-02 | FAIL (>1e-4) |
| Line: Tzz | 3.617173e-04 | 3.612007e-04 | FAIL (>1e-4) |
| Line: Vx | 6.916292e-03 | 6.432551e-03 | FAIL (>1e-4) |
| Line: Vz | 3.105852e-03 | 2.885896e-03 | FAIL (>1e-4) |

## p2_vti_layer_thomsen_har

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_vti_layer_thomsen_har`  
Candidate: `dev/benchmark/output/p2_vti_layer_thomsen_har`

- Overall: **FAIL**; worst `max_abs/max|ref|` = 2.799260e-02; worst `rel_L2` = 8.776929e-03; structural check (dims/vars/attrs/file sets): PASS

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 2.612351e-02 | 2.347249e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c11 | 2.799260e-02 | 3.275759e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c13 | 2.664149e-02 | 3.444446e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c33 | 2.774557e-02 | 3.064030e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c55 | 2.487002e-02 | 3.064939e-03 | FAIL (>1e-4) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 7.314223e-03 | 6.297286e-03 | FAIL (>1e-4) |
| volume.nc: Vz | 4.844048e-03 | 2.590109e-03 | FAIL (>1e-4) |
| volume.nc: Txx | 8.236952e-04 | 1.744217e-03 | FAIL (>1e-4) |
| volume.nc: Tzz | 3.990667e-04 | 1.193396e-03 | FAIL (>1e-4) |
| volume.nc: Txz | 9.191804e-04 | 2.525168e-03 | FAIL (>1e-4) |
| Station: Txx | 9.306345e-04 | 1.054061e-03 | FAIL (>1e-4) |
| Station: Txz | 5.961233e-03 | 5.057812e-03 | FAIL (>1e-4) |
| Station: Tzz | 1.160113e-03 | 1.384117e-03 | FAIL (>1e-4) |
| Station: Vx | 3.066943e-03 | 3.603354e-03 | FAIL (>1e-4) |
| Station: Vz | 2.790827e-03 | 2.964283e-03 | FAIL (>1e-4) |
| Line: Txx | 2.318356e-04 | 1.961580e-04 | FAIL (>1e-4) |
| Line: Txz | 9.143045e-03 | 8.776929e-03 | FAIL (>1e-4) |
| Line: Tzz | 3.027366e-04 | 3.046916e-04 | FAIL (>1e-4) |
| Line: Vx | 5.633581e-03 | 5.379736e-03 | FAIL (>1e-4) |
| Line: Vz | 2.752279e-03 | 2.409302e-03 | FAIL (>1e-4) |

## p2_vti_layer_thomsen_loc

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_vti_layer_thomsen_loc`  
Candidate: `dev/benchmark/output/p2_vti_layer_thomsen_loc`

- Overall: **FAIL**; worst `max_abs/max|ref|` = 3.041347e-01; worst `rel_L2` = 1.671892e-02; structural check (dims/vars/attrs/file sets): PASS

| Component | max_abs/max|ref| | rel_L2 | Result |
|---|---|---|---|
| coord_px0_pz0.nc: x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| coord_px0_pz0.nc: z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| media_px0_pz0.nc: rho | 1.399121e-01 | 5.526939e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c11 | 2.559173e-01 | 1.115851e-02 | FAIL (>1e-4) |
| media_px0_pz0.nc: c13 | 3.041347e-01 | 1.215886e-02 | FAIL (>1e-4) |
| media_px0_pz0.nc: c33 | 2.010425e-01 | 8.976413e-03 | FAIL (>1e-4) |
| media_px0_pz0.nc: c55 | 2.449488e-01 | 9.985689e-03 | FAIL (>1e-4) |
| metric_px0_pz0.nc: jac | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: xi_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_x | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| metric_px0_pz0.nc: zeta_z | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: time | 0.000000e+00 | 0.000000e+00 | PASS (<=5e-5) |
| volume.nc: Vx | 6.919194e-03 | 4.464701e-03 | FAIL (>1e-4) |
| volume.nc: Vz | 1.282082e-02 | 3.703463e-03 | FAIL (>1e-4) |
| volume.nc: Txx | 1.127419e-03 | 1.764158e-03 | FAIL (>1e-4) |
| volume.nc: Tzz | 3.118527e-03 | 2.879368e-03 | FAIL (>1e-4) |
| volume.nc: Txz | 2.399213e-03 | 3.921369e-03 | FAIL (>1e-4) |
| Station: Txx | 1.834891e-03 | 1.490448e-03 | FAIL (>1e-4) |
| Station: Txz | 7.478254e-03 | 5.757975e-03 | FAIL (>1e-4) |
| Station: Tzz | 9.185363e-04 | 8.182603e-04 | FAIL (>1e-4) |
| Station: Vx | 3.760450e-03 | 3.309076e-03 | FAIL (>1e-4) |
| Station: Vz | 4.538663e-03 | 4.004876e-03 | FAIL (>1e-4) |
| Line: Txx | 3.396730e-04 | 2.844445e-04 | FAIL (>1e-4) |
| Line: Txz | 1.931783e-02 | 1.671892e-02 | FAIL (>1e-4) |
| Line: Tzz | 3.019310e-04 | 3.221642e-04 | FAIL (>1e-4) |
| Line: Vx | 7.899288e-03 | 8.541728e-03 | FAIL (>1e-4) |
| Line: Vz | 3.255822e-03 | 2.834629e-03 | FAIL (>1e-4) |

