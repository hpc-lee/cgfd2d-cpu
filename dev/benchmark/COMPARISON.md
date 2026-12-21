# Numerical Comparison (cgfd2d vs Reference Solution)

- Generated: 2026-12-21 04:55:21 UTC
- Reference root: `/data/lihl/code/CGFD2D-elastic/benchmark/output`
- Candidate root: `dev/benchmark/output`
- Precision: FP32 single precision end-to-end
- Error measures per component: `max_abs/max|ref|` = max|new-ref| / max|ref|; `rel_L2` = ||new-ref||_2 / ||ref||_2
- Acceptance criteria: target <= 5e-05, upper limit <= 1e-04 (both measures). Values > upper limit are FAIL.
- SAC components are aggregated over all station files (`SAC station: <cmp>`) and all receiver-line files (`SAC line: <cmp>`) of the case; NetCDF rows are per variable.
- All numbers below are computed by `dev/benchmark/compare_baselines.py` from the actual output files.

## Summary

| Case | Components checked | Worst max_abs/max|ref| | Worst rel_L2 | Structural check | Overall |
|---|---|---|---|---|---|
| b01_cart_cfspml_analytic_code | 26 | 1.204909e-06 | 8.505038e-07 | PASS | PASS |
| b02_cart_ablexp_analytic_code | 26 | 0.000000e+00 | 0.000000e+00 | PASS | PASS |
| b03_import_cfspml_analytic_code | 26 | 1.428960e-06 | 7.610934e-07 | PASS | PASS |
| b04_import_ablexp_analytic_code | 26 | 0.000000e+00 | 0.000000e+00 | PASS | PASS |
| b05_cart_cfspml_discrete_code | 26 | 1.291750e-06 | 8.692662e-07 | PASS | PASS |
| b06_cart_cfspml_analytic_import_media | 26 | 1.693385e-06 | 8.822349e-07 | PASS | PASS |
| b07_cart_cfspml_analytic_layer_media | 26 | 1.204909e-06 | 8.505038e-07 | PASS | PASS |
| b08_cart_cfspml_analytic_grid_media | 26 | 1.204909e-06 | 8.505038e-07 | PASS | PASS |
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
| p2_aniso_code | 30 | 4.781257e-06 | 2.399460e-06 | PASS | PASS |
| p2_aniso_grid_cij_ari | 30 | 2.472657e-06 | 1.523483e-06 | PASS | PASS |
| p2_aniso_grid_cij_har | 30 | 3.070012e-06 | 1.561062e-06 | PASS | PASS |
| p2_aniso_grid_cij_loc | 30 | 3.008429e-06 | 1.577515e-06 | PASS | PASS |
| p2_aniso_grid_iso_tti | 30 | 3.703252e-06 | 2.713529e-06 | PASS | PASS |
| p2_aniso_grid_tti_bond_ari | 30 | 1.744728e-06 | 1.371351e-06 | PASS | PASS |
| p2_aniso_grid_tti_bond_har | 30 | 2.826135e-06 | 1.774585e-06 | PASS | PASS |
| p2_aniso_grid_tti_bond_loc | 30 | 3.748243e-06 | 2.041944e-06 | PASS | PASS |
| p2_aniso_grid_tti_thomsen_ari | 30 | 2.519117e-06 | 1.461511e-06 | PASS | PASS |
| p2_aniso_grid_tti_thomsen_har | 30 | 2.736702e-06 | 1.798848e-06 | PASS | PASS |
| p2_aniso_grid_tti_thomsen_loc | 30 | 1.890892e-06 | 1.275697e-06 | PASS | PASS |
| p2_aniso_grid_vti_tti | 30 | 3.192398e-06 | 1.649640e-06 | PASS | PASS |
| p2_aniso_import | 30 | 3.239350e-06 | 1.806815e-06 | PASS | PASS |
| p2_aniso_layer_cij_ari | 30 | 2.764882e-06 | 1.454291e-06 | PASS | PASS |
| p2_aniso_layer_cij_har | 30 | 2.224740e-06 | 1.383887e-06 | PASS | PASS |
| p2_aniso_layer_cij_loc | 30 | 2.385746e-06 | 1.355993e-06 | PASS | PASS |
| p2_aniso_layer_iso_tti | 30 | 3.780818e-06 | 2.303839e-06 | PASS | PASS |
| p2_aniso_layer_tti_bond_ari | 30 | 2.582548e-06 | 1.774930e-06 | PASS | PASS |
| p2_aniso_layer_tti_bond_har | 30 | 2.446660e-06 | 1.546437e-06 | PASS | PASS |
| p2_aniso_layer_tti_bond_loc | 30 | 3.426757e-06 | 1.464209e-06 | PASS | PASS |
| p2_aniso_layer_tti_thomsen_ari | 30 | 2.016842e-06 | 1.191522e-06 | PASS | PASS |
| p2_aniso_layer_tti_thomsen_har | 30 | 2.069473e-06 | 1.319139e-06 | PASS | PASS |
| p2_aniso_layer_tti_thomsen_loc | 30 | 2.496084e-06 | 1.532801e-06 | PASS | PASS |
| p2_aniso_layer_vti_tti | 30 | 3.935792e-06 | 1.901540e-06 | PASS | PASS |
| p2_eliso_grid_ari | 29 | 3.553935e-06 | 2.140792e-06 | PASS | PASS |
| p2_eliso_grid_har | 29 | 2.728713e-06 | 1.651586e-06 | PASS | PASS |
| p2_eliso_layer_ari | 29 | 2.705247e-06 | 1.959228e-06 | PASS | PASS |
| p2_eliso_layer_har | 29 | 3.506101e-06 | 2.173787e-06 | PASS | PASS |
| p2_visco_gmb_ablexp | 44 | 9.044963e-06 | 6.626054e-06 | PASS | PASS |
| p2_visco_gmb_code | 44 | 6.575123e-06 | 6.799000e-06 | PASS | PASS |
| p2_visco_gmb_import | 44 | 8.255449e-06 | 7.068537e-06 | PASS | PASS |
| p2_visco_graves_code | 27 | 4.972188e-06 | 2.474245e-06 | PASS | PASS |
| p2_vti_code | 28 | 4.781257e-06 | 2.399460e-06 | PASS | PASS |
| p2_vti_grid_cij_ari | 28 | 3.520779e-06 | 1.808366e-06 | PASS | PASS |
| p2_vti_grid_cij_har | 28 | 5.971072e-06 | 2.333438e-06 | PASS | PASS |
| p2_vti_grid_cij_loc | 28 | 2.929263e-06 | 1.821432e-06 | PASS | PASS |
| p2_vti_grid_prem_ari | 28 | 2.380606e-06 | 1.499782e-06 | PASS | PASS |
| p2_vti_grid_prem_har | 28 | 4.201615e-06 | 2.632461e-06 | PASS | PASS |
| p2_vti_grid_prem_loc | 28 | 3.602066e-06 | 1.666999e-06 | PASS | PASS |
| p2_vti_grid_thomsen_ari | 28 | 3.192398e-06 | 1.649640e-06 | PASS | PASS |
| p2_vti_grid_thomsen_har | 28 | 3.203855e-06 | 1.854180e-06 | PASS | PASS |
| p2_vti_grid_thomsen_loc | 28 | 3.883425e-06 | 1.975382e-06 | PASS | PASS |
| p2_vti_import | 28 | 3.526979e-06 | 2.144941e-06 | PASS | PASS |
| p2_vti_layer_cij_ari | 28 | 2.963363e-06 | 1.881799e-06 | PASS | PASS |
| p2_vti_layer_cij_har | 28 | 4.384797e-06 | 2.049287e-06 | PASS | PASS |
| p2_vti_layer_cij_loc | 28 | 4.070031e-06 | 2.197651e-06 | PASS | PASS |
| p2_vti_layer_prem_ari | 28 | 3.301181e-06 | 1.713456e-06 | PASS | PASS |
| p2_vti_layer_prem_har | 28 | 4.423056e-06 | 2.859330e-06 | PASS | PASS |
| p2_vti_layer_prem_loc | 28 | 2.867710e-06 | 1.670950e-06 | PASS | PASS |
| p2_vti_layer_thomsen_ari | 28 | 2.950616e-06 | 1.505255e-06 | PASS | PASS |
| p2_vti_layer_thomsen_har | 28 | 2.886028e-06 | 1.428758e-06 | PASS | PASS |
| p2_vti_layer_thomsen_loc | 28 | 5.025403e-06 | 2.655640e-06 | PASS | PASS |

## b01_cart_cfspml_analytic_code

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/b01_cart_cfspml_analytic_code`  
Candidate: `dev/benchmark/output/b01_cart_cfspml_analytic_code`

- Overall: **PASS**; worst `max_abs/max|ref|` = 1.204909e-06; worst `rel_L2` = 8.505038e-07; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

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
| volume_vel.nc: Vx | 2.046027e-07 | 1.651719e-07 | PASS (<=5e-5) |
| volume_vel.nc: Vz | 1.263905e-07 | 1.597691e-07 | PASS (<=5e-5) |
| SAC station: Exx | 8.829376e-09 | 1.413807e-09 | PASS (<=5e-5) |
| SAC station: Exz | 5.168769e-09 | 7.679810e-10 | PASS (<=5e-5) |
| SAC station: Ezz | 3.355078e-09 | 5.228940e-10 | PASS (<=5e-5) |
| SAC station: Txx | 8.896486e-09 | 1.417622e-09 | PASS (<=5e-5) |
| SAC station: Txz | 5.169129e-09 | 7.679863e-10 | PASS (<=5e-5) |
| SAC station: Tzz | 2.927325e-09 | 5.808959e-10 | PASS (<=5e-5) |
| SAC station: Vx | 6.700102e-09 | 9.183811e-10 | PASS (<=5e-5) |
| SAC station: Vz | 1.123331e-09 | 1.420509e-10 | PASS (<=5e-5) |
| SAC line: Txx | 1.365608e-08 | 2.265303e-08 | PASS (<=5e-5) |
| SAC line: Txz | 1.204909e-06 | 8.505038e-07 | PASS (<=5e-5) |
| SAC line: Tzz | 4.169731e-09 | 5.811618e-09 | PASS (<=5e-5) |
| SAC line: Vx | 4.239650e-07 | 1.260720e-07 | PASS (<=5e-5) |
| SAC line: Vz | 3.306793e-08 | 3.519419e-08 | PASS (<=5e-5) |

## b02_cart_ablexp_analytic_code

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/b02_cart_ablexp_analytic_code`  
Candidate: `dev/benchmark/output/b02_cart_ablexp_analytic_code`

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
Candidate: `dev/benchmark/output/b03_import_cfspml_analytic_code`

- Overall: **PASS**; worst `max_abs/max|ref|` = 1.428960e-06; worst `rel_L2` = 7.610934e-07; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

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
| volume_vel.nc: Vx | 4.088685e-07 | 1.598279e-07 | PASS (<=5e-5) |
| volume_vel.nc: Vz | 1.443509e-07 | 1.458587e-07 | PASS (<=5e-5) |
| SAC station: Exx | 5.330093e-10 | 1.526203e-10 | PASS (<=5e-5) |
| SAC station: Exz | 8.514891e-10 | 2.152272e-10 | PASS (<=5e-5) |
| SAC station: Ezz | 7.875395e-10 | 2.093146e-10 | PASS (<=5e-5) |
| SAC station: Txx | 5.337817e-10 | 1.521183e-10 | PASS (<=5e-5) |
| SAC station: Txz | 8.525307e-10 | 2.154972e-10 | PASS (<=5e-5) |
| SAC station: Tzz | 7.362757e-10 | 2.003565e-10 | PASS (<=5e-5) |
| SAC station: Vx | 3.755505e-10 | 7.830205e-11 | PASS (<=5e-5) |
| SAC station: Vz | 1.230445e-10 | 3.469218e-11 | PASS (<=5e-5) |
| SAC line: Txx | 8.205646e-08 | 1.063257e-07 | PASS (<=5e-5) |
| SAC line: Txz | 1.428960e-06 | 7.610934e-07 | PASS (<=5e-5) |
| SAC line: Tzz | 4.350872e-08 | 5.477217e-08 | PASS (<=5e-5) |
| SAC line: Vx | 2.833586e-07 | 1.251822e-07 | PASS (<=5e-5) |
| SAC line: Vz | 5.267259e-08 | 4.585841e-08 | PASS (<=5e-5) |

## b04_import_ablexp_analytic_code

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/b04_import_ablexp_analytic_code`  
Candidate: `dev/benchmark/output/b04_import_ablexp_analytic_code`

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
Candidate: `dev/benchmark/output/b05_cart_cfspml_discrete_code`

- Overall: **PASS**; worst `max_abs/max|ref|` = 1.291750e-06; worst `rel_L2` = 8.692662e-07; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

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
| volume_vel.nc: Vx | 2.250628e-07 | 1.612811e-07 | PASS (<=5e-5) |
| volume_vel.nc: Vz | 1.444465e-07 | 1.551153e-07 | PASS (<=5e-5) |
| SAC station: Exx | 8.948540e-10 | 2.231048e-10 | PASS (<=5e-5) |
| SAC station: Exz | 1.036623e-09 | 2.065782e-10 | PASS (<=5e-5) |
| SAC station: Ezz | 9.829167e-10 | 1.760996e-10 | PASS (<=5e-5) |
| SAC station: Txx | 9.094185e-10 | 2.221681e-10 | PASS (<=5e-5) |
| SAC station: Txz | 1.036211e-09 | 2.065318e-10 | PASS (<=5e-5) |
| SAC station: Tzz | 7.942300e-10 | 1.669279e-10 | PASS (<=5e-5) |
| SAC station: Vx | 5.979508e-10 | 1.388625e-10 | PASS (<=5e-5) |
| SAC station: Vz | 6.944156e-11 | 1.952378e-11 | PASS (<=5e-5) |
| SAC line: Txx | 1.194907e-08 | 2.111381e-08 | PASS (<=5e-5) |
| SAC line: Txz | 1.291750e-06 | 8.692662e-07 | PASS (<=5e-5) |
| SAC line: Tzz | 4.137950e-09 | 5.580576e-09 | PASS (<=5e-5) |
| SAC line: Vx | 3.533042e-07 | 1.261726e-07 | PASS (<=5e-5) |
| SAC line: Vz | 3.306792e-08 | 3.120980e-08 | PASS (<=5e-5) |

## b06_cart_cfspml_analytic_import_media

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/b06_cart_cfspml_analytic_import_media`  
Candidate: `dev/benchmark/output/b06_cart_cfspml_analytic_import_media`

- Overall: **PASS**; worst `max_abs/max|ref|` = 1.693385e-06; worst `rel_L2` = 8.822349e-07; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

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
| volume_vel.nc: Vx | 2.455233e-07 | 1.630365e-07 | PASS (<=5e-5) |
| volume_vel.nc: Vz | 1.341289e-07 | 1.568820e-07 | PASS (<=5e-5) |
| SAC station: Exx | 3.464749e-09 | 6.160493e-10 | PASS (<=5e-5) |
| SAC station: Exz | 1.119321e-08 | 1.301795e-09 | PASS (<=5e-5) |
| SAC station: Ezz | 6.183791e-09 | 8.899036e-10 | PASS (<=5e-5) |
| SAC station: Txx | 3.327213e-09 | 6.035176e-10 | PASS (<=5e-5) |
| SAC station: Txz | 1.119359e-08 | 1.301808e-09 | PASS (<=5e-5) |
| SAC station: Tzz | 4.842973e-09 | 8.223799e-10 | PASS (<=5e-5) |
| SAC station: Vx | 2.193940e-09 | 3.991455e-10 | PASS (<=5e-5) |
| SAC station: Vz | 9.104563e-10 | 1.357880e-10 | PASS (<=5e-5) |
| SAC line: Txx | 1.160767e-08 | 1.920280e-08 | PASS (<=5e-5) |
| SAC line: Txz | 1.693385e-06 | 8.822349e-07 | PASS (<=5e-5) |
| SAC line: Tzz | 3.356125e-09 | 5.792085e-09 | PASS (<=5e-5) |
| SAC line: Vx | 3.533041e-07 | 1.270393e-07 | PASS (<=5e-5) |
| SAC line: Vz | 2.728104e-08 | 3.341876e-08 | PASS (<=5e-5) |

## b07_cart_cfspml_analytic_layer_media

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/b07_cart_cfspml_analytic_layer_media`  
Candidate: `dev/benchmark/output/b07_cart_cfspml_analytic_layer_media`

- Overall: **PASS**; worst `max_abs/max|ref|` = 1.204909e-06; worst `rel_L2` = 8.505038e-07; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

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
| volume_vel.nc: Vx | 2.046027e-07 | 1.651719e-07 | PASS (<=5e-5) |
| volume_vel.nc: Vz | 1.263905e-07 | 1.597691e-07 | PASS (<=5e-5) |
| SAC station: Exx | 8.829376e-09 | 1.413807e-09 | PASS (<=5e-5) |
| SAC station: Exz | 5.168769e-09 | 7.679810e-10 | PASS (<=5e-5) |
| SAC station: Ezz | 3.355078e-09 | 5.228940e-10 | PASS (<=5e-5) |
| SAC station: Txx | 8.896486e-09 | 1.417622e-09 | PASS (<=5e-5) |
| SAC station: Txz | 5.169129e-09 | 7.679863e-10 | PASS (<=5e-5) |
| SAC station: Tzz | 2.927325e-09 | 5.808959e-10 | PASS (<=5e-5) |
| SAC station: Vx | 6.700102e-09 | 9.183811e-10 | PASS (<=5e-5) |
| SAC station: Vz | 1.123331e-09 | 1.420509e-10 | PASS (<=5e-5) |
| SAC line: Txx | 1.365608e-08 | 2.265303e-08 | PASS (<=5e-5) |
| SAC line: Txz | 1.204909e-06 | 8.505038e-07 | PASS (<=5e-5) |
| SAC line: Tzz | 4.169731e-09 | 5.811618e-09 | PASS (<=5e-5) |
| SAC line: Vx | 4.239650e-07 | 1.260720e-07 | PASS (<=5e-5) |
| SAC line: Vz | 3.306793e-08 | 3.519419e-08 | PASS (<=5e-5) |

## b08_cart_cfspml_analytic_grid_media

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/b08_cart_cfspml_analytic_grid_media`  
Candidate: `dev/benchmark/output/b08_cart_cfspml_analytic_grid_media`

- Overall: **PASS**; worst `max_abs/max|ref|` = 1.204909e-06; worst `rel_L2` = 8.505038e-07; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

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
| volume_vel.nc: Vx | 2.046027e-07 | 1.651719e-07 | PASS (<=5e-5) |
| volume_vel.nc: Vz | 1.263905e-07 | 1.597691e-07 | PASS (<=5e-5) |
| SAC station: Exx | 8.829376e-09 | 1.413807e-09 | PASS (<=5e-5) |
| SAC station: Exz | 5.168769e-09 | 7.679810e-10 | PASS (<=5e-5) |
| SAC station: Ezz | 3.355078e-09 | 5.228940e-10 | PASS (<=5e-5) |
| SAC station: Txx | 8.896486e-09 | 1.417622e-09 | PASS (<=5e-5) |
| SAC station: Txz | 5.169129e-09 | 7.679863e-10 | PASS (<=5e-5) |
| SAC station: Tzz | 2.927325e-09 | 5.808959e-10 | PASS (<=5e-5) |
| SAC station: Vx | 6.700102e-09 | 9.183811e-10 | PASS (<=5e-5) |
| SAC station: Vz | 1.123331e-09 | 1.420509e-10 | PASS (<=5e-5) |
| SAC line: Txx | 1.365608e-08 | 2.265303e-08 | PASS (<=5e-5) |
| SAC line: Txz | 1.204909e-06 | 8.505038e-07 | PASS (<=5e-5) |
| SAC line: Tzz | 4.169731e-09 | 5.811618e-09 | PASS (<=5e-5) |
| SAC line: Vx | 4.239650e-07 | 1.260720e-07 | PASS (<=5e-5) |
| SAC line: Vz | 3.306793e-08 | 3.519419e-08 | PASS (<=5e-5) |

## b09_import_ablexp_discrete_layer_media

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/b09_import_ablexp_discrete_layer_media`  
Candidate: `dev/benchmark/output/b09_import_ablexp_discrete_layer_media`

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
Candidate: `dev/benchmark/output/p2_acoustic_code`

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
Candidate: `dev/benchmark/output/p2_acoustic_force`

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
Candidate: `dev/benchmark/output/p2_acoustic_grid_ari`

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
Candidate: `dev/benchmark/output/p2_acoustic_grid_har`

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
Candidate: `dev/benchmark/output/p2_acoustic_grid_loc`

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
Candidate: `dev/benchmark/output/p2_acoustic_import`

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
Candidate: `dev/benchmark/output/p2_acoustic_layer_ari`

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
Candidate: `dev/benchmark/output/p2_acoustic_layer_har`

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
Candidate: `dev/benchmark/output/p2_acoustic_layer_loc`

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
Candidate: `dev/benchmark/output/p2_acoustic_snapshot_strain`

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
Candidate: `dev/benchmark/output/p2_aniso_code`

- Overall: **PASS**; worst `max_abs/max|ref|` = 4.781257e-06; worst `rel_L2` = 2.399460e-06; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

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
| volume.nc: Vx | 1.647521e-06 | 5.074711e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 8.715665e-07 | 3.655431e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 1.473479e-07 | 2.406525e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 1.848227e-07 | 2.046819e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 1.750412e-07 | 1.978204e-07 | PASS (<=5e-5) |
| SAC station: Txx | 1.347734e-06 | 5.756651e-07 | PASS (<=5e-5) |
| SAC station: Txz | 2.375722e-06 | 1.050881e-06 | PASS (<=5e-5) |
| SAC station: Tzz | 3.624032e-07 | 1.647553e-07 | PASS (<=5e-5) |
| SAC station: Vx | 7.950334e-07 | 4.733757e-07 | PASS (<=5e-5) |
| SAC station: Vz | 1.669995e-06 | 8.331870e-07 | PASS (<=5e-5) |
| SAC line: Txx | 2.525220e-07 | 8.608465e-08 | PASS (<=5e-5) |
| SAC line: Txz | 4.781257e-06 | 2.217946e-06 | PASS (<=5e-5) |
| SAC line: Tzz | 2.183088e-07 | 9.737218e-08 | PASS (<=5e-5) |
| SAC line: Vx | 4.495328e-06 | 2.399460e-06 | PASS (<=5e-5) |
| SAC line: Vz | 7.756906e-07 | 4.792444e-07 | PASS (<=5e-5) |

## p2_aniso_grid_cij_ari

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_aniso_grid_cij_ari`  
Candidate: `dev/benchmark/output/p2_aniso_grid_cij_ari`

- Overall: **PASS**; worst `max_abs/max|ref|` = 2.472657e-06; worst `rel_L2` = 1.523483e-06; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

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
| volume.nc: Vx | 1.486881e-06 | 7.363957e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 1.120808e-06 | 4.729556e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 2.251336e-07 | 4.237816e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 4.100049e-07 | 4.669094e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 4.515747e-07 | 4.889721e-07 | PASS (<=5e-5) |
| SAC station: Txx | 8.293811e-07 | 5.899811e-07 | PASS (<=5e-5) |
| SAC station: Txz | 1.592787e-06 | 7.631683e-07 | PASS (<=5e-5) |
| SAC station: Tzz | 4.401515e-07 | 1.983017e-07 | PASS (<=5e-5) |
| SAC station: Vx | 1.295153e-06 | 4.990890e-07 | PASS (<=5e-5) |
| SAC station: Vz | 1.380680e-06 | 6.097654e-07 | PASS (<=5e-5) |
| SAC line: Txx | 1.892303e-07 | 1.229906e-07 | PASS (<=5e-5) |
| SAC line: Txz | 1.814973e-06 | 8.625774e-07 | PASS (<=5e-5) |
| SAC line: Tzz | 3.612196e-07 | 2.267269e-07 | PASS (<=5e-5) |
| SAC line: Vx | 2.472657e-06 | 1.523483e-06 | PASS (<=5e-5) |
| SAC line: Vz | 9.106658e-07 | 5.149794e-07 | PASS (<=5e-5) |

## p2_aniso_grid_cij_har

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_aniso_grid_cij_har`  
Candidate: `dev/benchmark/output/p2_aniso_grid_cij_har`

- Overall: **PASS**; worst `max_abs/max|ref|` = 3.070012e-06; worst `rel_L2` = 1.561062e-06; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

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
| volume.nc: Vx | 1.124775e-06 | 7.712680e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 1.090249e-06 | 5.503385e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 2.814257e-07 | 3.651571e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 1.024989e-07 | 2.583542e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 2.483301e-07 | 4.384964e-07 | PASS (<=5e-5) |
| SAC station: Txx | 5.278370e-07 | 2.661369e-07 | PASS (<=5e-5) |
| SAC station: Txz | 1.821187e-06 | 8.669825e-07 | PASS (<=5e-5) |
| SAC station: Tzz | 2.750775e-07 | 1.840688e-07 | PASS (<=5e-5) |
| SAC station: Vx | 1.312683e-06 | 5.380217e-07 | PASS (<=5e-5) |
| SAC station: Vz | 1.104708e-06 | 5.529975e-07 | PASS (<=5e-5) |
| SAC line: Txx | 1.892340e-07 | 1.125541e-07 | PASS (<=5e-5) |
| SAC line: Txz | 9.503783e-07 | 5.859512e-07 | PASS (<=5e-5) |
| SAC line: Tzz | 1.806236e-07 | 6.863020e-08 | PASS (<=5e-5) |
| SAC line: Vx | 3.070012e-06 | 1.561062e-06 | PASS (<=5e-5) |
| SAC line: Vz | 1.081491e-06 | 5.366586e-07 | PASS (<=5e-5) |

## p2_aniso_grid_cij_loc

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_aniso_grid_cij_loc`  
Candidate: `dev/benchmark/output/p2_aniso_grid_cij_loc`

- Overall: **PASS**; worst `max_abs/max|ref|` = 3.008429e-06; worst `rel_L2` = 1.577515e-06; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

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
| volume.nc: Vx | 1.099679e-06 | 7.979682e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 1.438289e-06 | 5.703974e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 2.251034e-07 | 3.661294e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 4.098474e-07 | 4.427696e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 1.889976e-07 | 4.187579e-07 | PASS (<=5e-5) |
| SAC station: Txx | 6.787011e-07 | 2.507514e-07 | PASS (<=5e-5) |
| SAC station: Txz | 1.134625e-06 | 6.935320e-07 | PASS (<=5e-5) |
| SAC station: Tzz | 3.852917e-07 | 2.400633e-07 | PASS (<=5e-5) |
| SAC station: Vx | 1.292281e-06 | 5.001279e-07 | PASS (<=5e-5) |
| SAC station: Vz | 1.173084e-06 | 6.648755e-07 | PASS (<=5e-5) |
| SAC line: Txx | 1.892183e-07 | 1.025680e-07 | PASS (<=5e-5) |
| SAC line: Txz | 1.380824e-06 | 7.798217e-07 | PASS (<=5e-5) |
| SAC line: Tzz | 1.806159e-07 | 1.064337e-07 | PASS (<=5e-5) |
| SAC line: Vx | 3.008429e-06 | 1.577515e-06 | PASS (<=5e-5) |
| SAC line: Vz | 1.420308e-06 | 5.581444e-07 | PASS (<=5e-5) |

## p2_aniso_grid_iso_tti

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_aniso_grid_iso_tti`  
Candidate: `dev/benchmark/output/p2_aniso_grid_iso_tti`

- Overall: **PASS**; worst `max_abs/max|ref|` = 3.703252e-06; worst `rel_L2` = 2.713529e-06; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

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
| volume.nc: Vx | 1.022308e-06 | 7.559586e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 1.958585e-06 | 5.249432e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 2.007215e-07 | 3.096064e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 1.789447e-07 | 2.744405e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 3.533019e-07 | 4.118786e-07 | PASS (<=5e-5) |
| SAC station: Txx | 3.574659e-07 | 2.171200e-07 | PASS (<=5e-5) |
| SAC station: Txz | 1.926300e-06 | 9.242829e-07 | PASS (<=5e-5) |
| SAC station: Tzz | 3.158921e-07 | 1.405773e-07 | PASS (<=5e-5) |
| SAC station: Vx | 4.930263e-07 | 2.941924e-07 | PASS (<=5e-5) |
| SAC station: Vz | 8.017960e-07 | 4.628367e-07 | PASS (<=5e-5) |
| SAC line: Txx | 1.713642e-07 | 7.752281e-08 | PASS (<=5e-5) |
| SAC line: Txz | 3.703252e-06 | 2.713529e-06 | PASS (<=5e-5) |
| SAC line: Tzz | 2.631585e-07 | 9.083510e-08 | PASS (<=5e-5) |
| SAC line: Vx | 1.516599e-06 | 1.067451e-06 | PASS (<=5e-5) |
| SAC line: Vz | 1.070022e-06 | 5.434405e-07 | PASS (<=5e-5) |

## p2_aniso_grid_tti_bond_ari

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_aniso_grid_tti_bond_ari`  
Candidate: `dev/benchmark/output/p2_aniso_grid_tti_bond_ari`

- Overall: **PASS**; worst `max_abs/max|ref|` = 1.744728e-06; worst `rel_L2` = 1.371351e-06; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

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
| volume.nc: Vx | 1.284130e-06 | 5.955016e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 8.378914e-07 | 4.763832e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 2.218429e-07 | 3.027793e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 3.638009e-07 | 4.196389e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 3.807573e-07 | 4.636334e-07 | PASS (<=5e-5) |
| SAC station: Txx | 4.349442e-07 | 2.515637e-07 | PASS (<=5e-5) |
| SAC station: Txz | 1.744728e-06 | 9.254991e-07 | PASS (<=5e-5) |
| SAC station: Tzz | 4.336314e-07 | 1.950403e-07 | PASS (<=5e-5) |
| SAC station: Vx | 7.461259e-07 | 3.594185e-07 | PASS (<=5e-5) |
| SAC station: Vz | 7.325357e-07 | 4.929447e-07 | PASS (<=5e-5) |
| SAC line: Txx | 2.825547e-07 | 9.295414e-08 | PASS (<=5e-5) |
| SAC line: Txz | 8.693708e-07 | 6.435461e-07 | PASS (<=5e-5) |
| SAC line: Tzz | 2.736241e-07 | 1.309073e-07 | PASS (<=5e-5) |
| SAC line: Vx | 1.727576e-06 | 1.371351e-06 | PASS (<=5e-5) |
| SAC line: Vz | 1.246821e-06 | 6.916423e-07 | PASS (<=5e-5) |

## p2_aniso_grid_tti_bond_har

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_aniso_grid_tti_bond_har`  
Candidate: `dev/benchmark/output/p2_aniso_grid_tti_bond_har`

- Overall: **PASS**; worst `max_abs/max|ref|` = 2.826135e-06; worst `rel_L2` = 1.774585e-06; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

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
| volume.nc: Vx | 9.763369e-07 | 7.071049e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 8.774876e-07 | 4.796684e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 1.663870e-07 | 2.962858e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 1.169332e-07 | 2.722056e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 2.610918e-07 | 4.122969e-07 | PASS (<=5e-5) |
| SAC station: Txx | 3.914514e-07 | 2.763015e-07 | PASS (<=5e-5) |
| SAC station: Txz | 1.091481e-06 | 6.708713e-07 | PASS (<=5e-5) |
| SAC station: Tzz | 2.168008e-07 | 1.761808e-07 | PASS (<=5e-5) |
| SAC station: Vx | 6.363795e-07 | 4.233033e-07 | PASS (<=5e-5) |
| SAC station: Vz | 7.991401e-07 | 4.823245e-07 | PASS (<=5e-5) |
| SAC line: Txx | 1.883711e-07 | 9.625697e-08 | PASS (<=5e-5) |
| SAC line: Txz | 1.069109e-06 | 6.886238e-07 | PASS (<=5e-5) |
| SAC line: Tzz | 2.736374e-07 | 8.790265e-08 | PASS (<=5e-5) |
| SAC line: Vx | 2.826135e-06 | 1.774585e-06 | PASS (<=5e-5) |
| SAC line: Vz | 1.459798e-06 | 5.605831e-07 | PASS (<=5e-5) |

## p2_aniso_grid_tti_bond_loc

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_aniso_grid_tti_bond_loc`  
Candidate: `dev/benchmark/output/p2_aniso_grid_tti_bond_loc`

- Overall: **PASS**; worst `max_abs/max|ref|` = 3.748243e-06; worst `rel_L2` = 2.041944e-06; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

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
| volume.nc: Vx | 8.020562e-07 | 6.656142e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 1.190813e-06 | 4.873064e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 1.663636e-07 | 3.449415e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 1.623831e-07 | 3.039455e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 2.555472e-07 | 4.302751e-07 | PASS (<=5e-5) |
| SAC station: Txx | 5.215034e-07 | 2.416069e-07 | PASS (<=5e-5) |
| SAC station: Txz | 2.259434e-06 | 1.071613e-06 | PASS (<=5e-5) |
| SAC station: Tzz | 2.170807e-07 | 1.983701e-07 | PASS (<=5e-5) |
| SAC station: Vx | 9.691636e-07 | 4.452451e-07 | PASS (<=5e-5) |
| SAC station: Vz | 8.989386e-07 | 6.564567e-07 | PASS (<=5e-5) |
| SAC line: Txx | 2.825569e-07 | 1.095699e-07 | PASS (<=5e-5) |
| SAC line: Txz | 1.177852e-06 | 8.105148e-07 | PASS (<=5e-5) |
| SAC line: Tzz | 1.824280e-07 | 9.602232e-08 | PASS (<=5e-5) |
| SAC line: Vx | 3.748243e-06 | 2.041944e-06 | PASS (<=5e-5) |
| SAC line: Vz | 1.244447e-06 | 6.504888e-07 | PASS (<=5e-5) |

## p2_aniso_grid_tti_thomsen_ari

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_aniso_grid_tti_thomsen_ari`  
Candidate: `dev/benchmark/output/p2_aniso_grid_tti_thomsen_ari`

- Overall: **PASS**; worst `max_abs/max|ref|` = 2.519117e-06; worst `rel_L2` = 1.461511e-06; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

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
| volume.nc: Vx | 1.269399e-06 | 7.415497e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 1.260970e-06 | 4.965858e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 1.629987e-07 | 3.235008e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 1.609448e-07 | 2.768565e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 2.574043e-07 | 4.686215e-07 | PASS (<=5e-5) |
| SAC station: Txx | 6.708147e-07 | 3.195695e-07 | PASS (<=5e-5) |
| SAC station: Txz | 1.483382e-06 | 8.511586e-07 | PASS (<=5e-5) |
| SAC station: Tzz | 3.239785e-07 | 1.654500e-07 | PASS (<=5e-5) |
| SAC station: Vx | 7.166299e-07 | 4.005083e-07 | PASS (<=5e-5) |
| SAC station: Vz | 1.097186e-06 | 5.201567e-07 | PASS (<=5e-5) |
| SAC line: Txx | 2.761857e-07 | 1.229720e-07 | PASS (<=5e-5) |
| SAC line: Txz | 1.389543e-06 | 7.303794e-07 | PASS (<=5e-5) |
| SAC line: Tzz | 1.782407e-07 | 8.608710e-08 | PASS (<=5e-5) |
| SAC line: Vx | 2.519117e-06 | 1.461511e-06 | PASS (<=5e-5) |
| SAC line: Vz | 1.210129e-06 | 5.721530e-07 | PASS (<=5e-5) |

## p2_aniso_grid_tti_thomsen_har

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_aniso_grid_tti_thomsen_har`  
Candidate: `dev/benchmark/output/p2_aniso_grid_tti_thomsen_har`

- Overall: **PASS**; worst `max_abs/max|ref|` = 2.736702e-06; worst `rel_L2` = 1.798848e-06; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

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
| volume.nc: Vx | 1.126444e-06 | 8.041404e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 1.653276e-06 | 5.700568e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 2.173596e-07 | 3.145554e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 1.479983e-07 | 3.259280e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 2.042530e-07 | 4.065724e-07 | PASS (<=5e-5) |
| SAC station: Txx | 5.031394e-07 | 2.660603e-07 | PASS (<=5e-5) |
| SAC station: Txz | 2.736702e-06 | 1.798848e-06 | PASS (<=5e-5) |
| SAC station: Tzz | 2.426708e-07 | 1.786916e-07 | PASS (<=5e-5) |
| SAC station: Vx | 6.533646e-07 | 3.875265e-07 | PASS (<=5e-5) |
| SAC station: Vz | 1.008979e-06 | 6.079896e-07 | PASS (<=5e-5) |
| SAC line: Txx | 1.841254e-07 | 8.529424e-08 | PASS (<=5e-5) |
| SAC line: Txz | 1.221938e-06 | 6.942846e-07 | PASS (<=5e-5) |
| SAC line: Tzz | 2.674151e-07 | 1.160831e-07 | PASS (<=5e-5) |
| SAC line: Vx | 1.570216e-06 | 1.155465e-06 | PASS (<=5e-5) |
| SAC line: Vz | 1.151057e-06 | 5.608192e-07 | PASS (<=5e-5) |

## p2_aniso_grid_tti_thomsen_loc

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_aniso_grid_tti_thomsen_loc`  
Candidate: `dev/benchmark/output/p2_aniso_grid_tti_thomsen_loc`

- Overall: **PASS**; worst `max_abs/max|ref|` = 1.890892e-06; worst `rel_L2` = 1.275697e-06; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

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
| volume.nc: Vx | 1.268619e-06 | 8.174291e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 1.044739e-06 | 4.586126e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 1.629969e-07 | 2.969447e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 3.089409e-07 | 3.411246e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 2.543981e-07 | 3.939249e-07 | PASS (<=5e-5) |
| SAC station: Txx | 5.863913e-07 | 2.455239e-07 | PASS (<=5e-5) |
| SAC station: Txz | 1.668698e-06 | 9.518212e-07 | PASS (<=5e-5) |
| SAC station: Tzz | 3.240207e-07 | 1.554752e-07 | PASS (<=5e-5) |
| SAC station: Vx | 6.781060e-07 | 4.272809e-07 | PASS (<=5e-5) |
| SAC station: Vz | 8.915251e-07 | 4.599491e-07 | PASS (<=5e-5) |
| SAC line: Txx | 2.762052e-07 | 9.993922e-08 | PASS (<=5e-5) |
| SAC line: Txz | 1.890892e-06 | 8.426310e-07 | PASS (<=5e-5) |
| SAC line: Tzz | 2.673771e-07 | 1.416465e-07 | PASS (<=5e-5) |
| SAC line: Vx | 1.750840e-06 | 1.275697e-06 | PASS (<=5e-5) |
| SAC line: Vz | 1.411771e-06 | 5.370020e-07 | PASS (<=5e-5) |

## p2_aniso_grid_vti_tti

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_aniso_grid_vti_tti`  
Candidate: `dev/benchmark/output/p2_aniso_grid_vti_tti`

- Overall: **PASS**; worst `max_abs/max|ref|` = 3.192398e-06; worst `rel_L2` = 1.649640e-06; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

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
| volume.nc: Vx | 1.375284e-06 | 8.219335e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 1.233870e-06 | 4.725000e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 1.574730e-07 | 2.686530e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 1.022059e-07 | 2.469612e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 2.603733e-07 | 4.228035e-07 | PASS (<=5e-5) |
| SAC station: Txx | 4.854172e-07 | 2.801108e-07 | PASS (<=5e-5) |
| SAC station: Txz | 2.075646e-06 | 8.543818e-07 | PASS (<=5e-5) |
| SAC station: Tzz | 2.145594e-07 | 1.346010e-07 | PASS (<=5e-5) |
| SAC station: Vx | 8.680821e-07 | 4.406072e-07 | PASS (<=5e-5) |
| SAC station: Vz | 8.437683e-07 | 4.484031e-07 | PASS (<=5e-5) |
| SAC line: Txx | 1.856442e-07 | 8.858527e-08 | PASS (<=5e-5) |
| SAC line: Txz | 3.142799e-06 | 1.649640e-06 | PASS (<=5e-5) |
| SAC line: Tzz | 1.325623e-07 | 7.574719e-08 | PASS (<=5e-5) |
| SAC line: Vx | 3.192398e-06 | 1.452770e-06 | PASS (<=5e-5) |
| SAC line: Vz | 1.386180e-06 | 6.225263e-07 | PASS (<=5e-5) |

## p2_aniso_import

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_aniso_import`  
Candidate: `dev/benchmark/output/p2_aniso_import`

- Overall: **PASS**; worst `max_abs/max|ref|` = 3.239350e-06; worst `rel_L2` = 1.806815e-06; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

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
| volume.nc: Vx | 1.588434e-06 | 8.935589e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 8.075759e-07 | 5.362634e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 2.216459e-07 | 3.205987e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 1.404282e-07 | 3.109223e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 3.573189e-07 | 4.319576e-07 | PASS (<=5e-5) |
| SAC station: Txx | 4.388303e-07 | 2.302996e-07 | PASS (<=5e-5) |
| SAC station: Txz | 2.209875e-06 | 1.139303e-06 | PASS (<=5e-5) |
| SAC station: Tzz | 3.225218e-07 | 2.045209e-07 | PASS (<=5e-5) |
| SAC station: Vx | 1.137398e-06 | 4.185222e-07 | PASS (<=5e-5) |
| SAC station: Vz | 1.656917e-06 | 8.628584e-07 | PASS (<=5e-5) |
| SAC line: Txx | 1.870944e-07 | 1.159359e-07 | PASS (<=5e-5) |
| SAC line: Txz | 2.038957e-06 | 1.435926e-06 | PASS (<=5e-5) |
| SAC line: Tzz | 1.863768e-07 | 1.125845e-07 | PASS (<=5e-5) |
| SAC line: Vx | 3.239350e-06 | 1.806815e-06 | PASS (<=5e-5) |
| SAC line: Vz | 1.429415e-06 | 5.184750e-07 | PASS (<=5e-5) |

## p2_aniso_layer_cij_ari

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_aniso_layer_cij_ari`  
Candidate: `dev/benchmark/output/p2_aniso_layer_cij_ari`

- Overall: **PASS**; worst `max_abs/max|ref|` = 2.764882e-06; worst `rel_L2` = 1.454291e-06; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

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
| volume.nc: Vx | 9.786160e-07 | 6.835128e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 9.029959e-07 | 4.949853e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 1.123262e-07 | 2.480514e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 2.552449e-07 | 2.874678e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 2.125809e-07 | 4.119218e-07 | PASS (<=5e-5) |
| SAC station: Txx | 4.469642e-07 | 2.007761e-07 | PASS (<=5e-5) |
| SAC station: Txz | 1.684222e-06 | 7.706409e-07 | PASS (<=5e-5) |
| SAC station: Tzz | 3.280887e-07 | 1.604961e-07 | PASS (<=5e-5) |
| SAC station: Vx | 6.533904e-07 | 3.615022e-07 | PASS (<=5e-5) |
| SAC station: Vz | 1.316081e-06 | 6.681636e-07 | PASS (<=5e-5) |
| SAC line: Txx | 1.893493e-07 | 9.583924e-08 | PASS (<=5e-5) |
| SAC line: Txz | 1.068944e-06 | 6.236804e-07 | PASS (<=5e-5) |
| SAC line: Tzz | 1.799011e-07 | 1.067524e-07 | PASS (<=5e-5) |
| SAC line: Vx | 2.764882e-06 | 1.454291e-06 | PASS (<=5e-5) |
| SAC line: Vz | 1.280496e-06 | 5.398541e-07 | PASS (<=5e-5) |

## p2_aniso_layer_cij_har

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_aniso_layer_cij_har`  
Candidate: `dev/benchmark/output/p2_aniso_layer_cij_har`

- Overall: **PASS**; worst `max_abs/max|ref|` = 2.224740e-06; worst `rel_L2` = 1.383887e-06; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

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
| volume.nc: Vx | 9.132094e-07 | 6.560088e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 8.241136e-07 | 3.674491e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 1.404128e-07 | 2.419816e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 1.021035e-07 | 2.483618e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 3.028234e-07 | 4.568216e-07 | PASS (<=5e-5) |
| SAC station: Txx | 5.959765e-07 | 2.274938e-07 | PASS (<=5e-5) |
| SAC station: Txz | 1.378103e-06 | 7.259357e-07 | PASS (<=5e-5) |
| SAC station: Tzz | 2.187151e-07 | 1.347737e-07 | PASS (<=5e-5) |
| SAC station: Vx | 7.569712e-07 | 3.936006e-07 | PASS (<=5e-5) |
| SAC station: Vz | 7.793803e-07 | 5.665431e-07 | PASS (<=5e-5) |
| SAC line: Txx | 2.840168e-07 | 9.398300e-08 | PASS (<=5e-5) |
| SAC line: Txz | 1.068644e-06 | 7.188833e-07 | PASS (<=5e-5) |
| SAC line: Tzz | 1.799030e-07 | 9.968258e-08 | PASS (<=5e-5) |
| SAC line: Vx | 2.224740e-06 | 1.383887e-06 | PASS (<=5e-5) |
| SAC line: Vz | 6.652613e-07 | 5.044909e-07 | PASS (<=5e-5) |

## p2_aniso_layer_cij_loc

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_aniso_layer_cij_loc`  
Candidate: `dev/benchmark/output/p2_aniso_layer_cij_loc`

- Overall: **PASS**; worst `max_abs/max|ref|` = 2.385746e-06; worst `rel_L2` = 1.355993e-06; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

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
| volume.nc: Vx | 1.444349e-06 | 7.789288e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 8.625938e-07 | 4.563423e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 1.403970e-07 | 3.004153e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 1.148343e-07 | 2.573239e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 2.274986e-07 | 4.107267e-07 | PASS (<=5e-5) |
| SAC station: Txx | 5.957541e-07 | 3.274204e-07 | PASS (<=5e-5) |
| SAC station: Txz | 1.452786e-06 | 5.847424e-07 | PASS (<=5e-5) |
| SAC station: Tzz | 3.280130e-07 | 1.534824e-07 | PASS (<=5e-5) |
| SAC station: Vx | 9.871033e-07 | 4.616292e-07 | PASS (<=5e-5) |
| SAC station: Vz | 7.608582e-07 | 4.561475e-07 | PASS (<=5e-5) |
| SAC line: Txx | 1.893144e-07 | 8.354294e-08 | PASS (<=5e-5) |
| SAC line: Txz | 1.160440e-06 | 6.281992e-07 | PASS (<=5e-5) |
| SAC line: Tzz | 2.698694e-07 | 1.070711e-07 | PASS (<=5e-5) |
| SAC line: Vx | 2.385746e-06 | 1.355993e-06 | PASS (<=5e-5) |
| SAC line: Vz | 1.166971e-06 | 4.767512e-07 | PASS (<=5e-5) |

## p2_aniso_layer_iso_tti

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_aniso_layer_iso_tti`  
Candidate: `dev/benchmark/output/p2_aniso_layer_iso_tti`

- Overall: **PASS**; worst `max_abs/max|ref|` = 3.780818e-06; worst `rel_L2` = 2.303839e-06; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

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
| volume.nc: Vx | 1.111465e-06 | 7.434625e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 1.234983e-06 | 5.391349e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 2.000349e-07 | 2.659099e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 1.286517e-07 | 2.843537e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 1.955894e-07 | 4.264346e-07 | PASS (<=5e-5) |
| SAC station: Txx | 3.553598e-07 | 1.975652e-07 | PASS (<=5e-5) |
| SAC station: Txz | 3.154967e-06 | 1.075264e-06 | PASS (<=5e-5) |
| SAC station: Tzz | 2.667901e-07 | 1.808507e-07 | PASS (<=5e-5) |
| SAC station: Vx | 4.665635e-07 | 3.376427e-07 | PASS (<=5e-5) |
| SAC station: Vz | 7.908403e-07 | 4.896541e-07 | PASS (<=5e-5) |
| SAC line: Txx | 2.565124e-07 | 1.101429e-07 | PASS (<=5e-5) |
| SAC line: Txz | 3.780818e-06 | 2.303839e-06 | PASS (<=5e-5) |
| SAC line: Tzz | 2.602388e-07 | 1.157917e-07 | PASS (<=5e-5) |
| SAC line: Vx | 3.255699e-06 | 1.843917e-06 | PASS (<=5e-5) |
| SAC line: Vz | 1.184985e-06 | 6.365397e-07 | PASS (<=5e-5) |

## p2_aniso_layer_tti_bond_ari

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_aniso_layer_tti_bond_ari`  
Candidate: `dev/benchmark/output/p2_aniso_layer_tti_bond_ari`

- Overall: **PASS**; worst `max_abs/max|ref|` = 2.582548e-06; worst `rel_L2` = 1.774930e-06; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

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
| volume.nc: Vx | 1.324855e-06 | 7.697221e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 2.228125e-06 | 5.232300e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 3.317718e-07 | 4.583347e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 1.038234e-07 | 2.503215e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 2.628997e-07 | 4.263766e-07 | PASS (<=5e-5) |
| SAC station: Txx | 5.599703e-07 | 3.406014e-07 | PASS (<=5e-5) |
| SAC station: Txz | 1.759488e-06 | 8.665251e-07 | PASS (<=5e-5) |
| SAC station: Tzz | 2.158751e-07 | 1.435943e-07 | PASS (<=5e-5) |
| SAC station: Vx | 8.739914e-07 | 4.828997e-07 | PASS (<=5e-5) |
| SAC station: Vz | 9.334703e-07 | 5.778036e-07 | PASS (<=5e-5) |
| SAC line: Txx | 3.764730e-07 | 1.551984e-07 | PASS (<=5e-5) |
| SAC line: Txz | 1.395153e-06 | 8.072605e-07 | PASS (<=5e-5) |
| SAC line: Tzz | 1.814174e-07 | 8.284205e-08 | PASS (<=5e-5) |
| SAC line: Vx | 2.582548e-06 | 1.774930e-06 | PASS (<=5e-5) |
| SAC line: Vz | 1.461304e-06 | 5.689867e-07 | PASS (<=5e-5) |

## p2_aniso_layer_tti_bond_har

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_aniso_layer_tti_bond_har`  
Candidate: `dev/benchmark/output/p2_aniso_layer_tti_bond_har`

- Overall: **PASS**; worst `max_abs/max|ref|` = 2.446660e-06; worst `rel_L2` = 1.546437e-06; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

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
| volume.nc: Vx | 8.257424e-07 | 6.946590e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 8.205717e-07 | 5.004228e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 1.658990e-07 | 3.019745e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 1.362741e-07 | 2.895974e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 3.477117e-07 | 4.911671e-07 | PASS (<=5e-5) |
| SAC station: Txx | 7.324316e-07 | 3.556104e-07 | PASS (<=5e-5) |
| SAC station: Txz | 1.849374e-06 | 1.130996e-06 | PASS (<=5e-5) |
| SAC station: Tzz | 2.158985e-07 | 1.467392e-07 | PASS (<=5e-5) |
| SAC station: Vx | 7.780951e-07 | 4.831191e-07 | PASS (<=5e-5) |
| SAC station: Vz | 1.000240e-06 | 5.732783e-07 | PASS (<=5e-5) |
| SAC line: Txx | 2.823446e-07 | 1.204946e-07 | PASS (<=5e-5) |
| SAC line: Txz | 1.951272e-06 | 1.219379e-06 | PASS (<=5e-5) |
| SAC line: Tzz | 1.360647e-07 | 8.317939e-08 | PASS (<=5e-5) |
| SAC line: Vx | 2.446660e-06 | 1.546437e-06 | PASS (<=5e-5) |
| SAC line: Vz | 8.525205e-07 | 5.577141e-07 | PASS (<=5e-5) |

## p2_aniso_layer_tti_bond_loc

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_aniso_layer_tti_bond_loc`  
Candidate: `dev/benchmark/output/p2_aniso_layer_tti_bond_loc`

- Overall: **PASS**; worst `max_abs/max|ref|` = 3.426757e-06; worst `rel_L2` = 1.464209e-06; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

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
| volume.nc: Vx | 1.229034e-06 | 7.696713e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 8.967954e-07 | 4.765548e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 1.140524e-07 | 3.019294e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 3.114913e-07 | 3.793368e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 2.629299e-07 | 4.697773e-07 | PASS (<=5e-5) |
| SAC station: Txx | 4.304825e-07 | 2.880257e-07 | PASS (<=5e-5) |
| SAC station: Txz | 2.721325e-06 | 1.281898e-06 | PASS (<=5e-5) |
| SAC station: Tzz | 3.237572e-07 | 1.674500e-07 | PASS (<=5e-5) |
| SAC station: Vx | 6.399289e-07 | 4.204780e-07 | PASS (<=5e-5) |
| SAC station: Vz | 1.033263e-06 | 6.640095e-07 | PASS (<=5e-5) |
| SAC line: Txx | 1.882039e-07 | 8.780461e-08 | PASS (<=5e-5) |
| SAC line: Txz | 2.013931e-06 | 1.222102e-06 | PASS (<=5e-5) |
| SAC line: Tzz | 2.267536e-07 | 1.253063e-07 | PASS (<=5e-5) |
| SAC line: Vx | 3.426757e-06 | 1.464209e-06 | PASS (<=5e-5) |
| SAC line: Vz | 1.308332e-06 | 6.219291e-07 | PASS (<=5e-5) |

## p2_aniso_layer_tti_thomsen_ari

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_aniso_layer_tti_thomsen_ari`  
Candidate: `dev/benchmark/output/p2_aniso_layer_tti_thomsen_ari`

- Overall: **PASS**; worst `max_abs/max|ref|` = 2.016842e-06; worst `rel_L2` = 1.191522e-06; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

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
| volume.nc: Vx | 1.721719e-06 | 8.210700e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 1.437766e-06 | 6.030048e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 2.708016e-07 | 3.483290e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 2.067307e-07 | 3.382493e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 2.575224e-07 | 4.580769e-07 | PASS (<=5e-5) |
| SAC station: Txx | 4.976588e-07 | 1.977852e-07 | PASS (<=5e-5) |
| SAC station: Txz | 1.071282e-06 | 7.246222e-07 | PASS (<=5e-5) |
| SAC station: Tzz | 3.800784e-07 | 2.443595e-07 | PASS (<=5e-5) |
| SAC station: Vx | 6.044452e-07 | 3.112448e-07 | PASS (<=5e-5) |
| SAC station: Vz | 9.446073e-07 | 5.418065e-07 | PASS (<=5e-5) |
| SAC line: Txx | 1.837732e-07 | 6.556496e-08 | PASS (<=5e-5) |
| SAC line: Txz | 1.958406e-06 | 1.191522e-06 | PASS (<=5e-5) |
| SAC line: Tzz | 2.207745e-07 | 1.068601e-07 | PASS (<=5e-5) |
| SAC line: Vx | 2.016842e-06 | 1.171268e-06 | PASS (<=5e-5) |
| SAC line: Vz | 1.654104e-06 | 6.042336e-07 | PASS (<=5e-5) |

## p2_aniso_layer_tti_thomsen_har

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_aniso_layer_tti_thomsen_har`  
Candidate: `dev/benchmark/output/p2_aniso_layer_tti_thomsen_har`

- Overall: **PASS**; worst `max_abs/max|ref|` = 2.069473e-06; worst `rel_L2` = 1.319139e-06; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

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
| volume.nc: Vx | 9.571877e-07 | 8.093637e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 9.241168e-07 | 4.786635e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 4.333199e-07 | 4.430845e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 1.421059e-07 | 2.999128e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 1.930334e-07 | 4.352179e-07 | PASS (<=5e-5) |
| SAC station: Txx | 4.979688e-07 | 2.688394e-07 | PASS (<=5e-5) |
| SAC station: Txz | 2.069473e-06 | 9.451343e-07 | PASS (<=5e-5) |
| SAC station: Tzz | 3.257076e-07 | 1.588745e-07 | PASS (<=5e-5) |
| SAC station: Vx | 5.650957e-07 | 3.904314e-07 | PASS (<=5e-5) |
| SAC station: Vz | 1.416891e-06 | 6.437067e-07 | PASS (<=5e-5) |
| SAC line: Txx | 1.837688e-07 | 1.257771e-07 | PASS (<=5e-5) |
| SAC line: Txz | 1.717519e-06 | 8.244386e-07 | PASS (<=5e-5) |
| SAC line: Tzz | 1.766689e-07 | 9.860554e-08 | PASS (<=5e-5) |
| SAC line: Vx | 1.580626e-06 | 1.319139e-06 | PASS (<=5e-5) |
| SAC line: Vz | 2.009260e-06 | 6.831185e-07 | PASS (<=5e-5) |

## p2_aniso_layer_tti_thomsen_loc

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_aniso_layer_tti_thomsen_loc`  
Candidate: `dev/benchmark/output/p2_aniso_layer_tti_thomsen_loc`

- Overall: **PASS**; worst `max_abs/max|ref|` = 2.496084e-06; worst `rel_L2` = 1.532801e-06; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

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
| volume.nc: Vx | 1.057556e-06 | 7.454807e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 9.000669e-07 | 4.578801e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 1.218722e-07 | 2.895007e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 1.033537e-07 | 2.489366e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 2.574279e-07 | 4.816540e-07 | PASS (<=5e-5) |
| SAC station: Txx | 4.558538e-07 | 2.860929e-07 | PASS (<=5e-5) |
| SAC station: Txz | 1.332975e-06 | 7.507699e-07 | PASS (<=5e-5) |
| SAC station: Tzz | 3.257450e-07 | 1.354811e-07 | PASS (<=5e-5) |
| SAC station: Vx | 9.491959e-07 | 5.356414e-07 | PASS (<=5e-5) |
| SAC station: Vz | 1.094188e-06 | 6.028039e-07 | PASS (<=5e-5) |
| SAC line: Txx | 2.755901e-07 | 1.216359e-07 | PASS (<=5e-5) |
| SAC line: Txz | 1.483676e-06 | 7.806967e-07 | PASS (<=5e-5) |
| SAC line: Tzz | 2.649281e-07 | 1.073431e-07 | PASS (<=5e-5) |
| SAC line: Vx | 2.496084e-06 | 1.532801e-06 | PASS (<=5e-5) |
| SAC line: Vz | 1.179351e-06 | 6.570353e-07 | PASS (<=5e-5) |

## p2_aniso_layer_vti_tti

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_aniso_layer_vti_tti`  
Candidate: `dev/benchmark/output/p2_aniso_layer_vti_tti`

- Overall: **PASS**; worst `max_abs/max|ref|` = 3.935792e-06; worst `rel_L2` = 1.901540e-06; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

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
| volume.nc: Vx | 1.187905e-06 | 8.015020e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 2.006454e-06 | 5.946903e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 2.183178e-07 | 3.043364e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 2.055589e-07 | 2.980885e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 2.786533e-07 | 4.325472e-07 | PASS (<=5e-5) |
| SAC station: Txx | 5.198750e-07 | 2.568569e-07 | PASS (<=5e-5) |
| SAC station: Txz | 2.074199e-06 | 9.111793e-07 | PASS (<=5e-5) |
| SAC station: Tzz | 2.711359e-07 | 1.427435e-07 | PASS (<=5e-5) |
| SAC station: Vx | 5.862395e-07 | 3.627045e-07 | PASS (<=5e-5) |
| SAC station: Vz | 8.949258e-07 | 5.321828e-07 | PASS (<=5e-5) |
| SAC line: Txx | 2.316367e-07 | 1.414458e-07 | PASS (<=5e-5) |
| SAC line: Txz | 3.935792e-06 | 1.901540e-06 | PASS (<=5e-5) |
| SAC line: Tzz | 1.749323e-07 | 8.992498e-08 | PASS (<=5e-5) |
| SAC line: Vx | 1.982665e-06 | 1.258883e-06 | PASS (<=5e-5) |
| SAC line: Vz | 1.331395e-06 | 6.074550e-07 | PASS (<=5e-5) |

## p2_eliso_grid_ari

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_eliso_grid_ari`  
Candidate: `dev/benchmark/output/p2_eliso_grid_ari`

- Overall: **PASS**; worst `max_abs/max|ref|` = 3.553935e-06; worst `rel_L2` = 2.140792e-06; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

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
| volume.nc: Vx | 1.310328e-06 | 8.727720e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 1.167249e-06 | 5.483098e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 1.097419e-07 | 2.703399e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 1.023504e-07 | 2.592055e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 4.070616e-07 | 5.169727e-07 | PASS (<=5e-5) |
| SAC station: Exx | 4.834297e-07 | 2.155815e-07 | PASS (<=5e-5) |
| SAC station: Exz | 3.553935e-06 | 1.323672e-06 | PASS (<=5e-5) |
| SAC station: Ezz | 3.417064e-07 | 1.371555e-07 | PASS (<=5e-5) |
| SAC station: Txx | 7.150085e-07 | 2.838169e-07 | PASS (<=5e-5) |
| SAC station: Txz | 3.549742e-06 | 1.320515e-06 | PASS (<=5e-5) |
| SAC station: Tzz | 3.165263e-07 | 1.660601e-07 | PASS (<=5e-5) |
| SAC station: Vx | 7.890427e-07 | 4.135212e-07 | PASS (<=5e-5) |
| SAC station: Vz | 5.858797e-07 | 4.518748e-07 | PASS (<=5e-5) |
| SAC line: Txx | 1.713654e-07 | 9.048327e-08 | PASS (<=5e-5) |
| SAC line: Txz | 3.103867e-06 | 2.140792e-06 | PASS (<=5e-5) |
| SAC line: Tzz | 1.753869e-07 | 9.756571e-08 | PASS (<=5e-5) |
| SAC line: Vx | 3.427404e-06 | 1.711126e-06 | PASS (<=5e-5) |
| SAC line: Vz | 1.302667e-06 | 6.251426e-07 | PASS (<=5e-5) |

## p2_eliso_grid_har

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_eliso_grid_har`  
Candidate: `dev/benchmark/output/p2_eliso_grid_har`

- Overall: **PASS**; worst `max_abs/max|ref|` = 2.728713e-06; worst `rel_L2` = 1.651586e-06; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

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
| volume.nc: Vx | 1.404612e-06 | 8.828313e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 1.271954e-06 | 4.597197e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 2.007216e-07 | 2.852440e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 2.045082e-07 | 2.900302e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 1.424015e-07 | 3.643474e-07 | PASS (<=5e-5) |
| SAC station: Exx | 3.452303e-07 | 1.511541e-07 | PASS (<=5e-5) |
| SAC station: Exz | 1.334863e-06 | 7.462340e-07 | PASS (<=5e-5) |
| SAC station: Ezz | 2.843405e-07 | 1.340618e-07 | PASS (<=5e-5) |
| SAC station: Txx | 4.289590e-07 | 1.901097e-07 | PASS (<=5e-5) |
| SAC station: Txz | 1.322536e-06 | 7.459520e-07 | PASS (<=5e-5) |
| SAC station: Tzz | 3.158921e-07 | 1.540653e-07 | PASS (<=5e-5) |
| SAC station: Vx | 5.094605e-07 | 3.389264e-07 | PASS (<=5e-5) |
| SAC station: Vz | 6.872539e-07 | 4.597036e-07 | PASS (<=5e-5) |
| SAC line: Txx | 1.713642e-07 | 8.841788e-08 | PASS (<=5e-5) |
| SAC line: Txz | 2.728713e-06 | 1.651586e-06 | PASS (<=5e-5) |
| SAC line: Tzz | 1.754390e-07 | 8.045802e-08 | PASS (<=5e-5) |
| SAC line: Vx | 2.099906e-06 | 1.331322e-06 | PASS (<=5e-5) |
| SAC line: Vz | 1.054514e-06 | 5.248819e-07 | PASS (<=5e-5) |

## p2_eliso_layer_ari

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_eliso_layer_ari`  
Candidate: `dev/benchmark/output/p2_eliso_layer_ari`

- Overall: **PASS**; worst `max_abs/max|ref|` = 2.705247e-06; worst `rel_L2` = 1.959228e-06; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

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
| volume.nc: Vx | 2.591301e-06 | 9.650187e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 1.946922e-06 | 4.774524e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 1.499981e-07 | 2.942237e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 1.399498e-07 | 2.688710e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 2.472594e-07 | 4.419522e-07 | PASS (<=5e-5) |
| SAC station: Exx | 2.754814e-07 | 1.818820e-07 | PASS (<=5e-5) |
| SAC station: Exz | 1.855450e-06 | 8.501249e-07 | PASS (<=5e-5) |
| SAC station: Ezz | 2.312033e-07 | 1.314112e-07 | PASS (<=5e-5) |
| SAC station: Txx | 3.551684e-07 | 2.287870e-07 | PASS (<=5e-5) |
| SAC station: Txz | 1.838316e-06 | 8.488269e-07 | PASS (<=5e-5) |
| SAC station: Tzz | 2.134387e-07 | 1.451643e-07 | PASS (<=5e-5) |
| SAC station: Vx | 7.063204e-07 | 3.444032e-07 | PASS (<=5e-5) |
| SAC station: Vz | 1.467632e-06 | 6.142468e-07 | PASS (<=5e-5) |
| SAC line: Txx | 1.710060e-07 | 1.024063e-07 | PASS (<=5e-5) |
| SAC line: Txz | 2.705247e-06 | 1.959228e-06 | PASS (<=5e-5) |
| SAC line: Tzz | 2.601406e-07 | 1.016723e-07 | PASS (<=5e-5) |
| SAC line: Vx | 2.054612e-06 | 1.415244e-06 | PASS (<=5e-5) |
| SAC line: Vz | 1.497113e-06 | 6.927176e-07 | PASS (<=5e-5) |

## p2_eliso_layer_har

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_eliso_layer_har`  
Candidate: `dev/benchmark/output/p2_eliso_layer_har`

- Overall: **PASS**; worst `max_abs/max|ref|` = 3.506101e-06; worst `rel_L2` = 2.173787e-06; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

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
| volume.nc: Vx | 1.711392e-06 | 9.695360e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 1.307187e-06 | 4.148252e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 1.500366e-07 | 2.453356e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 2.572732e-07 | 3.308997e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 2.084239e-07 | 3.971934e-07 | PASS (<=5e-5) |
| SAC station: Exx | 2.755033e-07 | 1.481812e-07 | PASS (<=5e-5) |
| SAC station: Exz | 3.506101e-06 | 1.241550e-06 | PASS (<=5e-5) |
| SAC station: Ezz | 2.889763e-07 | 1.524796e-07 | PASS (<=5e-5) |
| SAC station: Txx | 3.553850e-07 | 1.939612e-07 | PASS (<=5e-5) |
| SAC station: Txz | 3.473723e-06 | 1.243000e-06 | PASS (<=5e-5) |
| SAC station: Tzz | 2.667433e-07 | 1.797136e-07 | PASS (<=5e-5) |
| SAC station: Vx | 6.961033e-07 | 3.870935e-07 | PASS (<=5e-5) |
| SAC station: Vz | 6.782889e-07 | 3.774665e-07 | PASS (<=5e-5) |
| SAC line: Txx | 1.710094e-07 | 6.040594e-08 | PASS (<=5e-5) |
| SAC line: Txz | 3.256555e-06 | 2.173787e-06 | PASS (<=5e-5) |
| SAC line: Tzz | 1.301274e-07 | 6.374892e-08 | PASS (<=5e-5) |
| SAC line: Vx | 2.368065e-06 | 1.302975e-06 | PASS (<=5e-5) |
| SAC line: Vz | 1.060289e-06 | 4.370886e-07 | PASS (<=5e-5) |

## p2_visco_gmb_ablexp

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_visco_gmb_ablexp`  
Candidate: `dev/benchmark/output/p2_visco_gmb_ablexp`

- Overall: **PASS**; worst `max_abs/max|ref|` = 9.044963e-06; worst `rel_L2` = 6.626054e-06; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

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
| volume.nc: Vx | 6.284595e-07 | 5.658602e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 6.170288e-07 | 3.058568e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 3.845941e-07 | 5.453780e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 6.652437e-07 | 4.688023e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 1.553898e-06 | 7.871324e-07 | PASS (<=5e-5) |
| SAC station: Jxx1 | 3.746823e-07 | 2.344892e-07 | PASS (<=5e-5) |
| SAC station: Jxx2 | 1.197721e-06 | 5.709815e-07 | PASS (<=5e-5) |
| SAC station: Jxz1 | 3.445204e-06 | 1.236629e-06 | PASS (<=5e-5) |
| SAC station: Jxz2 | 9.044963e-06 | 3.255437e-06 | PASS (<=5e-5) |
| SAC station: Jzz1 | 3.682073e-07 | 2.535560e-07 | PASS (<=5e-5) |
| SAC station: Jzz2 | 7.748792e-07 | 4.750685e-07 | PASS (<=5e-5) |
| SAC station: Txx | 3.654120e-07 | 2.417318e-07 | PASS (<=5e-5) |
| SAC station: Txz | 3.452161e-06 | 1.123489e-06 | PASS (<=5e-5) |
| SAC station: Tzz | 1.189619e-07 | 1.090662e-07 | PASS (<=5e-5) |
| SAC station: Vx | 7.536152e-07 | 4.354264e-07 | PASS (<=5e-5) |
| SAC station: Vz | 1.396918e-06 | 7.316261e-07 | PASS (<=5e-5) |
| SAC line: Jxx1 | 3.494581e-07 | 2.267272e-07 | PASS (<=5e-5) |
| SAC line: Jxx2 | 4.281284e-07 | 2.484151e-07 | PASS (<=5e-5) |
| SAC line: Jxz1 | 7.457117e-06 | 3.718128e-06 | PASS (<=5e-5) |
| SAC line: Jxz2 | 8.390816e-06 | 6.626054e-06 | PASS (<=5e-5) |
| SAC line: Jzz1 | 4.143332e-07 | 3.643665e-07 | PASS (<=5e-5) |
| SAC line: Jzz2 | 4.249666e-07 | 2.577287e-07 | PASS (<=5e-5) |
| SAC line: Txx | 2.287956e-07 | 9.688778e-08 | PASS (<=5e-5) |
| SAC line: Txz | 7.381002e-06 | 3.668457e-06 | PASS (<=5e-5) |
| SAC line: Tzz | 1.542183e-07 | 1.286374e-07 | PASS (<=5e-5) |
| SAC line: Vx | 3.382377e-06 | 1.580513e-06 | PASS (<=5e-5) |
| SAC line: Vz | 1.341022e-06 | 6.552288e-07 | PASS (<=5e-5) |

## p2_visco_gmb_code

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_visco_gmb_code`  
Candidate: `dev/benchmark/output/p2_visco_gmb_code`

- Overall: **PASS**; worst `max_abs/max|ref|` = 6.575123e-06; worst `rel_L2` = 6.799000e-06; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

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
| volume.nc: Vx | 3.253982e-06 | 1.083980e-06 | PASS (<=5e-5) |
| volume.nc: Vz | 1.198607e-06 | 4.516601e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 1.140883e-07 | 2.658230e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 1.492026e-07 | 2.881440e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 2.136016e-07 | 4.097985e-07 | PASS (<=5e-5) |
| SAC station: Jxx1 | 5.501838e-07 | 3.670917e-07 | PASS (<=5e-5) |
| SAC station: Jxx2 | 1.530852e-06 | 8.301302e-07 | PASS (<=5e-5) |
| SAC station: Jxz1 | 3.526036e-06 | 1.854754e-06 | PASS (<=5e-5) |
| SAC station: Jxz2 | 5.591589e-06 | 3.748205e-06 | PASS (<=5e-5) |
| SAC station: Jzz1 | 6.319720e-07 | 4.684864e-07 | PASS (<=5e-5) |
| SAC station: Jzz2 | 1.111351e-06 | 6.406255e-07 | PASS (<=5e-5) |
| SAC station: Txx | 4.851204e-07 | 2.916066e-07 | PASS (<=5e-5) |
| SAC station: Txz | 3.465290e-06 | 1.708202e-06 | PASS (<=5e-5) |
| SAC station: Tzz | 3.171144e-07 | 2.117506e-07 | PASS (<=5e-5) |
| SAC station: Vx | 8.762771e-07 | 5.581784e-07 | PASS (<=5e-5) |
| SAC station: Vz | 9.011392e-07 | 6.635435e-07 | PASS (<=5e-5) |
| SAC line: Jxx1 | 3.617786e-07 | 3.432385e-07 | PASS (<=5e-5) |
| SAC line: Jxx2 | 3.874587e-07 | 2.451648e-07 | PASS (<=5e-5) |
| SAC line: Jxz1 | 4.349120e-06 | 3.375290e-06 | PASS (<=5e-5) |
| SAC line: Jxz2 | 6.575123e-06 | 6.799000e-06 | PASS (<=5e-5) |
| SAC line: Jzz1 | 5.955260e-07 | 5.263036e-07 | PASS (<=5e-5) |
| SAC line: Jzz2 | 6.785996e-07 | 3.931089e-07 | PASS (<=5e-5) |
| SAC line: Txx | 1.215092e-07 | 5.213504e-08 | PASS (<=5e-5) |
| SAC line: Txz | 4.071414e-06 | 3.139741e-06 | PASS (<=5e-5) |
| SAC line: Tzz | 1.252566e-07 | 8.581911e-08 | PASS (<=5e-5) |
| SAC line: Vx | 2.764650e-06 | 1.904658e-06 | PASS (<=5e-5) |
| SAC line: Vz | 1.130509e-06 | 6.895754e-07 | PASS (<=5e-5) |

## p2_visco_gmb_import

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_visco_gmb_import`  
Candidate: `dev/benchmark/output/p2_visco_gmb_import`

- Overall: **PASS**; worst `max_abs/max|ref|` = 8.255449e-06; worst `rel_L2` = 7.068537e-06; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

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
| volume.nc: Vx | 2.610753e-06 | 1.050274e-06 | PASS (<=5e-5) |
| volume.nc: Vz | 1.042780e-06 | 4.289001e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 2.378879e-07 | 3.494862e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 3.112891e-07 | 3.441433e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 2.672166e-07 | 4.517607e-07 | PASS (<=5e-5) |
| SAC station: Jxx1 | 8.504438e-07 | 3.617526e-07 | PASS (<=5e-5) |
| SAC station: Jxx2 | 1.121567e-06 | 8.035310e-07 | PASS (<=5e-5) |
| SAC station: Jxz1 | 4.358915e-06 | 1.669945e-06 | PASS (<=5e-5) |
| SAC station: Jxz2 | 7.844479e-06 | 3.705382e-06 | PASS (<=5e-5) |
| SAC station: Jzz1 | 4.783890e-07 | 4.239948e-07 | PASS (<=5e-5) |
| SAC station: Jzz2 | 8.139253e-07 | 5.854792e-07 | PASS (<=5e-5) |
| SAC station: Txx | 2.551932e-07 | 2.086397e-07 | PASS (<=5e-5) |
| SAC station: Txz | 3.904409e-06 | 1.438059e-06 | PASS (<=5e-5) |
| SAC station: Tzz | 2.471545e-07 | 1.883094e-07 | PASS (<=5e-5) |
| SAC station: Vx | 7.715786e-07 | 5.100169e-07 | PASS (<=5e-5) |
| SAC station: Vz | 9.523821e-07 | 6.792392e-07 | PASS (<=5e-5) |
| SAC line: Jxx1 | 2.747111e-07 | 2.047796e-07 | PASS (<=5e-5) |
| SAC line: Jxx2 | 3.948564e-07 | 2.537346e-07 | PASS (<=5e-5) |
| SAC line: Jxz1 | 5.612314e-06 | 3.234395e-06 | PASS (<=5e-5) |
| SAC line: Jxz2 | 8.255449e-06 | 7.068537e-06 | PASS (<=5e-5) |
| SAC line: Jzz1 | 7.073261e-07 | 6.797120e-07 | PASS (<=5e-5) |
| SAC line: Jzz2 | 5.345831e-07 | 3.154492e-07 | PASS (<=5e-5) |
| SAC line: Txx | 1.275783e-07 | 8.790113e-08 | PASS (<=5e-5) |
| SAC line: Txz | 4.805115e-06 | 2.859536e-06 | PASS (<=5e-5) |
| SAC line: Tzz | 1.317961e-07 | 9.823135e-08 | PASS (<=5e-5) |
| SAC line: Vx | 3.595407e-06 | 1.896687e-06 | PASS (<=5e-5) |
| SAC line: Vz | 1.442441e-06 | 7.663572e-07 | PASS (<=5e-5) |

## p2_visco_graves_code

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_visco_graves_code`  
Candidate: `dev/benchmark/output/p2_visco_graves_code`

- Overall: **PASS**; worst `max_abs/max|ref|` = 4.972188e-06; worst `rel_L2` = 2.474245e-06; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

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
| volume.nc: Vx | 1.292117e-06 | 9.462328e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 1.112144e-06 | 4.720746e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 1.531327e-07 | 2.513121e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 3.752892e-07 | 3.765156e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 1.840905e-07 | 3.797918e-07 | PASS (<=5e-5) |
| SAC station: Txx | 3.895448e-07 | 2.393638e-07 | PASS (<=5e-5) |
| SAC station: Txz | 4.972188e-06 | 1.945315e-06 | PASS (<=5e-5) |
| SAC station: Tzz | 2.375836e-07 | 1.758890e-07 | PASS (<=5e-5) |
| SAC station: Vx | 9.308771e-07 | 4.770183e-07 | PASS (<=5e-5) |
| SAC station: Vz | 1.414944e-06 | 7.550119e-07 | PASS (<=5e-5) |
| SAC line: Txx | 1.216699e-07 | 7.934040e-08 | PASS (<=5e-5) |
| SAC line: Txz | 4.318323e-06 | 2.474245e-06 | PASS (<=5e-5) |
| SAC line: Tzz | 2.508978e-07 | 1.456710e-07 | PASS (<=5e-5) |
| SAC line: Vx | 2.568239e-06 | 1.298353e-06 | PASS (<=5e-5) |
| SAC line: Vz | 2.089566e-06 | 7.323862e-07 | PASS (<=5e-5) |

## p2_vti_code

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_vti_code`  
Candidate: `dev/benchmark/output/p2_vti_code`

- Overall: **PASS**; worst `max_abs/max|ref|` = 4.781257e-06; worst `rel_L2` = 2.399460e-06; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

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
| volume.nc: Vx | 1.647521e-06 | 5.074711e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 8.715665e-07 | 3.655431e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 1.473479e-07 | 2.406525e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 1.848227e-07 | 2.046819e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 1.750412e-07 | 1.978204e-07 | PASS (<=5e-5) |
| SAC station: Txx | 1.347734e-06 | 5.756651e-07 | PASS (<=5e-5) |
| SAC station: Txz | 2.375722e-06 | 1.050881e-06 | PASS (<=5e-5) |
| SAC station: Tzz | 3.624032e-07 | 1.647553e-07 | PASS (<=5e-5) |
| SAC station: Vx | 7.950334e-07 | 4.733757e-07 | PASS (<=5e-5) |
| SAC station: Vz | 1.669995e-06 | 8.331870e-07 | PASS (<=5e-5) |
| SAC line: Txx | 2.525220e-07 | 8.608465e-08 | PASS (<=5e-5) |
| SAC line: Txz | 4.781257e-06 | 2.217946e-06 | PASS (<=5e-5) |
| SAC line: Tzz | 2.183088e-07 | 9.737218e-08 | PASS (<=5e-5) |
| SAC line: Vx | 4.495328e-06 | 2.399460e-06 | PASS (<=5e-5) |
| SAC line: Vz | 7.756906e-07 | 4.792444e-07 | PASS (<=5e-5) |

## p2_vti_grid_cij_ari

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_vti_grid_cij_ari`  
Candidate: `dev/benchmark/output/p2_vti_grid_cij_ari`

- Overall: **PASS**; worst `max_abs/max|ref|` = 3.520779e-06; worst `rel_L2` = 1.808366e-06; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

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
| volume.nc: Vx | 9.095398e-07 | 6.674739e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 1.780427e-06 | 5.817488e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 2.245254e-07 | 3.588728e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 1.166465e-07 | 2.760071e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 1.858910e-07 | 3.939185e-07 | PASS (<=5e-5) |
| SAC station: Txx | 6.033904e-07 | 2.915878e-07 | PASS (<=5e-5) |
| SAC station: Txz | 2.127956e-06 | 1.240003e-06 | PASS (<=5e-5) |
| SAC station: Tzz | 2.161538e-07 | 1.715278e-07 | PASS (<=5e-5) |
| SAC station: Vx | 1.182844e-06 | 4.857628e-07 | PASS (<=5e-5) |
| SAC station: Vz | 9.938641e-07 | 5.551004e-07 | PASS (<=5e-5) |
| SAC line: Txx | 1.899718e-07 | 9.974940e-08 | PASS (<=5e-5) |
| SAC line: Txz | 2.483433e-06 | 1.808366e-06 | PASS (<=5e-5) |
| SAC line: Tzz | 2.710141e-07 | 1.135774e-07 | PASS (<=5e-5) |
| SAC line: Vx | 3.520779e-06 | 1.632630e-06 | PASS (<=5e-5) |
| SAC line: Vz | 1.154696e-06 | 5.722218e-07 | PASS (<=5e-5) |

## p2_vti_grid_cij_har

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_vti_grid_cij_har`  
Candidate: `dev/benchmark/output/p2_vti_grid_cij_har`

- Overall: **PASS**; worst `max_abs/max|ref|` = 5.971072e-06; worst `rel_L2` = 2.333438e-06; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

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
| volume.nc: Vx | 1.025433e-06 | 6.551628e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 8.492415e-07 | 4.549856e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 3.368239e-07 | 4.251886e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 2.008610e-07 | 3.349934e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 1.759767e-07 | 3.629202e-07 | PASS (<=5e-5) |
| SAC station: Txx | 6.033838e-07 | 3.349386e-07 | PASS (<=5e-5) |
| SAC station: Txz | 2.411715e-06 | 9.877201e-07 | PASS (<=5e-5) |
| SAC station: Tzz | 2.160428e-07 | 1.561077e-07 | PASS (<=5e-5) |
| SAC station: Vx | 9.666598e-07 | 4.539151e-07 | PASS (<=5e-5) |
| SAC station: Vz | 7.458762e-07 | 4.875553e-07 | PASS (<=5e-5) |
| SAC line: Txx | 1.899741e-07 | 1.085817e-07 | PASS (<=5e-5) |
| SAC line: Txz | 5.971072e-06 | 2.333438e-06 | PASS (<=5e-5) |
| SAC line: Tzz | 1.806918e-07 | 7.099664e-08 | PASS (<=5e-5) |
| SAC line: Vx | 2.615747e-06 | 1.493178e-06 | PASS (<=5e-5) |
| SAC line: Vz | 1.039406e-06 | 4.958575e-07 | PASS (<=5e-5) |

## p2_vti_grid_cij_loc

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_vti_grid_cij_loc`  
Candidate: `dev/benchmark/output/p2_vti_grid_cij_loc`

- Overall: **PASS**; worst `max_abs/max|ref|` = 2.929263e-06; worst `rel_L2` = 1.821432e-06; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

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
| volume.nc: Vx | 1.144559e-06 | 7.307126e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 7.649345e-07 | 4.793547e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 1.683491e-07 | 3.097648e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 1.036729e-07 | 2.493632e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 1.793133e-07 | 3.676531e-07 | PASS (<=5e-5) |
| SAC station: Txx | 7.750592e-07 | 4.138862e-07 | PASS (<=5e-5) |
| SAC station: Txz | 2.283065e-06 | 9.563348e-07 | PASS (<=5e-5) |
| SAC station: Tzz | 2.163563e-07 | 1.344685e-07 | PASS (<=5e-5) |
| SAC station: Vx | 1.096590e-06 | 4.603403e-07 | PASS (<=5e-5) |
| SAC station: Vz | 7.006181e-07 | 4.623863e-07 | PASS (<=5e-5) |
| SAC line: Txx | 1.899729e-07 | 1.100269e-07 | PASS (<=5e-5) |
| SAC line: Txz | 2.929263e-06 | 1.821432e-06 | PASS (<=5e-5) |
| SAC line: Tzz | 2.258619e-07 | 1.073688e-07 | PASS (<=5e-5) |
| SAC line: Vx | 2.864942e-06 | 1.488855e-06 | PASS (<=5e-5) |
| SAC line: Vz | 1.152298e-06 | 4.970732e-07 | PASS (<=5e-5) |

## p2_vti_grid_prem_ari

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_vti_grid_prem_ari`  
Candidate: `dev/benchmark/output/p2_vti_grid_prem_ari`

- Overall: **PASS**; worst `max_abs/max|ref|` = 2.380606e-06; worst `rel_L2` = 1.499782e-06; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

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
| volume.nc: Vx | 1.527517e-06 | 8.804076e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 7.372349e-07 | 4.712041e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 1.073994e-07 | 2.715011e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 1.022438e-07 | 2.654490e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 4.280275e-07 | 5.561878e-07 | PASS (<=5e-5) |
| SAC station: Txx | 6.330583e-07 | 2.222800e-07 | PASS (<=5e-5) |
| SAC station: Txz | 2.061397e-06 | 9.304404e-07 | PASS (<=5e-5) |
| SAC station: Tzz | 3.189962e-07 | 1.785313e-07 | PASS (<=5e-5) |
| SAC station: Vx | 8.081016e-07 | 3.866269e-07 | PASS (<=5e-5) |
| SAC station: Vz | 8.136918e-07 | 3.889793e-07 | PASS (<=5e-5) |
| SAC line: Txx | 1.826588e-07 | 9.161049e-08 | PASS (<=5e-5) |
| SAC line: Txz | 2.380606e-06 | 1.499782e-06 | PASS (<=5e-5) |
| SAC line: Tzz | 1.774390e-07 | 8.497415e-08 | PASS (<=5e-5) |
| SAC line: Vx | 2.191480e-06 | 1.309659e-06 | PASS (<=5e-5) |
| SAC line: Vz | 8.555080e-07 | 4.462330e-07 | PASS (<=5e-5) |

## p2_vti_grid_prem_har

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_vti_grid_prem_har`  
Candidate: `dev/benchmark/output/p2_vti_grid_prem_har`

- Overall: **PASS**; worst `max_abs/max|ref|` = 4.201615e-06; worst `rel_L2` = 2.632461e-06; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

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
| volume.nc: Vx | 1.072671e-06 | 7.579899e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 1.250871e-06 | 4.595749e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 4.296807e-07 | 4.520557e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 2.043518e-07 | 2.859519e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 1.765034e-07 | 3.879720e-07 | PASS (<=5e-5) |
| SAC station: Txx | 5.539250e-07 | 2.933814e-07 | PASS (<=5e-5) |
| SAC station: Txz | 1.804506e-06 | 7.912102e-07 | PASS (<=5e-5) |
| SAC station: Tzz | 3.186176e-07 | 1.956639e-07 | PASS (<=5e-5) |
| SAC station: Vx | 8.884032e-07 | 5.256521e-07 | PASS (<=5e-5) |
| SAC station: Vz | 7.570968e-07 | 5.343374e-07 | PASS (<=5e-5) |
| SAC line: Txx | 3.196524e-07 | 1.807860e-07 | PASS (<=5e-5) |
| SAC line: Txz | 4.201615e-06 | 2.632461e-06 | PASS (<=5e-5) |
| SAC line: Tzz | 1.774743e-07 | 1.230994e-07 | PASS (<=5e-5) |
| SAC line: Vx | 3.027140e-06 | 1.485446e-06 | PASS (<=5e-5) |
| SAC line: Vz | 9.980217e-07 | 6.076809e-07 | PASS (<=5e-5) |

## p2_vti_grid_prem_loc

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_vti_grid_prem_loc`  
Candidate: `dev/benchmark/output/p2_vti_grid_prem_loc`

- Overall: **PASS**; worst `max_abs/max|ref|` = 3.602066e-06; worst `rel_L2` = 1.666999e-06; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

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
| volume.nc: Vx | 8.951310e-07 | 7.566075e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 1.083019e-06 | 5.275824e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 2.148071e-07 | 3.143436e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 2.044982e-07 | 3.577919e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 3.405121e-07 | 5.071703e-07 | PASS (<=5e-5) |
| SAC station: Txx | 5.536661e-07 | 2.117196e-07 | PASS (<=5e-5) |
| SAC station: Txz | 2.314690e-06 | 8.471895e-07 | PASS (<=5e-5) |
| SAC station: Tzz | 2.126671e-07 | 1.563834e-07 | PASS (<=5e-5) |
| SAC station: Vx | 8.100935e-07 | 3.521360e-07 | PASS (<=5e-5) |
| SAC station: Vz | 1.051543e-06 | 4.979075e-07 | PASS (<=5e-5) |
| SAC line: Txx | 1.369947e-07 | 7.620768e-08 | PASS (<=5e-5) |
| SAC line: Txz | 3.602066e-06 | 1.666999e-06 | PASS (<=5e-5) |
| SAC line: Tzz | 1.774527e-07 | 1.165126e-07 | PASS (<=5e-5) |
| SAC line: Vx | 2.169907e-06 | 1.468079e-06 | PASS (<=5e-5) |
| SAC line: Vz | 8.524558e-07 | 5.412742e-07 | PASS (<=5e-5) |

## p2_vti_grid_thomsen_ari

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_vti_grid_thomsen_ari`  
Candidate: `dev/benchmark/output/p2_vti_grid_thomsen_ari`

- Overall: **PASS**; worst `max_abs/max|ref|` = 3.192398e-06; worst `rel_L2` = 1.649640e-06; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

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
| volume.nc: Vx | 1.375284e-06 | 8.219335e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 1.233870e-06 | 4.725000e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 1.574730e-07 | 2.686530e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 1.022059e-07 | 2.469612e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 2.603733e-07 | 4.228035e-07 | PASS (<=5e-5) |
| SAC station: Txx | 4.854172e-07 | 2.801108e-07 | PASS (<=5e-5) |
| SAC station: Txz | 2.075646e-06 | 8.543818e-07 | PASS (<=5e-5) |
| SAC station: Tzz | 2.145594e-07 | 1.346010e-07 | PASS (<=5e-5) |
| SAC station: Vx | 8.680821e-07 | 4.406072e-07 | PASS (<=5e-5) |
| SAC station: Vz | 8.437683e-07 | 4.484031e-07 | PASS (<=5e-5) |
| SAC line: Txx | 1.856442e-07 | 8.858527e-08 | PASS (<=5e-5) |
| SAC line: Txz | 3.142799e-06 | 1.649640e-06 | PASS (<=5e-5) |
| SAC line: Tzz | 1.325623e-07 | 7.574719e-08 | PASS (<=5e-5) |
| SAC line: Vx | 3.192398e-06 | 1.452770e-06 | PASS (<=5e-5) |
| SAC line: Vz | 1.386180e-06 | 6.225263e-07 | PASS (<=5e-5) |

## p2_vti_grid_thomsen_har

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_vti_grid_thomsen_har`  
Candidate: `dev/benchmark/output/p2_vti_grid_thomsen_har`

- Overall: **PASS**; worst `max_abs/max|ref|` = 3.203855e-06; worst `rel_L2` = 1.854180e-06; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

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
| volume.nc: Vx | 1.097275e-06 | 8.498168e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 1.088193e-06 | 4.661315e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 1.095716e-07 | 2.558570e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 1.404131e-07 | 2.336572e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 2.019785e-07 | 4.357759e-07 | PASS (<=5e-5) |
| SAC station: Txx | 4.044622e-07 | 2.302303e-07 | PASS (<=5e-5) |
| SAC station: Txz | 2.233420e-06 | 9.055865e-07 | PASS (<=5e-5) |
| SAC station: Tzz | 3.212703e-07 | 1.396006e-07 | PASS (<=5e-5) |
| SAC station: Vx | 7.160321e-07 | 4.297615e-07 | PASS (<=5e-5) |
| SAC station: Vz | 9.192761e-07 | 5.736918e-07 | PASS (<=5e-5) |
| SAC line: Txx | 1.856421e-07 | 7.371965e-08 | PASS (<=5e-5) |
| SAC line: Txz | 3.203855e-06 | 1.854180e-06 | PASS (<=5e-5) |
| SAC line: Tzz | 1.767932e-07 | 1.045815e-07 | PASS (<=5e-5) |
| SAC line: Vx | 1.985464e-06 | 1.337310e-06 | PASS (<=5e-5) |
| SAC line: Vz | 9.426190e-07 | 4.562239e-07 | PASS (<=5e-5) |

## p2_vti_grid_thomsen_loc

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_vti_grid_thomsen_loc`  
Candidate: `dev/benchmark/output/p2_vti_grid_thomsen_loc`

- Overall: **PASS**; worst `max_abs/max|ref|` = 3.883425e-06; worst `rel_L2` = 1.975382e-06; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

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
| volume.nc: Vx | 1.800904e-06 | 9.112041e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 1.042949e-06 | 4.823937e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 2.190855e-07 | 3.691066e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 1.085714e-07 | 2.381481e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 3.329951e-07 | 5.224121e-07 | PASS (<=5e-5) |
| SAC station: Txx | 7.275886e-07 | 3.236733e-07 | PASS (<=5e-5) |
| SAC station: Txz | 3.154039e-06 | 1.069266e-06 | PASS (<=5e-5) |
| SAC station: Tzz | 4.290139e-07 | 1.704074e-07 | PASS (<=5e-5) |
| SAC station: Vx | 8.932237e-07 | 4.645419e-07 | PASS (<=5e-5) |
| SAC station: Vz | 6.788149e-07 | 5.004644e-07 | PASS (<=5e-5) |
| SAC line: Txx | 2.784624e-07 | 1.712696e-07 | PASS (<=5e-5) |
| SAC line: Txz | 3.598139e-06 | 1.767881e-06 | PASS (<=5e-5) |
| SAC line: Tzz | 2.651540e-07 | 9.934474e-08 | PASS (<=5e-5) |
| SAC line: Vx | 3.883425e-06 | 1.975382e-06 | PASS (<=5e-5) |
| SAC line: Vz | 1.546894e-06 | 6.076065e-07 | PASS (<=5e-5) |

## p2_vti_import

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_vti_import`  
Candidate: `dev/benchmark/output/p2_vti_import`

- Overall: **PASS**; worst `max_abs/max|ref|` = 3.526979e-06; worst `rel_L2` = 2.144941e-06; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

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
| volume.nc: Vx | 8.740095e-07 | 7.065212e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 7.719228e-07 | 4.785576e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 2.184186e-07 | 3.617351e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 3.046569e-07 | 3.498698e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 1.600739e-07 | 3.338343e-07 | PASS (<=5e-5) |
| SAC station: Txx | 7.185784e-07 | 3.094508e-07 | PASS (<=5e-5) |
| SAC station: Txz | 3.526979e-06 | 1.408638e-06 | PASS (<=5e-5) |
| SAC station: Tzz | 2.116714e-07 | 1.434157e-07 | PASS (<=5e-5) |
| SAC station: Vx | 8.376679e-07 | 4.866594e-07 | PASS (<=5e-5) |
| SAC station: Vz | 1.163127e-06 | 7.415713e-07 | PASS (<=5e-5) |
| SAC line: Txx | 2.305943e-07 | 1.468899e-07 | PASS (<=5e-5) |
| SAC line: Txz | 3.147031e-06 | 2.144941e-06 | PASS (<=5e-5) |
| SAC line: Tzz | 1.388961e-07 | 8.212975e-08 | PASS (<=5e-5) |
| SAC line: Vx | 1.959439e-06 | 1.484321e-06 | PASS (<=5e-5) |
| SAC line: Vz | 7.933131e-07 | 5.286012e-07 | PASS (<=5e-5) |

## p2_vti_layer_cij_ari

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_vti_layer_cij_ari`  
Candidate: `dev/benchmark/output/p2_vti_layer_cij_ari`

- Overall: **PASS**; worst `max_abs/max|ref|` = 2.963363e-06; worst `rel_L2` = 1.881799e-06; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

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
| volume.nc: Vx | 2.061835e-06 | 8.182499e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 1.006670e-06 | 4.682244e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 2.236599e-07 | 3.881502e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 1.554368e-07 | 2.755634e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 2.217701e-07 | 4.284490e-07 | PASS (<=5e-5) |
| SAC station: Txx | 8.529506e-07 | 4.070555e-07 | PASS (<=5e-5) |
| SAC station: Txz | 2.123274e-06 | 9.691045e-07 | PASS (<=5e-5) |
| SAC station: Tzz | 2.154269e-07 | 1.318385e-07 | PASS (<=5e-5) |
| SAC station: Vx | 1.013386e-06 | 4.944313e-07 | PASS (<=5e-5) |
| SAC station: Vz | 1.055753e-06 | 5.485448e-07 | PASS (<=5e-5) |
| SAC line: Txx | 9.486770e-08 | 7.812017e-08 | PASS (<=5e-5) |
| SAC line: Txz | 2.845602e-06 | 1.881799e-06 | PASS (<=5e-5) |
| SAC line: Tzz | 1.792864e-07 | 8.590160e-08 | PASS (<=5e-5) |
| SAC line: Vx | 2.963363e-06 | 1.765785e-06 | PASS (<=5e-5) |
| SAC line: Vz | 6.941523e-07 | 3.974701e-07 | PASS (<=5e-5) |

## p2_vti_layer_cij_har

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_vti_layer_cij_har`  
Candidate: `dev/benchmark/output/p2_vti_layer_cij_har`

- Overall: **PASS**; worst `max_abs/max|ref|` = 4.384797e-06; worst `rel_L2` = 2.049287e-06; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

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
| volume.nc: Vx | 9.073438e-07 | 5.957203e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 1.381000e-06 | 4.551326e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 4.473695e-07 | 4.815320e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 1.165733e-07 | 2.303530e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 3.547513e-07 | 4.288665e-07 | PASS (<=5e-5) |
| SAC station: Txx | 5.972512e-07 | 2.326429e-07 | PASS (<=5e-5) |
| SAC station: Txz | 2.779372e-06 | 1.112083e-06 | PASS (<=5e-5) |
| SAC station: Tzz | 2.423355e-07 | 1.503917e-07 | PASS (<=5e-5) |
| SAC station: Vx | 9.041638e-07 | 4.483838e-07 | PASS (<=5e-5) |
| SAC station: Vz | 6.834288e-07 | 4.281420e-07 | PASS (<=5e-5) |
| SAC line: Txx | 2.845908e-07 | 1.498593e-07 | PASS (<=5e-5) |
| SAC line: Txz | 3.082355e-06 | 2.049287e-06 | PASS (<=5e-5) |
| SAC line: Tzz | 1.793048e-07 | 8.752822e-08 | PASS (<=5e-5) |
| SAC line: Vx | 4.384797e-06 | 2.022140e-06 | PASS (<=5e-5) |
| SAC line: Vz | 8.099967e-07 | 5.547782e-07 | PASS (<=5e-5) |

## p2_vti_layer_cij_loc

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_vti_layer_cij_loc`  
Candidate: `dev/benchmark/output/p2_vti_layer_cij_loc`

- Overall: **PASS**; worst `max_abs/max|ref|` = 4.070031e-06; worst `rel_L2` = 2.197651e-06; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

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
| volume.nc: Vx | 1.504976e-06 | 7.682147e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 1.254218e-06 | 4.859887e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 2.236807e-07 | 3.411866e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 1.910897e-07 | 2.955327e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 3.548083e-07 | 4.487730e-07 | PASS (<=5e-5) |
| SAC station: Txx | 4.263223e-07 | 2.313058e-07 | PASS (<=5e-5) |
| SAC station: Txz | 1.890835e-06 | 7.546076e-07 | PASS (<=5e-5) |
| SAC station: Tzz | 4.308040e-07 | 1.737427e-07 | PASS (<=5e-5) |
| SAC station: Vx | 9.278709e-07 | 4.562942e-07 | PASS (<=5e-5) |
| SAC station: Vz | 9.300810e-07 | 4.817861e-07 | PASS (<=5e-5) |
| SAC line: Txx | 1.896898e-07 | 7.088493e-08 | PASS (<=5e-5) |
| SAC line: Txz | 4.070031e-06 | 2.197651e-06 | PASS (<=5e-5) |
| SAC line: Tzz | 2.240916e-07 | 1.239151e-07 | PASS (<=5e-5) |
| SAC line: Vx | 3.736161e-06 | 1.647773e-06 | PASS (<=5e-5) |
| SAC line: Vz | 1.416657e-06 | 6.537546e-07 | PASS (<=5e-5) |

## p2_vti_layer_prem_ari

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_vti_layer_prem_ari`  
Candidate: `dev/benchmark/output/p2_vti_layer_prem_ari`

- Overall: **PASS**; worst `max_abs/max|ref|` = 3.301181e-06; worst `rel_L2` = 1.713456e-06; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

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
| volume.nc: Vx | 8.383874e-07 | 7.106189e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 9.844932e-07 | 4.065206e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 1.604908e-07 | 3.035402e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 2.568639e-07 | 2.706283e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 2.600319e-07 | 3.868775e-07 | PASS (<=5e-5) |
| SAC station: Txx | 6.278939e-07 | 3.004586e-07 | PASS (<=5e-5) |
| SAC station: Txz | 2.009265e-06 | 1.074700e-06 | PASS (<=5e-5) |
| SAC station: Tzz | 3.215431e-07 | 1.800621e-07 | PASS (<=5e-5) |
| SAC station: Vx | 1.236903e-06 | 4.861690e-07 | PASS (<=5e-5) |
| SAC station: Vz | 9.144074e-07 | 4.449203e-07 | PASS (<=5e-5) |
| SAC line: Txx | 2.734549e-07 | 8.162488e-08 | PASS (<=5e-5) |
| SAC line: Txz | 3.301181e-06 | 1.713456e-06 | PASS (<=5e-5) |
| SAC line: Tzz | 8.784333e-08 | 6.820251e-08 | PASS (<=5e-5) |
| SAC line: Vx | 2.437689e-06 | 1.628837e-06 | PASS (<=5e-5) |
| SAC line: Vz | 9.576004e-07 | 4.774060e-07 | PASS (<=5e-5) |

## p2_vti_layer_prem_har

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_vti_layer_prem_har`  
Candidate: `dev/benchmark/output/p2_vti_layer_prem_har`

- Overall: **PASS**; worst `max_abs/max|ref|` = 4.423056e-06; worst `rel_L2` = 2.859330e-06; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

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
| volume.nc: Vx | 1.673969e-06 | 6.761457e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 9.445742e-07 | 3.952926e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 2.140318e-07 | 2.859872e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 1.476498e-07 | 2.550484e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 2.472996e-07 | 4.034931e-07 | PASS (<=5e-5) |
| SAC station: Txx | 3.142009e-07 | 1.754798e-07 | PASS (<=5e-5) |
| SAC station: Txz | 1.560377e-06 | 7.074834e-07 | PASS (<=5e-5) |
| SAC station: Tzz | 2.142889e-07 | 1.080765e-07 | PASS (<=5e-5) |
| SAC station: Vx | 7.420057e-07 | 3.350476e-07 | PASS (<=5e-5) |
| SAC station: Vz | 1.202298e-06 | 6.278837e-07 | PASS (<=5e-5) |
| SAC line: Txx | 1.823041e-07 | 8.033406e-08 | PASS (<=5e-5) |
| SAC line: Txz | 4.423056e-06 | 2.859330e-06 | PASS (<=5e-5) |
| SAC line: Tzz | 1.757441e-07 | 7.234406e-08 | PASS (<=5e-5) |
| SAC line: Vx | 2.179502e-06 | 1.564637e-06 | PASS (<=5e-5) |
| SAC line: Vz | 1.429374e-06 | 5.826676e-07 | PASS (<=5e-5) |

## p2_vti_layer_prem_loc

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_vti_layer_prem_loc`  
Candidate: `dev/benchmark/output/p2_vti_layer_prem_loc`

- Overall: **PASS**; worst `max_abs/max|ref|` = 2.867710e-06; worst `rel_L2` = 1.670950e-06; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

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
| volume.nc: Vx | 1.347048e-06 | 7.914057e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 1.018653e-06 | 4.627112e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 2.140338e-07 | 2.851819e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 2.054349e-07 | 3.158985e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 3.247858e-07 | 4.840934e-07 | PASS (<=5e-5) |
| SAC station: Txx | 4.707575e-07 | 2.342309e-07 | PASS (<=5e-5) |
| SAC station: Txz | 1.493684e-06 | 8.635396e-07 | PASS (<=5e-5) |
| SAC station: Tzz | 2.678417e-07 | 1.636474e-07 | PASS (<=5e-5) |
| SAC station: Vx | 7.830831e-07 | 4.029734e-07 | PASS (<=5e-5) |
| SAC station: Vz | 8.022558e-07 | 4.667337e-07 | PASS (<=5e-5) |
| SAC line: Txx | 1.822901e-07 | 9.909935e-08 | PASS (<=5e-5) |
| SAC line: Txz | 1.975561e-06 | 1.412496e-06 | PASS (<=5e-5) |
| SAC line: Tzz | 2.635515e-07 | 1.246805e-07 | PASS (<=5e-5) |
| SAC line: Vx | 2.867710e-06 | 1.670950e-06 | PASS (<=5e-5) |
| SAC line: Vz | 1.056113e-06 | 5.320535e-07 | PASS (<=5e-5) |

## p2_vti_layer_thomsen_ari

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_vti_layer_thomsen_ari`  
Candidate: `dev/benchmark/output/p2_vti_layer_thomsen_ari`

- Overall: **PASS**; worst `max_abs/max|ref|` = 2.950616e-06; worst `rel_L2` = 1.505255e-06; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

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
| volume.nc: Vx | 1.138827e-06 | 7.899833e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 1.244080e-06 | 4.750816e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 2.182537e-07 | 3.320893e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 1.028127e-07 | 2.352605e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 3.349433e-07 | 4.590533e-07 | PASS (<=5e-5) |
| SAC station: Txx | 7.190732e-07 | 3.384774e-07 | PASS (<=5e-5) |
| SAC station: Txz | 1.512260e-06 | 6.006741e-07 | PASS (<=5e-5) |
| SAC station: Tzz | 3.253422e-07 | 1.894706e-07 | PASS (<=5e-5) |
| SAC station: Vx | 8.931832e-07 | 4.333083e-07 | PASS (<=5e-5) |
| SAC station: Vz | 7.488508e-07 | 4.677291e-07 | PASS (<=5e-5) |
| SAC line: Txx | 9.265653e-08 | 6.645978e-08 | PASS (<=5e-5) |
| SAC line: Txz | 2.950616e-06 | 1.505255e-06 | PASS (<=5e-5) |
| SAC line: Tzz | 8.743470e-08 | 7.277958e-08 | PASS (<=5e-5) |
| SAC line: Vx | 2.672735e-06 | 1.372399e-06 | PASS (<=5e-5) |
| SAC line: Vz | 7.210785e-07 | 4.449802e-07 | PASS (<=5e-5) |

## p2_vti_layer_thomsen_har

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_vti_layer_thomsen_har`  
Candidate: `dev/benchmark/output/p2_vti_layer_thomsen_har`

- Overall: **PASS**; worst `max_abs/max|ref|` = 2.886028e-06; worst `rel_L2` = 1.428758e-06; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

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
| volume.nc: Vx | 1.196431e-06 | 8.008171e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 1.675676e-06 | 4.717564e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 5.457420e-07 | 4.642445e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 1.284660e-07 | 2.609924e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 1.755365e-07 | 4.432504e-07 | PASS (<=5e-5) |
| SAC station: Txx | 5.597561e-07 | 2.940519e-07 | PASS (<=5e-5) |
| SAC station: Txz | 2.886028e-06 | 1.316888e-06 | PASS (<=5e-5) |
| SAC station: Tzz | 3.251894e-07 | 1.794711e-07 | PASS (<=5e-5) |
| SAC station: Vx | 6.703289e-07 | 3.952389e-07 | PASS (<=5e-5) |
| SAC station: Vz | 4.997540e-07 | 4.037094e-07 | PASS (<=5e-5) |
| SAC line: Txx | 2.779664e-07 | 1.198564e-07 | PASS (<=5e-5) |
| SAC line: Txz | 2.096149e-06 | 1.355904e-06 | PASS (<=5e-5) |
| SAC line: Tzz | 1.312063e-07 | 5.805659e-08 | PASS (<=5e-5) |
| SAC line: Vx | 2.668234e-06 | 1.428758e-06 | PASS (<=5e-5) |
| SAC line: Vz | 1.387034e-06 | 5.224298e-07 | PASS (<=5e-5) |

## p2_vti_layer_thomsen_loc

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_vti_layer_thomsen_loc`  
Candidate: `dev/benchmark/output/p2_vti_layer_thomsen_loc`

- Overall: **PASS**; worst `max_abs/max|ref|` = 5.025403e-06; worst `rel_L2` = 2.655640e-06; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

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
| volume.nc: Vx | 1.866969e-06 | 9.480745e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 1.527183e-06 | 5.697855e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 1.637341e-07 | 2.983409e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 5.139902e-07 | 5.293245e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 3.510777e-07 | 5.132564e-07 | PASS (<=5e-5) |
| SAC station: Txx | 7.990641e-07 | 3.250872e-07 | PASS (<=5e-5) |
| SAC station: Txz | 2.062380e-06 | 9.022879e-07 | PASS (<=5e-5) |
| SAC station: Tzz | 3.252031e-07 | 1.935208e-07 | PASS (<=5e-5) |
| SAC station: Vx | 9.339214e-07 | 4.985756e-07 | PASS (<=5e-5) |
| SAC station: Vz | 8.330369e-07 | 5.281410e-07 | PASS (<=5e-5) |
| SAC line: Txx | 1.852641e-07 | 8.198758e-08 | PASS (<=5e-5) |
| SAC line: Txz | 5.025403e-06 | 2.655640e-06 | PASS (<=5e-5) |
| SAC line: Tzz | 4.372208e-07 | 2.982143e-07 | PASS (<=5e-5) |
| SAC line: Vx | 2.472220e-06 | 1.478356e-06 | PASS (<=5e-5) |
| SAC line: Vz | 9.692665e-07 | 4.862030e-07 | PASS (<=5e-5) |

