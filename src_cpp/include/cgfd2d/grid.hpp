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

  // Domain-decomposition metadata.  Serial grids keep the defaults: the
  // local block is the whole physical grid and all four sides are physical.
  int global_ni = 0, global_nk = 0;
  int gi0 = 0, gk0 = 0;
  bool physical_left = true, physical_right = true;
  bool physical_bottom = true, physical_top = true;
  int mpi_rank = 0, mpi_size = 1;
  int npx = 1, npz = 1;
  int neigh_x_low = -1, neigh_x_high = -1;
  int neigh_z_low = -1, neigh_z_high = -1;
  std::vector<int> x_part_starts, x_part_sizes;
  std::vector<int> z_part_starts, z_part_sizes;

  Grid() = default;

  float coord_get_x(int i, int k) const {
    return x2d[static_cast<size_t>(i) + static_cast<size_t>(k) * siz_iz];
  }
  float coord_get_z(int i, int k) const {
    return z2d[static_cast<size_t>(i) + static_cast<size_t>(k) * siz_iz];
  }

};

} // namespace cgfd2d
