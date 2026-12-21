# Numerical Comparison (cgfd2d vs Reference Solution)

- Generated: 2026-12-21 17:57:03 UTC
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
| p2_acoustic_grid_loc | 19 | 6.804570e-07 | 5.333160e-07 | PASS | PASS |
| p2_acoustic_import | 19 | 7.588455e-07 | 6.498114e-07 | PASS | PASS |
| p2_acoustic_layer_loc | 19 | 6.798810e-07 | 4.605230e-07 | PASS | PASS |
| p2_acoustic_snapshot_strain | 17 | 8.163774e-07 | 5.473063e-07 | PASS | PASS |
| p2_aniso_code | 30 | 5.674748e-06 | 3.217609e-06 | PASS | PASS |
| p2_aniso_grid_cij_loc | 30 | 3.023446e-06 | 1.586696e-06 | PASS | PASS |
| p2_aniso_grid_tti_bond_loc | 30 | 3.207956e-06 | 2.047529e-06 | PASS | PASS |
| p2_aniso_grid_tti_thomsen_loc | 30 | 3.515393e-06 | 1.646202e-06 | PASS | PASS |
| p2_aniso_import | 30 | 3.999450e-06 | 2.063105e-06 | PASS | PASS |
| p2_aniso_layer_cij_loc | 30 | 2.735855e-06 | 1.535736e-06 | PASS | PASS |
| p2_aniso_layer_tti_bond_loc | 30 | 2.719110e-06 | 2.048533e-06 | PASS | PASS |
| p2_aniso_layer_tti_thomsen_loc | 30 | 2.320239e-06 | 1.441471e-06 | PASS | PASS |
| p2_visco_gmb_ablexp | 44 | 9.563726e-06 | 6.014867e-06 | PASS | PASS |
| p2_visco_gmb_code | 44 | 7.075673e-06 | 5.808195e-06 | PASS | PASS |
| p2_visco_gmb_import | 44 | 7.333252e-06 | 5.979117e-06 | PASS | PASS |
| p2_visco_graves_code | 27 | 5.310520e-06 | 3.195408e-06 | PASS | PASS |
| p2_vti_code | 28 | 5.674748e-06 | 3.217609e-06 | PASS | PASS |
| p2_vti_grid_cij_loc | 28 | 3.464998e-06 | 1.896200e-06 | PASS | PASS |
| p2_vti_grid_prem_loc | 28 | 3.481494e-06 | 2.509376e-06 | PASS | PASS |
| p2_vti_grid_thomsen_loc | 28 | 2.653243e-06 | 1.786904e-06 | PASS | PASS |
| p2_vti_import | 28 | 4.018416e-06 | 2.710978e-06 | PASS | PASS |
| p2_vti_layer_cij_loc | 28 | 4.098073e-06 | 2.578008e-06 | PASS | PASS |
| p2_vti_layer_prem_loc | 28 | 3.964747e-06 | 2.407907e-06 | PASS | PASS |
| p2_vti_layer_thomsen_loc | 28 | 3.425135e-06 | 2.454683e-06 | PASS | PASS |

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

## p2_acoustic_layer_loc

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_acoustic_layer_loc`  
Candidate: `dev/benchmark/output/p2_acoustic_layer_loc`

- Overall: **PASS**; worst `max_abs/max|ref|` = 6.798810e-07; worst `rel_L2` = 4.605230e-07; structural check (dims/vars/attrs/file sets): PASS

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
| volume.nc: Vx | 2.947244e-07 | 3.151617e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 2.434797e-07 | 2.583244e-07 | PASS (<=5e-5) |
| volume.nc: Tii | 3.847307e-07 | 2.225661e-07 | PASS (<=5e-5) |
| Station: P | 2.808438e-07 | 1.982935e-07 | PASS (<=5e-5) |
| Station: Vx | 2.673763e-07 | 2.104621e-07 | PASS (<=5e-5) |
| Station: Vz | 6.798810e-07 | 3.644701e-07 | PASS (<=5e-5) |
| Line: P | 2.237923e-07 | 1.709305e-07 | PASS (<=5e-5) |
| Line: Vx | 5.965936e-07 | 4.605230e-07 | PASS (<=5e-5) |
| Line: Vz | 2.586591e-07 | 2.482963e-07 | PASS (<=5e-5) |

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

## p2_aniso_grid_cij_loc

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_aniso_grid_cij_loc`  
Candidate: `dev/benchmark/output/p2_aniso_grid_cij_loc`

- Overall: **PASS**; worst `max_abs/max|ref|` = 3.023446e-06; worst `rel_L2` = 1.586696e-06; structural check (dims/vars/attrs/file sets): PASS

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
| volume.nc: Vx | 1.564928e-06 | 9.494381e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 1.228539e-06 | 5.442463e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 2.251034e-07 | 3.217079e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 6.147711e-07 | 5.362814e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 2.031019e-07 | 4.389445e-07 | PASS (<=5e-5) |
| Station: Txx | 4.524674e-07 | 2.462345e-07 | PASS (<=5e-5) |
| Station: Txz | 1.285908e-06 | 7.296089e-07 | PASS (<=5e-5) |
| Station: Tzz | 3.302500e-07 | 1.651224e-07 | PASS (<=5e-5) |
| Station: Vx | 8.928488e-07 | 4.875614e-07 | PASS (<=5e-5) |
| Station: Vz | 1.069577e-06 | 6.879501e-07 | PASS (<=5e-5) |
| Line: Txx | 1.419138e-07 | 7.601698e-08 | PASS (<=5e-5) |
| Line: Txz | 1.380824e-06 | 8.155611e-07 | PASS (<=5e-5) |
| Line: Tzz | 2.709238e-07 | 1.366823e-07 | PASS (<=5e-5) |
| Line: Vx | 3.023446e-06 | 1.586696e-06 | PASS (<=5e-5) |
| Line: Vz | 1.164653e-06 | 6.018380e-07 | PASS (<=5e-5) |

## p2_aniso_grid_tti_bond_loc

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_aniso_grid_tti_bond_loc`  
Candidate: `dev/benchmark/output/p2_aniso_grid_tti_bond_loc`

- Overall: **PASS**; worst `max_abs/max|ref|` = 3.207956e-06; worst `rel_L2` = 2.047529e-06; structural check (dims/vars/attrs/file sets): PASS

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
| volume.nc: Vx | 1.720353e-06 | 7.455018e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 1.111426e-06 | 5.368507e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 2.772726e-07 | 4.324009e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 1.104205e-07 | 2.710829e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 3.479791e-07 | 4.452933e-07 | PASS (<=5e-5) |
| Station: Txx | 3.476689e-07 | 2.370803e-07 | PASS (<=5e-5) |
| Station: Txz | 2.085631e-06 | 1.119514e-06 | PASS (<=5e-5) |
| Station: Tzz | 2.170807e-07 | 1.592609e-07 | PASS (<=5e-5) |
| Station: Vx | 7.378859e-07 | 4.078459e-07 | PASS (<=5e-5) |
| Station: Vz | 1.198585e-06 | 6.581308e-07 | PASS (<=5e-5) |
| Line: Txx | 1.883713e-07 | 1.233678e-07 | PASS (<=5e-5) |
| Line: Txz | 1.713239e-06 | 1.108340e-06 | PASS (<=5e-5) |
| Line: Tzz | 1.824280e-07 | 9.993739e-08 | PASS (<=5e-5) |
| Line: Vx | 3.207956e-06 | 2.047529e-06 | PASS (<=5e-5) |
| Line: Vz | 1.183743e-06 | 6.441198e-07 | PASS (<=5e-5) |

## p2_aniso_grid_tti_thomsen_loc

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_aniso_grid_tti_thomsen_loc`  
Candidate: `dev/benchmark/output/p2_aniso_grid_tti_thomsen_loc`

- Overall: **PASS**; worst `max_abs/max|ref|` = 3.515393e-06; worst `rel_L2` = 1.646202e-06; structural check (dims/vars/attrs/file sets): PASS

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
| volume.nc: Vx | 1.106284e-06 | 7.384401e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 1.196226e-06 | 5.339264e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 3.803261e-07 | 4.855292e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 2.059606e-07 | 3.409880e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 2.172984e-07 | 4.079380e-07 | PASS (<=5e-5) |
| Station: Txx | 4.188509e-07 | 2.807026e-07 | PASS (<=5e-5) |
| Station: Txz | 1.862733e-06 | 1.018263e-06 | PASS (<=5e-5) |
| Station: Tzz | 3.240207e-07 | 2.100550e-07 | PASS (<=5e-5) |
| Station: Vx | 6.781060e-07 | 4.957722e-07 | PASS (<=5e-5) |
| Station: Vz | 8.320901e-07 | 5.022951e-07 | PASS (<=5e-5) |
| Line: Txx | 3.682736e-07 | 1.795494e-07 | PASS (<=5e-5) |
| Line: Txz | 1.724048e-06 | 9.281692e-07 | PASS (<=5e-5) |
| Line: Tzz | 1.782514e-07 | 1.119396e-07 | PASS (<=5e-5) |
| Line: Vx | 3.515393e-06 | 1.646202e-06 | PASS (<=5e-5) |
| Line: Vz | 1.117652e-06 | 5.416483e-07 | PASS (<=5e-5) |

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

## p2_aniso_layer_cij_loc

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_aniso_layer_cij_loc`  
Candidate: `dev/benchmark/output/p2_aniso_layer_cij_loc`

- Overall: **PASS**; worst `max_abs/max|ref|` = 2.735855e-06; worst `rel_L2` = 1.535736e-06; structural check (dims/vars/attrs/file sets): PASS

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
| volume.nc: Vx | 1.124925e-06 | 7.432097e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 1.039033e-06 | 4.989793e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 2.246352e-07 | 3.279024e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 3.572623e-07 | 4.208612e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 2.729983e-07 | 4.292022e-07 | PASS (<=5e-5) |
| Station: Txx | 2.978771e-07 | 2.033182e-07 | PASS (<=5e-5) |
| Station: Txz | 1.529248e-06 | 7.863340e-07 | PASS (<=5e-5) |
| Station: Tzz | 2.733442e-07 | 1.787053e-07 | PASS (<=5e-5) |
| Station: Vx | 6.886767e-07 | 3.955799e-07 | PASS (<=5e-5) |
| Station: Vz | 1.521716e-06 | 7.523091e-07 | PASS (<=5e-5) |
| Line: Txx | 2.839715e-07 | 1.403259e-07 | PASS (<=5e-5) |
| Line: Txz | 1.205072e-06 | 6.769636e-07 | PASS (<=5e-5) |
| Line: Tzz | 3.598259e-07 | 1.317023e-07 | PASS (<=5e-5) |
| Line: Vx | 2.735855e-06 | 1.535736e-06 | PASS (<=5e-5) |
| Line: Vz | 5.977167e-07 | 4.242530e-07 | PASS (<=5e-5) |

## p2_aniso_layer_tti_bond_loc

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_aniso_layer_tti_bond_loc`  
Candidate: `dev/benchmark/output/p2_aniso_layer_tti_bond_loc`

- Overall: **PASS**; worst `max_abs/max|ref|` = 2.719110e-06; worst `rel_L2` = 2.048533e-06; structural check (dims/vars/attrs/file sets): PASS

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
| volume.nc: Vx | 9.982295e-07 | 7.015943e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 1.403680e-06 | 5.159094e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 1.105963e-07 | 2.579648e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 3.114913e-07 | 4.070475e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 2.738853e-07 | 3.882539e-07 | PASS (<=5e-5) |
| Station: Txx | 3.443860e-07 | 2.673732e-07 | PASS (<=5e-5) |
| Station: Txz | 1.843478e-06 | 9.439551e-07 | PASS (<=5e-5) |
| Station: Tzz | 2.158382e-07 | 1.521068e-07 | PASS (<=5e-5) |
| Station: Vx | 1.023886e-06 | 5.040273e-07 | PASS (<=5e-5) |
| Station: Vz | 9.332699e-07 | 5.889824e-07 | PASS (<=5e-5) |
| Line: Txx | 1.882039e-07 | 1.244501e-07 | PASS (<=5e-5) |
| Line: Txz | 1.398563e-06 | 8.943956e-07 | PASS (<=5e-5) |
| Line: Tzz | 1.814029e-07 | 1.528521e-07 | PASS (<=5e-5) |
| Line: Vx | 2.719110e-06 | 2.048533e-06 | PASS (<=5e-5) |
| Line: Vz | 1.125774e-06 | 6.472108e-07 | PASS (<=5e-5) |

## p2_aniso_layer_tti_thomsen_loc

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_aniso_layer_tti_thomsen_loc`  
Candidate: `dev/benchmark/output/p2_aniso_layer_tti_thomsen_loc`

- Overall: **PASS**; worst `max_abs/max|ref|` = 2.320239e-06; worst `rel_L2` = 1.441471e-06; structural check (dims/vars/attrs/file sets): PASS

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
| volume.nc: Vx | 1.448131e-06 | 7.676229e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 1.063715e-06 | 5.442936e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 2.166617e-07 | 3.408843e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 5.167684e-07 | 4.879996e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 2.788802e-07 | 4.802086e-07 | PASS (<=5e-5) |
| Station: Txx | 4.144126e-07 | 2.796432e-07 | PASS (<=5e-5) |
| Station: Txz | 2.132761e-06 | 1.201848e-06 | PASS (<=5e-5) |
| Station: Tzz | 3.257450e-07 | 1.779310e-07 | PASS (<=5e-5) |
| Station: Vx | 1.090565e-06 | 4.873531e-07 | PASS (<=5e-5) |
| Station: Vz | 1.182906e-06 | 6.418363e-07 | PASS (<=5e-5) |
| Line: Txx | 2.296584e-07 | 1.200607e-07 | PASS (<=5e-5) |
| Line: Txz | 1.691391e-06 | 9.630197e-07 | PASS (<=5e-5) |
| Line: Tzz | 2.207735e-07 | 1.912430e-07 | PASS (<=5e-5) |
| Line: Vx | 2.320239e-06 | 1.441471e-06 | PASS (<=5e-5) |
| Line: Vz | 9.434811e-07 | 6.067862e-07 | PASS (<=5e-5) |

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

## p2_vti_grid_cij_loc

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_vti_grid_cij_loc`  
Candidate: `dev/benchmark/output/p2_vti_grid_cij_loc`

- Overall: **PASS**; worst `max_abs/max|ref|` = 3.464998e-06; worst `rel_L2` = 1.896200e-06; structural check (dims/vars/attrs/file sets): PASS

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
| volume.nc: Vx | 1.214634e-06 | 7.637956e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 1.650648e-06 | 6.042727e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 3.928145e-07 | 4.927848e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 1.490298e-07 | 2.815446e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 2.869185e-07 | 4.464338e-07 | PASS (<=5e-5) |
| Station: Txx | 6.889415e-07 | 3.698703e-07 | PASS (<=5e-5) |
| Station: Txz | 2.004642e-06 | 1.117504e-06 | PASS (<=5e-5) |
| Station: Tzz | 2.974899e-07 | 1.977364e-07 | PASS (<=5e-5) |
| Station: Vx | 8.224422e-07 | 5.161929e-07 | PASS (<=5e-5) |
| Station: Vz | 1.047035e-06 | 6.279268e-07 | PASS (<=5e-5) |
| Line: Txx | 2.849593e-07 | 1.757754e-07 | PASS (<=5e-5) |
| Line: Txz | 3.464998e-06 | 1.896200e-06 | PASS (<=5e-5) |
| Line: Tzz | 1.806895e-07 | 1.098175e-07 | PASS (<=5e-5) |
| Line: Vx | 2.358488e-06 | 1.656179e-06 | PASS (<=5e-5) |
| Line: Vz | 1.555602e-06 | 7.817462e-07 | PASS (<=5e-5) |

## p2_vti_grid_prem_loc

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_vti_grid_prem_loc`  
Candidate: `dev/benchmark/output/p2_vti_grid_prem_loc`

- Overall: **PASS**; worst `max_abs/max|ref|` = 3.481494e-06; worst `rel_L2` = 2.509376e-06; structural check (dims/vars/attrs/file sets): PASS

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
| volume.nc: Vx | 9.893553e-07 | 7.857095e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 1.805032e-06 | 5.753132e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 3.222107e-07 | 4.066197e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 3.067473e-07 | 3.818351e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 3.632129e-07 | 5.569402e-07 | PASS (<=5e-5) |
| Station: Txx | 4.745709e-07 | 2.341966e-07 | PASS (<=5e-5) |
| Station: Txz | 2.314690e-06 | 1.142247e-06 | PASS (<=5e-5) |
| Station: Tzz | 2.658339e-07 | 1.399089e-07 | PASS (<=5e-5) |
| Station: Vx | 8.708505e-07 | 5.363341e-07 | PASS (<=5e-5) |
| Station: Vz | 9.347049e-07 | 5.846769e-07 | PASS (<=5e-5) |
| Line: Txx | 1.826596e-07 | 1.162247e-07 | PASS (<=5e-5) |
| Line: Txz | 3.481494e-06 | 2.509376e-06 | PASS (<=5e-5) |
| Line: Tzz | 2.661791e-07 | 1.510066e-07 | PASS (<=5e-5) |
| Line: Vx | 2.468823e-06 | 1.820734e-06 | PASS (<=5e-5) |
| Line: Vz | 1.648081e-06 | 7.635408e-07 | PASS (<=5e-5) |

## p2_vti_grid_thomsen_loc

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_vti_grid_thomsen_loc`  
Candidate: `dev/benchmark/output/p2_vti_grid_thomsen_loc`

- Overall: **PASS**; worst `max_abs/max|ref|` = 2.653243e-06; worst `rel_L2` = 1.786904e-06; structural check (dims/vars/attrs/file sets): PASS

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
| volume.nc: Vx | 1.975992e-06 | 9.814694e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 1.140087e-06 | 4.829515e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 1.643141e-07 | 3.190561e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 1.021848e-07 | 2.482129e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 2.720813e-07 | 4.554877e-07 | PASS (<=5e-5) |
| Station: Txx | 7.275886e-07 | 2.916493e-07 | PASS (<=5e-5) |
| Station: Txz | 2.587297e-06 | 1.465066e-06 | PASS (<=5e-5) |
| Station: Tzz | 3.217604e-07 | 1.889483e-07 | PASS (<=5e-5) |
| Station: Vx | 1.045725e-06 | 4.396250e-07 | PASS (<=5e-5) |
| Station: Vz | 7.070988e-07 | 5.693951e-07 | PASS (<=5e-5) |
| Line: Txx | 2.784624e-07 | 1.390602e-07 | PASS (<=5e-5) |
| Line: Txz | 2.360441e-06 | 1.786904e-06 | PASS (<=5e-5) |
| Line: Tzz | 1.767693e-07 | 9.916516e-08 | PASS (<=5e-5) |
| Line: Vx | 2.653243e-06 | 1.703933e-06 | PASS (<=5e-5) |
| Line: Vz | 1.215417e-06 | 6.235079e-07 | PASS (<=5e-5) |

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

## p2_vti_layer_cij_loc

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_vti_layer_cij_loc`  
Candidate: `dev/benchmark/output/p2_vti_layer_cij_loc`

- Overall: **PASS**; worst `max_abs/max|ref|` = 4.098073e-06; worst `rel_L2` = 2.578008e-06; structural check (dims/vars/attrs/file sets): PASS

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
| volume.nc: Vx | 9.758826e-07 | 7.223101e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 1.175212e-06 | 5.142014e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 2.236807e-07 | 3.186506e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 2.267166e-07 | 4.130875e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 2.990230e-07 | 4.983700e-07 | PASS (<=5e-5) |
| Station: Txx | 4.263223e-07 | 2.653569e-07 | PASS (<=5e-5) |
| Station: Txz | 2.269003e-06 | 1.160082e-06 | PASS (<=5e-5) |
| Station: Tzz | 3.231030e-07 | 2.148780e-07 | PASS (<=5e-5) |
| Station: Vx | 5.964884e-07 | 4.065646e-07 | PASS (<=5e-5) |
| Station: Vz | 7.440648e-07 | 5.520884e-07 | PASS (<=5e-5) |
| Line: Txx | 1.896898e-07 | 1.146618e-07 | PASS (<=5e-5) |
| Line: Txz | 4.098073e-06 | 2.578008e-06 | PASS (<=5e-5) |
| Line: Tzz | 1.792733e-07 | 1.103168e-07 | PASS (<=5e-5) |
| Line: Vx | 3.196112e-06 | 1.682032e-06 | PASS (<=5e-5) |
| Line: Vz | 1.387746e-06 | 6.878170e-07 | PASS (<=5e-5) |

## p2_vti_layer_prem_loc

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_vti_layer_prem_loc`  
Candidate: `dev/benchmark/output/p2_vti_layer_prem_loc`

- Overall: **PASS**; worst `max_abs/max|ref|` = 3.964747e-06; worst `rel_L2` = 2.407907e-06; structural check (dims/vars/attrs/file sets): PASS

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
| volume.nc: Vx | 1.118531e-06 | 8.068305e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 7.835795e-07 | 4.206901e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 2.140338e-07 | 3.109957e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 2.054349e-07 | 3.579545e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 3.938028e-07 | 4.920895e-07 | PASS (<=5e-5) |
| Station: Txx | 4.707575e-07 | 3.140052e-07 | PASS (<=5e-5) |
| Station: Txz | 2.950026e-06 | 1.047298e-06 | PASS (<=5e-5) |
| Station: Tzz | 3.214101e-07 | 1.966139e-07 | PASS (<=5e-5) |
| Station: Vx | 9.201227e-07 | 5.925494e-07 | PASS (<=5e-5) |
| Station: Vz | 6.016918e-07 | 4.444444e-07 | PASS (<=5e-5) |
| Line: Txx | 1.822901e-07 | 9.899724e-08 | PASS (<=5e-5) |
| Line: Txz | 3.964747e-06 | 2.407907e-06 | PASS (<=5e-5) |
| Line: Tzz | 1.757010e-07 | 1.161610e-07 | PASS (<=5e-5) |
| Line: Vx | 2.265123e-06 | 1.489928e-06 | PASS (<=5e-5) |
| Line: Vz | 1.084657e-06 | 5.756320e-07 | PASS (<=5e-5) |

## p2_vti_layer_thomsen_loc

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_vti_layer_thomsen_loc`  
Candidate: `dev/benchmark/output/p2_vti_layer_thomsen_loc`

- Overall: **PASS**; worst `max_abs/max|ref|` = 3.425135e-06; worst `rel_L2` = 2.454683e-06; structural check (dims/vars/attrs/file sets): PASS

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
| volume.nc: Vx | 1.711388e-06 | 8.661623e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 1.165481e-06 | 5.227580e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 2.183121e-07 | 3.412910e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 3.340937e-07 | 4.387793e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 1.878814e-07 | 4.637266e-07 | PASS (<=5e-5) |
| Station: Txx | 6.392513e-07 | 3.309982e-07 | PASS (<=5e-5) |
| Station: Txz | 2.484230e-06 | 1.298483e-06 | PASS (<=5e-5) |
| Station: Tzz | 2.981029e-07 | 1.742083e-07 | PASS (<=5e-5) |
| Station: Vx | 1.070337e-06 | 5.089054e-07 | PASS (<=5e-5) |
| Station: Vz | 8.885727e-07 | 6.310280e-07 | PASS (<=5e-5) |
| Line: Txx | 2.778961e-07 | 1.663561e-07 | PASS (<=5e-5) |
| Line: Txz | 3.425135e-06 | 2.454683e-06 | PASS (<=5e-5) |
| Line: Tzz | 4.372208e-07 | 2.933863e-07 | PASS (<=5e-5) |
| Line: Vx | 2.129108e-06 | 1.375442e-06 | PASS (<=5e-5) |
| Line: Vz | 1.024653e-06 | 6.028432e-07 | PASS (<=5e-5) |

