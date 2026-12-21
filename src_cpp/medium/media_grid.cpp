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
      float var[8] = {0, 0, 0, 0, 0, 0, 0, 0};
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
        float var[8] = {0};
        int on = ctx.assign(i, k, P, var);
        if (on == 0) Policy::template add<Harmonic>(var, acc, media_type);
        return on;
      },
      [&](size_t, size_t, size_t indx, int num_dis) {
        Policy::template store<Harmonic>(md, indx, acc, num_dis);
        for (float& value : acc) value = 0.0f;
      });
}

// ---------------------------------------------------------------------------
// Shared TTI cell traversal: geometry/intersection plus policy accumulation.
// ---------------------------------------------------------------------------
struct IsoTtiPolicy {
  static void apply(Medium& md, size_t i, size_t k, size_t indx, double theta,
                    const Point2* SubGrid, int nsg,
                    const GridEquivContext& ctx, int) {
    float tmp1 = 0.0f, tmp2 = 0.0f, harM = 0.0f, harmu = 0.0f;
    int num_dis = nsg;
    for (int isg = 0; isg < nsg; isg++) {
      float var[8] = {0};
      int on = ctx.assign(i, k, SubGrid[isg], var);
      if (on == 1) {
        num_dis--;
      } else {
        float vp = var[1], vs = var[2], rho = var[0];
        float mu = vs * vs * rho, lam2mu = vp * vp * rho;
        float lam = lam2mu - 2.0 * mu;
        tmp1 += (lam / lam2mu);
        tmp2 += (lam2mu - lam * lam / lam2mu);
        harM += (1 / lam2mu);
        harmu += (1 / mu);
      }
    }
    tmp1 /= num_dis;
    tmp2 /= num_dis;
    harM = static_cast<float>(num_dis * 1.0 / harM);
    harmu = static_cast<float>(num_dis * 1.0 / harmu);
    float A = tmp2 + harM * tmp1 * tmp1;
    float B = harM * tmp1;
    BondTransform2d(A, B, 0, harM, 0, harmu, static_cast<float>(theta),
                    md.c11[indx], md.c13[indx], md.c15[indx], md.c33[indx],
                    md.c35[indx], md.c55[indx]);
  }
};

struct VtiTtiPolicy {
  static void apply(Medium& md, size_t i, size_t k, size_t indx, double theta,
                    const Point2* SubGrid, int nsg,
                    const GridEquivContext& ctx, int media_type) {
    float tmp1 = 0.0f, tmp2 = 0.0f, har33 = 0.0f, har55 = 0.0f;
    int num_dis = nsg;
    for (int isg = 0; isg < nsg; isg++) {
      float var[8] = {0};
      int on = ctx.assign(i, k, SubGrid[isg], var);
      if (on == 1) {
        num_dis--;
      } else {
        float c11_p, c33_p, c55_p, c13_p, rho_p;
        para2vti(var, media_type, c11_p, c33_p, c55_p, c13_p, rho_p);
        tmp1 += (c13_p / c33_p);
        tmp2 += (c11_p - c13_p * c13_p / c33_p);
        har33 += (1 / c33_p);
        har55 += (1 / c55_p);
      }
    }
    tmp1 /= num_dis;
    tmp2 /= num_dis;
    har33 = static_cast<float>(num_dis * 1.0 / har33);
    har55 = static_cast<float>(num_dis * 1.0 / har55);
    float c11_z = tmp2 + har33 * tmp1 * tmp1;
    float c13_z = har33 * tmp1;
    float c33_z = har33;
    float c55_z = har55;
    BondTransform2d(c11_z, c13_z, 0, c33_z, 0, c55_z,
                    static_cast<float>(theta), md.c11[indx], md.c13[indx],
                    md.c15[indx], md.c33[indx], md.c35[indx], md.c55[indx]);
  }
};

template <typename CellPolicy>
void run_grid_tti_cells(Medium& md, const Grid& g, const GridModel& gm,
                        int media_type) {
  GridEquivContext ctx(gm, media_type);
  int NX = gm.NX;
  std::vector<float> Hx, Hz;
  GenerateHalfGrid(g.nx, g.nz, GRID_CURV, g.x2d, g.z2d, Hx, Hz);
  std::vector<int> MaterNum(g.nx * g.nz, 0);
  MarkLayerNumber(GRID_CURV, Hx, Hz, g.nx, g.nz, gm.NL, gm.NGz,
                  MaterNum.data(), gm);
  for (int k = 1; k < g.nz - 1; k++) {
    for (int i = 1; i < g.nx - 1; i++) {
      size_t indx = static_cast<size_t>(i) +
                    static_cast<size_t>(k) * static_cast<size_t>(g.nx);
      int v[4];
      v[0] = MaterNum[indx - 1 - g.nx];
      v[1] = MaterNum[indx - g.nx];
      v[2] = MaterNum[indx];
      v[3] = MaterNum[indx - 1];
      if (NumOfValues(v, 4, gm.NL) != 2) continue;
      Mesh2 M = GenerateHalfMesh(GRID_CURV, i, k, indx, g.nx, g.nx * g.nz,
                                 Hx, Hz);
      int sum = v[0] + v[1] + v[2] + v[3];
      int interNum = -1;
      sum = sum / 4 + 1;
      for (int jv = 0; jv < 4; jv++) {
        interNum = std::max(interNum, v[jv]);
        v[jv] -= sum;
      }
      int cubeState = 0;
      if (v[0] < 0) cubeState |= 1;
      if (v[1] < 0) cubeState |= 2;
      if (v[2] < 0) cubeState |= 4;
      if (v[3] < 0) cubeState |= 8;
      std::set<Point2> intersectionList;
      const auto& elev_arr = gm.get("elevation");
      const float* zrow = elev_arr.data() + static_cast<size_t>(interNum) * NX;
      if (edgeTable[cubeState] & 1)
        getInterfaceIntersection_grid(ctx.xvec, zrow, M.v[0], M.v[1],
                                      intersectionList);
      if (edgeTable[cubeState] & 2)
        getInterfaceIntersection_grid(ctx.xvec, zrow, M.v[1], M.v[2],
                                      intersectionList);
      if (edgeTable[cubeState] & 4)
        getInterfaceIntersection_grid(ctx.xvec, zrow, M.v[2], M.v[3],
                                      intersectionList);
      if (edgeTable[cubeState] & 8)
        getInterfaceIntersection_grid(ctx.xvec, zrow, M.v[3], M.v[0],
                                      intersectionList);
      if (intersectionList.size() != 2) continue;
      auto it = intersectionList.begin();
      Point2 P1 = *it;
      it++;
      Point2 P2 = *it;
      Vector2 x_new = P2 - P1;
      if (P1.x > P2.x) x_new = P1 - P2;
      double theta = std::atan2(x_new.z, x_new.x);
      Point2 SubGrid[(NG_SUB + 1) * (NG_SUB + 1)];
      MeshSubdivide(M, SubGrid);
      int nsg = (NG_SUB + 1) * (NG_SUB + 1);
      CellPolicy::apply(md, static_cast<size_t>(i), static_cast<size_t>(k),
                        indx, theta, SubGrid, nsg, ctx, media_type);
    }
  }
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

void grid_equiv_tti_medium(Medium& md, const Grid& g, const GridModel& gm,
                           int media_type) {
  if (md.kind != MediumKind::ElasticAniso) {
    throw std::runtime_error("tti method not supported for this medium");
  }
  if (media_type == ELASTIC_ISOTROPIC) {
    run_grid_equiv<IsoEquivPolicy, true>(md, g, gm, media_type);
    for (size_t i = 0; i < g.siz_icmp; ++i) {
      md.c11[i] = md.c13[i] + 2.0 * md.c55[i];
      md.c33[i] = md.c11[i];
      md.c15[i] = 0.0f;
      md.c35[i] = 0.0f;
    }
    if (gm.NL < 2) return;
    run_grid_tti_cells<IsoTtiPolicy>(md, g, gm, media_type);
  } else if (media_type == ELASTIC_VTI_PREM ||
             media_type == ELASTIC_VTI_THOMSEN ||
             media_type == ELASTIC_VTI_CIJ) {
    run_grid_equiv<VtiEquivPolicy, false>(md, g, gm, media_type);
    for (size_t i = 0; i < g.siz_icmp; ++i) {
      md.c15[i] = 0.0f;
      md.c35[i] = 0.0f;
    }
    if (gm.NL < 2) return;
    run_grid_tti_cells<VtiTtiPolicy>(md, g, gm, media_type);
  } else {
    // Direct anisotropic tti method is a no-op.
  }
}

} // namespace media_detail
} // namespace cgfd2d
