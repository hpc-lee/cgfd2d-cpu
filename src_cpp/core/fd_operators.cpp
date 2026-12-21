#include "cgfd2d/fd_operators.hpp"

#include <stdexcept>

namespace cgfd2d {

FdScheme::FdScheme() {
  rk_a[0] = 0.5f;
  rk_a[1] = 0.5f;
  rk_a[2] = 1.0f;

  rk_b[0] = 1.0f / 6.0f;
  rk_b[1] = 1.0f / 3.0f;
  rk_b[2] = 1.0f / 3.0f;
  rk_b[3] = 1.0f / 6.0f;

  rk_rhs_time[0] = 0.0f;
  rk_rhs_time[1] = 0.5f;
  rk_rhs_time[2] = 0.5f;
  rk_rhs_time[3] = 1.0f;

  // Layer 0: at free surface, 2-point (not used for interior)
  // Layer 1: second point from surface, 2-point
  // Layer 2: fourth-order, 3-point
  // Layer 3: DRP, 5-point (normal operator)
  const int mac_all_indx[4][2][kMaxStencil] = {
      {{0, 1, 0, 0, 0}, {-1, 0, 0, 0, 0}},
      {{0, 1, 0, 0, 0}, {-1, 0, 0, 0, 0}},
      {{0, 1, 2, 0, 0}, {-2, -1, 0, 0, 0}},
      {{-1, 0, 1, 2, 3}, {-3, -2, -1, 0, 1}},
  };

  const double mac_all_coef[4][2][kMaxStencil] = {
      {{-1.0, 1.0, 0.0, 0.0, 0.0}, {-1.0, 1.0, 0.0, 0.0, 0.0}},
      {{-1.0, 1.0, 0.0, 0.0, 0.0}, {-1.0, 1.0, 0.0, 0.0, 0.0}},
      {{-7.0 / 6.0, 8.0 / 6.0, -1.0 / 6.0, 0.0, 0.0},
       {1.0 / 6.0, -8.0 / 6.0, 7.0 / 6.0, 0.0, 0.0}},
      {{-0.30874, -0.6326, 1.233, -0.3334, 0.04168},
       {-0.04168, 0.3334, -1.233, 0.6326, 0.30874}},
  };

  const int mac_all_total_len[4][2] = {{2, 2}, {2, 2}, {3, 3}, {5, 5}};
  const int mac_all_half_len[4][2] = {{1, 1}, {1, 1}, {2, 2}, {3, 3}};
  const int mac_all_left_len[4][2] = {{0, 1}, {0, 1}, {0, 2}, {1, 3}};
  const int mac_all_right_len[4][2] = {{1, 0}, {1, 0}, {2, 0}, {3, 1}};

  const int FD_Flags[4][2] = {
      {0, 0}, {1, 0}, {1, 1}, {0, 1}}; // 0(B), 1(F)

  for (int ipair = 0; ipair < num_of_pairs; ipair++) {
    const int idir0 = FD_Flags[ipair][0];
    const int kdir0 = FD_Flags[ipair][1];
    for (int istage = 0; istage < num_rk_stages; istage++) {
      const int idir = (idir0 + istage) % 2;
      const int kdir = (kdir0 + istage) % 2;

      FdOp& fdx_op = pair_fdx_op[ipair][istage][0];
      if (mac_all_total_len[3][idir] > kMaxStencil) {
        throw std::runtime_error(
            "finite-difference stencil exceeds kMaxStencil");
      }
      fdx_op.total_len = mac_all_total_len[3][idir];
      fdx_op.half_len = mac_all_half_len[3][idir];
      fdx_op.left_len = mac_all_left_len[3][idir];
      fdx_op.right_len = mac_all_right_len[3][idir];
      for (int n = 0; n < fdx_op.total_len; n++) {
        fdx_op.indx[n] = mac_all_indx[3][idir][n];
        fdx_op.coef[n] = static_cast<float>(mac_all_coef[3][idir][n]);
      }

      for (int ilay = 0; ilay < num_of_fdz_op; ilay++) {
        FdOp& fdz_op = pair_fdz_op[ipair][istage][ilay];
        if (mac_all_total_len[ilay][kdir] > kMaxStencil) {
          throw std::runtime_error(
              "finite-difference stencil exceeds kMaxStencil");
        }
        fdz_op.total_len = mac_all_total_len[ilay][kdir];
        fdz_op.half_len = mac_all_half_len[ilay][kdir];
        fdz_op.left_len = mac_all_left_len[ilay][kdir];
        fdz_op.right_len = mac_all_right_len[ilay][kdir];
        for (int n = 0; n < fdz_op.total_len; n++) {
          fdz_op.indx[n] = mac_all_indx[ilay][kdir][n];
          fdz_op.coef[n] = static_cast<float>(mac_all_coef[ilay][kdir][n]);
        }
      }
    }
  }

  const int mac_center_all_indx[7] = {-3, -2, -1, 0, 1, 2, 3};
  const double mac_center_all_coef[7] = {
      -0.02084, 0.1667, -0.7709, 0.0, 0.7709, -0.1667, 0.02084};
  fdc_len = 7;
  fdc_half_len = 3;
  for (int i = 0; i < fdc_len; i++) {
    fdc_indx[i] = mac_center_all_indx[i];
    fdc_coef[i] = static_cast<float>(mac_center_all_coef[i]);
  }
}

} // namespace cgfd2d
