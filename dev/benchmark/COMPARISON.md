# Numerical Comparison (cgfd2d vs Reference Solution)

- Generated: 2026-12-21 04:37:36 UTC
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
| b01_cart_cfspml_analytic_code | 26 | 1.601118e-06 | 8.845724e-07 | PASS | PASS |
| b02_cart_ablexp_analytic_code | 26 | 0.000000e+00 | 0.000000e+00 | PASS | PASS |
| b03_import_cfspml_analytic_code | 26 | 1.428960e-06 | 8.331088e-07 | PASS | PASS |
| b04_import_ablexp_analytic_code | 26 | 0.000000e+00 | 0.000000e+00 | PASS | PASS |
| b05_cart_cfspml_discrete_code | 26 | 1.313460e-06 | 8.669721e-07 | PASS | PASS |
| b06_cart_cfspml_analytic_import_media | 26 | 1.104500e-06 | 8.465345e-07 | PASS | PASS |
| b07_cart_cfspml_analytic_layer_media | 26 | 1.601118e-06 | 8.845724e-07 | PASS | PASS |
| b08_cart_cfspml_analytic_grid_media | 26 | 1.601118e-06 | 8.845724e-07 | PASS | PASS |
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
| p2_eliso_grid_ari | 29 | 6.871367e-06 | 4.076283e-06 | PASS | PASS |
| p2_eliso_grid_har | 29 | 3.382177e-06 | 2.157137e-06 | PASS | PASS |
| p2_eliso_layer_ari | 29 | 2.661412e-06 | 2.084410e-06 | PASS | PASS |
| p2_eliso_layer_har | 29 | 2.815505e-06 | 1.762109e-06 | PASS | PASS |
| p2_visco_gmb_ablexp | 44 | 0.000000e+00 | 0.000000e+00 | PASS | PASS |
| p2_visco_gmb_code | 44 | 0.000000e+00 | 0.000000e+00 | PASS | PASS |
| p2_visco_gmb_import | 44 | 9.957459e-06 | 6.388629e-06 | PASS | PASS |
| p2_visco_graves_code | 27 | 3.804598e-06 | 2.304004e-06 | PASS | PASS |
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
Candidate: `dev/benchmark/output/b01_cart_cfspml_analytic_code`

- Overall: **PASS**; worst `max_abs/max|ref|` = 1.601118e-06; worst `rel_L2` = 8.845724e-07; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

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
| volume_vel.nc: Vx | 2.455233e-07 | 1.655428e-07 | PASS (<=5e-5) |
| volume_vel.nc: Vz | 1.341287e-07 | 1.596935e-07 | PASS (<=5e-5) |
| SAC station: Exx | 8.851860e-09 | 1.418652e-09 | PASS (<=5e-5) |
| SAC station: Exz | 5.134061e-09 | 7.667188e-10 | PASS (<=5e-5) |
| SAC station: Ezz | 3.360100e-09 | 5.257602e-10 | PASS (<=5e-5) |
| SAC station: Txx | 8.918453e-09 | 1.422430e-09 | PASS (<=5e-5) |
| SAC station: Txz | 5.134014e-09 | 7.667232e-10 | PASS (<=5e-5) |
| SAC station: Tzz | 2.935556e-09 | 5.828233e-10 | PASS (<=5e-5) |
| SAC station: Vx | 6.712094e-09 | 9.207012e-10 | PASS (<=5e-5) |
| SAC station: Vz | 1.126496e-09 | 1.430006e-10 | PASS (<=5e-5) |
| SAC line: Txx | 1.229047e-08 | 2.141821e-08 | PASS (<=5e-5) |
| SAC line: Txz | 1.601118e-06 | 8.845724e-07 | PASS (<=5e-5) |
| SAC line: Tzz | 4.169731e-09 | 6.177595e-09 | PASS (<=5e-5) |
| SAC line: Vx | 3.533042e-07 | 1.321939e-07 | PASS (<=5e-5) |
| SAC line: Vz | 3.306793e-08 | 3.888662e-08 | PASS (<=5e-5) |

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

- Overall: **PASS**; worst `max_abs/max|ref|` = 1.428960e-06; worst `rel_L2` = 8.331088e-07; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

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
| volume_vel.nc: Vx | 3.679816e-07 | 1.593878e-07 | PASS (<=5e-5) |
| volume_vel.nc: Vz | 1.443509e-07 | 1.456503e-07 | PASS (<=5e-5) |
| SAC station: Exx | 5.945104e-10 | 1.596256e-10 | PASS (<=5e-5) |
| SAC station: Exz | 9.256930e-10 | 2.236829e-10 | PASS (<=5e-5) |
| SAC station: Ezz | 7.550637e-10 | 2.016875e-10 | PASS (<=5e-5) |
| SAC station: Txx | 5.871598e-10 | 1.602563e-10 | PASS (<=5e-5) |
| SAC station: Txz | 9.242389e-10 | 2.236243e-10 | PASS (<=5e-5) |
| SAC station: Tzz | 7.140392e-10 | 1.933842e-10 | PASS (<=5e-5) |
| SAC station: Vx | 3.666089e-10 | 7.657132e-11 | PASS (<=5e-5) |
| SAC station: Vz | 1.064168e-10 | 3.447705e-11 | PASS (<=5e-5) |
| SAC line: Txx | 9.846775e-08 | 1.011767e-07 | PASS (<=5e-5) |
| SAC line: Txz | 1.428960e-06 | 8.331088e-07 | PASS (<=5e-5) |
| SAC line: Tzz | 3.686720e-08 | 4.997875e-08 | PASS (<=5e-5) |
| SAC line: Vx | 2.833586e-07 | 1.115596e-07 | PASS (<=5e-5) |
| SAC line: Vz | 4.974634e-08 | 4.671305e-08 | PASS (<=5e-5) |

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

- Overall: **PASS**; worst `max_abs/max|ref|` = 1.313460e-06; worst `rel_L2` = 8.669721e-07; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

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
| volume_vel.nc: Vx | 2.046026e-07 | 1.602656e-07 | PASS (<=5e-5) |
| volume_vel.nc: Vz | 1.573435e-07 | 1.542923e-07 | PASS (<=5e-5) |
| SAC station: Exx | 9.105927e-10 | 2.213923e-10 | PASS (<=5e-5) |
| SAC station: Exz | 1.073645e-09 | 2.105093e-10 | PASS (<=5e-5) |
| SAC station: Ezz | 9.874370e-10 | 1.760285e-10 | PASS (<=5e-5) |
| SAC station: Txx | 9.255274e-10 | 2.207720e-10 | PASS (<=5e-5) |
| SAC station: Txz | 1.073313e-09 | 2.104662e-10 | PASS (<=5e-5) |
| SAC station: Tzz | 7.692543e-10 | 1.690162e-10 | PASS (<=5e-5) |
| SAC station: Vx | 6.061269e-10 | 1.374203e-10 | PASS (<=5e-5) |
| SAC station: Vz | 6.172583e-11 | 1.938314e-11 | PASS (<=5e-5) |
| SAC line: Txx | 1.911851e-08 | 2.225847e-08 | PASS (<=5e-5) |
| SAC line: Txz | 1.313460e-06 | 8.669721e-07 | PASS (<=5e-5) |
| SAC line: Tzz | 3.254425e-09 | 5.323781e-09 | PASS (<=5e-5) |
| SAC line: Vx | 3.533042e-07 | 1.302384e-07 | PASS (<=5e-5) |
| SAC line: Vz | 2.645434e-08 | 3.058802e-08 | PASS (<=5e-5) |

## b06_cart_cfspml_analytic_import_media

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/b06_cart_cfspml_analytic_import_media`  
Candidate: `dev/benchmark/output/b06_cart_cfspml_analytic_import_media`

- Overall: **PASS**; worst `max_abs/max|ref|` = 1.104500e-06; worst `rel_L2` = 8.465345e-07; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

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
| volume_vel.nc: Vx | 2.455233e-07 | 1.627838e-07 | PASS (<=5e-5) |
| volume_vel.nc: Vz | 1.341289e-07 | 1.559794e-07 | PASS (<=5e-5) |
| SAC station: Exx | 3.559181e-09 | 6.185382e-10 | PASS (<=5e-5) |
| SAC station: Exz | 1.104697e-08 | 1.284418e-09 | PASS (<=5e-5) |
| SAC station: Ezz | 6.114982e-09 | 8.759736e-10 | PASS (<=5e-5) |
| SAC station: Txx | 3.428260e-09 | 6.061653e-10 | PASS (<=5e-5) |
| SAC station: Txz | 1.104717e-08 | 1.284408e-09 | PASS (<=5e-5) |
| SAC station: Tzz | 4.750230e-09 | 8.071406e-10 | PASS (<=5e-5) |
| SAC station: Vx | 2.260439e-09 | 3.988998e-10 | PASS (<=5e-5) |
| SAC station: Vz | 8.867156e-10 | 1.327443e-10 | PASS (<=5e-5) |
| SAC line: Txx | 1.638730e-08 | 1.938206e-08 | PASS (<=5e-5) |
| SAC line: Txz | 1.104500e-06 | 8.465345e-07 | PASS (<=5e-5) |
| SAC line: Tzz | 4.627385e-09 | 5.872898e-09 | PASS (<=5e-5) |
| SAC line: Vx | 2.826433e-07 | 1.274373e-07 | PASS (<=5e-5) |
| SAC line: Vz | 3.306793e-08 | 3.293356e-08 | PASS (<=5e-5) |

## b07_cart_cfspml_analytic_layer_media

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/b07_cart_cfspml_analytic_layer_media`  
Candidate: `dev/benchmark/output/b07_cart_cfspml_analytic_layer_media`

- Overall: **PASS**; worst `max_abs/max|ref|` = 1.601118e-06; worst `rel_L2` = 8.845724e-07; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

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
| volume_vel.nc: Vx | 2.455233e-07 | 1.655428e-07 | PASS (<=5e-5) |
| volume_vel.nc: Vz | 1.341287e-07 | 1.596935e-07 | PASS (<=5e-5) |
| SAC station: Exx | 8.851860e-09 | 1.418652e-09 | PASS (<=5e-5) |
| SAC station: Exz | 5.134061e-09 | 7.667188e-10 | PASS (<=5e-5) |
| SAC station: Ezz | 3.360100e-09 | 5.257602e-10 | PASS (<=5e-5) |
| SAC station: Txx | 8.918453e-09 | 1.422430e-09 | PASS (<=5e-5) |
| SAC station: Txz | 5.134014e-09 | 7.667232e-10 | PASS (<=5e-5) |
| SAC station: Tzz | 2.935556e-09 | 5.828233e-10 | PASS (<=5e-5) |
| SAC station: Vx | 6.712094e-09 | 9.207012e-10 | PASS (<=5e-5) |
| SAC station: Vz | 1.126496e-09 | 1.430006e-10 | PASS (<=5e-5) |
| SAC line: Txx | 1.229047e-08 | 2.141821e-08 | PASS (<=5e-5) |
| SAC line: Txz | 1.601118e-06 | 8.845724e-07 | PASS (<=5e-5) |
| SAC line: Tzz | 4.169731e-09 | 6.177595e-09 | PASS (<=5e-5) |
| SAC line: Vx | 3.533042e-07 | 1.321939e-07 | PASS (<=5e-5) |
| SAC line: Vz | 3.306793e-08 | 3.888662e-08 | PASS (<=5e-5) |

## b08_cart_cfspml_analytic_grid_media

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/b08_cart_cfspml_analytic_grid_media`  
Candidate: `dev/benchmark/output/b08_cart_cfspml_analytic_grid_media`

- Overall: **PASS**; worst `max_abs/max|ref|` = 1.601118e-06; worst `rel_L2` = 8.845724e-07; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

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
| volume_vel.nc: Vx | 2.455233e-07 | 1.655428e-07 | PASS (<=5e-5) |
| volume_vel.nc: Vz | 1.341287e-07 | 1.596935e-07 | PASS (<=5e-5) |
| SAC station: Exx | 8.851860e-09 | 1.418652e-09 | PASS (<=5e-5) |
| SAC station: Exz | 5.134061e-09 | 7.667188e-10 | PASS (<=5e-5) |
| SAC station: Ezz | 3.360100e-09 | 5.257602e-10 | PASS (<=5e-5) |
| SAC station: Txx | 8.918453e-09 | 1.422430e-09 | PASS (<=5e-5) |
| SAC station: Txz | 5.134014e-09 | 7.667232e-10 | PASS (<=5e-5) |
| SAC station: Tzz | 2.935556e-09 | 5.828233e-10 | PASS (<=5e-5) |
| SAC station: Vx | 6.712094e-09 | 9.207012e-10 | PASS (<=5e-5) |
| SAC station: Vz | 1.126496e-09 | 1.430006e-10 | PASS (<=5e-5) |
| SAC line: Txx | 1.229047e-08 | 2.141821e-08 | PASS (<=5e-5) |
| SAC line: Txz | 1.601118e-06 | 8.845724e-07 | PASS (<=5e-5) |
| SAC line: Tzz | 4.169731e-09 | 6.177595e-09 | PASS (<=5e-5) |
| SAC line: Vx | 3.533042e-07 | 1.321939e-07 | PASS (<=5e-5) |
| SAC line: Vz | 3.306793e-08 | 3.888662e-08 | PASS (<=5e-5) |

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
Candidate: `dev/benchmark/output/p2_aniso_grid_cij_ari`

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
Candidate: `dev/benchmark/output/p2_aniso_grid_cij_har`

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
Candidate: `dev/benchmark/output/p2_aniso_grid_cij_loc`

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
Candidate: `dev/benchmark/output/p2_aniso_grid_iso_tti`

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
Candidate: `dev/benchmark/output/p2_aniso_grid_tti_bond_ari`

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
Candidate: `dev/benchmark/output/p2_aniso_grid_tti_bond_har`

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
Candidate: `dev/benchmark/output/p2_aniso_grid_tti_bond_loc`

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
Candidate: `dev/benchmark/output/p2_aniso_grid_tti_thomsen_ari`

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
Candidate: `dev/benchmark/output/p2_aniso_grid_tti_thomsen_har`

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
Candidate: `dev/benchmark/output/p2_aniso_grid_tti_thomsen_loc`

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
Candidate: `dev/benchmark/output/p2_aniso_grid_vti_tti`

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
Candidate: `dev/benchmark/output/p2_aniso_import`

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
Candidate: `dev/benchmark/output/p2_aniso_layer_cij_ari`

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
Candidate: `dev/benchmark/output/p2_aniso_layer_cij_har`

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
Candidate: `dev/benchmark/output/p2_aniso_layer_cij_loc`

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
Candidate: `dev/benchmark/output/p2_aniso_layer_iso_tti`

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
Candidate: `dev/benchmark/output/p2_aniso_layer_tti_bond_ari`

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
Candidate: `dev/benchmark/output/p2_aniso_layer_tti_bond_har`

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
Candidate: `dev/benchmark/output/p2_aniso_layer_tti_bond_loc`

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
Candidate: `dev/benchmark/output/p2_aniso_layer_tti_thomsen_ari`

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
Candidate: `dev/benchmark/output/p2_aniso_layer_tti_thomsen_har`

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
Candidate: `dev/benchmark/output/p2_aniso_layer_tti_thomsen_loc`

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
Candidate: `dev/benchmark/output/p2_aniso_layer_vti_tti`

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
Candidate: `dev/benchmark/output/p2_eliso_grid_ari`

- Overall: **PASS**; worst `max_abs/max|ref|` = 6.871367e-06; worst `rel_L2` = 4.076283e-06; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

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
| volume.nc: Vx | 1.474829e-06 | 8.914554e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 1.308221e-06 | 4.592953e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 1.128774e-07 | 2.831850e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 2.558759e-07 | 2.906901e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 4.070616e-07 | 5.492264e-07 | PASS (<=5e-5) |
| SAC station: Exx | 3.453069e-07 | 2.072414e-07 | PASS (<=5e-5) |
| SAC station: Exz | 1.502477e-06 | 6.624630e-07 | PASS (<=5e-5) |
| SAC station: Ezz | 2.278042e-07 | 1.056579e-07 | PASS (<=5e-5) |
| SAC station: Txx | 5.005060e-07 | 2.787121e-07 | PASS (<=5e-5) |
| SAC station: Txz | 1.545856e-06 | 6.611113e-07 | PASS (<=5e-5) |
| SAC station: Tzz | 2.110175e-07 | 1.305869e-07 | PASS (<=5e-5) |
| SAC station: Vx | 5.578778e-07 | 3.364716e-07 | PASS (<=5e-5) |
| SAC station: Vz | 8.288054e-07 | 4.692303e-07 | PASS (<=5e-5) |
| SAC line: Txx | 1.713654e-07 | 9.404890e-08 | PASS (<=5e-5) |
| SAC line: Txz | 6.871367e-06 | 4.076283e-06 | PASS (<=5e-5) |
| SAC line: Tzz | 1.753869e-07 | 8.187125e-08 | PASS (<=5e-5) |
| SAC line: Vx | 2.928527e-06 | 1.513558e-06 | PASS (<=5e-5) |
| SAC line: Vz | 7.443811e-07 | 4.257469e-07 | PASS (<=5e-5) |

## p2_eliso_grid_har

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_eliso_grid_har`  
Candidate: `dev/benchmark/output/p2_eliso_grid_har`

- Overall: **PASS**; worst `max_abs/max|ref|` = 3.382177e-06; worst `rel_L2` = 2.157137e-06; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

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
| volume.nc: Vx | 1.152575e-06 | 8.747210e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 1.710947e-06 | 6.061025e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 2.007216e-07 | 2.996588e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 1.469903e-07 | 3.000456e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 1.830876e-07 | 4.200443e-07 | PASS (<=5e-5) |
| SAC station: Exx | 4.833224e-07 | 1.778971e-07 | PASS (<=5e-5) |
| SAC station: Exz | 1.842692e-06 | 9.971593e-07 | PASS (<=5e-5) |
| SAC station: Ezz | 2.274724e-07 | 1.411067e-07 | PASS (<=5e-5) |
| SAC station: Txx | 5.004522e-07 | 2.415724e-07 | PASS (<=5e-5) |
| SAC station: Txz | 1.854426e-06 | 9.977354e-07 | PASS (<=5e-5) |
| SAC station: Tzz | 3.158921e-07 | 1.806823e-07 | PASS (<=5e-5) |
| SAC station: Vx | 4.930263e-07 | 3.136787e-07 | PASS (<=5e-5) |
| SAC station: Vz | 6.872539e-07 | 4.443121e-07 | PASS (<=5e-5) |
| SAC line: Txx | 2.570463e-07 | 8.476166e-08 | PASS (<=5e-5) |
| SAC line: Txz | 3.382177e-06 | 2.157137e-06 | PASS (<=5e-5) |
| SAC line: Tzz | 3.508780e-07 | 1.206828e-07 | PASS (<=5e-5) |
| SAC line: Vx | 2.283504e-06 | 1.404942e-06 | PASS (<=5e-5) |
| SAC line: Vz | 1.380173e-06 | 5.809628e-07 | PASS (<=5e-5) |

## p2_eliso_layer_ari

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_eliso_layer_ari`  
Candidate: `dev/benchmark/output/p2_eliso_layer_ari`

- Overall: **PASS**; worst `max_abs/max|ref|` = 2.661412e-06; worst `rel_L2` = 2.084410e-06; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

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
| volume.nc: Vx | 1.117589e-06 | 8.250427e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 1.487536e-06 | 4.677845e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 1.249985e-07 | 2.621572e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 2.059031e-07 | 2.919561e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 2.008982e-07 | 3.434896e-07 | PASS (<=5e-5) |
| SAC station: Exx | 2.066111e-07 | 1.200990e-07 | PASS (<=5e-5) |
| SAC station: Exz | 1.855450e-06 | 8.917335e-07 | PASS (<=5e-5) |
| SAC station: Ezz | 3.468050e-07 | 1.518886e-07 | PASS (<=5e-5) |
| SAC station: Txx | 2.308594e-07 | 1.685494e-07 | PASS (<=5e-5) |
| SAC station: Txz | 1.890839e-06 | 8.918321e-07 | PASS (<=5e-5) |
| SAC station: Tzz | 3.201580e-07 | 1.844961e-07 | PASS (<=5e-5) |
| SAC station: Vx | 3.867006e-07 | 2.610136e-07 | PASS (<=5e-5) |
| SAC station: Vz | 1.354738e-06 | 5.988468e-07 | PASS (<=5e-5) |
| SAC line: Txx | 1.710060e-07 | 6.726994e-08 | PASS (<=5e-5) |
| SAC line: Txz | 2.661412e-06 | 2.084410e-06 | PASS (<=5e-5) |
| SAC line: Tzz | 1.734271e-07 | 1.217351e-07 | PASS (<=5e-5) |
| SAC line: Vx | 2.478340e-06 | 1.275316e-06 | PASS (<=5e-5) |
| SAC line: Vz | 1.918176e-06 | 8.467444e-07 | PASS (<=5e-5) |

## p2_eliso_layer_har

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_eliso_layer_har`  
Candidate: `dev/benchmark/output/p2_eliso_layer_har`

- Overall: **PASS**; worst `max_abs/max|ref|` = 2.815505e-06; worst `rel_L2` = 1.762109e-06; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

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
| volume.nc: Vx | 1.618884e-06 | 8.972956e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 2.056495e-06 | 5.347301e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 3.000732e-07 | 3.984152e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 1.543639e-07 | 2.778003e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 2.470209e-07 | 4.022434e-07 | PASS (<=5e-5) |
| SAC station: Exx | 3.443792e-07 | 2.174077e-07 | PASS (<=5e-5) |
| SAC station: Exz | 2.815505e-06 | 1.082659e-06 | PASS (<=5e-5) |
| SAC station: Ezz | 2.311811e-07 | 1.161253e-07 | PASS (<=5e-5) |
| SAC station: Txx | 4.975390e-07 | 2.903110e-07 | PASS (<=5e-5) |
| SAC station: Txz | 2.789505e-06 | 1.086066e-06 | PASS (<=5e-5) |
| SAC station: Tzz | 2.133946e-07 | 1.369582e-07 | PASS (<=5e-5) |
| SAC station: Vx | 5.378980e-07 | 3.582960e-07 | PASS (<=5e-5) |
| SAC station: Vz | 1.695722e-06 | 5.434094e-07 | PASS (<=5e-5) |
| SAC line: Txx | 1.710094e-07 | 8.784940e-08 | PASS (<=5e-5) |
| SAC line: Txz | 2.577582e-06 | 1.762109e-06 | PASS (<=5e-5) |
| SAC line: Tzz | 2.602548e-07 | 8.785373e-08 | PASS (<=5e-5) |
| SAC line: Vx | 2.597718e-06 | 1.490256e-06 | PASS (<=5e-5) |
| SAC line: Vz | 1.122659e-06 | 5.198400e-07 | PASS (<=5e-5) |

## p2_visco_gmb_ablexp

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_visco_gmb_ablexp`  
Candidate: `dev/benchmark/output/p2_visco_gmb_ablexp`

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
Candidate: `dev/benchmark/output/p2_visco_gmb_code`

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
Candidate: `dev/benchmark/output/p2_visco_gmb_import`

- Overall: **PASS**; worst `max_abs/max|ref|` = 9.957459e-06; worst `rel_L2` = 6.388629e-06; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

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
| volume.nc: Vx | 1.681928e-06 | 9.405212e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 8.900874e-07 | 3.948705e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 3.964799e-07 | 4.535961e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 1.611164e-07 | 2.387006e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 2.073920e-07 | 3.648581e-07 | PASS (<=5e-5) |
| SAC station: Jxx1 | 6.614563e-07 | 4.108132e-07 | PASS (<=5e-5) |
| SAC station: Jxx2 | 1.414150e-06 | 6.698252e-07 | PASS (<=5e-5) |
| SAC station: Jxz1 | 2.970808e-06 | 1.439856e-06 | PASS (<=5e-5) |
| SAC station: Jxz2 | 3.057040e-06 | 1.982418e-06 | PASS (<=5e-5) |
| SAC station: Jzz1 | 3.986575e-07 | 2.380300e-07 | PASS (<=5e-5) |
| SAC station: Jzz2 | 7.170295e-07 | 4.435062e-07 | PASS (<=5e-5) |
| SAC station: Txx | 3.062318e-07 | 1.764015e-07 | PASS (<=5e-5) |
| SAC station: Txz | 3.574036e-06 | 1.555009e-06 | PASS (<=5e-5) |
| SAC station: Tzz | 2.471545e-07 | 1.138288e-07 | PASS (<=5e-5) |
| SAC station: Vx | 9.966224e-07 | 3.764591e-07 | PASS (<=5e-5) |
| SAC station: Vz | 6.349214e-07 | 4.391215e-07 | PASS (<=5e-5) |
| SAC line: Jxx1 | 2.197689e-07 | 1.139423e-07 | PASS (<=5e-5) |
| SAC line: Jxx2 | 2.729029e-07 | 1.674609e-07 | PASS (<=5e-5) |
| SAC line: Jxz1 | 6.126027e-06 | 3.004085e-06 | PASS (<=5e-5) |
| SAC line: Jxz2 | 9.957459e-06 | 6.388629e-06 | PASS (<=5e-5) |
| SAC line: Jzz1 | 2.135324e-07 | 1.657636e-07 | PASS (<=5e-5) |
| SAC line: Jzz2 | 3.742082e-07 | 2.378454e-07 | PASS (<=5e-5) |
| SAC line: Txx | 2.232620e-07 | 1.648865e-07 | PASS (<=5e-5) |
| SAC line: Txz | 5.252555e-06 | 2.705706e-06 | PASS (<=5e-5) |
| SAC line: Tzz | 1.317961e-07 | 5.867652e-08 | PASS (<=5e-5) |
| SAC line: Vx | 2.810798e-06 | 1.753009e-06 | PASS (<=5e-5) |
| SAC line: Vz | 1.202034e-06 | 5.688416e-07 | PASS (<=5e-5) |

## p2_visco_graves_code

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_visco_graves_code`  
Candidate: `dev/benchmark/output/p2_visco_graves_code`

- Overall: **PASS**; worst `max_abs/max|ref|` = 3.804598e-06; worst `rel_L2` = 2.304004e-06; structural check (dims/vars/attrs/file sets/SAC headers): PASS; SAC header-difference files: 0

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
| volume.nc: Vx | 1.730949e-06 | 8.017721e-07 | PASS (<=5e-5) |
| volume.nc: Vz | 1.024343e-06 | 4.584465e-07 | PASS (<=5e-5) |
| volume.nc: Txx | 2.679822e-07 | 3.013677e-07 | PASS (<=5e-5) |
| volume.nc: Tzz | 1.501157e-07 | 2.694384e-07 | PASS (<=5e-5) |
| volume.nc: Txz | 2.454540e-07 | 3.562818e-07 | PASS (<=5e-5) |
| SAC station: Txx | 3.408517e-07 | 1.671946e-07 | PASS (<=5e-5) |
| SAC station: Txz | 3.587528e-06 | 1.239084e-06 | PASS (<=5e-5) |
| SAC station: Tzz | 1.583891e-07 | 9.900718e-08 | PASS (<=5e-5) |
| SAC station: Vx | 7.584155e-07 | 3.815541e-07 | PASS (<=5e-5) |
| SAC station: Vz | 1.029050e-06 | 5.656615e-07 | PASS (<=5e-5) |
| SAC line: Txx | 1.216699e-07 | 7.651649e-08 | PASS (<=5e-5) |
| SAC line: Txz | 3.804598e-06 | 2.304004e-06 | PASS (<=5e-5) |
| SAC line: Tzz | 1.254489e-07 | 6.770578e-08 | PASS (<=5e-5) |
| SAC line: Vx | 2.438748e-06 | 1.561355e-06 | PASS (<=5e-5) |
| SAC line: Vz | 1.910460e-06 | 5.856021e-07 | PASS (<=5e-5) |

## p2_vti_code

Reference: `/data/lihl/code/CGFD2D-elastic/benchmark/output/p2_vti_code`  
Candidate: `dev/benchmark/output/p2_vti_code`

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
Candidate: `dev/benchmark/output/p2_vti_grid_cij_ari`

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
Candidate: `dev/benchmark/output/p2_vti_grid_cij_har`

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
Candidate: `dev/benchmark/output/p2_vti_grid_cij_loc`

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
Candidate: `dev/benchmark/output/p2_vti_grid_prem_ari`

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
Candidate: `dev/benchmark/output/p2_vti_grid_prem_har`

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
Candidate: `dev/benchmark/output/p2_vti_grid_prem_loc`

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
Candidate: `dev/benchmark/output/p2_vti_grid_thomsen_ari`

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
Candidate: `dev/benchmark/output/p2_vti_grid_thomsen_har`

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
Candidate: `dev/benchmark/output/p2_vti_grid_thomsen_loc`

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
Candidate: `dev/benchmark/output/p2_vti_import`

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
Candidate: `dev/benchmark/output/p2_vti_layer_cij_ari`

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
Candidate: `dev/benchmark/output/p2_vti_layer_cij_har`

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
Candidate: `dev/benchmark/output/p2_vti_layer_cij_loc`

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
Candidate: `dev/benchmark/output/p2_vti_layer_prem_ari`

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
Candidate: `dev/benchmark/output/p2_vti_layer_prem_har`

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
Candidate: `dev/benchmark/output/p2_vti_layer_prem_loc`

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
Candidate: `dev/benchmark/output/p2_vti_layer_thomsen_ari`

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
Candidate: `dev/benchmark/output/p2_vti_layer_thomsen_har`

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
Candidate: `dev/benchmark/output/p2_vti_layer_thomsen_loc`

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

