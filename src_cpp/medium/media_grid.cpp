#include "media_internal.hpp"

namespace cgfd2d {
namespace media_detail {

namespace {

inline float mean_float(float sum, int count) {
  return static_cast<float>(static_cast<double>(sum) /
                            static_cast<double>(count));
}

inline float harmonic_float(float inv_sum, int count) {
  return static_cast<float>(static_cast<double>(count) /
                            static_cast<double>(inv_sum));
}

// Shared interpolation context for one grid-media discretization call.
struct GridEquivContext {
  GridFieldCache cache;
  std::vector<float> xvec;
  std::vector<int> layer_rows;

  GridEquivContext(const GridModel& gm, int media_type)
      : cache(gm, media_type) {
    int NX = gm.NX;
    xvec.resize(static_cast<size_t>(NX));
    for (int i = 0; i < NX; i++) {
      int gcol = gm.COL0 + i;
      xvec[static_cast<size_t>(i)] =
          gm.CONTEXT_MINX + gm.DX * static_cast<float>(gcol - gm.CONTEXT_IX0);
    }
    int cum = 0;
    for (int i = 0; i < gm.NL - 1; i++) {
      cum += gm.NGz[static_cast<size_t>(i)];
      layer_rows.push_back(cum);
    }
  }

  int assign(size_t i, size_t k, const Point2& P, float* var) const {
    return assign_grid_point(i, k, P, cache, xvec, layer_rows, var);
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
// Acoustic and isotropic media are dedicated policies because their grid
// fields are wave speeds and density rather than stiffness components; their
// constitutive conversion and harmonic/arithmetic combinations therefore
// differ from the generic stiffness-member policy below.
// ---------------------------------------------------------------------------
struct AcousticEquivPolicy {
  template <bool Harmonic>
  inline void add(const float* var, float* acc, int) const {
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
  inline void store(Medium& md, size_t indx, const float* acc,
                    int num_dis) const {
    md.density[indx] = mean_float(acc[0], num_dis);
    if constexpr (Harmonic) {
      md.kappa[indx] = harmonic_float(acc[1], num_dis);
    } else {
      md.kappa[indx] = mean_float(acc[1], num_dis);
    }
  }
};

struct IsoEquivPolicy {
  template <bool Harmonic>
  inline void add(const float* var, float* acc, int) const {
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
  inline void store(Medium& md, size_t indx, const float* acc,
                    int num_dis) const {
    if constexpr (Harmonic) {
      float har_mu = harmonic_float(acc[2], num_dis);
      float har_kappa = harmonic_float(acc[1], num_dis);
      float ari_rho = mean_float(acc[0], num_dis);
      store_iso_results(md, indx, har_kappa - har_mu, har_mu, ari_rho);
    } else {
      store_iso_results(md, indx, mean_float(acc[1], num_dis),
                        mean_float(acc[2], num_dis),
                        mean_float(acc[0], num_dis));
    }
  }
};

// Generic stiffness-component policy: the member list tells the store step
// which Medium arrays correspond to the accumulated stiffness values; density
// is always arithmetic averaged.
using MediumVecPtr = std::vector<float> Medium::*;
const MediumVecPtr kVtiEquivMembers[] = {
    &Medium::c11, &Medium::c13, &Medium::c33, &Medium::c55};
const MediumVecPtr kAnisoEquivMembers[] = {
    &Medium::c11, &Medium::c13, &Medium::c15,
    &Medium::c33, &Medium::c35, &Medium::c55};

struct StiffnessEquivPolicy {
  const MediumVecPtr* members;
  int count;
  bool vti;

  template <bool Harmonic>
  inline void add(const float* var, float* acc, int media_type) const {
    float values[6] = {0};
    float rho = 0.0f;
    if (vti) {
      float c11_p, c33_p, c55_p, c13_p, rho_p;
      para2vti(var, media_type, c11_p, c33_p, c55_p, c13_p, rho_p);
      values[0] = c11_p;
      values[1] = c13_p;
      values[2] = c33_p;
      values[3] = c55_p;
      rho = rho_p;
    } else {
      float c11_p, c13_p, c15_p, c33_p, c35_p, c55_p, rho_p;
      para2tti(var, media_type, c11_p, c13_p, c15_p, c33_p, c35_p, c55_p,
               rho_p);
      values[0] = c11_p;
      values[1] = c13_p;
      values[2] = c15_p;
      values[3] = c33_p;
      values[4] = c35_p;
      values[5] = c55_p;
      rho = rho_p;
    }
    if constexpr (Harmonic) {
      for (int i = 0; i < count; i++) acc[i] += (1.0 / values[i]);
    } else {
      for (int i = 0; i < count; i++) acc[i] += values[i];
    }
    acc[count] += rho;
  }

  template <bool Harmonic>
  inline void store(Medium& md, size_t indx, const float* acc,
                    int num_dis) const {
    for (int i = 0; i < count; i++) {
      if constexpr (Harmonic) {
        (md.*(members[i]))[indx] = harmonic_float(acc[i], num_dis);
      } else {
        (md.*(members[i]))[indx] = mean_float(acc[i], num_dis);
      }
    }
    md.density[indx] = mean_float(acc[count], num_dis);
  }
};

template <typename Policy, bool Harmonic>
void run_grid_equiv(Medium& md, const Grid& g, const GridModel& gm,
                    int media_type, GridEquivContext& ctx,
                    const Policy& policy) {
  float acc[7] = {0.0f};
  run_grid_submesh(
      g.nx, g.nz, gm.NL, gm, g.x2d, g.z2d,
      [&](size_t i, size_t k, const Point2& P) {
        float var[MAX_MEDIA_PROPS] = {0};
        int on = ctx.assign(i, k, P, var);
        if (on == 0) policy.template add<Harmonic>(var, acc, media_type);
        return on;
      },
      [&](size_t, size_t, size_t indx, int num_dis) {
        policy.template store<Harmonic>(md, indx, acc, num_dis);
        for (float& value : acc) value = 0.0f;
      });
}

template <bool Harmonic>
void dispatch_grid_equiv(Medium& md, const Grid& g, const GridModel& gm,
                         int media_type, GridEquivContext& ctx) {
  switch (md.kind) {
    case MediumKind::AcousticIso:
      run_grid_equiv<AcousticEquivPolicy, Harmonic>(
          md, g, gm, media_type, ctx, AcousticEquivPolicy{});
      break;
    case MediumKind::ElasticIso:
      run_grid_equiv<IsoEquivPolicy, Harmonic>(
          md, g, gm, media_type, ctx, IsoEquivPolicy{});
      break;
    case MediumKind::ElasticVti:
      run_grid_equiv<StiffnessEquivPolicy, Harmonic>(
          md, g, gm, media_type, ctx,
          StiffnessEquivPolicy{kVtiEquivMembers, 4, true});
      break;
    case MediumKind::ElasticAniso:
      if (media_type == ELASTIC_ISOTROPIC) {
        run_grid_equiv<IsoEquivPolicy, Harmonic>(
            md, g, gm, media_type, ctx, IsoEquivPolicy{});
      } else if (is_vti_format(media_type)) {
        run_grid_equiv<StiffnessEquivPolicy, Harmonic>(
            md, g, gm, media_type, ctx,
            StiffnessEquivPolicy{kVtiEquivMembers, 4, true});
      } else {
        run_grid_equiv<StiffnessEquivPolicy, Harmonic>(
            md, g, gm, media_type, ctx,
            StiffnessEquivPolicy{kAnisoEquivMembers, 6, false});
      }
      break;
    default:
      throw std::runtime_error(
          "equivalent method not supported for this medium");
  }
}

} // namespace

void run_grid_equiv_for(Medium& md, const Grid& g, const GridModel& gm,
                        int media_type, GridEquivKind method) {
  GridEquivContext ctx(gm, media_type);
  fill_local_grid(ctx, md, g, media_type);
  if (method == GridEquivKind::Loc || gm.NL < 2) return;
  if (method == GridEquivKind::Har) {
    dispatch_grid_equiv<true>(md, g, gm, media_type, ctx);
  } else {
    dispatch_grid_equiv<false>(md, g, gm, media_type, ctx);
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
  media_detail::GridEquivKind equiv_kind;
  if (method == "loc") {
    equiv_kind = media_detail::GridEquivKind::Loc;
  } else if (method == "har") {
    equiv_kind = media_detail::GridEquivKind::Har;
  } else if (method == "ari") {
    equiv_kind = media_detail::GridEquivKind::Ari;
  } else if (method == "tti") {
    throw std::runtime_error(
        "equivalent_method 'tti' has been removed; use loc, har, or ari");
  } else {
    throw std::runtime_error("Unknown equivalent_method: " + method);
  }
  media_detail::run_grid_equiv_for(*this, g, gm, mt, equiv_kind);
  if (kind == MediumKind::ElasticAniso) {
    if (mt == ELASTIC_ISOTROPIC) {
      for (size_t indx = 0; indx < g.siz_icmp; indx++) {
        c11[indx] = c13[indx] + 2.0 * c55[indx];
        c33[indx] = c11[indx];
        c15[indx] = 0.0f;
        c35[indx] = 0.0f;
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
