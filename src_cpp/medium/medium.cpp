#include "cgfd2d/medium.hpp"

#include <cfloat>
#include <cmath>
#include <cstdio>
#include <stdexcept>

namespace cgfd2d {

namespace {

std::vector<float> export_medium_physical(const std::vector<float>& v, int nx,
                                          int nz, size_t siz_iz) {
  int ni = nx - 6;
  int nk = nz - 6;
  std::vector<float> out(static_cast<size_t>(ni) * static_cast<size_t>(nk));
  if (v.empty()) return out;
  for (int k = 3; k <= nz - 4; k++) {
    for (int i = 3; i <= nx - 4; i++) {
      size_t iptr = static_cast<size_t>(i) +
                    static_cast<size_t>(k) * siz_iz;
      size_t iptr1 = static_cast<size_t>(i - 3) +
                     static_cast<size_t>(ni) * static_cast<size_t>(k - 3);
      out[iptr1] = v[iptr];
    }
  }
  return out;
}

void copy_physical_and_symmetrize(const Grid& g, std::vector<float>& dst,
                                  const float* src) {
  dst.assign(g.siz_icmp, 0.0f);
  for (int k = g.nk1; k <= g.nk2; k++) {
    for (int i = g.ni1; i <= g.ni2; i++) {
      size_t iptr = static_cast<size_t>(i) +
                    static_cast<size_t>(k) * g.siz_iz;
      size_t iptr1 = static_cast<size_t>(i - 3) +
                     static_cast<size_t>(g.ni) * static_cast<size_t>(k - 3);
      dst[iptr] = src[iptr1];
    }
  }
  g.geometric_symmetry(dst);
}

} // namespace

Medium::Medium(const Grid& g, MediumKind kind_, ViscoKind visco_kind_,
               int nmaxwell_)
    : kind(kind_),
      visco_kind(visco_kind_),
      nmaxwell(nmaxwell_),
      nx(g.nx),
      nz(g.nz),
      ni(g.ni),
      nk(g.nk),
      siz_iz(g.siz_iz),
      siz_icmp(g.siz_icmp) {
  density.assign(siz_icmp, 0.0f);
  slowness.assign(siz_icmp, 0.0f);
  if (kind == MediumKind::AcousticIso) {
    kappa.assign(siz_icmp, 0.0f);
  } else if (kind == MediumKind::ElasticIso) {
    lambda.assign(siz_icmp, 0.0f);
    mu.assign(siz_icmp, 0.0f);
  } else if (kind == MediumKind::ElasticVti) {
    c11.assign(siz_icmp, 0.0f);
    c13.assign(siz_icmp, 0.0f);
    c33.assign(siz_icmp, 0.0f);
    c55.assign(siz_icmp, 0.0f);
  } else if (kind == MediumKind::ElasticAniso) {
    c11.assign(siz_icmp, 0.0f);
    c13.assign(siz_icmp, 0.0f);
    c15.assign(siz_icmp, 0.0f);
    c33.assign(siz_icmp, 0.0f);
    c35.assign(siz_icmp, 0.0f);
    c55.assign(siz_icmp, 0.0f);
  } else if (kind == MediumKind::ViscoelasticIso) {
    lambda.assign(siz_icmp, 0.0f);
    mu.assign(siz_icmp, 0.0f);
    Qs.assign(siz_icmp, 0.0f);
    if (visco_kind == ViscoKind::GMB) {
      if (nmaxwell <= 0) {
        throw std::runtime_error("GMB viscoelastic medium requires nmaxwell > 0");
      }
      Qp.assign(siz_icmp, 0.0f);
      Ylam.assign(nmaxwell, std::vector<float>(siz_icmp, 0.0f));
      Ymu.assign(nmaxwell, std::vector<float>(siz_icmp, 0.0f));
      wl.assign(nmaxwell, 0.0f);
    }
  }
}

std::vector<std::string> Medium::component_names() const {
  std::vector<std::string> names;
  names.push_back("rho");
  if (kind == MediumKind::AcousticIso) {
    names.push_back("kappa");
  } else if (kind == MediumKind::ElasticIso) {
    names.push_back("lambda");
    names.push_back("mu");
  } else if (kind == MediumKind::ElasticVti) {
    names.push_back("c11");
    names.push_back("c13");
    names.push_back("c33");
    names.push_back("c55");
  } else if (kind == MediumKind::ElasticAniso) {
    names.push_back("c11");
    names.push_back("c13");
    names.push_back("c15");
    names.push_back("c33");
    names.push_back("c35");
    names.push_back("c55");
  } else if (kind == MediumKind::ViscoelasticIso) {
    names.push_back("lambda");
    names.push_back("mu");
    if (visco_kind == ViscoKind::GMB) {
      names.push_back("Qp");
      names.push_back("Qs");
      for (int n = 0; n < nmaxwell; n++) {
        names.push_back("Ylam" + std::to_string(n + 1));
        names.push_back("Ymu" + std::to_string(n + 1));
      }
    } else {
      names.push_back("Qs");
    }
  }
  return names;
}

bool Medium::has_component(const std::string& name) const {
  for (const auto& nm : component_names()) {
    if (nm == name) return true;
  }
  return false;
}

const std::vector<float>* Medium::component_storage(
    const std::string& name) const {
  if (name == "rho") return &density;
  if (name == "kappa") return &kappa;
  if (name == "lambda") return &lambda;
  if (name == "mu") return &mu;
  if (name == "c11") return &c11;
  if (name == "c13") return &c13;
  if (name == "c15") return &c15;
  if (name == "c33") return &c33;
  if (name == "c35") return &c35;
  if (name == "c55") return &c55;
  if (name == "Qp") return &Qp;
  if (name == "Qs") return &Qs;
  if (name.rfind("Ylam", 0) == 0 || name.rfind("Ymu", 0) == 0) {
    bool is_lam = name.rfind("Ylam", 0) == 0;
    int idx = std::stoi(name.substr(is_lam ? 4 : 3)) - 1;
    if (idx >= 0 && idx < nmaxwell) {
      return is_lam ? &Ylam[static_cast<size_t>(idx)]
                    : &Ymu[static_cast<size_t>(idx)];
    }
  }
  return nullptr;
}

std::vector<float>* Medium::component_storage(const std::string& name) {
  return const_cast<std::vector<float>*>(
      static_cast<const Medium*>(this)->component_storage(name));
}

std::vector<float> Medium::export_component(const std::string& name) const {
  const std::vector<float>* v = component_storage(name);
  if (v == nullptr) {
    throw std::runtime_error("unknown medium component: " + name);
  }
  return export_medium_physical(*v, nx, nz, siz_iz);
}


std::vector<float> Medium::raw_component(const std::string& name) const {
  const std::vector<float>* v = component_storage(name);
  if (v == nullptr) {
    throw std::runtime_error("unknown medium component: " + name);
  }
  return *v;
}

void Medium::set_component_physical(const Grid& g, const std::string& name,
                                    const float* phys) {
  if (!has_component(name)) {
    throw std::runtime_error("medium component not present: " + name);
  }
  std::vector<float>* storage = component_storage(name);
  if (storage == nullptr) {
    throw std::runtime_error("medium component not present: " + name);
  }
  copy_physical_and_symmetrize(g, *storage, phys);
}

void Medium::set_component_physical_region(const Grid& g,
                                           const std::string& name,
                                           const float* data, int data_nk,
                                           int data_ni, int gi_first,
                                           int gk_first) {
  if (!has_component(name)) {
    throw std::runtime_error("medium component not present: " + name);
  }
  std::vector<float>* storage = component_storage(name);
  if (storage == nullptr) {
    throw std::runtime_error("medium component not present: " + name);
  }
  storage->assign(g.siz_icmp, 0.0f);
  const int gi_end = gi_first + data_ni;
  const int gk_end = gk_first + data_nk;
  for (int k = 0; k < g.nz; k++) {
    int gk = g.gk0 + (k - g.nk1);
    if (gk < gk_first || gk >= gk_end) continue;
    for (int i = 0; i < g.nx; i++) {
      int gi = g.gi0 + (i - g.ni1);
      if (gi < gi_first || gi >= gi_end) continue;
      size_t iptr = static_cast<size_t>(i) +
                    static_cast<size_t>(k) * g.siz_iz;
      size_t sidx = static_cast<size_t>(gi - gi_first) +
                    static_cast<size_t>(gk - gk_first) *
                        static_cast<size_t>(data_ni);
      (*storage)[iptr] = data[sidx];
    }
  }
  g.geometric_symmetry(*storage);
}

void Medium::set_code_ac_iso() {
  for (int k = 0; k < nz; k++) {
    for (int i = 0; i < nx; i++) {
      size_t iptr = static_cast<size_t>(i) +
                    static_cast<size_t>(k) * siz_iz;
      float Vp = 3000.0;
      float rho_l = 1500.0;
      float kappa_l = Vp * Vp * rho_l;
      kappa[iptr] = kappa_l;
      density[iptr] = rho_l;
    }
  }
}

void Medium::set_code_el_iso() {
  for (int k = 0; k < nz; k++) {
    for (int i = 0; i < nx; i++) {
      size_t iptr = static_cast<size_t>(i) +
                    static_cast<size_t>(k) * siz_iz;
      float Vp = 3000.0;
      float Vs = 2000.0;
      float rho_l = 1500.0;
      float mu_l = Vs * Vs * rho_l;
      float lam_l = Vp * Vp * rho_l - 2.0 * mu_l;
      lambda[iptr] = lam_l;
      mu[iptr] = mu_l;
      density[iptr] = rho_l;
    }
  }
}

void Medium::set_code_el_vti() {
  for (int k = 0; k < nz; k++) {
    for (int i = 0; i < nx; i++) {
      size_t iptr = static_cast<size_t>(i) +
                    static_cast<size_t>(k) * siz_iz;
      float rho_l = 1500.0;
      density[iptr] = rho_l;
      c11[iptr] = static_cast<float>(25.2 * 1e9);
      c13[iptr] = static_cast<float>(10.9620 * 1e9);
      c33[iptr] = static_cast<float>(18.0 * 1e9);
      c55[iptr] = static_cast<float>(5.12 * 1e9);
    }
  }
}

void Medium::set_code_el_aniso() {
  for (int k = 0; k < nz; k++) {
    for (int i = 0; i < nx; i++) {
      size_t iptr = static_cast<size_t>(i) +
                    static_cast<size_t>(k) * siz_iz;
      float rho_l = 1500.0;
      density[iptr] = rho_l;
      c11[iptr] = static_cast<float>(25.2 * 1e9);
      c13[iptr] = static_cast<float>(10.9620 * 1e9);
      c15[iptr] = 0.0f;
      c33[iptr] = static_cast<float>(18.0 * 1e9);
      c35[iptr] = 0.0f;
      c55[iptr] = static_cast<float>(5.12 * 1e9);
    }
  }
}

void Medium::set_code_vis_iso(float Qs_freq, float fr, float fmin, float fmax) {
  visco_Qs_freq = Qs_freq;
  if (visco_kind == ViscoKind::GMB) {
    for (int k = 0; k < nz; k++) {
      for (int i = 0; i < nx; i++) {
        size_t iptr = static_cast<size_t>(i) +
                      static_cast<size_t>(k) * siz_iz;
        float Vp = 3000.0;
        float Vs = 2000.0;
        float rho_l = 1500.0;
        float mu_l = Vs * Vs * rho_l;
        float lam_l = Vp * Vp * rho_l - 2.0 * mu_l;
        lambda[iptr] = lam_l;
        mu[iptr] = mu_l;
        density[iptr] = rho_l;
        Qs[iptr] = 40.0f;
        Qp[iptr] = 80.0f;
      }
    }
    (void)fr;
    (void)fmin;
    (void)fmax;
  } else {
    // Graves Qs: elastic isotropic background with Qs = 20.
    for (int k = 0; k < nz; k++) {
      for (int i = 0; i < nx; i++) {
        size_t iptr = static_cast<size_t>(i) +
                      static_cast<size_t>(k) * siz_iz;
        float Vp = 3000.0;
        float Vs = 2000.0;
        float rho_l = 1500.0;
        float mu_l = Vs * Vs * rho_l;
        float lam_l = Vp * Vp * rho_l - 2.0 * mu_l;
        lambda[iptr] = lam_l;
        mu[iptr] = mu_l;
        density[iptr] = rho_l;
        Qs[iptr] = 20.0f;
      }
    }
  }
}

void Medium::set_code() {
  switch (kind) {
    case MediumKind::AcousticIso:
      set_code_ac_iso();
      break;
    case MediumKind::ElasticIso:
      set_code_el_iso();
      break;
    case MediumKind::ElasticVti:
      set_code_el_vti();
      break;
    case MediumKind::ElasticAniso:
      set_code_el_aniso();
      break;
    case MediumKind::ViscoelasticIso:
      set_code_vis_iso(visco_Qs_freq, 0.0f, 0.0f, 0.0f);
      break;
  }
}

void Medium::prepare_for_time_stepping() {
  if (slowness.size() != siz_icmp) {
    slowness.assign(siz_icmp, 0.0f);
  }
  for (size_t iptr = 0; iptr < siz_icmp; iptr++) {
    const float rho = density[iptr];
    slowness[iptr] =
        rho > 1e-10f ? static_cast<float>(1.0 / rho) : 0.0f;
  }
}

// ---------------------------------------------------------------------------
// GMB coefficient fitting (md_vis_GMB_cal_Y / md_visco_LS / mat_inv)
// ---------------------------------------------------------------------------
DtEstimate Medium::estimate_dtmax(const Grid& g, float CFL) const {
  DtEstimate est;
  float dtmax_local = 1.0e10f;
  float Vp = 0.0f;
  est.i = 0;
  est.k = 0;
  est.Vp = 0.0f;
  est.L = 0.0f;

  auto dist_point2line = [](float x0, float z0, const float* p1,
                            const float* p2) -> float {
    float A, B, C;
    A = p2[1] - p1[1];
    B = p1[0] - p2[0];
    C = -p1[1] * B - p1[0] * A;
    float num = A * x0 + B * z0 + C;
    float den2 = A * A + B * B;
    float L = static_cast<float>(
        std::fabs(static_cast<double>(num) /
                  std::sqrt(static_cast<double>(den2))));
    if (L < 1e-6f) {
      std::fprintf(stderr, "ERROR: L=%g\n", L);
      std::fprintf(stderr, "   x0=%g,z0=%g,p1=[%g,%g],p2=[%g,%g]\n", x0, z0,
                   p1[0], p1[1], p2[0], p2[1]);
      std::fprintf(stderr, "   A,B,C=%g,%g,%g\n", A, B, C);
    }
    return L;
  };

  for (int k = g.nk1; k <= g.nk2; k++) {
    for (int i = g.ni1; i <= g.ni2; i++) {
      size_t iptr = static_cast<size_t>(i) +
                    static_cast<size_t>(k) * g.siz_iz;

      if (kind == MediumKind::AcousticIso) {
        Vp = static_cast<float>(
            std::sqrt(static_cast<double>(kappa[iptr] / density[iptr])));
      } else if (kind == MediumKind::ElasticIso ||
                 (kind == MediumKind::ViscoelasticIso &&
                  visco_kind == ViscoKind::Graves)) {
        Vp = static_cast<float>(std::sqrt(
            (lambda[iptr] + 2.0 * mu[iptr]) / density[iptr]));
      } else if (kind == MediumKind::ViscoelasticIso &&
                 visco_kind == ViscoKind::GMB) {
        Vp = static_cast<float>(std::sqrt(
            (lambda[iptr] + 2.0 * mu[iptr]) / density[iptr]));
        if (nmaxwell > 0 && !Ylam.empty()) {
          float Ymax = Ylam[0][iptr];
          for (int n = 0; n < nmaxwell; n++) {
            Ymax = Ymax > Ylam[n][iptr] ? Ymax : Ylam[n][iptr];
            Ymax = Ymax > Ymu[n][iptr] ? Ymax : Ymu[n][iptr];
          }
          float V_vis = static_cast<float>(
              static_cast<double>(Vp) *
              (1.0 + std::sqrt(static_cast<double>(
                             static_cast<float>(nmaxwell) * Ymax))));
          Vp = V_vis > Vp ? V_vis : Vp;
        }
      } else if (kind == MediumKind::ElasticVti) {
        float Vpv = static_cast<float>(
            std::sqrt(static_cast<double>(c33[iptr] / density[iptr])));
        float Vph = static_cast<float>(
            std::sqrt(static_cast<double>(c11[iptr] / density[iptr])));
        Vp = Vph > Vpv ? Vph : Vpv;
      } else if (kind == MediumKind::ElasticAniso) {
        Vp = static_cast<float>(
            std::sqrt(static_cast<double>(c11[iptr] / density[iptr])));
      }

      float dtLe = 1.0e20f;
      float x0 = g.x2d[iptr];
      float z0 = g.z2d[iptr];

      for (int kk = -1; kk <= 1; kk++) {
        for (int ii = -1; ii <= 1; ii++) {
          if (ii != 0 && kk != 0) {
            long idx1 = static_cast<long>(iptr) - ii;
            long idx2 = static_cast<long>(iptr) -
                        static_cast<long>(kk) * static_cast<long>(g.siz_iz);
            float p1[2] = {g.x2d[idx1], g.z2d[idx1]};
            float p2[2] = {g.x2d[idx2], g.z2d[idx2]};
            float L = dist_point2line(x0, z0, p1, p2);
            if (dtLe > L) dtLe = L;
          }
        }
      }

      float dt_point = CFL / Vp * dtLe;
      if (dt_point < dtmax_local) {
        dtmax_local = dt_point;
        est.i = i;
        est.k = k;
        est.Vp = Vp;
        est.L = dtLe;
      }
    }
  }
  est.dtmax = dtmax_local;
  return est;
}

} // namespace cgfd2d
