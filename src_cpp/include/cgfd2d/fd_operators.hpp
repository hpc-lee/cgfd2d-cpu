#pragma once

#include <array>
#include <vector>

#include "cgfd2d/constants.hpp"

namespace cgfd2d {

// Maximum number of points in a one-dimensional finite-difference stencil.
constexpr int kMaxStencil = 5;

// One-dimensional finite-difference operator used by the DRP/MacCormack
// scheme. indx holds offsets relative to the current point; coef holds the
// corresponding weights.
struct FdOp {
  int total_len = 0;
  std::array<int, kMaxStencil> indx{};
  std::array<float, kMaxStencil> coef{};
};

// All operators of the collocated DRP/MacCormack scheme.  The tables are
// generated in Python (cgfd2d/fd.py) and copied into this structure.
struct FdScheme {
  int num_rk_stages = NUM_RK_STAGES;
  int num_of_pairs = NUM_RK_PAIRS;
  int num_of_fdz_op = 4;
  std::array<float, 3> rk_a{};
  std::array<float, 4> rk_b{};
  std::array<float, 4> rk_rhs_time{};

  // [pair][stage][nlay]
  FdOp pair_fdx_op[NUM_RK_PAIRS][NUM_RK_STAGES][1];
  FdOp pair_fdz_op[NUM_RK_PAIRS][NUM_RK_STAGES][4];

  // Centered operator used for metric calculation and diagnostics.
  int fdc_len = 7;
  int fdc_half_len = 3;
  std::array<int, 7> fdc_indx{};
  std::array<float, 7> fdc_coef{};
};

} // namespace cgfd2d
