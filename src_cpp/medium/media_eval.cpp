#include "media_internal.hpp"

namespace cgfd2d {
namespace media_detail {

void eval_layer_fields(int media_type, const LayerModel& lm, const Point2& A,
                       const std::vector<float>& elevation,
                       const std::vector<int>& internum, int mi,
                       float* var) {
  const int NI = lm.NI;
  (void)NI;
  float dz = 0.0f;
  if (mi >= 0) {
    dz = static_cast<float>(static_cast<double>(elevation[mi]) - A.z);
  }
  std::vector<std::pair<int, std::string>> specs;
  switch (media_type) {
    case ONE_COMPONENT:
      specs = {{0, "var"}};
      break;
    case ACOUSTIC_ISOTROPIC:
      specs = {{0, "rho"}, {1, "vp"}};
      break;
    case ELASTIC_ISOTROPIC:
      specs = {{0, "rho"}, {1, "vp"}, {2, "vs"}};
      break;
    case ELASTIC_VTI_PREM:
      specs = {{0, "rho"}, {1, "vph"}, {2, "vpv"}, {3, "vsv"}, {4, "eta"}};
      break;
    case ELASTIC_VTI_THOMSEN:
      specs = {{0, "rho"}, {1, "vp0"}, {2, "vs0"}, {3, "epsilon"},
               {4, "delta"}};
      break;
    case ELASTIC_VTI_CIJ:
      specs = {{0, "rho"}, {1, "c11"}, {2, "c33"}, {3, "c55"}, {4, "c13"}};
      break;
    case ELASTIC_TTI_THOMSEN:
      specs = {{0, "rho"}, {1, "vp0"}, {2, "vs0"}, {3, "epsilon"},
               {4, "delta"}, {5, "dip"}};
      break;
    case ELASTIC_TTI_BOND:
      specs = {{0, "rho"}, {1, "c11"}, {2, "c33"}, {3, "c55"}, {4, "c13"},
               {5, "dip"}};
      break;
    case ELASTIC_ANISO_CIJ:
      specs = {{0, "rho"}, {1, "c11"}, {2, "c13"}, {3, "c15"}, {4, "c33"},
               {5, "c35"}, {6, "c55"}};
      break;
    default:
      throw std::runtime_error("Error: Unknow media");
  }

  float ax = static_cast<float>(A.x);
  if (mi == -1) {
    int mi2 = findLastGreaterEqualIndex(elevation[0], elevation);
    int k = internum[mi2];
    const LayerInterface& itf = lm.interfaces[k];
    for (const auto& sp : specs) {
      const auto& arr = itf.get(sp.second);
      var[sp.first] = LinearInterp(itf.npoint, itf.xloc.data(), arr.data(), ax);
    }
    return;
  }
  int k = internum[mi];
  const LayerInterface& itf = lm.interfaces[k];
  for (const auto& sp : specs) {
    const auto& base = itf.get(sp.second);
    const auto& grad = itf.get(sp.second + "_grad");
    const auto& pw = itf.get(sp.second + "_pow");
    float b = LinearInterp(itf.npoint, itf.xloc.data(), base.data(), ax);
    float g = LinearInterp(itf.npoint, itf.xloc.data(), grad.data(), ax);
    float p = LinearInterp(itf.npoint, itf.xloc.data(), pw.data(), ax);
    var[sp.first] = b + pow(dz, p) * g;
  }
  if (isEqual(dz, 0.0)) {
    int fi = findFirstGreaterEqualIndex(static_cast<float>(A.z), elevation) - 1;
    if (fi >= 0) {
      int k2 = internum[fi];
      const LayerInterface& itf2 = lm.interfaces[k2];
      float dz2 = static_cast<float>(static_cast<double>(elevation[fi]) - A.z);
      for (const auto& sp : specs) {
        const auto& base = itf2.get(sp.second);
        const auto& grad = itf2.get(sp.second + "_grad");
        const auto& pw = itf2.get(sp.second + "_pow");
        float b = LinearInterp(itf2.npoint, itf2.xloc.data(), base.data(), ax);
        float g = LinearInterp(itf2.npoint, itf2.xloc.data(), grad.data(), ax);
        float p = LinearInterp(itf2.npoint, itf2.xloc.data(), pw.data(), ax);
        float top = b + pow(dz2, p) * g;
        var[sp.first] = static_cast<float>(
            (static_cast<double>(var[sp.first]) + static_cast<double>(top)) /
            2.0);
      }
    }
  }
}

int assign_layer_point(size_t ix, size_t iz, const Point2& A,
                       const LayerModel& lm, int media_type, float* var) {
  int NI = lm.NI;
  int num_out_range = 0;
  int isPointOnInter = 0;
  std::vector<float> elevation;
  std::vector<int> internum4elev;
  for (int ni = 0; ni < NI; ni++) {
    const LayerInterface& itf = lm.interfaces[ni];
    int npoint = itf.npoint;
    float MINX = itf.xloc[0];
    float MAXX = itf.xloc[npoint - 1];
    if (A.x < MINX || A.x > MAXX) {
      num_out_range++;
    } else {
      float elev = LinearInterp(npoint, itf.xloc.data(),
                                itf.elevation.data(), static_cast<float>(A.x));
      elevation.push_back(elev);
      internum4elev.push_back(ni);
    }
  }
  if (num_out_range == NI) {
    throw std::runtime_error(
        "Error: Grid(" + std::to_string(ix) + ", " + std::to_string(iz) +
        ")=(" + std::to_string(A.x) + "," + std::to_string(A.z) +
        ") is out of every interface, please check the in_lay_file and give "
        "a larger interface range in x!");
  }
  int mi = findLastGreaterEqualIndex(static_cast<float>(A.z), elevation);
  if (mi > -1 && isEqual(static_cast<float>(A.z), elevation[mi])) {
    isPointOnInter = 1;
  }
  eval_layer_fields(media_type, lm, A, elevation, internum4elev, mi, var);
  return isPointOnInter;
}

void eval_grid_fields(int media_type, const GridModel& gm, const Point2& A,
                      const std::vector<float>& xvec,
                      const std::vector<float>& elevation,
                      const std::set<int>& layer_indx, int mi, float* var) {
  int NI = gm.NI;
  int NX = gm.NX;
  float dis_r = 1.0 / 2.0;
  if (mi >= 0 && mi + 1 < NI) {
    if (std::fabs(elevation[mi + 1] - elevation[mi]) > 1e-6) {
      dis_r = static_cast<float>((A.z - elevation[mi]) /
                                 (elevation[mi + 1] - elevation[mi]));
    }
  }
  struct Spec {
    int idx;
    std::string name;
  };
  std::vector<Spec> specs;
  switch (media_type) {
    case ONE_COMPONENT:
      specs = {{0, "var"}};
      break;
    case ACOUSTIC_ISOTROPIC:
      specs = {{0, "rho"}, {1, "vp"}};
      break;
    case ELASTIC_ISOTROPIC:
      specs = {{0, "rho"}, {1, "vp"}, {2, "vs"}};
      break;
    case ELASTIC_VTI_PREM:
      specs = {{0, "rho"}, {1, "vph"}, {2, "vpv"}, {3, "vsv"}, {4, "eta"}};
      break;
    case ELASTIC_VTI_THOMSEN:
      specs = {{0, "rho"}, {1, "vp0"}, {2, "vs0"}, {3, "epsilon"},
               {4, "delta"}};
      break;
    case ELASTIC_VTI_CIJ:
      specs = {{0, "rho"}, {1, "c11"}, {2, "c33"}, {3, "c55"}, {4, "c13"}};
      break;
    case ELASTIC_TTI_THOMSEN:
      specs = {{0, "rho"}, {1, "vp0"}, {2, "vs0"}, {3, "epsilon"},
               {4, "delta"}, {5, "dip"}};
      break;
    case ELASTIC_TTI_BOND:
      specs = {{0, "rho"}, {1, "c11"}, {2, "c33"}, {3, "c55"}, {4, "c13"},
               {5, "dip"}};
      break;
    case ELASTIC_ANISO_CIJ:
      specs = {{0, "rho"}, {1, "c11"}, {2, "c13"}, {3, "c15"}, {4, "c33"},
               {5, "c35"}, {6, "c55"}};
      break;
    default:
      throw std::runtime_error("Error: Unknow media!");
  }
  auto interp_row = [&](int row, const std::string& name) -> float {
    const auto& arr = gm.get(name);
    return LinearInterpolation(xvec, arr.data() + row * NX,
                               static_cast<float>(A.x));
  };

  if (mi == -1) {
    int mi2 = findLastGreaterEqualIndex(elevation[0], elevation);
    for (const auto& sp : specs) {
      var[sp.idx] = interp_row(mi2, sp.name);
    }
  } else if (mi == NI - 1) {
    for (const auto& sp : specs) {
      var[sp.idx] = interp_row(mi, sp.name);
    }
  } else {
    if (mi > 0 && isEqual(elevation[mi], static_cast<float>(A.z)) &&
        layer_indx.count(mi)) {
      mi--;
      dis_r = 1.0 / 2.0;
    }
    for (const auto& sp : specs) {
      float v0 = interp_row(mi, sp.name);
      float v1 = interp_row(mi + 1, sp.name);
      var[sp.idx] = v0 + (v1 - v0) * dis_r;
    }
  }
}

int assign_grid_point(size_t ix, size_t iz, const Point2& A,
                      const GridModel& gm, int media_type,
                      const std::vector<float>& xvec,
                      const std::set<int>& layer_indx, float* var) {
  int NI = gm.NI;
  int NX = gm.NX;
  float MINX = gm.MINX;
  float DX = gm.DX;
  float MAXX = MINX + (NX - 1) * DX;
  int isPointOnInter = 0;
  if (A.x < MINX || A.x > MAXX) {
    throw std::runtime_error(
        "Error: Grid(" + std::to_string(ix) + ", " + std::to_string(iz) +
        ") = (" + std::to_string(A.x) + ", " + std::to_string(A.z) +
        ") is out of the MEDIA GRID MESH area.");
  }
  std::vector<float> elevation(NI, -FLT_MAX);
  for (int ni = 0; ni < NI; ni++) {
    const auto& arr = gm.get("elevation");
    elevation[ni] = LinearInterpolation(
        xvec, arr.data() + static_cast<size_t>(ni) * NX,
        static_cast<float>(A.x));
  }
  int mi = findLastGreaterEqualIndex(static_cast<float>(A.z), elevation);
  if (layer_indx.count(mi) &&
      isEqual(static_cast<float>(A.z), elevation[mi])) {
    isPointOnInter = 1;
  }
  eval_grid_fields(media_type, gm, A, xvec, elevation, layer_indx, mi, var);
  return isPointOnInter;
}

// ---------------------------------------------------------------------------
// Layer two-step averaging infrastructure
// ---------------------------------------------------------------------------
void MarkInterfaceNumber(int grid_type, const std::vector<float>& Hx,
                         const std::vector<float>& Hz, size_t nx, size_t nz,
                         int* MaterNum, const LayerModel& lm) {
  size_t NI = lm.NI;
  for (int k = 0; k < static_cast<int>(nz); k++) {
    for (int i = 0; i < static_cast<int>(nx); i++) {
      int indx = i + k * static_cast<int>(nx);
      int indx_x = indx, indx_z = indx;
      if (grid_type != GRID_CURV) indx_x = i;
      if (grid_type == GRID_CART) indx_z = k;
      std::vector<float> elevation;
      std::vector<int> internum4elev;
      for (int ni = 0; ni < static_cast<int>(NI); ni++) {
        const LayerInterface& itf = lm.interfaces[ni];
        int n = itf.npoint;
        if (Hx[indx_x] >= itf.xloc[0] && Hx[indx_x] <= itf.xloc[n - 1]) {
          float elev = LinearInterp(n, itf.xloc.data(), itf.elevation.data(),
                                    Hx[indx_x]);
          elevation.push_back(elev);
          internum4elev.push_back(ni);
        }
      }
      int mi = findLastGreaterEqualIndex(Hz[indx_z], elevation);
      if (mi == -1) mi = findLastGreaterEqualIndex(elevation[0], elevation);
      MaterNum[indx] = internum4elev[mi];
    }
  }
}

// ---------------------------------------------------------------------------
// Grid averaging infrastructure
// ---------------------------------------------------------------------------
int LayerNumberAtPoint(const Point2& A, int NL, const std::vector<int>& NGz,
                       const GridModel& gm) {
  std::vector<float> elevation(NL, -FLT_MAX);
  int NX = gm.NX;
  std::vector<float> XVEC(NX);
  for (int i = 0; i < NX; i++) XVEC[i] = gm.MINX + gm.DX * i;
  int ni = 0;
  for (int nl = 0; nl < NL; nl++) {
    const auto& arr = gm.get("elevation");
    elevation[nl] = LinearInterpolation(
        XVEC, arr.data() + static_cast<size_t>(ni) * NX,
        static_cast<float>(A.x));
    ni += NGz[nl];
  }
  int mi = findLastGreaterEqualIndex(static_cast<float>(A.z), elevation);
  if (mi == -1) mi = findLastGreaterEqualIndex(elevation[0], elevation);
  return mi;
}

void MarkLayerNumber(int grid_type, const std::vector<float>& Hx,
                     const std::vector<float>& Hz, size_t nx, size_t nz,
                     int NL, const std::vector<int>& NGz, int* MaterNum,
                     const GridModel& gm) {
  size_t siz_slice = nx * nz;
  if (grid_type == GRID_CART) {
    for (size_t k = 0; k < nz; k++)
      for (size_t i = 0; i < nx; i++) {
        size_t indx = i + k * nx;
        MaterNum[indx] =
            LayerNumberAtPoint(Point2(Hx[i], Hz[k]), NL, NGz, gm);
      }
  } else if (grid_type == GRID_VMAP) {
    for (size_t k = 0; k < nz; k++)
      for (size_t i = 0; i < nx; i++) {
        size_t indx = i + k * nx;
        MaterNum[indx] =
            LayerNumberAtPoint(Point2(Hx[i], Hz[indx]), NL, NGz, gm);
      }
  } else if (grid_type == GRID_CURV) {
    for (size_t i = 0; i < siz_slice; i++) {
      MaterNum[i] =
          LayerNumberAtPoint(Point2(Hx[i], Hz[i]), NL, NGz, gm);
    }
  }
}

// ---------------------------------------------------------------------------
// Geometry intersections for TTI equivalent methods
// ---------------------------------------------------------------------------
void getInterfaceIntersection_layer(int npoint, const float* x, const float* z,
                                    const Point2& v1, const Point2& v2,
                                    std::set<Point2>& intersectionList) {
  for (int i = 0; i < npoint - 1; i++) {
    Point2 b1(x[i], z[i]);
    Point2 b2(x[i + 1], z[i + 1]);
    if (SegmentProperIntersection(v1, v2, b1, b2)) {
      Point2 intersectionP =
          GetLineIntersection(v1, v2 - v1, b1, b2 - b1);
      intersectionList.insert(intersectionP);
    } else {
      if (b1 == v1 || b1 == v2) {
        intersectionList.insert(b1);
      } else if (b2 == v1 || b2 == v2) {
        intersectionList.insert(b2);
      } else {
        if (isPointOnSegment(b1, v1, v2)) intersectionList.insert(b1);
        if (isPointOnSegment(b2, v1, v2)) intersectionList.insert(b2);
        if (isPointOnSegment(v1, b1, b2)) intersectionList.insert(v1);
        if (isPointOnSegment(v2, b1, b2)) intersectionList.insert(v2);
      }
    }
  }
}

void getInterfaceIntersection_grid(const std::vector<float>& x, const float* z,
                                   const Point2& v1, const Point2& v2,
                                   std::set<Point2>& intersectionList) {
  size_t npoint = x.size();
  for (int i = 0; i < static_cast<int>(npoint) - 1; i++) {
    Point2 b1(x[i], z[i]);
    Point2 b2(x[i + 1], z[i + 1]);
    if (SegmentProperIntersection(v1, v2, b1, b2)) {
      Point2 intersectionP =
          GetLineIntersection(v1, v2 - v1, b1, b2 - b1);
      intersectionList.insert(intersectionP);
    } else {
      if (b1 == v1 || b1 == v2) {
        intersectionList.insert(b1);
      } else if (b2 == v1 || b2 == v2) {
        intersectionList.insert(b2);
      } else {
        if (isPointOnSegment(b1, v1, v2)) intersectionList.insert(b1);
        if (isPointOnSegment(b2, v1, v2)) intersectionList.insert(b2);
        if (isPointOnSegment(v1, b1, b2)) intersectionList.insert(v1);
        if (isPointOnSegment(v2, b1, b2)) intersectionList.insert(v2);
      }
    }
  }
}

// ---------------------------------------------------------------------------
// Loc conversions
// ---------------------------------------------------------------------------
bool is_vti_format(int mt) {
  return mt == ELASTIC_VTI_PREM || mt == ELASTIC_VTI_THOMSEN ||
         mt == ELASTIC_VTI_CIJ;
}

bool is_direct_tti_format(int mt) {
  return mt == ELASTIC_TTI_THOMSEN || mt == ELASTIC_TTI_BOND ||
         mt == ELASTIC_ANISO_CIJ;
}

void store_iso_results(Medium& md, size_t indx, float lam, float mu,
                              float rho) {
  if (md.kind == MediumKind::ElasticAniso) {
    md.c13[indx] = lam;
    md.c55[indx] = mu;
    md.rho[indx] = rho;
  } else {
    md.lambda[indx] = lam;
    md.mu[indx] = mu;
    md.rho[indx] = rho;
  }
}

void convert_point_var_to_medium(Medium& md, size_t indx,
                                        const float* var, int media_type) {
  if (md.kind == MediumKind::AcousticIso) {
    float vp = var[1], rho = var[0];
    md.kappa[indx] = vp * vp * rho;
    md.rho[indx] = rho;
  } else if (md.kind == MediumKind::ElasticIso) {
    float vp = var[1], vs = var[2], rho = var[0];
    float mu = vs * vs * rho;
    float lam = vp * vp * rho - 2.0 * mu;
    md.lambda[indx] = lam;
    md.mu[indx] = mu;
    md.rho[indx] = rho;
  } else if (md.kind == MediumKind::ElasticVti ||
             (md.kind == MediumKind::ElasticAniso &&
              (media_type == ELASTIC_ISOTROPIC || is_vti_format(media_type)))) {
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
      md.rho[indx] = rho;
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
    md.rho[indx] = rho;
  }
}


} // namespace media_detail
} // namespace cgfd2d
