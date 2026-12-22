#include "media_internal.hpp"

namespace cgfd2d {
namespace media_detail {

const char* const* media_field_names(int media_type, int& n) {
  static const char* const k_one[] = {"var"};
  static const char* const k_acoustic[] = {"rho", "vp"};
  static const char* const k_iso[] = {"rho", "vp", "vs"};
  static const char* const k_vti_prem[] = {"rho", "vph", "vpv", "vsv", "eta"};
  static const char* const k_vti_thomsen[] = {"rho", "vp0", "vs0", "epsilon",
                                              "delta"};
  static const char* const k_vti_cij[] = {"rho", "c11", "c33", "c55", "c13"};
  static const char* const k_tti_thomsen[] = {"rho", "vp0", "vs0", "epsilon",
                                              "delta", "dip"};
  static const char* const k_tti_bond[] = {"rho", "c11", "c33", "c55", "c13",
                                           "dip"};
  static const char* const k_aniso_cij[] = {"rho", "c11", "c13", "c15",
                                            "c33", "c35", "c55"};
  switch (media_type) {
    case ONE_COMPONENT:
      n = 1;
      return k_one;
    case ACOUSTIC_ISOTROPIC:
      n = 2;
      return k_acoustic;
    case ELASTIC_ISOTROPIC:
      n = 3;
      return k_iso;
    case ELASTIC_VTI_PREM:
      n = 5;
      return k_vti_prem;
    case ELASTIC_VTI_THOMSEN:
      n = 5;
      return k_vti_thomsen;
    case ELASTIC_VTI_CIJ:
      n = 5;
      return k_vti_cij;
    case ELASTIC_TTI_THOMSEN:
      n = 6;
      return k_tti_thomsen;
    case ELASTIC_TTI_BOND:
      n = 6;
      return k_tti_bond;
    case ELASTIC_ANISO_CIJ:
      n = 7;
      return k_aniso_cij;
    default:
      n = 0;
      return nullptr;
  }
}

GridFieldCache::GridFieldCache(const GridModel& gm, int media_type) {
  const char* const* names = media_field_names(media_type, nprop);
  if (names == nullptr) {
    throw std::runtime_error("Error: Unknow media!");
  }
  NI = gm.NI;
  NX = gm.NX;
  MINX = gm.MINX;
  DX = gm.DX;
  elevation = gm.get("elevation").data();
  for (int p = 0; p < nprop; p++) {
    field[p] = gm.get(names[p]).data();
  }
}

namespace {

float vertical_spacing_near(const SmallVec<float, 16>& elevation, int NI,
                            int mi) {
  if (mi < 0 || NI < 2) return 0.0f;
  auto gap = [&](int a, int b) {
    return std::fabs(elevation[a] - elevation[b]);
  };
  if (mi + 1 < NI && gap(mi + 1, mi) > 0.0f) return gap(mi + 1, mi);
  if (mi > 0 && gap(mi, mi - 1) > 0.0f) return gap(mi, mi - 1);
  for (int r = mi + 1; r < NI; r++) {
    if (gap(r, r - 1) > 0.0f) return gap(r, r - 1);
  }
  for (int r = mi - 1; r > 0; r--) {
    if (gap(r, r - 1) > 0.0f) return gap(r, r - 1);
  }
  return gap(0, NI - 1);
}

} // namespace

int assign_grid_point(size_t ix, size_t iz, const Point2& A,
                      const GridFieldCache& cache,
                      const std::vector<float>& xvec,
                      const std::vector<int>& layer_rows, float* var) {
  auto is_layer_row = [&](int row) {
    return std::binary_search(layer_rows.begin(), layer_rows.end(), row);
  };
  int NI = cache.NI;
  int NX = cache.NX;
  float MINX = cache.MINX;
  float DX = cache.DX;
  float MAXX = MINX + (NX - 1) * DX;
  int isPointOnInter = 0;
  if (A.x < MINX || A.x > MAXX) {
    throw std::runtime_error(
        "Error: Grid(" + std::to_string(ix) + ", " + std::to_string(iz) +
        ") = (" + std::to_string(A.x) + ", " + std::to_string(A.z) +
        ") is out of the MEDIA GRID MESH area.");
  }
  SmallVec<float, 16> elevation;
  elevation.assign(NI, -FLT_MAX);
  for (int ni = 0; ni < NI; ni++) {
    elevation[ni] = LinearInterpolation(
        xvec, cache.elevation + static_cast<size_t>(ni) * NX,
        static_cast<float>(A.x));
  }
  int mi = findLastGreaterEqualIndex(static_cast<float>(A.z),
                                     elevation.data(), NI);
  float vertical_spacing = vertical_spacing_near(elevation, NI, mi);
  if (is_layer_row(mi) &&
      isEqual(static_cast<float>(A.z), elevation[mi], vertical_spacing)) {
    isPointOnInter = 1;
  }
  float dis_r = 1.0 / 2.0;
  if (mi >= 0 && mi + 1 < NI) {
    if (std::fabs(elevation[mi + 1] - elevation[mi]) > 1e-6) {
      dis_r = static_cast<float>((A.z - elevation[mi]) /
                                 (elevation[mi + 1] - elevation[mi]));
    }
  }
  auto interp_row = [&](int row, int prop) -> float {
    return LinearInterpolation(
        xvec, cache.field[prop] + static_cast<size_t>(row) * NX,
        static_cast<float>(A.x));
  };
  if (mi == -1) {
    int mi2 = findLastGreaterEqualIndex(elevation[0], elevation.data(), NI);
    for (int p = 0; p < cache.nprop; p++) {
      var[p] = interp_row(mi2, p);
    }
  } else if (mi == NI - 1) {
    for (int p = 0; p < cache.nprop; p++) {
      var[p] = interp_row(mi, p);
    }
  } else {
    if (mi > 0 &&
        isEqual(elevation[mi], static_cast<float>(A.z), vertical_spacing) &&
        is_layer_row(mi)) {
      mi--;
      dis_r = 1.0 / 2.0;
    }
    for (int p = 0; p < cache.nprop; p++) {
      float v0 = interp_row(mi, p);
      float v1 = interp_row(mi + 1, p);
      var[p] = v0 + (v1 - v0) * dis_r;
    }
  }
  return isPointOnInter;
}

namespace {

int layer_number_at_point_impl(const Point2& A, int NL,
                               const std::vector<int>& NGz, int NX,
                               const std::vector<float>& xvec,
                               const float* elev_arr) {
  SmallVec<float, 16> elevation;
  elevation.assign(NL, -FLT_MAX);
  int ni = 0;
  for (int nl = 0; nl < NL; nl++) {
    elevation[nl] = LinearInterpolation(
        xvec, elev_arr + static_cast<size_t>(ni) * NX,
        static_cast<float>(A.x));
    ni += NGz[nl];
  }
  int mi = findLastGreaterEqualIndex(static_cast<float>(A.z),
                                     elevation.data(), NL);
  if (mi == -1) {
    mi = findLastGreaterEqualIndex(elevation[0], elevation.data(), NL);
  }
  return mi;
}

} // namespace

int LayerNumberAtPoint(const Point2& A, int NL, const std::vector<int>& NGz,
                       const GridModel& gm) {
  int NX = gm.NX;
  std::vector<float> XVEC(static_cast<size_t>(NX));
  for (int i = 0; i < NX; i++) XVEC[static_cast<size_t>(i)] = gm.MINX + gm.DX * i;
  const auto& arr = gm.get("elevation");
  return layer_number_at_point_impl(A, NL, NGz, NX, XVEC, arr.data());
}

void MarkLayerNumber(int grid_type, const std::vector<float>& Hx,
                     const std::vector<float>& Hz, size_t nx, size_t nz,
                     int NL, const std::vector<int>& NGz, int* MaterNum,
                     const GridModel& gm) {
  int NX = gm.NX;
  std::vector<float> XVEC(static_cast<size_t>(NX));
  for (int i = 0; i < NX; i++) XVEC[static_cast<size_t>(i)] = gm.MINX + gm.DX * i;
  const float* elev_arr = gm.get("elevation").data();
  size_t siz_slice = nx * nz;
  if (grid_type == GRID_CART) {
    for (size_t k = 0; k < nz; k++)
      for (size_t i = 0; i < nx; i++) {
        size_t indx = i + k * nx;
        MaterNum[indx] = layer_number_at_point_impl(
            Point2(Hx[i], Hz[k]), NL, NGz, NX, XVEC, elev_arr);
      }
  } else if (grid_type == GRID_VMAP) {
    for (size_t k = 0; k < nz; k++)
      for (size_t i = 0; i < nx; i++) {
        size_t indx = i + k * nx;
        MaterNum[indx] = layer_number_at_point_impl(
            Point2(Hx[i], Hz[indx]), NL, NGz, NX, XVEC, elev_arr);
      }
  } else if (grid_type == GRID_CURV) {
    for (size_t i = 0; i < siz_slice; i++) {
      MaterNum[i] = layer_number_at_point_impl(
          Point2(Hx[i], Hz[i]), NL, NGz, NX, XVEC, elev_arr);
    }
  }
}

bool is_vti_format(int mt) {
  return mt == ELASTIC_VTI_PREM || mt == ELASTIC_VTI_THOMSEN ||
         mt == ELASTIC_VTI_CIJ;
}

void store_iso_results(Medium& md, size_t indx, float lam, float mu,
                       float rho) {
  if (md.kind == MediumKind::ElasticAniso) {
    md.c13[indx] = lam;
    md.c55[indx] = mu;
    md.density[indx] = rho;
  } else {
    md.lambda[indx] = lam;
    md.mu[indx] = mu;
    md.density[indx] = rho;
  }
}

void convert_point_var_to_medium(Medium& md, size_t indx, const float* var,
                                 int media_type) {
  if (md.kind == MediumKind::AcousticIso) {
    float vp = var[1], rho = var[0];
    md.kappa[indx] = vp * vp * rho;
    md.density[indx] = rho;
  } else if (md.kind == MediumKind::ElasticIso) {
    float vp = var[1], vs = var[2], rho = var[0];
    float mu = vs * vs * rho;
    float lam = vp * vp * rho - 2.0 * mu;
    md.lambda[indx] = lam;
    md.mu[indx] = mu;
    md.density[indx] = rho;
  } else if (md.kind == MediumKind::ElasticVti ||
             (md.kind == MediumKind::ElasticAniso &&
              (media_type == ELASTIC_ISOTROPIC ||
               is_vti_format(media_type)))) {
    if (media_type == ELASTIC_ISOTROPIC) {
      float vp = var[1], vs = var[2], rho = var[0];
      float mu = vs * vs * rho;
      float lam = vp * vp * rho - 2.0 * mu;
      store_iso_results(md, indx, lam, mu, rho);
    } else {
      float c11, c33, c55, c13, rho;
      para2vti(var, media_type, c11, c33, c55, c13, rho);
      md.c11[indx] = c11;
      md.c13[indx] = c13;
      md.c33[indx] = c33;
      md.c55[indx] = c55;
      md.density[indx] = rho;
    }
  } else if (md.kind == MediumKind::ElasticAniso) {
    float c11, c13, c15, c33, c35, c55, rho;
    para2tti(var, media_type, c11, c13, c15, c33, c35, c55, rho);
    md.c11[indx] = c11;
    md.c13[indx] = c13;
    md.c15[indx] = c15;
    md.c33[indx] = c33;
    md.c35[indx] = c35;
    md.c55[indx] = c55;
    md.density[indx] = rho;
  }
}

} // namespace media_detail
} // namespace cgfd2d
