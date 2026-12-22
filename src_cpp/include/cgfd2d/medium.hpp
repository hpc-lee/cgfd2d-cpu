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

  // Import helper
  void set_component_physical(const Grid& g, const std::string& name,
                              const float* phys);
  // Local MPI import helper: data covers global physical indices
  // [gi_first, gi_first+data_ni) x [gk_first, gk_first+data_nk).  Points
  // outside the supplied global physical range are zero before physical
  // outer sides are geometrically symmetrized; split-side ghosts retain the
  // supplied neighbor values.
  void set_component_physical_region(const Grid& g, const std::string& name,
                                     const float* data, int data_nk,
                                     int data_ni, int gi_first,
                                     int gk_first);

  // Grid-medium pointwise interpolation (implemented in media_grid.cpp)
  void build_grid_medium(const Grid& g, const GridModel& gm,
                         const std::string& method);

  std::vector<std::string> component_names() const;
  bool has_component(const std::string& name) const;
  std::vector<float> export_component(const std::string& name) const;

  // Fill slowness[] with 1/density[] without modifying the physical density.
  void prepare_for_time_stepping();
  void cal_gmb_coeffs(float fr, float fmin, float fmax);
  DtEstimate estimate_dtmax(const Grid& g, float CFL) const;

 private:
  const std::vector<float>* component_storage(const std::string& name) const;
  std::vector<float>* component_storage(const std::string& name);
};

} // namespace cgfd2d
