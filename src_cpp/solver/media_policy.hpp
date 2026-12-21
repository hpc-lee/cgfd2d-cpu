#pragma once

#include <stdexcept>
#include <string>
#include <vector>

#include "run_context.hpp"

namespace cgfd2d {
namespace detail {

// Compile-time media policies.  A policy defines only the constitutive
// relation (stress rates from velocity gradients and the face-velocity
// matrix used at the free surface); loop bounds, boundary regions and the
// point-update hot paths are shared by all media.
struct ElasticIsoPolicy {
  static constexpr bool kIsAcoustic = false;
  static constexpr const char* kName = "elastic_iso";

  static inline void stress_rates(const PolicyPoint& mat, size_t iptr,
                                  float xix, float xiz, float ztx, float ztz,
                                  float DxVx, float DzVx, float DxVz,
                                  float DzVz, float& hTxx, float& hTzz,
                                  float& hTxz) {
    const float lam_l = mat.lam[iptr];
    const float mu_l = mat.mu[iptr];
    const float lam2mu = lam_l + 2.0f * mu_l;
    hTxx = lam2mu * (xix * DxVx + ztx * DzVx) +
           lam_l * (xiz * DxVz + ztz * DzVz);
    hTzz = lam2mu * (xiz * DxVz + ztz * DzVz) +
           lam_l * (xix * DxVx + ztx * DzVx);
    hTxz = mu_l * (xiz * DxVx + xix * DxVz + ztz * DzVx + ztx * DzVz);
  }

  static inline void directional_stress_rates(
      const PolicyPoint& mat, size_t iptr, float m1, float m2, float D1Vx,
      float D1Vz, float& hTxx, float& hTzz, float& hTxz) {
    const float lam_l = mat.lam[iptr];
    const float mu_l = mat.mu[iptr];
    const float lam2mu = lam_l + 2.0f * mu_l;
    hTxx = lam2mu * m1 * D1Vx + lam_l * m2 * D1Vz;
    hTzz = lam_l * m1 * D1Vx + lam2mu * m2 * D1Vz;
    hTxz = mu_l * (m2 * D1Vx + m1 * D1Vz);
  }

  static inline void free_surface_matrix(const Medium& md, size_t iptr,
                                         float e11, float e12, float e21,
                                         float e22, float A[2][2],
                                         float B[2][2], float& sign,
                                         bool& store_A) {
    const float lam = md.lambda[iptr];
    const float miu = md.mu[iptr];
    const float lam2mu = lam + 2.0f * miu;
    A[0][0] = lam2mu * e21 * e21 + miu * e22 * e22;
    A[0][1] = lam * e21 * e22 + miu * e22 * e21;
    A[1][0] = lam * e22 * e21 + miu * e21 * e22;
    A[1][1] = lam2mu * e22 * e22 + miu * e21 * e21;
    B[0][0] = -lam2mu * e21 * e11 - miu * e22 * e12;
    B[0][1] = -lam * e21 * e12 - miu * e22 * e11;
    B[1][0] = -lam * e22 * e11 - miu * e21 * e12;
    B[1][1] = -lam2mu * e22 * e12 - miu * e21 * e11;
    sign = 1.0f;
    store_A = (md.kind == MediumKind::ViscoelasticIso &&
               md.visco_kind == ViscoKind::GMB);
  }

  static inline void source_force(const RunContext& ctx, size_t iptr, float V,
                                  float fx, float fz) {
    ctx.w_rhs[iptr] += fx * V;
    ctx.w_rhs[ctx.siz_icmp + iptr] += fz * V;
  }
  static inline void source_moment(const RunContext& ctx, size_t iptr,
                                   float rjac, float Mxx, float Mzz,
                                   float Mxz) {
    const size_t base = 2 * ctx.siz_icmp;
    ctx.w_rhs[base + iptr] -= Mxx * rjac;
    ctx.w_rhs[base + ctx.siz_icmp + iptr] -= Mzz * rjac;
    ctx.w_rhs[base + 2 * ctx.siz_icmp + iptr] -= Mxz * rjac;
  }

  static inline int ncmp(const Medium& md) {
    if (md.kind == MediumKind::ViscoelasticIso &&
        md.visco_kind == ViscoKind::GMB) {
      return 5 + 3 * md.nmaxwell;
    }
    return 5;
  }
  static inline void component_names(const Medium& md,
                                     std::vector<std::string>& names) {
    names.insert(names.end(), {"Vx", "Vz", "Txx", "Tzz", "Txz"});
    if (md.kind == MediumKind::ViscoelasticIso &&
        md.visco_kind == ViscoKind::GMB) {
      for (int n = 0; n < md.nmaxwell; n++) {
        std::string suf = std::to_string(n + 1);
        names.push_back("Jxx" + suf);
        names.push_back("Jzz" + suf);
        names.push_back("Jxz" + suf);
      }
    }
  }
  static inline bool snapshot_strain_supported(const Medium&) { return true; }
  static inline void receiver_stiffness(const Medium& md, size_t iptr,
                                        float& lam0, float& mu0) {
    lam0 = md.lambda[iptr];
    mu0 = md.mu[iptr];
  }
};

struct ElasticVtiPolicy {
  static constexpr bool kIsAcoustic = false;
  static constexpr const char* kName = "elastic_vti";

  static inline void stress_rates(const PolicyPoint& mat, size_t iptr,
                                  float xix, float xiz, float ztx, float ztz,
                                  float DxVx, float DzVx, float DxVz,
                                  float DzVz, float& hTxx, float& hTzz,
                                  float& hTxz) {
    const float c11_l = mat.c11[iptr];
    const float c13_l = mat.c13[iptr];
    const float c33_l = mat.c33[iptr];
    const float c55_l = mat.c55[iptr];
    hTxx = (c11_l * xix) * DxVx + (c13_l * xiz) * DxVz +
           (c11_l * ztx) * DzVx + (c13_l * ztz) * DzVz;
    hTzz = (c13_l * xix) * DxVx + (c33_l * xiz) * DxVz +
           (c13_l * ztx) * DzVx + (c33_l * ztz) * DzVz;
    hTxz = (c55_l * xiz) * DxVx + (c55_l * xix) * DxVz +
           (c55_l * ztz) * DzVx + (c55_l * ztx) * DzVz;
  }

  static inline void directional_stress_rates(
      const PolicyPoint& mat, size_t iptr, float m1, float m2, float D1Vx,
      float D1Vz, float& hTxx, float& hTzz, float& hTxz) {
    const float c11_l = mat.c11[iptr];
    const float c13_l = mat.c13[iptr];
    const float c33_l = mat.c33[iptr];
    const float c55_l = mat.c55[iptr];
    hTxx = (c11_l * m1) * D1Vx + (c13_l * m2) * D1Vz;
    hTzz = (c13_l * m1) * D1Vx + (c33_l * m2) * D1Vz;
    hTxz = (c55_l * m2) * D1Vx + (c55_l * m1) * D1Vz;
  }

  static inline void free_surface_matrix(const Medium& md, size_t iptr,
                                         float e11, float e12, float e21,
                                         float e22, float A[2][2],
                                         float B[2][2], float& sign,
                                         bool& store_A) {
    const float c11 = md.c11[iptr], c13 = md.c13[iptr];
    const float c33 = md.c33[iptr], c55 = md.c55[iptr];
    A[0][0] = (c11 * e21) * e21 + (c55 * e22) * e22;
    A[1][0] = (c55 * e22) * e21 + (c13 * e21) * e22;
    A[0][1] = (c13 * e22) * e21 + (c55 * e21) * e22;
    A[1][1] = (c55 * e21) * e21 + (c33 * e22) * e22;
    B[0][0] = (c11 * e11) * e21 + (c55 * e12) * e22;
    B[1][0] = (c55 * e12) * e21 + (c13 * e11) * e22;
    B[0][1] = (c13 * e12) * e21 + (c55 * e11) * e22;
    B[1][1] = (c55 * e11) * e21 + (c33 * e12) * e22;
    sign = -1.0f;
    store_A = false;
  }

  static inline void source_force(const RunContext& ctx, size_t iptr, float V,
                                  float fx, float fz) {
    ctx.w_rhs[iptr] += fx * V;
    ctx.w_rhs[ctx.siz_icmp + iptr] += fz * V;
  }
  static inline void source_moment(const RunContext& ctx, size_t iptr,
                                   float rjac, float Mxx, float Mzz,
                                   float Mxz) {
    const size_t base = 2 * ctx.siz_icmp;
    ctx.w_rhs[base + iptr] -= Mxx * rjac;
    ctx.w_rhs[base + ctx.siz_icmp + iptr] -= Mzz * rjac;
    ctx.w_rhs[base + 2 * ctx.siz_icmp + iptr] -= Mxz * rjac;
  }
  static inline int ncmp(const Medium&) { return 5; }
  static inline void component_names(const Medium&,
                                     std::vector<std::string>& names) {
    names.insert(names.end(), {"Vx", "Vz", "Txx", "Tzz", "Txz"});
  }
  static inline bool snapshot_strain_supported(const Medium&) { return false; }
  static inline void receiver_stiffness(const Medium&, size_t, float& lam0,
                                        float& mu0) {
    lam0 = 0.0f;
    mu0 = 0.0f;
  }
};

struct ElasticAnisoPolicy {
  static constexpr bool kIsAcoustic = false;
  static constexpr const char* kName = "elastic_aniso";

  static inline void stress_rates(const PolicyPoint& mat, size_t iptr,
                                  float xix, float xiz, float ztx, float ztz,
                                  float DxVx, float DzVx, float DxVz,
                                  float DzVz, float& hTxx, float& hTzz,
                                  float& hTxz) {
    const float c11_l = mat.c11[iptr];
    const float c13_l = mat.c13[iptr];
    const float c15_l = mat.c15[iptr];
    const float c33_l = mat.c33[iptr];
    const float c35_l = mat.c35[iptr];
    const float c55_l = mat.c55[iptr];
    hTxx = (c11_l * xix + c15_l * xiz) * DxVx +
           (c15_l * xix + c13_l * xiz) * DxVz +
           (c11_l * ztx + c15_l * ztz) * DzVx +
           (c15_l * ztx + c13_l * ztz) * DzVz;
    hTzz = (c13_l * xix + c35_l * xiz) * DxVx +
           (c35_l * xix + c33_l * xiz) * DxVz +
           (c13_l * ztx + c35_l * ztz) * DzVx +
           (c35_l * ztx + c33_l * ztz) * DzVz;
    hTxz = (c15_l * xix + c55_l * xiz) * DxVx +
           (c55_l * xix + c35_l * xiz) * DxVz +
           (c15_l * ztx + c55_l * ztz) * DzVx +
           (c55_l * ztx + c35_l * ztz) * DzVz;
  }

  static inline void directional_stress_rates(
      const PolicyPoint& mat, size_t iptr, float m1, float m2, float D1Vx,
      float D1Vz, float& hTxx, float& hTzz, float& hTxz) {
    const float c11_l = mat.c11[iptr];
    const float c13_l = mat.c13[iptr];
    const float c15_l = mat.c15[iptr];
    const float c33_l = mat.c33[iptr];
    const float c35_l = mat.c35[iptr];
    const float c55_l = mat.c55[iptr];
    hTxx = (c11_l * m1 + c15_l * m2) * D1Vx +
           (c15_l * m1 + c13_l * m2) * D1Vz;
    hTzz = (c13_l * m1 + c35_l * m2) * D1Vx +
           (c35_l * m1 + c33_l * m2) * D1Vz;
    hTxz = (c15_l * m1 + c55_l * m2) * D1Vx +
           (c55_l * m1 + c35_l * m2) * D1Vz;
  }

  static inline void free_surface_matrix(const Medium& md, size_t iptr,
                                         float e11, float e12, float e21,
                                         float e22, float A[2][2],
                                         float B[2][2], float& sign,
                                         bool& store_A) {
    const float c11 = md.c11[iptr], c13 = md.c13[iptr];
    const float c15 = md.c15[iptr], c33 = md.c33[iptr];
    const float c35 = md.c35[iptr], c55 = md.c55[iptr];
    A[0][0] = (c11 * e21 + c15 * e22) * e21 + (c15 * e21 + c55 * e22) * e22;
    A[1][0] = (c15 * e21 + c55 * e22) * e21 + (c13 * e21 + c35 * e22) * e22;
    A[0][1] = (c15 * e21 + c13 * e22) * e21 + (c55 * e21 + c35 * e22) * e22;
    A[1][1] = (c55 * e21 + c35 * e22) * e21 + (c35 * e21 + c33 * e22) * e22;
    B[0][0] = (c11 * e11 + c15 * e12) * e21 + (c15 * e11 + c55 * e12) * e22;
    B[1][0] = (c15 * e11 + c55 * e12) * e21 + (c13 * e11 + c35 * e12) * e22;
    B[0][1] = (c15 * e11 + c13 * e12) * e21 + (c55 * e11 + c35 * e12) * e22;
    B[1][1] = (c55 * e11 + c35 * e12) * e21 + (c35 * e11 + c33 * e12) * e22;
    sign = -1.0f;
    store_A = false;
  }

  static inline void source_force(const RunContext& ctx, size_t iptr, float V,
                                  float fx, float fz) {
    ctx.w_rhs[iptr] += fx * V;
    ctx.w_rhs[ctx.siz_icmp + iptr] += fz * V;
  }
  static inline void source_moment(const RunContext& ctx, size_t iptr,
                                   float rjac, float Mxx, float Mzz,
                                   float Mxz) {
    const size_t base = 2 * ctx.siz_icmp;
    ctx.w_rhs[base + iptr] -= Mxx * rjac;
    ctx.w_rhs[base + ctx.siz_icmp + iptr] -= Mzz * rjac;
    ctx.w_rhs[base + 2 * ctx.siz_icmp + iptr] -= Mxz * rjac;
  }
  static inline int ncmp(const Medium&) { return 5; }
  static inline void component_names(const Medium&,
                                     std::vector<std::string>& names) {
    names.insert(names.end(), {"Vx", "Vz", "Txx", "Tzz", "Txz"});
  }
  static inline bool snapshot_strain_supported(const Medium&) { return false; }
  static inline void receiver_stiffness(const Medium&, size_t, float& lam0,
                                        float& mu0) {
    lam0 = 0.0f;
    mu0 = 0.0f;
  }
};

struct AcousticIsoPolicy {
  static constexpr bool kIsAcoustic = true;
  static constexpr const char* kName = "acoustic_iso";

  static inline void acoustic_update(const PolicyPoint& mat, size_t iptr,
                                     float xix, float xiz, float ztx,
                                     float ztz, float DxVx, float DzVx,
                                     float DxVz, float DzVz, float DxP,
                                     float DzP, float& hVx, float& hVz,
                                     float& hP) {
    const float xix_l = xix;
    const float xiz_l = xiz;
    const float ztx_l = ztx;
    const float ztz_l = ztz;
    const float kappa_l = mat.kappa[iptr];
    const float slw_l = mat.slw[iptr];
    hVx = -slw_l * (xix_l * DxP + ztx_l * DzP);
    hVz = -slw_l * (xiz_l * DxP + ztz_l * DzP);
    hP = -kappa_l * (xix_l * DxVx + ztx_l * DzVx + xiz_l * DxVz +
                     ztz_l * DzVz);
  }

  static inline void acoustic_directional(
      const PolicyPoint& mat, size_t iptr, float m1, float m2, float D1Vx,
      float D1Vz, float D1P, float& hVx, float& hVz, float& hP) {
    const float kappa_l = mat.kappa[iptr];
    const float slw_l = mat.slw[iptr];
    hVx = -slw_l * (m1 * D1P);
    hVz = -slw_l * (m2 * D1P);
    hP = -kappa_l * (m1 * D1Vx + m2 * D1Vz);
  }

  static inline void acoustic_free_surface_pressure(
      const float* kappa, size_t iptr, float xix, float xiz, float ztx,
      float ztz, float DxVx, float DzVx, float DxVz, float DzVz,
      float& hP) {
    const float kappa_l = kappa[iptr];
    hP = -kappa_l * (xix * DxVx + ztx * DzVx + xiz * DxVz + ztz * DzVz);
  }

  static inline void free_surface_matrix(const Medium&, size_t, float, float,
                                         float, float, float[2][2],
                                         float[2][2], float&, bool&) {}

  static inline void source_force(const RunContext& ctx, size_t iptr, float V,
                                  float fx, float fz) {
    ctx.w_rhs[iptr] += fx * V;
    ctx.w_rhs[ctx.siz_icmp + iptr] += fz * V;
  }
  static inline void source_moment(const RunContext& ctx, size_t iptr,
                                   float rjac, float Mii, float, float) {
    ctx.w_rhs[2 * ctx.siz_icmp + iptr] -= Mii * rjac;
  }
  static inline int ncmp(const Medium&) { return 3; }
  static inline void component_names(const Medium&,
                                     std::vector<std::string>& names) {
    names.insert(names.end(), {"Vx", "Vz", "P"});
  }
  static inline bool snapshot_strain_supported(const Medium&) { return true; }
  static inline void receiver_stiffness(const Medium&, size_t, float& lam0,
                                        float& mu0) {
    lam0 = 0.0f;
    mu0 = 0.0f;
  }
};

// The only registration point for media: add a policy struct above and one
// entry in this list.  Solver kernels and boundary code are templated and do
// not need to be edited.
#define CG_MEDIUM_POLICY_LIST(X)      \
  X(ElasticIso, ElasticIsoPolicy)     \
  X(ElasticVti, ElasticVtiPolicy)     \
  X(ElasticAniso, ElasticAnisoPolicy) \
  X(AcousticIso, AcousticIsoPolicy)   \
  X(ViscoelasticIso, ElasticIsoPolicy)

template <typename Fn>
inline void visit_medium_policy(MediumKind kind, Fn&& fn) {
  switch (kind) {
#define CG_VISIT_MEDIUM(CASE_NAME, POLICY) \
  case MediumKind::CASE_NAME:              \
    fn(POLICY{});                          \
    return;
    CG_MEDIUM_POLICY_LIST(CG_VISIT_MEDIUM)
#undef CG_VISIT_MEDIUM
    default:
      throw std::runtime_error("Unsupported medium kind in policy dispatch");
  }
}

inline int medium_ncmp(const Medium& md) {
  int result = 0;
  visit_medium_policy(md.kind, [&](auto policy) {
    result = decltype(policy)::ncmp(md);
  });
  return result;
}

inline void medium_component_names(const Medium& md,
                                   std::vector<std::string>& names) {
  visit_medium_policy(md.kind, [&](auto policy) {
    decltype(policy)::component_names(md, names);
  });
}

inline bool medium_snapshot_strain_supported(const Medium& md) {
  bool result = false;
  visit_medium_policy(md.kind, [&](auto policy) {
    result = decltype(policy)::snapshot_strain_supported(md);
  });
  return result;
}

inline bool medium_is_acoustic(const Medium& md) {
  bool result = false;
  visit_medium_policy(md.kind, [&](auto policy) {
    result = decltype(policy)::kIsAcoustic;
  });
  return result;
}

inline void medium_receiver_stiffness(const Medium& md, size_t iptr,
                                      float& lam0, float& mu0) {
  visit_medium_policy(md.kind, [&](auto policy) {
    decltype(policy)::receiver_stiffness(md, iptr, lam0, mu0);
  });
}


struct PointInputs {
  float xix = 0.0f, xiz = 0.0f, ztx = 0.0f, ztz = 0.0f;
  float DxVx = 0.0f, DzVx = 0.0f, DxVz = 0.0f, DzVz = 0.0f;
  float DxTxx = 0.0f, DzTxx = 0.0f, DxTzz = 0.0f, DzTzz = 0.0f;
  float DxTxz = 0.0f, DzTxz = 0.0f;
  float DxP = 0.0f, DzP = 0.0f;
};

struct PointRates {
  float hVx = 0.0f, hVz = 0.0f;
  float hTxx = 0.0f, hTzz = 0.0f, hTxz = 0.0f;
  float hP = 0.0f;
};

// Evaluate the compile-time media constitutive update for one point.  This
// helper is used by consistency tests and the same Policy methods are used by
// the solver kernels.
inline PointRates evaluate_interior_rates(MediumKind kind,
                                          const PolicyPoint& mat, size_t iptr,
                                          const PointInputs& in) {
  PointRates out;
  visit_medium_policy(kind, [&](auto policy) {
    using Policy = decltype(policy);
    if constexpr (Policy::kIsAcoustic) {
      Policy::acoustic_update(mat, iptr, in.xix, in.xiz, in.ztx, in.ztz,
                              in.DxVx, in.DzVx, in.DxVz, in.DzVz, in.DxP,
                              in.DzP, out.hVx, out.hVz, out.hP);
    } else {
      float slw_l = mat.slw[iptr];
      out.hVx = slw_l * (in.xix * in.DxTxx + in.xiz * in.DxTxz +
                         in.ztx * in.DzTxx + in.ztz * in.DzTxz);
      out.hVz = slw_l * (in.xix * in.DxTxz + in.xiz * in.DxTzz +
                         in.ztx * in.DzTxz + in.ztz * in.DzTzz);
      Policy::stress_rates(mat, iptr, in.xix, in.xiz, in.ztx, in.ztz,
                           in.DxVx, in.DzVx, in.DxVz, in.DzVz, out.hTxx,
                           out.hTzz, out.hTxz);
    }
  });
  return out;
}


struct DirectionalInputs {
  float m1 = 0.0f, m2 = 0.0f;
  float D1Vx = 0.0f, D1Vz = 0.0f;
  float D1Txx = 0.0f, D1Tzz = 0.0f, D1Txz = 0.0f;
  float D1P = 0.0f;
};

inline PointRates evaluate_directional_rates(MediumKind kind,
                                            const PolicyPoint& mat, size_t iptr,
                                            const DirectionalInputs& in) {
  PointRates out;
  visit_medium_policy(kind, [&](auto policy) {
    using Policy = decltype(policy);
    if constexpr (Policy::kIsAcoustic) {
      Policy::acoustic_directional(mat, iptr, in.m1, in.m2, in.D1Vx, in.D1Vz,
                                   in.D1P, out.hVx, out.hVz, out.hP);
    } else {
      float slw_l = mat.slw[iptr];
      out.hVx = slw_l * (in.m1 * in.D1Txx + in.m2 * in.D1Txz);
      out.hVz = slw_l * (in.m1 * in.D1Txz + in.m2 * in.D1Tzz);
      Policy::directional_stress_rates(mat, iptr, in.m1, in.m2, in.D1Vx,
                                       in.D1Vz, out.hTxx, out.hTzz, out.hTxz);
    }
  });
  return out;
}

} // namespace detail
} // namespace cgfd2d
