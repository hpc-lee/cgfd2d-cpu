#pragma once

#include <cstddef>
#include <string>
#include <vector>

#include "constants.hpp"
#include "grid.hpp"

namespace cgfd2d {

struct LayerInterface {
  int npoint = 0;
  std::vector<float> xloc;
  std::vector<float> elevation;
  std::vector<float> rho, rho_grad, rho_pow;
  std::vector<float> vp, vp_grad, vp_pow;
  std::vector<float> vs, vs_grad, vs_pow;
};

struct LayerModel {
  int NI = 0;
  std::vector<LayerInterface> interfaces;
};

struct GridModel {
  int NL = 0;
  std::vector<int> NGz;
  int NI = 0;
  int NX = 0;
  float MINX = 0.0f;
  float DX = 0.0f;
  std::vector<float> elevation;
  std::vector<float> rho;
  std::vector<float> vp;
  std::vector<float> vs;
};

struct DtEstimate {
  float dtmax = 0.0f;
  float Vp = 0.0f;
  float L = 0.0f;
  int i = 0;
  int k = 0;
};

struct Medium {
  int nx = 0, nz = 0;
  size_t siz_iz = 0;
  size_t siz_icmp = 0;

  // Stored for the full grid including ghosts. After run() starts, rho holds
  // slowness (1/rho), matching the original solver.
  std::vector<float> rho;
  std::vector<float> lambda;
  std::vector<float> mu;

  explicit Medium(const Grid& g);

  void set_code_el_iso();
  void import_el_iso(const Grid& g, const float* rho_phys,
                     const float* lam_phys, const float* mu_phys);
  void set_layer_el_iso(const Grid& g, const LayerModel& lm);
  void set_grid_el_iso(const Grid& g, const GridModel& gm);

  std::vector<float> export_rho() const;
  std::vector<float> export_lambda() const;
  std::vector<float> export_mu() const;

  void rho_to_slow();
  DtEstimate estimate_dtmax(const Grid& g, float CFL) const;
};

} // namespace cgfd2d
