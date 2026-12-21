#pragma once

#include <cstddef>
#include <vector>

#include "cgfd2d/constants.hpp"

namespace cgfd2d {

// Lightweight grid view: integer layout plus borrowed pointers to the
// full-grid tensors prepared by Python.
struct Grid {
  int ni = 0, nk = 0;
  int nx = 0, nz = 0;
  int ni1 = 3, ni2 = 0;
  int nk1 = 3, nk2 = 0;
  int fdx_nghosts = 3;
  int fdz_nghosts = 3;
  int npoint_ghosts = 3;

  size_t siz_iz = 0;
  size_t siz_icmp = 0;

  const float* x2d = nullptr;
  const float* z2d = nullptr;
  const float* jac = nullptr;
  const float* xi_x = nullptr;
  const float* xi_z = nullptr;
  const float* zeta_x = nullptr;
  const float* zeta_z = nullptr;

  float xmin = 0.0f, xmax = 0.0f;
  float zmin = 0.0f, zmax = 0.0f;

  Grid() = default;

  // Geometric symmetry for a single component over the full grid.
  void geometric_symmetry(std::vector<float>& v) const;

  bool lindx_is_inner(int i, int k) const {
    return (i >= ni1 && i <= ni2 && k >= nk1 && k <= nk2);
  }
  bool pindx_is_inner(int i_phy, int k_phy) const {
    int i = i_phy + fdx_nghosts;
    int k = k_phy + fdz_nghosts;
    return (i >= ni1 && i <= ni2 && k >= nk1 && k <= nk2);
  }
  bool pindx_is_inner_i(int i_phy) const {
    int i = i_phy + fdx_nghosts;
    return (i >= ni1 && i <= ni2);
  }
  bool pindx_is_inner_k(int k_phy) const {
    int k = k_phy + fdz_nghosts;
    return (k >= nk1 && k <= nk2);
  }

  float coord_get_x(int i, int k) const {
    return x2d[static_cast<size_t>(i) + static_cast<size_t>(k) * siz_iz];
  }
  float coord_get_z(int i, int k) const {
    return z2d[static_cast<size_t>(i) + static_cast<size_t>(k) * siz_iz];
  }

  // Temporary localization helpers (moved to Python in a later step).
  int coord_to_local_indx(float sx, float sz, int& si, int& sk,
                          float& sx_inc, float& sz_inc) const;
  void depth_to_axis(float sx, float& sz) const;
};

} // namespace cgfd2d
