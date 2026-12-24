#pragma once

#include <cstddef>
#include <vector>

#include "cgfd2d/medium_types.hpp"

namespace cgfd2d {

// Plain medium-data container.  All medium construction, interpolation,
// viscoelastic relaxation coefficients, and scaling prepare these arrays in
// Python; the C++ solver only consumes them inside the time-step operators.
struct Medium {
  MediumKind kind = MediumKind::ElasticIso;
  ViscoKind visco_kind = ViscoKind::None;
  int nmaxwell = 0;

  int nx = 0, nz = 0;
  int ni = 0, nk = 0;
  size_t siz_iz = 0;
  size_t siz_icmp = 0;

  std::vector<float> density;
  std::vector<float> slowness;
  std::vector<float> kappa;
  std::vector<float> lambda;
  std::vector<float> mu;
  std::vector<float> c11, c13, c15, c33, c35, c55;
  std::vector<float> Qp, Qs;
  std::vector<std::vector<float>> Ylam, Ymu;
  std::vector<float> wl;
  float visco_Qs_freq = 0.0f;
};

} // namespace cgfd2d
