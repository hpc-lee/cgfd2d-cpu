# Numerical Comparison (cgfd2d vs Reference Solution)

- Generated: 2026-12-22 13:49:59 UTC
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
| b03_import_cfspml_analytic_code | 26 | 1.185862e-05 | 6.104353e-06 | PASS | PASS |
| b04_import_ablexp_analytic_code | 26 | 1.185862e-05 | 6.221508e-06 | PASS | PASS |
| b05_cart_cfspml_discrete_code | 26 | 2.764779e-05 | 2.182836e-05 | PASS | PASS |
| b06_cart_cfspml_analytic_import_media | 26 | 1.674932e-05 | 7.661883e-06 | PASS | PASS |
| b07_cart_cfspml_analytic_layer_media | 26 | 1.766115e-05 | 7.377303e-06 | PASS | PASS |
| b08_cart_cfspml_analytic_grid_media | 26 | 1.766115e-05 | 7.377303e-06 | PASS | PASS |
| b09_import_ablexp_discrete_layer_media | 26 | 1.397302e-05 | 1.181532e-05 | PASS | PASS |
| p2_acoustic_code | 19 | 8.163774e-07 | 5.473063e-07 | PASS | PASS |
| p2_acoustic_force | 19 | 1.943816e-06 | 1.140369e-06 | PASS | PASS |
| p2_acoustic_grid_ari | 19 | 8.007976e-07 | 6.062963e-07 | PASS | PASS |
| p2_acoustic_grid_har | 19 | 7.899238e-07 | 5.839460e-07 | PASS | PASS |
| p2_acoustic_grid_loc | 19 | 6.804570e-07 | 5.333160e-07 | PASS | PASS |
| p2_acoustic_import | 19 | 7.588455e-07 | 6.498114e-07 | PASS | PASS |
| p2_acoustic_layer_ari | 19 | 1.038675e-06 | 8.342662e-07 | PASS | PASS |
| p2_acoustic_layer_har | 19 | 6.870116e-07 | 4.593694e-07 | PASS | PASS |
| p2_acoustic_layer_loc | 19 | 6.798810e-07 | 4.605230e-07 | PASS | PASS |
| p2_acoustic_snapshot_strain | 17 | 8.163774e-07 | 5.473063e-07 | PASS | PASS |
| p2_aniso_code | 30 | 5.674748e-06 | 3.217609e-06 | PASS | PASS |
| p2_aniso_grid_cij_ari | 30 | 3.678953e-06 | 2.045743e-06 | PASS | PASS |
| p2_aniso_grid_cij_har | 30 | 2.844460e-06 | 1.634636e-06 | PASS | PASS |
| p2_aniso_grid_cij_loc | 30 | 3.023446e-06 | 1.586696e-06 | PASS | PASS |
| p2_aniso_grid_tti_bond_ari | 30 | 2.082260e-06 | 1.538428e-06 | PASS | PASS |
| p2_aniso_grid_tti_bond_har | 30 | 4.292344e-06 | 1.915265e-06 | PASS | PASS |
| p2_aniso_grid_tti_bond_loc | 30 | 3.207956e-06 | 2.047529e-06 | PASS | PASS |
| p2_aniso_grid_tti_thomsen_ari | 30 | 2.301755e-06 | 1.817255e-06 | PASS | PASS |
| p2_aniso_grid_tti_thomsen_har | 30 | 2.300229e-06 | 1.672695e-06 | PASS | PASS |
| p2_aniso_grid_tti_thomsen_loc | 30 | 3.515393e-06 | 1.646202e-06 | PASS | PASS |
| p2_aniso_import | 30 | 3.999450e-06 | 2.063105e-06 | PASS | PASS |
| p2_aniso_layer_cij_ari | 30 | 2.679444e-06 | 1.630577e-06 | PASS | PASS |
| p2_aniso_layer_cij_har | 30 | 2.314933e-06 | 1.580279e-06 | PASS | PASS |
| p2_aniso_layer_cij_loc | 30 | 2.735855e-06 | 1.535736e-06 | PASS | PASS |
| p2_aniso_layer_tti_bond_ari | 30 | 2.776725e-06 | 1.986094e-06 | PASS | PASS |
| p2_aniso_layer_tti_bond_har | 30 | 3.258422e-06 | 1.856744e-06 | PASS | PASS |
| p2_aniso_layer_tti_bond_loc | 30 | 2.719110e-06 | 2.048533e-06 | PASS | PASS |
| p2_aniso_layer_tti_thomsen_ari | 30 | 2.906087e-06 | 1.661679e-06 | PASS | PASS |
| p2_aniso_layer_tti_thomsen_har | 30 | 2.405300e-06 | 1.608135e-06 | PASS | PASS |
| p2_aniso_layer_tti_thomsen_loc | 30 | 2.320239e-06 | 1.441471e-06 | PASS | PASS |
| p2_eliso_grid_ari | 29 | 3.159170e-06 | 2.758517e-06 | PASS | PASS |
| p2_eliso_grid_har | 29 | 4.203575e-06 | 2.688072e-06 | PASS | PASS |
| p2_eliso_layer_ari | 29 | 3.908362e-06 | 2.975710e-06 | PASS | PASS |
| p2_eliso_layer_har | 29 | 3.813751e-06 | 2.007796e-06 | PASS | PASS |
| p2_visco_gmb_ablexp | 44 | 9.563726e-06 | 6.014867e-06 | PASS | PASS |
| p2_visco_gmb_code | 44 | 7.075673e-06 | 5.808195e-06 | PASS | PASS |
| p2_visco_gmb_import | 44 | 7.333252e-06 | 5.979117e-06 | PASS | PASS |
| p2_visco_graves_code | 27 | 5.310520e-06 | 3.195408e-06 | PASS | PASS |
| p2_vti_code | 28 | 5.674748e-06 | 3.217609e-06 | PASS | PASS |
| p2_vti_grid_cij_ari | 28 | 3.324246e-06 | 2.178775e-06 | PASS | PASS |
| p2_vti_grid_cij_har | 28 | 4.270011e-06 | 2.516065e-06 | PASS | PASS |
| p2_vti_grid_cij_loc | 28 | 3.464998e-06 | 1.896200e-06 | PASS | PASS |
| p2_vti_grid_prem_ari | 28 | 5.047487e-06 | 2.964027e-06 | PASS | PASS |
| p2_vti_grid_prem_har | 28 | 3.043332e-06 | 2.044820e-06 | PASS | PASS |
| p2_vti_grid_prem_loc | 28 | 3.481494e-06 | 2.509376e-06 | PASS | PASS |
| p2_vti_grid_thomsen_ari | 28 | 3.416294e-06 | 2.300761e-06 | PASS | PASS |
| p2_vti_grid_thomsen_har | 28 | 4.446167e-06 | 3.278949e-06 | PASS | PASS |
| p2_vti_grid_thomsen_loc | 28 | 2.653243e-06 | 1.786904e-06 | PASS | PASS |
| p2_vti_import | 28 | 4.018416e-06 | 2.710978e-06 | PASS | PASS |
| p2_vti_layer_cij_ari | 28 | 4.457711e-06 | 2.413921e-06 | PASS | PASS |
| p2_vti_layer_cij_har | 28 | 3.226092e-06 | 2.008962e-06 | PASS | PASS |
| p2_vti_layer_cij_loc | 28 | 4.098073e-06 | 2.578008e-06 | PASS | PASS |
| p2_vti_layer_prem_ari | 28 | 3.639416e-06 | 2.441489e-06 | PASS | PASS |
| p2_vti_layer_prem_har | 28 | 4.287379e-06 | 2.470180e-06 | PASS | PASS |
| p2_vti_layer_prem_loc | 28 | 3.964747e-06 | 2.407907e-06 | PASS | PASS |
| p2_vti_layer_thomsen_ari | 28 | 2.551938e-06 | 2.080878e-06 | PASS | PASS |
| p2_vti_layer_thomsen_har | 28 | 3.144224e-06 | 1.913227e-06 | PASS | PASS |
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

- Overall: **PASS**; worst `max_abs/max|ref|` = 1.185862e-05; worst `rel_L2` = 6.104353e-06; structural check (dims/vars/attrs/file sets): PASS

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
| volume_vel.nc: Vx | 1.553700e-06 | 6.394479e-07 | PASS (<=5e-5) |
| volume_vel.nc: Vz | 3.794367e-06 | 7.700790e-07 | PASS (<=5e-5) |
| Station: Exx | 1.175573e-06 | 1.236509e-06 | PASS (<=5e-5) |
| Station: Exz | 3.759425e-06 | 3.058705e-06 | PASS (<=5e-5) |
| Station: Ezz | 2.593912e-06 | 2.376289e-06 | PASS (<=5e-5) |
| Station: Txx | 1.093185e-06 | 1.208122e-06 | PASS (<=5e-5) |
| Station: Txz | 3.759425e-06 | 3.058933e-06 | PASS (<=5e-5) |
| Station: Tzz | 2.428820e-06 | 2.287475e-06 | PASS (<=5e-5) |
| Station: Vx | 8.698466e-07 | 8.401652e-07 | PASS (<=5e-5) |
| Station: Vz | 9.262521e-07 | 7.030566e-07 | PASS (<=5e-5) |
| Line: Txx | 1.444194e-06 | 1.429020e-06 | PASS (<=5e-5) |
| Line: Txz | 1.185862e-05 | 6.104353e-06 | PASS (<=5e-5) |
| Line: Tzz | 8.327651e-07 | 1.071536e-06 | PASS (<=5e-5) |
| Line: Vx | 1.209947e-06 | 6.048356e-07 | PASS (<=5e-5) |
| Line: Vz | 8.895816e-07 | 6.481112e-07 | PASS (<=5e-5) |

## b04_import_ablexp_analytic_code

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/b04_import_ablexp_analytic_code`  
Candidate: `dev/benchmark/output/b04_import_ablexp_analytic_code`

- Overall: **PASS**; worst `max_abs/max|ref|` = 1.185862e-05; worst `rel_L2` = 6.221508e-06; structural check (dims/vars/attrs/file sets): PASS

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
| volume_vel.nc: Vx | 1.553700e-06 | 6.399233e-07 | PASS (<=5e-5) |
| volume_vel.nc: Vz | 3.794367e-06 | 7.702638e-07 | PASS (<=5e-5) |
| Station: Exx | 1.175573e-06 | 1.226592e-06 | PASS (<=5e-5) |
| Station: Exz | 3.759425e-06 | 3.057045e-06 | PASS (<=5e-5) |
| Station: Ezz | 2.593912e-06 | 2.358809e-06 | PASS (<=5e-5) |
| Station: Txx | 1.093185e-06 | 1.198342e-06 | PASS (<=5e-5) |
| Station: Txz | 3.759425e-06 | 3.057271e-06 | PASS (<=5e-5) |
| Station: Tzz | 2.428820e-06 | 2.270908e-06 | PASS (<=5e-5) |
| Station: Vx | 8.698466e-07 | 8.410950e-07 | PASS (<=5e-5) |
| Station: Vz | 9.262521e-07 | 7.020942e-07 | PASS (<=5e-5) |
| Line: Txx | 1.444194e-06 | 1.441564e-06 | PASS (<=5e-5) |
| Line: Txz | 1.185862e-05 | 6.221508e-06 | PASS (<=5e-5) |
| Line: Tzz | 8.327651e-07 | 1.122146e-06 | PASS (<=5e-5) |
| Line: Vx | 1.209947e-06 | 6.040925e-07 | PASS (<=5e-5) |
| Line: Vz | 8.895816e-07 | 6.480490e-07 | PASS (<=5e-5) |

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

- Overall: **PASS**; worst `max_abs/max|ref|` = 1.397302e-05; worst `rel_L2` = 1.181532e-05; structural check (dims/vars/attrs/file sets): PASS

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
| volume_vel.nc: Vx | 1.471926e-06 | 6.396554e-07 | PASS (<=5e-5) |
| volume_vel.nc: Vz | 4.330528e-06 | 7.840962e-07 | PASS (<=5e-5) |
| Station: Exx | 1.028626e-06 | 1.239121e-06 | PASS (<=5e-5) |
| Station: Exz | 3.590276e-06 | 3.073053e-06 | PASS (<=5e-5) |
| Station: Ezz | 2.427634e-06 | 2.505811e-06 | PASS (<=5e-5) |
| Station: Txx | 1.038526e-06 | 1.210164e-06 | PASS (<=5e-5) |
| Station: Txz | 3.589869e-06 | 3.072810e-06 | PASS (<=5e-5) |
| Station: Tzz | 2.277018e-06 | 2.423946e-06 | PASS (<=5e-5) |
| Station: Vx | 8.790026e-07 | 8.261721e-07 | PASS (<=5e-5) |
| Station: Vz | 8.717668e-07 | 7.297106e-07 | PASS (<=5e-5) |
| Line: Txx | 1.050322e-06 | 1.388912e-06 | PASS (<=5e-5) |
| Line: Txz | 1.397302e-05 | 1.181532e-05 | PASS (<=5e-5) |
| Line: Tzz | 1.110354e-06 | 1.144950e-06 | PASS (<=5e-5) |
| Line: Vx | 1.547681e-06 | 6.373206e-07 | PASS (<=5e-5) |
| Line: Vz | 7.959413e-07 | 6.542605e-07 | PASS (<=5e-5) |

## p2_acoustic_code

Reference: `/data/lihl/code/cgfd2d-cpu/dev/benchmark/reference_output/p2_acoustic_code`  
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

Reference: `/data/lihl/code/cgfd2d-cpu/dev/benchmark/reference_output/p2_acoustic_force`  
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

Reference: `/data/lihl/code/cgfd2d-cpu/dev/benchmark/reference_output/p2_acoustic_grid_ari`  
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

Reference: `/data/lihl/code/cgfd2d-cpu/dev/benchmark/reference_output/p2_acoustic_grid_har`  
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

Reference: `/data/lihl/code/cgfd2d-cpu/dev/benchmark/reference_output/p2_acoustic_grid_loc`  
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

Reference: `/data/lihl/code/cgfd2d-cpu/dev/benchmark/reference_output/p2_acoustic_import`  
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

Reference: `/data/lihl/code/cgfd2d-cpu/dev/benchmark/reference_output/p2_acoustic_layer_ari`  
Candidate: `dev/benchmark/output/p2_acoustic_layer_ari`

- Overall: **PASS**; worst `max_abs/max|ref|` = 1.038675e-06; worst `rel_L2` = 8.342662e-07; structural check (dims/vars/attrs/file sets): PASS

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
| volume.nc: Vx | 4.132832e-07 | 3.216422e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 2.673405e-07 | 2.515491e-07 | PASS (<=5e-5) |
| volume.nc: Tii | 4.221351e-07 | 2.270149e-07 | PASS (<=5e-5) |
| Station: P | 3.202377e-07 | 1.961828e-07 | PASS (<=5e-5) |
| Station: Vx | 2.998542e-07 | 2.350980e-07 | PASS (<=5e-5) |
| Station: Vz | 4.956480e-07 | 3.244864e-07 | PASS (<=5e-5) |
| Line: P | 2.797403e-07 | 1.773413e-07 | PASS (<=5e-5) |
| Line: Vx | 1.038675e-06 | 8.342662e-07 | PASS (<=5e-5) |
| Line: Vz | 3.240378e-07 | 2.705147e-07 | PASS (<=5e-5) |

## p2_acoustic_layer_har

Reference: `/data/lihl/code/cgfd2d-cpu/dev/benchmark/reference_output/p2_acoustic_layer_har`  
Candidate: `dev/benchmark/output/p2_acoustic_layer_har`

- Overall: **PASS**; worst `max_abs/max|ref|` = 6.870116e-07; worst `rel_L2` = 4.593694e-07; structural check (dims/vars/attrs/file sets): PASS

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
| volume.nc: Vx | 3.541237e-07 | 3.188298e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 2.674479e-07 | 2.433608e-07 | PASS (<=5e-5) |
| volume.nc: Tii | 4.274786e-07 | 2.241525e-07 | PASS (<=5e-5) |
| Station: P | 3.206059e-07 | 1.757084e-07 | PASS (<=5e-5) |
| Station: Vx | 2.666061e-07 | 2.536794e-07 | PASS (<=5e-5) |
| Station: Vz | 6.587298e-07 | 3.100165e-07 | PASS (<=5e-5) |
| Line: P | 3.077144e-07 | 1.706037e-07 | PASS (<=5e-5) |
| Line: Vx | 6.870116e-07 | 4.593694e-07 | PASS (<=5e-5) |
| Line: Vz | 2.801209e-07 | 2.520527e-07 | PASS (<=5e-5) |

## p2_acoustic_layer_loc

Reference: `/data/lihl/code/cgfd2d-cpu/dev/benchmark/reference_output/p2_acoustic_layer_loc`  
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

Reference: `/data/lihl/code/cgfd2d-cpu/dev/benchmark/reference_output/p2_acoustic_snapshot_strain`  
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

Reference: `/data/lihl/code/cgfd2d-cpu/dev/benchmark/reference_output/p2_aniso_code`  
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

Reference: `/data/lihl/code/cgfd2d-cpu/dev/benchmark/reference_output/p2_aniso_grid_cij_ari`  
Candidate: `dev/benchmark/output/p2_aniso_grid_cij_ari`

- Overall: **PASS**; worst `max_abs/max|ref|` = 3.678953e-06; worst `rel_L2` = 2.045743e-06; structural check (dims/vars/attrs/file sets): PASS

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
| volume.nc: Vx | 9.513221e-07 | 7.331996e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 1.040750e-06 | 5.510698e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 3.377004e-07 | 4.168913e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 4.100049e-07 | 4.634382e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 2.808230e-07 | 4.323298e-07 | PASS (<=5e-5) |
| Station: Txx | 3.015931e-07 | 2.553962e-07 | PASS (<=5e-5) |
| Station: Txz | 2.275410e-06 | 1.228696e-06 | PASS (<=5e-5) |
| Station: Tzz | 4.401515e-07 | 2.366485e-07 | PASS (<=5e-5) |
| Station: Vx | 1.377199e-06 | 5.380784e-07 | PASS (<=5e-5) |
| Station: Vz | 1.070027e-06 | 6.954922e-07 | PASS (<=5e-5) |
| Line: Txx | 1.892303e-07 | 1.184234e-07 | PASS (<=5e-5) |
| Line: Txz | 1.814973e-06 | 9.223353e-07 | PASS (<=5e-5) |
| Line: Tzz | 2.709147e-07 | 1.958414e-07 | PASS (<=5e-5) |
| Line: Vx | 3.678953e-06 | 2.045743e-06 | PASS (<=5e-5) |
| Line: Vz | 1.024499e-06 | 6.164875e-07 | PASS (<=5e-5) |

## p2_aniso_grid_cij_har

Reference: `/data/lihl/code/cgfd2d-cpu/dev/benchmark/reference_output/p2_aniso_grid_cij_har`  
Candidate: `dev/benchmark/output/p2_aniso_grid_cij_har`

- Overall: **PASS**; worst `max_abs/max|ref|` = 2.844460e-06; worst `rel_L2` = 1.634636e-06; structural check (dims/vars/attrs/file sets): PASS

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
| volume.nc: Vx | 1.071886e-06 | 8.395786e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 8.802010e-07 | 4.726996e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 2.814257e-07 | 3.774030e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 2.049978e-07 | 3.681322e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 2.709056e-07 | 4.814783e-07 | PASS (<=5e-5) |
| Station: Txx | 5.278370e-07 | 3.349830e-07 | PASS (<=5e-5) |
| Station: Txz | 1.441773e-06 | 9.049343e-07 | PASS (<=5e-5) |
| Station: Tzz | 2.200620e-07 | 1.755890e-07 | PASS (<=5e-5) |
| Station: Vx | 1.031394e-06 | 5.824768e-07 | PASS (<=5e-5) |
| Station: Vz | 1.933239e-06 | 8.450555e-07 | PASS (<=5e-5) |
| Line: Txx | 1.892340e-07 | 9.305418e-08 | PASS (<=5e-5) |
| Line: Txz | 1.295970e-06 | 7.252621e-07 | PASS (<=5e-5) |
| Line: Tzz | 1.806236e-07 | 1.442010e-07 | PASS (<=5e-5) |
| Line: Vx | 2.844460e-06 | 1.634636e-06 | PASS (<=5e-5) |
| Line: Vz | 9.107296e-07 | 5.556928e-07 | PASS (<=5e-5) |

## p2_aniso_grid_cij_loc

Reference: `/data/lihl/code/cgfd2d-cpu/dev/benchmark/reference_output/p2_aniso_grid_cij_loc`  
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

## p2_aniso_grid_tti_bond_ari

Reference: `/data/lihl/code/cgfd2d-cpu/dev/benchmark/reference_output/p2_aniso_grid_tti_bond_ari`  
Candidate: `dev/benchmark/output/p2_aniso_grid_tti_bond_ari`

- Overall: **PASS**; worst `max_abs/max|ref|` = 2.082260e-06; worst `rel_L2` = 1.538428e-06; structural check (dims/vars/attrs/file sets): PASS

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
| volume.nc: Vx | 8.309076e-07 | 6.447182e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 8.777910e-07 | 5.163545e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 1.663822e-07 | 2.737012e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 2.598578e-07 | 3.539151e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 2.910074e-07 | 4.441162e-07 | PASS (<=5e-5) |
| Station: Txx | 6.089219e-07 | 3.542388e-07 | PASS (<=5e-5) |
| Station: Txz | 1.744728e-06 | 9.299289e-07 | PASS (<=5e-5) |
| Station: Tzz | 2.168157e-07 | 1.611577e-07 | PASS (<=5e-5) |
| Station: Vx | 1.064327e-06 | 5.225945e-07 | PASS (<=5e-5) |
| Station: Vz | 9.989124e-07 | 6.236513e-07 | PASS (<=5e-5) |
| Line: Txx | 2.825547e-07 | 1.034010e-07 | PASS (<=5e-5) |
| Line: Txz | 1.551492e-06 | 7.586324e-07 | PASS (<=5e-5) |
| Line: Tzz | 1.824161e-07 | 1.021247e-07 | PASS (<=5e-5) |
| Line: Vx | 2.082260e-06 | 1.538428e-06 | PASS (<=5e-5) |
| Line: Vz | 1.429283e-06 | 7.414452e-07 | PASS (<=5e-5) |

## p2_aniso_grid_tti_bond_har

Reference: `/data/lihl/code/cgfd2d-cpu/dev/benchmark/reference_output/p2_aniso_grid_tti_bond_har`  
Candidate: `dev/benchmark/output/p2_aniso_grid_tti_bond_har`

- Overall: **PASS**; worst `max_abs/max|ref|` = 4.292344e-06; worst `rel_L2` = 1.915265e-06; structural check (dims/vars/attrs/file sets): PASS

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
| volume.nc: Vx | 9.879600e-07 | 7.822397e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 1.316231e-06 | 5.837141e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 1.247903e-07 | 2.703650e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 3.118218e-07 | 4.592364e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 3.481224e-07 | 5.175346e-07 | PASS (<=5e-5) |
| Station: Txx | 5.654298e-07 | 3.004550e-07 | PASS (<=5e-5) |
| Station: Txz | 1.659051e-06 | 1.049370e-06 | PASS (<=5e-5) |
| Station: Tzz | 2.710009e-07 | 1.685667e-07 | PASS (<=5e-5) |
| Station: Vx | 5.403740e-07 | 3.662067e-07 | PASS (<=5e-5) |
| Station: Vz | 1.032223e-06 | 8.132691e-07 | PASS (<=5e-5) |
| Line: Txx | 1.412783e-07 | 8.979526e-08 | PASS (<=5e-5) |
| Line: Txz | 2.458950e-06 | 1.104806e-06 | PASS (<=5e-5) |
| Line: Tzz | 1.824249e-07 | 1.309913e-07 | PASS (<=5e-5) |
| Line: Vx | 4.292344e-06 | 1.915265e-06 | PASS (<=5e-5) |
| Line: Vz | 1.034023e-06 | 6.502403e-07 | PASS (<=5e-5) |

## p2_aniso_grid_tti_bond_loc

Reference: `/data/lihl/code/cgfd2d-cpu/dev/benchmark/reference_output/p2_aniso_grid_tti_bond_loc`  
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

## p2_aniso_grid_tti_thomsen_ari

Reference: `/data/lihl/code/cgfd2d-cpu/dev/benchmark/reference_output/p2_aniso_grid_tti_thomsen_ari`  
Candidate: `dev/benchmark/output/p2_aniso_grid_tti_thomsen_ari`

- Overall: **PASS**; worst `max_abs/max|ref|` = 2.301755e-06; worst `rel_L2` = 1.817255e-06; structural check (dims/vars/attrs/file sets): PASS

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
| volume.nc: Vx | 1.317301e-06 | 8.921756e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 9.247114e-07 | 4.981854e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 2.173316e-07 | 3.580221e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 1.158803e-07 | 2.835657e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 2.759799e-07 | 4.515274e-07 | PASS (<=5e-5) |
| Station: Txx | 6.708147e-07 | 3.340274e-07 | PASS (<=5e-5) |
| Station: Txz | 1.795673e-06 | 1.036529e-06 | PASS (<=5e-5) |
| Station: Tzz | 3.239785e-07 | 1.836281e-07 | PASS (<=5e-5) |
| Station: Vx | 7.587846e-07 | 4.799378e-07 | PASS (<=5e-5) |
| Station: Vz | 5.782465e-07 | 4.935190e-07 | PASS (<=5e-5) |
| Line: Txx | 1.841238e-07 | 9.475694e-08 | PASS (<=5e-5) |
| Line: Txz | 1.889778e-06 | 8.680439e-07 | PASS (<=5e-5) |
| Line: Tzz | 1.782407e-07 | 1.112668e-07 | PASS (<=5e-5) |
| Line: Vx | 2.301755e-06 | 1.817255e-06 | PASS (<=5e-5) |
| Line: Vz | 7.673987e-07 | 5.542075e-07 | PASS (<=5e-5) |

## p2_aniso_grid_tti_thomsen_har

Reference: `/data/lihl/code/cgfd2d-cpu/dev/benchmark/reference_output/p2_aniso_grid_tti_thomsen_har`  
Candidate: `dev/benchmark/output/p2_aniso_grid_tti_thomsen_har`

- Overall: **PASS**; worst `max_abs/max|ref|` = 2.300229e-06; worst `rel_L2` = 1.672695e-06; structural check (dims/vars/attrs/file sets): PASS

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
| volume.nc: Vx | 1.515906e-06 | 7.461733e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 1.493197e-06 | 5.903983e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 2.309445e-07 | 3.456441e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 3.088660e-07 | 3.713902e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 2.360847e-07 | 4.426254e-07 | PASS (<=5e-5) |
| Station: Txx | 7.547091e-07 | 3.278191e-07 | PASS (<=5e-5) |
| Station: Txz | 2.111170e-06 | 1.292852e-06 | PASS (<=5e-5) |
| Station: Tzz | 3.235611e-07 | 1.810697e-07 | PASS (<=5e-5) |
| Station: Vx | 8.852037e-07 | 4.900223e-07 | PASS (<=5e-5) |
| Station: Vz | 1.123973e-06 | 8.297247e-07 | PASS (<=5e-5) |
| Line: Txx | 2.761880e-07 | 1.218721e-07 | PASS (<=5e-5) |
| Line: Txz | 1.333023e-06 | 9.222562e-07 | PASS (<=5e-5) |
| Line: Tzz | 2.674151e-07 | 1.556848e-07 | PASS (<=5e-5) |
| Line: Vx | 2.300229e-06 | 1.672695e-06 | PASS (<=5e-5) |
| Line: Vz | 1.918428e-06 | 7.180690e-07 | PASS (<=5e-5) |

## p2_aniso_grid_tti_thomsen_loc

Reference: `/data/lihl/code/cgfd2d-cpu/dev/benchmark/reference_output/p2_aniso_grid_tti_thomsen_loc`  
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

Reference: `/data/lihl/code/cgfd2d-cpu/dev/benchmark/reference_output/p2_aniso_import`  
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

Reference: `/data/lihl/code/cgfd2d-cpu/dev/benchmark/reference_output/p2_aniso_layer_cij_ari`  
Candidate: `dev/benchmark/output/p2_aniso_layer_cij_ari`

- Overall: **PASS**; worst `max_abs/max|ref|` = 2.679444e-06; worst `rel_L2` = 1.630577e-06; structural check (dims/vars/attrs/file sets): PASS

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
| volume.nc: Vx | 1.277059e-06 | 8.085813e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 1.217081e-06 | 5.035127e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 2.246524e-07 | 3.938633e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 2.552449e-07 | 3.739559e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 3.640182e-07 | 4.817921e-07 | PASS (<=5e-5) |
| Station: Txx | 4.842112e-07 | 2.759482e-07 | PASS (<=5e-5) |
| Station: Txz | 2.679444e-06 | 1.114591e-06 | PASS (<=5e-5) |
| Station: Tzz | 6.014960e-07 | 2.836918e-07 | PASS (<=5e-5) |
| Station: Vx | 7.565574e-07 | 4.743049e-07 | PASS (<=5e-5) |
| Station: Vz | 1.255472e-06 | 8.607111e-07 | PASS (<=5e-5) |
| Line: Txx | 1.893493e-07 | 9.780036e-08 | PASS (<=5e-5) |
| Line: Txz | 1.068944e-06 | 6.780697e-07 | PASS (<=5e-5) |
| Line: Tzz | 2.698516e-07 | 1.659114e-07 | PASS (<=5e-5) |
| Line: Vx | 1.875006e-06 | 1.630577e-06 | PASS (<=5e-5) |
| Line: Vz | 1.081308e-06 | 6.019534e-07 | PASS (<=5e-5) |

## p2_aniso_layer_cij_har

Reference: `/data/lihl/code/cgfd2d-cpu/dev/benchmark/reference_output/p2_aniso_layer_cij_har`  
Candidate: `dev/benchmark/output/p2_aniso_layer_cij_har`

- Overall: **PASS**; worst `max_abs/max|ref|` = 2.314933e-06; worst `rel_L2` = 1.580279e-06; structural check (dims/vars/attrs/file sets): PASS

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
| volume.nc: Vx | 1.111129e-06 | 7.821585e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 1.363712e-06 | 4.611585e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 3.369908e-07 | 4.173922e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 1.021035e-07 | 2.392219e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 2.196536e-07 | 4.002213e-07 | PASS (<=5e-5) |
| Station: Txx | 6.704736e-07 | 3.705218e-07 | PASS (<=5e-5) |
| Station: Txz | 2.105435e-06 | 1.066457e-06 | PASS (<=5e-5) |
| Station: Tzz | 2.187151e-07 | 1.386611e-07 | PASS (<=5e-5) |
| Station: Vx | 1.101049e-06 | 5.245316e-07 | PASS (<=5e-5) |
| Station: Vz | 1.177730e-06 | 6.207442e-07 | PASS (<=5e-5) |
| Line: Txx | 2.840168e-07 | 1.259218e-07 | PASS (<=5e-5) |
| Line: Txz | 1.959181e-06 | 1.130532e-06 | PASS (<=5e-5) |
| Line: Tzz | 1.799030e-07 | 8.198655e-08 | PASS (<=5e-5) |
| Line: Vx | 2.314933e-06 | 1.580279e-06 | PASS (<=5e-5) |
| Line: Vz | 1.024573e-06 | 5.560483e-07 | PASS (<=5e-5) |

## p2_aniso_layer_cij_loc

Reference: `/data/lihl/code/cgfd2d-cpu/dev/benchmark/reference_output/p2_aniso_layer_cij_loc`  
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

## p2_aniso_layer_tti_bond_ari

Reference: `/data/lihl/code/cgfd2d-cpu/dev/benchmark/reference_output/p2_aniso_layer_tti_bond_ari`  
Candidate: `dev/benchmark/output/p2_aniso_layer_tti_bond_ari`

- Overall: **PASS**; worst `max_abs/max|ref|` = 2.776725e-06; worst `rel_L2` = 1.986094e-06; structural check (dims/vars/attrs/file sets): PASS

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
| volume.nc: Vx | 1.579745e-06 | 7.679525e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 2.658114e-06 | 5.765438e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 2.211812e-07 | 3.585331e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 2.336027e-07 | 3.467833e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 2.608458e-07 | 4.167749e-07 | PASS (<=5e-5) |
| Station: Txx | 6.030449e-07 | 3.334854e-07 | PASS (<=5e-5) |
| Station: Txz | 2.243348e-06 | 1.004708e-06 | PASS (<=5e-5) |
| Station: Tzz | 2.158751e-07 | 1.462984e-07 | PASS (<=5e-5) |
| Station: Vx | 1.321646e-06 | 5.774966e-07 | PASS (<=5e-5) |
| Station: Vz | 1.133500e-06 | 5.675150e-07 | PASS (<=5e-5) |
| Line: Txx | 2.823547e-07 | 1.003138e-07 | PASS (<=5e-5) |
| Line: Txz | 2.009021e-06 | 1.121731e-06 | PASS (<=5e-5) |
| Line: Tzz | 3.628348e-07 | 1.385741e-07 | PASS (<=5e-5) |
| Line: Vx | 2.776725e-06 | 1.986094e-06 | PASS (<=5e-5) |
| Line: Vz | 1.354751e-06 | 6.801930e-07 | PASS (<=5e-5) |

## p2_aniso_layer_tti_bond_har

Reference: `/data/lihl/code/cgfd2d-cpu/dev/benchmark/reference_output/p2_aniso_layer_tti_bond_har`  
Candidate: `dev/benchmark/output/p2_aniso_layer_tti_bond_har`

- Overall: **PASS**; worst `max_abs/max|ref|` = 3.258422e-06; worst `rel_L2` = 1.856744e-06; structural check (dims/vars/attrs/file sets): PASS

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
| volume.nc: Vx | 1.030918e-06 | 7.281609e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 1.015946e-06 | 5.359975e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 1.658990e-07 | 3.311604e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 2.141450e-07 | 3.650945e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 2.409341e-07 | 4.238336e-07 | PASS (<=5e-5) |
| Station: Txx | 5.170106e-07 | 3.324802e-07 | PASS (<=5e-5) |
| Station: Txz | 3.258422e-06 | 1.391961e-06 | PASS (<=5e-5) |
| Station: Tzz | 2.158985e-07 | 1.651724e-07 | PASS (<=5e-5) |
| Station: Vx | 1.033907e-06 | 5.171482e-07 | PASS (<=5e-5) |
| Station: Vz | 1.800432e-06 | 9.051608e-07 | PASS (<=5e-5) |
| Line: Txx | 1.882297e-07 | 8.902828e-08 | PASS (<=5e-5) |
| Line: Txz | 2.787532e-06 | 1.339475e-06 | PASS (<=5e-5) |
| Line: Tzz | 1.814196e-07 | 1.094038e-07 | PASS (<=5e-5) |
| Line: Vx | 2.762202e-06 | 1.856744e-06 | PASS (<=5e-5) |
| Line: Vz | 2.313984e-06 | 8.742447e-07 | PASS (<=5e-5) |

## p2_aniso_layer_tti_bond_loc

Reference: `/data/lihl/code/cgfd2d-cpu/dev/benchmark/reference_output/p2_aniso_layer_tti_bond_loc`  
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

## p2_aniso_layer_tti_thomsen_ari

Reference: `/data/lihl/code/cgfd2d-cpu/dev/benchmark/reference_output/p2_aniso_layer_tti_thomsen_ari`  
Candidate: `dev/benchmark/output/p2_aniso_layer_tti_thomsen_ari`

- Overall: **PASS**; worst `max_abs/max|ref|` = 2.906087e-06; worst `rel_L2` = 1.661679e-06; structural check (dims/vars/attrs/file sets): PASS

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
| volume.nc: Vx | 1.386940e-06 | 8.281195e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 9.345480e-07 | 4.970246e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 2.166413e-07 | 3.442357e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 2.454928e-07 | 3.411933e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 2.065544e-07 | 4.371721e-07 | PASS (<=5e-5) |
| Station: Txx | 5.806019e-07 | 3.335052e-07 | PASS (<=5e-5) |
| Station: Txz | 1.453883e-06 | 9.764688e-07 | PASS (<=5e-5) |
| Station: Tzz | 4.343753e-07 | 2.426489e-07 | PASS (<=5e-5) |
| Station: Vx | 9.268160e-07 | 4.482403e-07 | PASS (<=5e-5) |
| Station: Vz | 1.475949e-06 | 6.947250e-07 | PASS (<=5e-5) |
| Line: Txx | 1.837732e-07 | 1.004052e-07 | PASS (<=5e-5) |
| Line: Txz | 2.670554e-06 | 1.189496e-06 | PASS (<=5e-5) |
| Line: Tzz | 1.766196e-07 | 1.021571e-07 | PASS (<=5e-5) |
| Line: Vx | 2.906087e-06 | 1.661679e-06 | PASS (<=5e-5) |
| Line: Vz | 1.890405e-06 | 8.216127e-07 | PASS (<=5e-5) |

## p2_aniso_layer_tti_thomsen_har

Reference: `/data/lihl/code/cgfd2d-cpu/dev/benchmark/reference_output/p2_aniso_layer_tti_thomsen_har`  
Candidate: `dev/benchmark/output/p2_aniso_layer_tti_thomsen_har`

- Overall: **PASS**; worst `max_abs/max|ref|` = 2.405300e-06; worst `rel_L2` = 1.608135e-06; structural check (dims/vars/attrs/file sets): PASS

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
| volume.nc: Vx | 1.220414e-06 | 8.255497e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 1.098672e-06 | 4.838415e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 2.166600e-07 | 3.495249e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 1.568413e-07 | 3.088289e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 4.289631e-07 | 5.050329e-07 | PASS (<=5e-5) |
| Station: Txx | 7.469532e-07 | 2.983415e-07 | PASS (<=5e-5) |
| Station: Txz | 1.379649e-06 | 8.281000e-07 | PASS (<=5e-5) |
| Station: Tzz | 2.714230e-07 | 1.996307e-07 | PASS (<=5e-5) |
| Station: Vx | 6.458236e-07 | 4.628886e-07 | PASS (<=5e-5) |
| Station: Vz | 1.033150e-06 | 6.659691e-07 | PASS (<=5e-5) |
| Line: Txx | 1.837688e-07 | 1.079763e-07 | PASS (<=5e-5) |
| Line: Txz | 2.309766e-06 | 9.865864e-07 | PASS (<=5e-5) |
| Line: Tzz | 1.766689e-07 | 9.640315e-08 | PASS (<=5e-5) |
| Line: Vx | 2.405300e-06 | 1.608135e-06 | PASS (<=5e-5) |
| Line: Vz | 1.122822e-06 | 5.962342e-07 | PASS (<=5e-5) |

## p2_aniso_layer_tti_thomsen_loc

Reference: `/data/lihl/code/cgfd2d-cpu/dev/benchmark/reference_output/p2_aniso_layer_tti_thomsen_loc`  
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

## p2_eliso_grid_ari

Reference: `/data/lihl/code/cgfd2d-cpu/dev/benchmark/reference_output/p2_eliso_grid_ari`  
Candidate: `dev/benchmark/output/p2_eliso_grid_ari`

- Overall: **PASS**; worst `max_abs/max|ref|` = 3.159170e-06; worst `rel_L2` = 2.758517e-06; structural check (dims/vars/attrs/file sets): PASS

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
| volume.nc: Vx | 1.219570e-06 | 8.384030e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 1.398443e-06 | 5.319314e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 1.034709e-07 | 2.906138e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 2.047007e-07 | 3.034331e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 3.256493e-07 | 4.601585e-07 | PASS (<=5e-5) |
| Station: Exx | 4.143683e-07 | 2.200535e-07 | PASS (<=5e-5) |
| Station: Exz | 2.831591e-06 | 1.196691e-06 | PASS (<=5e-5) |
| Station: Ezz | 2.278042e-07 | 1.421425e-07 | PASS (<=5e-5) |
| Station: Txx | 5.720068e-07 | 2.823008e-07 | PASS (<=5e-5) |
| Station: Txz | 2.834069e-06 | 1.197484e-06 | PASS (<=5e-5) |
| Station: Tzz | 2.637719e-07 | 1.700340e-07 | PASS (<=5e-5) |
| Station: Vx | 9.863033e-07 | 4.862400e-07 | PASS (<=5e-5) |
| Station: Vz | 7.430669e-07 | 5.049053e-07 | PASS (<=5e-5) |
| Line: Txx | 1.713654e-07 | 9.691133e-08 | PASS (<=5e-5) |
| Line: Txz | 3.159170e-06 | 2.758517e-06 | PASS (<=5e-5) |
| Line: Tzz | 1.753869e-07 | 7.358162e-08 | PASS (<=5e-5) |
| Line: Vx | 1.182454e-06 | 1.174068e-06 | PASS (<=5e-5) |
| Line: Vz | 1.302667e-06 | 6.837320e-07 | PASS (<=5e-5) |

## p2_eliso_grid_har

Reference: `/data/lihl/code/cgfd2d-cpu/dev/benchmark/reference_output/p2_eliso_grid_har`  
Candidate: `dev/benchmark/output/p2_eliso_grid_har`

- Overall: **PASS**; worst `max_abs/max|ref|` = 4.203575e-06; worst `rel_L2` = 2.688072e-06; structural check (dims/vars/attrs/file sets): PASS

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
| volume.nc: Vx | 1.631162e-06 | 1.015144e-06 | PASS (<=5e-5) |
| volume.nc: Vz | 1.902303e-06 | 6.150010e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 1.254510e-07 | 3.039743e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 2.045082e-07 | 2.959788e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 2.441168e-07 | 4.334130e-07 | PASS (<=5e-5) |
| Station: Exx | 6.214145e-07 | 3.658197e-07 | PASS (<=5e-5) |
| Station: Exz | 1.944257e-06 | 1.074725e-06 | PASS (<=5e-5) |
| Station: Ezz | 2.274724e-07 | 1.602978e-07 | PASS (<=5e-5) |
| Station: Txx | 7.149317e-07 | 4.731077e-07 | PASS (<=5e-5) |
| Station: Txz | 1.940678e-06 | 1.074916e-06 | PASS (<=5e-5) |
| Station: Tzz | 3.158921e-07 | 1.897896e-07 | PASS (<=5e-5) |
| Station: Vx | 6.902368e-07 | 4.414779e-07 | PASS (<=5e-5) |
| Station: Vz | 7.516839e-07 | 5.502559e-07 | PASS (<=5e-5) |
| Line: Txx | 1.713642e-07 | 8.319375e-08 | PASS (<=5e-5) |
| Line: Txz | 4.203575e-06 | 2.688072e-06 | PASS (<=5e-5) |
| Line: Tzz | 2.631585e-07 | 1.408004e-07 | PASS (<=5e-5) |
| Line: Vx | 2.853424e-06 | 1.929417e-06 | PASS (<=5e-5) |
| Line: Vz | 1.163067e-06 | 6.818963e-07 | PASS (<=5e-5) |

## p2_eliso_layer_ari

Reference: `/data/lihl/code/cgfd2d-cpu/dev/benchmark/reference_output/p2_eliso_layer_ari`  
Candidate: `dev/benchmark/output/p2_eliso_layer_ari`

- Overall: **PASS**; worst `max_abs/max|ref|` = 3.908362e-06; worst `rel_L2` = 2.975710e-06; structural check (dims/vars/attrs/file sets): PASS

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
| volume.nc: Vx | 2.707113e-06 | 1.105491e-06 | PASS (<=5e-5) |
| volume.nc: Vz | 2.690690e-06 | 6.105439e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 1.445295e-07 | 2.731134e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 1.222550e-07 | 3.403272e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 2.940230e-07 | 4.636770e-07 | PASS (<=5e-5) |
| Station: Exx | 2.754814e-07 | 1.758255e-07 | PASS (<=5e-5) |
| Station: Exz | 1.643399e-06 | 9.604056e-07 | PASS (<=5e-5) |
| Station: Ezz | 2.890041e-07 | 1.709463e-07 | PASS (<=5e-5) |
| Station: Txx | 3.551684e-07 | 2.365944e-07 | PASS (<=5e-5) |
| Station: Txz | 1.628223e-06 | 9.580011e-07 | PASS (<=5e-5) |
| Station: Tzz | 3.201580e-07 | 2.083345e-07 | PASS (<=5e-5) |
| Station: Vx | 6.944826e-07 | 3.769073e-07 | PASS (<=5e-5) |
| Station: Vz | 1.298290e-06 | 5.907226e-07 | PASS (<=5e-5) |
| Line: Txx | 1.710060e-07 | 9.387892e-08 | PASS (<=5e-5) |
| Line: Txz | 3.908362e-06 | 2.975710e-06 | PASS (<=5e-5) |
| Line: Tzz | 2.601406e-07 | 9.712770e-08 | PASS (<=5e-5) |
| Line: Vx | 2.636532e-06 | 1.781526e-06 | PASS (<=5e-5) |
| Line: Vz | 1.497113e-06 | 7.812881e-07 | PASS (<=5e-5) |

## p2_eliso_layer_har

Reference: `/data/lihl/code/cgfd2d-cpu/dev/benchmark/reference_output/p2_eliso_layer_har`  
Candidate: `dev/benchmark/output/p2_eliso_layer_har`

- Overall: **PASS**; worst `max_abs/max|ref|` = 3.813751e-06; worst `rel_L2` = 2.007796e-06; structural check (dims/vars/attrs/file sets): PASS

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
| volume.nc: Vx | 1.376052e-06 | 8.352150e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 1.618943e-06 | 5.814799e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 6.001464e-07 | 6.055168e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 5.145464e-07 | 4.603214e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 3.293612e-07 | 4.723175e-07 | PASS (<=5e-5) |
| Station: Exx | 6.887584e-07 | 4.273481e-07 | PASS (<=5e-5) |
| Station: Exz | 3.399855e-06 | 1.107533e-06 | PASS (<=5e-5) |
| Station: Ezz | 2.311811e-07 | 1.641992e-07 | PASS (<=5e-5) |
| Station: Txx | 7.818469e-07 | 5.608781e-07 | PASS (<=5e-5) |
| Station: Txz | 3.368459e-06 | 1.107684e-06 | PASS (<=5e-5) |
| Station: Tzz | 3.200919e-07 | 1.834836e-07 | PASS (<=5e-5) |
| Station: Vx | 7.910264e-07 | 5.161577e-07 | PASS (<=5e-5) |
| Station: Vz | 7.913371e-07 | 4.487756e-07 | PASS (<=5e-5) |
| Line: Txx | 3.420188e-07 | 2.687551e-07 | PASS (<=5e-5) |
| Line: Txz | 2.873061e-06 | 2.007796e-06 | PASS (<=5e-5) |
| Line: Tzz | 2.602548e-07 | 1.623114e-07 | PASS (<=5e-5) |
| Line: Vx | 3.813751e-06 | 1.689520e-06 | PASS (<=5e-5) |
| Line: Vz | 9.667343e-07 | 6.650965e-07 | PASS (<=5e-5) |

## p2_visco_gmb_ablexp

Reference: `/data/lihl/code/cgfd2d-cpu/dev/benchmark/reference_output/p2_visco_gmb_ablexp`  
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

Reference: `/data/lihl/code/cgfd2d-cpu/dev/benchmark/reference_output/p2_visco_gmb_code`  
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

Reference: `/data/lihl/code/cgfd2d-cpu/dev/benchmark/reference_output/p2_visco_gmb_import`  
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

Reference: `/data/lihl/code/cgfd2d-cpu/dev/benchmark/reference_output/p2_visco_graves_code`  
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

Reference: `/data/lihl/code/cgfd2d-cpu/dev/benchmark/reference_output/p2_vti_code`  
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

Reference: `/data/lihl/code/cgfd2d-cpu/dev/benchmark/reference_output/p2_vti_grid_cij_ari`  
Candidate: `dev/benchmark/output/p2_vti_grid_cij_ari`

- Overall: **PASS**; worst `max_abs/max|ref|` = 3.324246e-06; worst `rel_L2` = 2.178775e-06; structural check (dims/vars/attrs/file sets): PASS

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
| volume.nc: Vx | 1.002826e-06 | 6.819033e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 1.760195e-06 | 6.360679e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 1.683941e-07 | 2.806065e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 2.073715e-07 | 3.171802e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 1.760078e-07 | 4.016711e-07 | PASS (<=5e-5) |
| Station: Txx | 5.171918e-07 | 3.165336e-07 | PASS (<=5e-5) |
| Station: Txz | 1.147976e-06 | 7.643734e-07 | PASS (<=5e-5) |
| Station: Tzz | 2.161538e-07 | 1.453033e-07 | PASS (<=5e-5) |
| Station: Vx | 1.228338e-06 | 4.731189e-07 | PASS (<=5e-5) |
| Station: Vz | 8.696311e-07 | 5.679740e-07 | PASS (<=5e-5) |
| Line: Txx | 9.498589e-08 | 7.983670e-08 | PASS (<=5e-5) |
| Line: Txz | 3.324246e-06 | 2.178775e-06 | PASS (<=5e-5) |
| Line: Tzz | 1.806761e-07 | 9.148393e-08 | PASS (<=5e-5) |
| Line: Vx | 2.685802e-06 | 1.578297e-06 | PASS (<=5e-5) |
| Line: Vz | 1.732044e-06 | 7.179221e-07 | PASS (<=5e-5) |

## p2_vti_grid_cij_har

Reference: `/data/lihl/code/cgfd2d-cpu/dev/benchmark/reference_output/p2_vti_grid_cij_har`  
Candidate: `dev/benchmark/output/p2_vti_grid_cij_har`

- Overall: **PASS**; worst `max_abs/max|ref|` = 4.270011e-06; worst `rel_L2` = 2.516065e-06; structural check (dims/vars/attrs/file sets): PASS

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
| volume.nc: Vx | 1.002128e-06 | 7.459854e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 8.492415e-07 | 5.131732e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 2.245493e-07 | 3.509054e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 1.684640e-07 | 3.362350e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 1.759767e-07 | 4.245801e-07 | PASS (<=5e-5) |
| Station: Txx | 3.447907e-07 | 2.650090e-07 | PASS (<=5e-5) |
| Station: Txz | 2.103240e-06 | 1.041614e-06 | PASS (<=5e-5) |
| Station: Tzz | 2.970588e-07 | 1.808749e-07 | PASS (<=5e-5) |
| Station: Vx | 8.643076e-07 | 5.049350e-07 | PASS (<=5e-5) |
| Station: Vz | 1.429596e-06 | 8.472540e-07 | PASS (<=5e-5) |
| Line: Txx | 1.899741e-07 | 1.191680e-07 | PASS (<=5e-5) |
| Line: Txz | 4.270011e-06 | 2.516065e-06 | PASS (<=5e-5) |
| Line: Tzz | 2.710378e-07 | 1.115076e-07 | PASS (<=5e-5) |
| Line: Vx | 2.407282e-06 | 1.770538e-06 | PASS (<=5e-5) |
| Line: Vz | 1.140459e-06 | 6.516008e-07 | PASS (<=5e-5) |

## p2_vti_grid_cij_loc

Reference: `/data/lihl/code/cgfd2d-cpu/dev/benchmark/reference_output/p2_vti_grid_cij_loc`  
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

## p2_vti_grid_prem_ari

Reference: `/data/lihl/code/cgfd2d-cpu/dev/benchmark/reference_output/p2_vti_grid_prem_ari`  
Candidate: `dev/benchmark/output/p2_vti_grid_prem_ari`

- Overall: **PASS**; worst `max_abs/max|ref|` = 5.047487e-06; worst `rel_L2` = 2.964027e-06; structural check (dims/vars/attrs/file sets): PASS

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
| volume.nc: Vx | 1.480517e-06 | 8.408342e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 1.333082e-06 | 4.567795e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 2.147988e-07 | 3.585239e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 3.067315e-07 | 3.769634e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 3.424220e-07 | 4.783802e-07 | PASS (<=5e-5) |
| Station: Txx | 5.539260e-07 | 3.217220e-07 | PASS (<=5e-5) |
| Station: Txz | 2.431392e-06 | 8.504167e-07 | PASS (<=5e-5) |
| Station: Tzz | 4.253282e-07 | 2.138794e-07 | PASS (<=5e-5) |
| Station: Vx | 1.111140e-06 | 4.658847e-07 | PASS (<=5e-5) |
| Station: Vz | 1.336779e-06 | 5.890248e-07 | PASS (<=5e-5) |
| Line: Txx | 1.826588e-07 | 9.104096e-08 | PASS (<=5e-5) |
| Line: Txz | 5.047487e-06 | 2.964027e-06 | PASS (<=5e-5) |
| Line: Tzz | 1.774390e-07 | 1.259121e-07 | PASS (<=5e-5) |
| Line: Vx | 3.304893e-06 | 1.857619e-06 | PASS (<=5e-5) |
| Line: Vz | 1.368813e-06 | 6.380042e-07 | PASS (<=5e-5) |

## p2_vti_grid_prem_har

Reference: `/data/lihl/code/cgfd2d-cpu/dev/benchmark/reference_output/p2_vti_grid_prem_har`  
Candidate: `dev/benchmark/output/p2_vti_grid_prem_har`

- Overall: **PASS**; worst `max_abs/max|ref|` = 3.043332e-06; worst `rel_L2` = 2.044820e-06; structural check (dims/vars/attrs/file sets): PASS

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
| volume.nc: Vx | 1.596534e-06 | 7.730232e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 1.109643e-06 | 4.663124e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 4.296807e-07 | 4.302233e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 3.065276e-07 | 3.634159e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 2.567322e-07 | 4.482713e-07 | PASS (<=5e-5) |
| Station: Txx | 3.956607e-07 | 2.765890e-07 | PASS (<=5e-5) |
| Station: Txz | 2.706759e-06 | 1.245192e-06 | PASS (<=5e-5) |
| Station: Tzz | 3.186176e-07 | 2.028421e-07 | PASS (<=5e-5) |
| Station: Vx | 8.480212e-07 | 5.037580e-07 | PASS (<=5e-5) |
| Station: Vz | 7.716563e-07 | 5.213505e-07 | PASS (<=5e-5) |
| Line: Txx | 2.739878e-07 | 1.779751e-07 | PASS (<=5e-5) |
| Line: Txz | 3.043332e-06 | 2.044820e-06 | PASS (<=5e-5) |
| Line: Tzz | 3.549487e-07 | 1.945668e-07 | PASS (<=5e-5) |
| Line: Vx | 2.257603e-06 | 1.722377e-06 | PASS (<=5e-5) |
| Line: Vz | 9.695068e-07 | 5.476109e-07 | PASS (<=5e-5) |

## p2_vti_grid_prem_loc

Reference: `/data/lihl/code/cgfd2d-cpu/dev/benchmark/reference_output/p2_vti_grid_prem_loc`  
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

## p2_vti_grid_thomsen_ari

Reference: `/data/lihl/code/cgfd2d-cpu/dev/benchmark/reference_output/p2_vti_grid_thomsen_ari`  
Candidate: `dev/benchmark/output/p2_vti_grid_thomsen_ari`

- Overall: **PASS**; worst `max_abs/max|ref|` = 3.416294e-06; worst `rel_L2` = 2.300761e-06; structural check (dims/vars/attrs/file sets): PASS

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
| volume.nc: Vx | 1.087725e-06 | 8.897185e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 1.711994e-06 | 5.900096e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 3.286393e-07 | 4.937367e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 1.277574e-07 | 2.928972e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 2.285047e-07 | 4.660403e-07 | PASS (<=5e-5) |
| Station: Txx | 8.090287e-07 | 4.984702e-07 | PASS (<=5e-5) |
| Station: Txz | 2.223907e-06 | 1.154109e-06 | PASS (<=5e-5) |
| Station: Tzz | 3.754790e-07 | 1.967316e-07 | PASS (<=5e-5) |
| Station: Vx | 9.548903e-07 | 5.798229e-07 | PASS (<=5e-5) |
| Station: Vz | 1.012522e-06 | 6.300204e-07 | PASS (<=5e-5) |
| Line: Txx | 1.856442e-07 | 1.145478e-07 | PASS (<=5e-5) |
| Line: Txz | 3.416294e-06 | 2.300761e-06 | PASS (<=5e-5) |
| Line: Tzz | 1.767498e-07 | 1.123208e-07 | PASS (<=5e-5) |
| Line: Vx | 2.437660e-06 | 1.357804e-06 | PASS (<=5e-5) |
| Line: Vz | 1.497075e-06 | 7.523166e-07 | PASS (<=5e-5) |

## p2_vti_grid_thomsen_har

Reference: `/data/lihl/code/cgfd2d-cpu/dev/benchmark/reference_output/p2_vti_grid_thomsen_har`  
Candidate: `dev/benchmark/output/p2_vti_grid_thomsen_har`

- Overall: **PASS**; worst `max_abs/max|ref|` = 4.446167e-06; worst `rel_L2` = 3.278949e-06; structural check (dims/vars/attrs/file sets): PASS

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
| volume.nc: Vx | 1.147152e-06 | 8.689032e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 1.129257e-06 | 4.814911e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 2.191432e-07 | 3.891217e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 3.063558e-07 | 3.439017e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 3.470235e-07 | 4.933413e-07 | PASS (<=5e-5) |
| Station: Txx | 7.280320e-07 | 4.970422e-07 | PASS (<=5e-5) |
| Station: Txz | 1.588210e-06 | 9.755920e-07 | PASS (<=5e-5) |
| Station: Tzz | 4.283604e-07 | 2.833124e-07 | PASS (<=5e-5) |
| Station: Vx | 1.540554e-06 | 7.911298e-07 | PASS (<=5e-5) |
| Station: Vz | 9.298425e-07 | 5.720698e-07 | PASS (<=5e-5) |
| Line: Txx | 2.784631e-07 | 1.297606e-07 | PASS (<=5e-5) |
| Line: Txz | 4.446167e-06 | 3.278949e-06 | PASS (<=5e-5) |
| Line: Tzz | 1.767932e-07 | 9.975691e-08 | PASS (<=5e-5) |
| Line: Vx | 3.745093e-06 | 2.285008e-06 | PASS (<=5e-5) |
| Line: Vz | 1.192136e-06 | 5.351887e-07 | PASS (<=5e-5) |

## p2_vti_grid_thomsen_loc

Reference: `/data/lihl/code/cgfd2d-cpu/dev/benchmark/reference_output/p2_vti_grid_thomsen_loc`  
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

Reference: `/data/lihl/code/cgfd2d-cpu/dev/benchmark/reference_output/p2_vti_import`  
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

Reference: `/data/lihl/code/cgfd2d-cpu/dev/benchmark/reference_output/p2_vti_layer_cij_ari`  
Candidate: `dev/benchmark/output/p2_vti_layer_cij_ari`

- Overall: **PASS**; worst `max_abs/max|ref|` = 4.457711e-06; worst `rel_L2` = 2.413921e-06; structural check (dims/vars/attrs/file sets): PASS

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
| volume.nc: Vx | 1.054347e-06 | 7.514019e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 7.303292e-07 | 4.373240e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 3.354899e-07 | 4.775486e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 2.072490e-07 | 2.930415e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 2.661242e-07 | 4.625363e-07 | PASS (<=5e-5) |
| Station: Txx | 6.823604e-07 | 3.640306e-07 | PASS (<=5e-5) |
| Station: Txz | 2.409099e-06 | 9.681143e-07 | PASS (<=5e-5) |
| Station: Tzz | 2.962120e-07 | 2.073054e-07 | PASS (<=5e-5) |
| Station: Vx | 9.693255e-07 | 5.275206e-07 | PASS (<=5e-5) |
| Station: Vz | 7.452375e-07 | 4.577260e-07 | PASS (<=5e-5) |
| Line: Txx | 2.371692e-07 | 1.581384e-07 | PASS (<=5e-5) |
| Line: Txz | 4.457711e-06 | 2.413921e-06 | PASS (<=5e-5) |
| Line: Tzz | 8.964319e-08 | 7.456548e-08 | PASS (<=5e-5) |
| Line: Vx | 3.100510e-06 | 1.630927e-06 | PASS (<=5e-5) |
| Line: Vz | 1.214767e-06 | 6.311639e-07 | PASS (<=5e-5) |

## p2_vti_layer_cij_har

Reference: `/data/lihl/code/cgfd2d-cpu/dev/benchmark/reference_output/p2_vti_layer_cij_har`  
Candidate: `dev/benchmark/output/p2_vti_layer_cij_har`

- Overall: **PASS**; worst `max_abs/max|ref|` = 3.226092e-06; worst `rel_L2` = 2.008962e-06; structural check (dims/vars/attrs/file sets): PASS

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
| volume.nc: Vx | 2.135917e-06 | 8.186531e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 1.183714e-06 | 5.007749e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 1.258227e-07 | 3.129014e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 1.100970e-07 | 2.667020e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 2.660634e-07 | 4.524009e-07 | PASS (<=5e-5) |
| Station: Txx | 5.119296e-07 | 3.072899e-07 | PASS (<=5e-5) |
| Station: Txz | 2.452387e-06 | 1.356984e-06 | PASS (<=5e-5) |
| Station: Tzz | 3.231140e-07 | 1.730088e-07 | PASS (<=5e-5) |
| Station: Vx | 1.212903e-06 | 5.406289e-07 | PASS (<=5e-5) |
| Station: Vz | 1.491117e-06 | 7.573335e-07 | PASS (<=5e-5) |
| Line: Txx | 1.897272e-07 | 9.196040e-08 | PASS (<=5e-5) |
| Line: Txz | 3.226092e-06 | 2.008962e-06 | PASS (<=5e-5) |
| Line: Tzz | 1.793048e-07 | 9.783772e-08 | PASS (<=5e-5) |
| Line: Vx | 2.121360e-06 | 1.815071e-06 | PASS (<=5e-5) |
| Line: Vz | 1.041424e-06 | 6.353734e-07 | PASS (<=5e-5) |

## p2_vti_layer_cij_loc

Reference: `/data/lihl/code/cgfd2d-cpu/dev/benchmark/reference_output/p2_vti_layer_cij_loc`  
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

## p2_vti_layer_prem_ari

Reference: `/data/lihl/code/cgfd2d-cpu/dev/benchmark/reference_output/p2_vti_layer_prem_ari`  
Candidate: `dev/benchmark/output/p2_vti_layer_prem_ari`

- Overall: **PASS**; worst `max_abs/max|ref|` = 3.639416e-06; worst `rel_L2` = 2.441489e-06; structural check (dims/vars/attrs/file sets): PASS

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
| volume.nc: Vx | 1.030019e-06 | 8.166219e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 7.875946e-07 | 4.651565e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 4.814723e-07 | 6.194226e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 1.155888e-07 | 2.650184e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 3.467092e-07 | 4.828386e-07 | PASS (<=5e-5) |
| Station: Txx | 8.633541e-07 | 4.374255e-07 | PASS (<=5e-5) |
| Station: Txz | 2.360886e-06 | 1.108442e-06 | PASS (<=5e-5) |
| Station: Tzz | 3.751336e-07 | 1.957768e-07 | PASS (<=5e-5) |
| Station: Vx | 7.401940e-07 | 5.312673e-07 | PASS (<=5e-5) |
| Station: Vz | 1.085859e-06 | 6.344905e-07 | PASS (<=5e-5) |
| Line: Txx | 3.646065e-07 | 2.330337e-07 | PASS (<=5e-5) |
| Line: Txz | 3.639416e-06 | 2.441489e-06 | PASS (<=5e-5) |
| Line: Tzz | 1.756867e-07 | 1.018024e-07 | PASS (<=5e-5) |
| Line: Vx | 3.119764e-06 | 1.862198e-06 | PASS (<=5e-5) |
| Line: Vz | 1.629350e-06 | 6.339268e-07 | PASS (<=5e-5) |

## p2_vti_layer_prem_har

Reference: `/data/lihl/code/cgfd2d-cpu/dev/benchmark/reference_output/p2_vti_layer_prem_har`  
Candidate: `dev/benchmark/output/p2_vti_layer_prem_har`

- Overall: **PASS**; worst `max_abs/max|ref|` = 4.287379e-06; worst `rel_L2` = 2.470180e-06; structural check (dims/vars/attrs/file sets): PASS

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
| volume.nc: Vx | 1.195692e-06 | 8.474902e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 1.023289e-06 | 4.161904e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 4.280636e-07 | 4.746280e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 2.054258e-07 | 2.692031e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 3.464225e-07 | 4.957850e-07 | PASS (<=5e-5) |
| Station: Txx | 7.069521e-07 | 3.371065e-07 | PASS (<=5e-5) |
| Station: Txz | 2.516738e-06 | 9.451367e-07 | PASS (<=5e-5) |
| Station: Tzz | 2.142889e-07 | 1.496178e-07 | PASS (<=5e-5) |
| Station: Vx | 1.015376e-06 | 4.628253e-07 | PASS (<=5e-5) |
| Station: Vz | 1.087793e-06 | 6.005805e-07 | PASS (<=5e-5) |
| Line: Txx | 2.734561e-07 | 1.801161e-07 | PASS (<=5e-5) |
| Line: Txz | 4.287379e-06 | 2.470180e-06 | PASS (<=5e-5) |
| Line: Tzz | 2.636162e-07 | 1.143458e-07 | PASS (<=5e-5) |
| Line: Vx | 2.556848e-06 | 1.550929e-06 | PASS (<=5e-5) |
| Line: Vz | 8.576242e-07 | 6.148732e-07 | PASS (<=5e-5) |

## p2_vti_layer_prem_loc

Reference: `/data/lihl/code/cgfd2d-cpu/dev/benchmark/reference_output/p2_vti_layer_prem_loc`  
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

## p2_vti_layer_thomsen_ari

Reference: `/data/lihl/code/cgfd2d-cpu/dev/benchmark/reference_output/p2_vti_layer_thomsen_ari`  
Candidate: `dev/benchmark/output/p2_vti_layer_thomsen_ari`

- Overall: **PASS**; worst `max_abs/max|ref|` = 2.551938e-06; worst `rel_L2` = 2.080878e-06; structural check (dims/vars/attrs/file sets): PASS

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
| volume.nc: Vx | 1.035298e-06 | 7.761566e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 1.705594e-06 | 5.105480e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 1.261779e-07 | 3.169593e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 4.112509e-07 | 4.691059e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 2.004169e-07 | 4.609143e-07 | PASS (<=5e-5) |
| Station: Txx | 3.195881e-07 | 1.994355e-07 | PASS (<=5e-5) |
| Station: Txz | 2.551938e-06 | 9.126729e-07 | PASS (<=5e-5) |
| Station: Tzz | 4.337896e-07 | 1.889445e-07 | PASS (<=5e-5) |
| Station: Vx | 1.128231e-06 | 5.132549e-07 | PASS (<=5e-5) |
| Station: Vz | 9.429974e-07 | 5.294122e-07 | PASS (<=5e-5) |
| Line: Txx | 9.265653e-08 | 7.840851e-08 | PASS (<=5e-5) |
| Line: Txz | 2.505240e-06 | 2.080878e-06 | PASS (<=5e-5) |
| Line: Tzz | 2.185867e-07 | 2.126341e-07 | PASS (<=5e-5) |
| Line: Vx | 1.890914e-06 | 1.411569e-06 | PASS (<=5e-5) |
| Line: Vz | 8.805478e-07 | 6.333918e-07 | PASS (<=5e-5) |

## p2_vti_layer_thomsen_har

Reference: `/data/lihl/code/cgfd2d-cpu/dev/benchmark/reference_output/p2_vti_layer_thomsen_har`  
Candidate: `dev/benchmark/output/p2_vti_layer_thomsen_har`

- Overall: **PASS**; worst `max_abs/max|ref|` = 3.144224e-06; worst `rel_L2` = 1.913227e-06; structural check (dims/vars/attrs/file sets): PASS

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
| volume.nc: Vx | 1.219005e-06 | 8.081747e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 1.424826e-06 | 5.436212e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 3.274452e-07 | 3.687844e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 1.413126e-07 | 2.857767e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 3.085602e-07 | 4.546583e-07 | PASS (<=5e-5) |
| Station: Txx | 4.797909e-07 | 3.464397e-07 | PASS (<=5e-5) |
| Station: Txz | 2.886028e-06 | 1.545989e-06 | PASS (<=5e-5) |
| Station: Tzz | 3.251894e-07 | 1.885901e-07 | PASS (<=5e-5) |
| Station: Vx | 1.047389e-06 | 4.887371e-07 | PASS (<=5e-5) |
| Station: Vz | 6.663386e-07 | 4.602011e-07 | PASS (<=5e-5) |
| Line: Txx | 2.779664e-07 | 1.437996e-07 | PASS (<=5e-5) |
| Line: Txz | 3.144224e-06 | 1.913227e-06 | PASS (<=5e-5) |
| Line: Tzz | 1.749417e-07 | 8.576565e-08 | PASS (<=5e-5) |
| Line: Vx | 2.658002e-06 | 1.407819e-06 | PASS (<=5e-5) |
| Line: Vz | 7.212579e-07 | 5.172810e-07 | PASS (<=5e-5) |

## p2_vti_layer_thomsen_loc

Reference: `/data/lihl/code/cgfd2d-cpu/dev/benchmark/reference_output/p2_vti_layer_thomsen_loc`  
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

