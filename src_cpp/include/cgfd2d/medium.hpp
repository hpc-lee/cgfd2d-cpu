#pragma once

#include "cgfd2d/constants.hpp"
#include "cgfd2d/grid.hpp"
#include "cgfd2d/medium_types.hpp"

namespace cgfd2d {

struct Medium {
  MediumKind kind = MediumKind::ElasticIso;
  ViscoKind visco_kind = ViscoKind::None;
  int nmaxwell = 0;

  int nx = 0, nz = 0;
  int ni = 0, nk = 0;
  size_t siz_iz = 0;
  size_t siz_icmp = 0;

  // Both arrays cover the full grid including ghosts. density holds the
  // physical density written by media setup; slowness holds 1/density and is
  // rebuilt by prepare_for_time_stepping() before each simulation run.
  std::vector<float> density;
  std::vector<float> slowness;
  std::vector<float> kappa;   // acoustic
  std::vector<float> lambda;  // elastic iso / visco
  std::vector<float> mu;      // elastic iso / visco
  std::vector<float> c11, c13, c15, c33, c35, c55; // vti / aniso
  std::vector<float> Qp, Qs;  // visco
  std::vector<std::vector<float>> Ylam, Ymu; // visco GMB
  std::vector<float> wl;      // visco GMB relaxation frequencies
  float visco_Qs_freq = 0.0f;
  float visco_GMB_freq = 0.0f;
  float visco_GMB_fmin = 0.0f;
  float visco_GMB_fmax = 0.0f;

  explicit Medium(const Grid& g, MediumKind kind_ = MediumKind::ElasticIso,
                  ViscoKind visco_kind_ = ViscoKind::None,
                  int nmaxwell_ = 0);

  // Built-in synthetic media used by the ``code`` input mode.
  void set_code();
  void set_code_el_iso();
  void set_code_ac_iso();
  void set_code_el_vti();
  void set_code_el_aniso();
  void set_code_vis_iso(float visco_Qs_freq_, float fr, float fmin,
                        float fmax);
  void set_visco_Qs_freq(float f) { visco_Qs_freq = f; }

  // Import helpers
  void import_el_iso(const Grid& g, const float* rho_phys,
                     const float* lam_phys, const float* mu_phys);
  void set_component_physical(const Grid& g, const std::string& name,
                              const float* phys);

  // Layer/grid discretization (implemented in media_discretize.cpp)
  void set_layer(const Grid& g, const LayerModel& lm,
                 const std::string& method);
  void set_grid(const Grid& g, const GridModel& gm,
                const std::string& method);

  // Convenience wrappers using the default equivalent-medium method.
  void set_layer_el_iso(const Grid& g, const LayerModel& lm) {
    set_layer(g, lm, "loc");
  }
  void set_grid_el_iso(const Grid& g, const GridModel& gm) {
    set_grid(g, gm, "loc");
  }

  std::vector<std::string> component_names() const;
  bool has_component(const std::string& name) const;
  std::vector<float> export_component(const std::string& name) const;

  std::vector<float> export_rho() const;
  std::vector<float> export_slowness() const;
  std::vector<float> export_lambda() const;
  std::vector<float> export_mu() const;
  std::vector<float> export_kappa() const;

  // Fill slowness[] with 1/density[] without modifying the physical density.
  void prepare_for_time_stepping();
  void cal_gmb_coeffs(float fr, float fmin, float fmax);
  DtEstimate estimate_dtmax(const Grid& g, float CFL) const;
};

} // namespace cgfd2d
