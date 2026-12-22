#include "media_internal.hpp"

namespace cgfd2d {
namespace media_detail {

namespace {

// Shared interpolation context for one grid-media discretization call.
struct GridEquivContext {
  GridFieldCache cache;
  std::vector<float> xvec;
  std::set<int> layer_indx;

  GridEquivContext(const GridModel& gm, int media_type)
      : cache(gm, media_type) {
    int NX = gm.NX;
    xvec.resize(static_cast<size_t>(NX));
    for (int i = 0; i < NX; i++) xvec[static_cast<size_t>(i)] =
        gm.MINX + gm.DX * i;
    int cum = 0;
    for (int i = 0; i < gm.NL - 1; i++) {
      cum += gm.NGz[static_cast<size_t>(i)];
      layer_indx.insert(cum);
    }
  }

  int assign(size_t i, size_t k, const Point2& P, float* var) const {
    return assign_grid_point(i, k, P, cache, xvec, layer_indx, var);
  }
};

void fill_local_grid(const GridEquivContext& ctx, Medium& md, const Grid& g,
                     int media_type) {
  for (int k = 0; k < g.nz; k++) {
    for (int i = 0; i < g.nx; i++) {
      size_t indx = static_cast<size_t>(i) +
                    static_cast<size_t>(k) * g.siz_iz;
      Point2 A(g.x2d[indx], g.z2d[indx]);
      float var[MAX_MEDIA_PROPS] = {0};
      ctx.assign(static_cast<size_t>(i), static_cast<size_t>(k), A, var);
      convert_point_var_to_medium(md, indx, var, media_type);
    }
  }
}

// ---------------------------------------------------------------------------
// Compile-time equivalent-medium policies for grid media.
// ---------------------------------------------------------------------------
struct AcousticEquivPolicy {
  template <bool Harmonic>
  static inline void add(const float* var, float* acc, int) {
    float vp = var[1], rho = var[0];
    if constexpr (Harmonic) {
      acc[0] += rho;
      acc[1] += (1.0 / (vp * vp * rho));
    } else {
      acc[0] += rho;
      acc[1] += (vp * vp * rho);
    }
  }
  template <bool Harmonic>
  static inline void store(Medium& md, size_t indx, const float* acc,
                           int num_dis) {
    if constexpr (Harmonic) {
      md.density[indx] = static_cast<float>(acc[0] / num_dis);
      md.kappa[indx] = static_cast<float>(1.0 * num_dis / acc[1]);
    } else {
      md.density[indx] = static_cast<float>(acc[0] / num_dis);
      md.kappa[indx] = static_cast<float>(acc[1] / num_dis);
    }
  }
};

struct IsoEquivPolicy {
  template <bool Harmonic>
  static inline void add(const float* var, float* acc, int) {
    float rho = var[0], vp = var[1], vs = var[2];
    float mu = vs * vs * rho;
    float lambda = vp * vp * rho - 2.0 * mu;
    if constexpr (Harmonic) {
      acc[0] += rho;
      acc[1] += (1.0 / (lambda + mu));
      acc[2] += (1.0 / mu);
    } else {
      acc[0] += rho;
      acc[1] += lambda;
      acc[2] += mu;
    }
  }
  template <bool Harmonic>
  static inline void store(Medium& md, size_t indx, const float* acc,
                           int num_dis) {
    if constexpr (Harmonic) {
      float har_mu = static_cast<float>(num_dis * 1.0 / acc[2]);
      float har_kappa = static_cast<float>(num_dis * 1.0 / acc[1]);
      float ari_rho = static_cast<float>(acc[0] / num_dis);
      store_iso_results(md, indx, har_kappa - har_mu, har_mu, ari_rho);
    } else {
      store_iso_results(
          md, indx,
          static_cast<float>(acc[1] / (num_dis * 1.0)),
          static_cast<float>(acc[2] / (num_dis * 1.0)),
          static_cast<float>(acc[0] / (num_dis * 1.0)));
    }
  }
};

struct VtiEquivPolicy {
  template <bool Harmonic>
  static inline void add(const float* var, float* acc, int media_type) {
    float c11_p, c33_p, c55_p, c13_p, rho_p;
    para2vti(var, media_type, c11_p, c33_p, c55_p, c13_p, rho_p);
    if constexpr (Harmonic) {
      acc[0] += (1.0 / c11_p);
      acc[1] += (1.0 / c13_p);
      acc[2] += (1.0 / c33_p);
      acc[3] += (1.0 / c55_p);
      acc[4] += rho_p;
    } else {
      acc[0] += c11_p;
      acc[1] += c13_p;
      acc[2] += c33_p;
      acc[3] += c55_p;
      acc[4] += rho_p;
    }
  }
  template <bool Harmonic>
  static inline void store(Medium& md, size_t indx, const float* acc,
                           int num_dis) {
    if constexpr (Harmonic) {
      md.c11[indx] = static_cast<float>(1.0 * num_dis / acc[0]);
      md.c13[indx] = static_cast<float>(1.0 * num_dis / acc[1]);
      md.c33[indx] = static_cast<float>(1.0 * num_dis / acc[2]);
      md.c55[indx] = static_cast<float>(1.0 * num_dis / acc[3]);
      md.density[indx] = static_cast<float>(acc[4] / num_dis);
    } else {
      md.c11[indx] = static_cast<float>(acc[0] / num_dis);
      md.c13[indx] = static_cast<float>(acc[1] / num_dis);
      md.c33[indx] = static_cast<float>(acc[2] / num_dis);
      md.c55[indx] = static_cast<float>(acc[3] / num_dis);
      md.density[indx] = static_cast<float>(acc[4] / num_dis);
    }
  }
};

struct AnisoEquivPolicy {
  template <bool Harmonic>
  static inline void add(const float* var, float* acc, int media_type) {
    float c11_p, c13_p, c15_p, c33_p, c35_p, c55_p, rho_p;
    para2tti(var, media_type, c11_p, c13_p, c15_p, c33_p, c35_p, c55_p,
             rho_p);
    if constexpr (Harmonic) {
      acc[0] += (1.0 / c11_p);
      acc[1] += (1.0 / c13_p);
      acc[2] += (1.0 / c15_p);
      acc[3] += (1.0 / c33_p);
      acc[4] += (1.0 / c35_p);
      acc[5] += (1.0 / c55_p);
      acc[6] += rho_p;
    } else {
      acc[0] += c11_p;
      acc[1] += c13_p;
      acc[2] += c15_p;
      acc[3] += c33_p;
      acc[4] += c35_p;
      acc[5] += c55_p;
      acc[6] += rho_p;
    }
  }
  template <bool Harmonic>
  static inline void store(Medium& md, size_t indx, const float* acc,
                           int num_dis) {
    if constexpr (Harmonic) {
      md.c11[indx] = static_cast<float>((1.0 * num_dis) / acc[0]);
      md.c13[indx] = static_cast<float>((1.0 * num_dis) / acc[1]);
      md.c15[indx] = static_cast<float>((1.0 * num_dis) / acc[2]);
      md.c33[indx] = static_cast<float>((1.0 * num_dis) / acc[3]);
      md.c35[indx] = static_cast<float>((1.0 * num_dis) / acc[4]);
      md.c55[indx] = static_cast<float>((1.0 * num_dis) / acc[5]);
      md.density[indx] = static_cast<float>(acc[6] / num_dis);
    } else {
      md.c11[indx] = static_cast<float>(acc[0] / num_dis);
      md.c13[indx] = static_cast<float>(acc[1] / num_dis);
      md.c15[indx] = static_cast<float>(acc[2] / num_dis);
      md.c33[indx] = static_cast<float>(acc[3] / num_dis);
      md.c35[indx] = static_cast<float>(acc[4] / num_dis);
      md.c55[indx] = static_cast<float>(acc[5] / num_dis);
      md.density[indx] = static_cast<float>(acc[6] / num_dis);
    }
  }
};

template <typename Policy, bool Harmonic>
void run_grid_equiv(Medium& md, const Grid& g, const GridModel& gm,
                    int media_type) {
  GridEquivContext ctx(gm, media_type);
  fill_local_grid(ctx, md, g, media_type);
  if (gm.NL < 2) return;
  float acc[7] = {0.0f};
  run_grid_submesh(
      g.nx, g.nz, gm.NL, gm, g.x2d, g.z2d,
      [&](size_t i, size_t k, const Point2& P) {
        float var[MAX_MEDIA_PROPS] = {0};
        int on = ctx.assign(i, k, P, var);
        if (on == 0) Policy::template add<Harmonic>(var, acc, media_type);
        return on;
      },
      [&](size_t, size_t, size_t indx, int num_dis) {
        Policy::template store<Harmonic>(md, indx, acc, num_dis);
        for (float& value : acc) value = 0.0f;
      });
}

} // namespace

void grid_loc_medium(Medium& md, const Grid& g, const GridModel& gm,
                     int media_type) {
  GridEquivContext ctx(gm, media_type);
  fill_local_grid(ctx, md, g, media_type);
}

void grid_equiv_har_medium(Medium& md, const Grid& g, const GridModel& gm,
                           int media_type) {
  switch (md.kind) {
    case MediumKind::AcousticIso:
      run_grid_equiv<AcousticEquivPolicy, true>(md, g, gm, media_type);
      break;
    case MediumKind::ElasticIso:
      run_grid_equiv<IsoEquivPolicy, true>(md, g, gm, media_type);
      break;
    case MediumKind::ElasticVti:
      run_grid_equiv<VtiEquivPolicy, true>(md, g, gm, media_type);
      break;
    case MediumKind::ElasticAniso:
      if (media_type == ELASTIC_ISOTROPIC) {
        run_grid_equiv<IsoEquivPolicy, true>(md, g, gm, media_type);
      } else if (is_vti_format(media_type)) {
        run_grid_equiv<VtiEquivPolicy, true>(md, g, gm, media_type);
      } else {
        run_grid_equiv<AnisoEquivPolicy, true>(md, g, gm, media_type);
      }
      break;
    default:
      throw std::runtime_error("har method not supported for this medium");
  }
}

void grid_equiv_ari_medium(Medium& md, const Grid& g, const GridModel& gm,
                           int media_type) {
  switch (md.kind) {
    case MediumKind::AcousticIso:
      run_grid_equiv<AcousticEquivPolicy, false>(md, g, gm, media_type);
      break;
    case MediumKind::ElasticIso:
      run_grid_equiv<IsoEquivPolicy, false>(md, g, gm, media_type);
      break;
    case MediumKind::ElasticVti:
      run_grid_equiv<VtiEquivPolicy, false>(md, g, gm, media_type);
      break;
    case MediumKind::ElasticAniso:
      if (media_type == ELASTIC_ISOTROPIC) {
        run_grid_equiv<IsoEquivPolicy, false>(md, g, gm, media_type);
      } else if (is_vti_format(media_type)) {
        run_grid_equiv<VtiEquivPolicy, false>(md, g, gm, media_type);
      } else {
        run_grid_equiv<AnisoEquivPolicy, false>(md, g, gm, media_type);
      }
      break;
    default:
      throw std::runtime_error("ari method not supported for this medium");
  }
}

} // namespace media_detail

void Medium::build_grid_medium(const Grid& g, const GridModel& gm,
                               const std::string& method) {
  int mt = gm.media_type_code;
  if (kind == MediumKind::ViscoelasticIso) {
    throw std::runtime_error(
        "viscoelastic_iso grid media input is not supported");
  }
  if (kind == MediumKind::AcousticIso && mt != ACOUSTIC_ISOTROPIC) {
    throw std::runtime_error("grid media_type is not acoustic_isotropic");
  }
  if (kind == MediumKind::ElasticIso && mt != ELASTIC_ISOTROPIC) {
    throw std::runtime_error("grid media_type is not elastic_isotropic");
  }
  if (kind == MediumKind::ElasticVti &&
      !(mt == ELASTIC_VTI_PREM || mt == ELASTIC_VTI_THOMSEN ||
        mt == ELASTIC_VTI_CIJ)) {
    throw std::runtime_error("grid media_type is not a VTI format");
  }
  if (kind == MediumKind::ElasticAniso) {
    if (!(mt == ELASTIC_ISOTROPIC || mt == ELASTIC_VTI_PREM ||
          mt == ELASTIC_VTI_THOMSEN || mt == ELASTIC_VTI_CIJ ||
          mt == ELASTIC_TTI_THOMSEN || mt == ELASTIC_TTI_BOND ||
          mt == ELASTIC_ANISO_CIJ)) {
      throw std::runtime_error("grid media_type is not supported for aniso");
    }
  }
  if (method == "loc") {
    media_detail::grid_loc_medium(*this, g, gm, mt);
  } else if (method == "har") {
    media_detail::grid_equiv_har_medium(*this, g, gm, mt);
  } else if (method == "ari") {
    media_detail::grid_equiv_ari_medium(*this, g, gm, mt);
  } else if (method == "tti") {
    throw std::runtime_error(
        "equivalent_method 'tti' has been removed; use loc, har, or ari");
  } else {
    throw std::runtime_error("Unknown equivalent_method: " + method);
  }
  if (kind == MediumKind::ElasticAniso &&
      (method == "loc" || method == "har" || method == "ari")) {
    if (mt == ELASTIC_ISOTROPIC) {
      for (int k = 0; k < g.nz; k++) {
        for (int i = 0; i < g.nx; i++) {
          size_t indx = static_cast<size_t>(i) +
                        static_cast<size_t>(k) * g.siz_iz;
          c11[indx] = c13[indx] + 2.0 * c55[indx];
          c33[indx] = c11[indx];
          c15[indx] = 0.0f;
          c35[indx] = 0.0f;
        }
      }
    } else if (media_detail::is_vti_format(mt)) {
      for (size_t indx = 0; indx < g.siz_icmp; indx++) {
        c15[indx] = 0.0f;
        c35[indx] = 0.0f;
      }
    }
  }
}

} // namespace cgfd2d
