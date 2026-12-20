#include "medium.hpp"

#include <algorithm>
#include <cfloat>
#include <cmath>
#include <set>
#include <stdexcept>
#include <string>

namespace cgfd2d {

namespace {

inline bool isEqual(float a, float b) {
  return std::fabs(a - b) < FLT_EPSILON;
}

float LinearInterp(int n, const float* x, const float* v, float xq) {
  int i = static_cast<int>(std::lower_bound(x, x + n, xq) - x);
  if (i == n) {
    return v[n - 1];
  } else if (i == 0) {
    return v[i];
  } else {
    if (isEqual(xq, x[i])) {
      return v[i];
    } else {
      float vq = v[i - 1] + (v[i] - v[i - 1]) / (x[i] - x[i - 1]) *
                                 (xq - x[i - 1]);
      return vq;
    }
  }
}

float LinearInterpolation(const std::vector<float>& x, const float* v,
                          float xq) {
  int n = static_cast<int>(x.size());
  int i = static_cast<int>(
      std::lower_bound(x.begin(), x.end(), xq) - x.begin());
  if (i == n) {
    return v[n - 1];
  } else if (i == 0) {
    return v[i];
  } else {
    if (isEqual(xq, x[i])) {
      return v[i];
    } else {
      float vq = v[i - 1] + (v[i] - v[i - 1]) / (x[i] - x[i - 1]) *
                                 (xq - x[i - 1]);
      return vq;
    }
  }
}

int findLastGreaterEqualIndex(float value, const std::vector<float>& x) {
  if (value > x[0]) return -1;
  float dist = FLT_MAX, newDist;
  int indx = -1;
  int n = static_cast<int>(x.size());
  for (int i = 0; i < n; i++) {
    if (x[i] == -FLT_MAX) continue;
    newDist = x[i] - value;
    if (newDist < 0) break;
    if (newDist >= 0 && newDist <= dist) {
      dist = newDist;
      indx = i;
    }
  }
  return indx;
}

int findFirstGreaterEqualIndex(float value, const std::vector<float>& x) {
  float dist = FLT_MAX, newDist;
  int idx = -1;
  int n = static_cast<int>(x.size());
  for (int i = 0; i < n; i++) {
    if (x[i] == -FLT_MAX) continue;
    newDist = x[i] - value;
    if (newDist >= 0 && newDist <= dist) {
      if (newDist <= 1e-6) return i;
      dist = newDist;
      idx = i;
    }
  }
  return idx;
}

inline float fpow(float base, float expo) {
  return static_cast<float>(std::pow(base, expo));
}

// Evaluate elastic isotropic properties (rho, vp, vs) at point (ax, az)
// following AssignLayerMediaPara2Point + CalPointValue_layer.
int assign_layer_point(int ix, int iz, float ax, float az,
                       const LayerModel& lm, float var[3]) {
  int NI = lm.NI;
  int num_out_range = 0;
  int isPointOnInter = 0;

  std::vector<float> elevation;
  std::vector<int> internum4elev;
  elevation.reserve(NI);
  internum4elev.reserve(NI);
  for (int ni = 0; ni < NI; ni++) {
    const LayerInterface& itf = lm.interfaces[ni];
    int npoint = itf.npoint;
    float MINX = itf.xloc[0];
    float MAXX = itf.xloc[npoint - 1];
    if (ax < MINX || ax > MAXX) {
      num_out_range++;
    } else {
      float elev = LinearInterp(npoint, itf.xloc.data(),
                                itf.elevation.data(), ax);
      elevation.push_back(elev);
      internum4elev.push_back(ni);
    }
  }

  if (num_out_range == NI) {
    throw std::runtime_error(
        "Error: Grid(" + std::to_string(ix) + ", " + std::to_string(iz) +
        ")=(" + std::to_string(ax) + "," + std::to_string(az) +
        ") is out of every interface, please check the in_lay_file and give "
        "a larger interface range in x!");
  }

  int mi = findLastGreaterEqualIndex(az, elevation);
  if (mi > -1 && isEqual(az, elevation[mi])) isPointOnInter = 1;

  float dz = 0.0f;
  if (mi >= 0) dz = elevation[mi] - az;

  if (mi == -1) {
    mi = findLastGreaterEqualIndex(elevation[0], elevation);
    int k = internum4elev[mi];
    const LayerInterface& itf = lm.interfaces[k];
    int n = itf.npoint;
    var[0] = LinearInterp(n, itf.xloc.data(), itf.rho.data(), ax);
    var[1] = LinearInterp(n, itf.xloc.data(), itf.vp.data(), ax);
    var[2] = LinearInterp(n, itf.xloc.data(), itf.vs.data(), ax);
  } else {
    int k = internum4elev[mi];
    const LayerInterface& itf = lm.interfaces[k];
    int n = itf.npoint;
    float vp = LinearInterp(n, itf.xloc.data(), itf.vp.data(), ax);
    float vp_grad = LinearInterp(n, itf.xloc.data(), itf.vp_grad.data(), ax);
    float vp_pow = LinearInterp(n, itf.xloc.data(), itf.vp_pow.data(), ax);
    float vs = LinearInterp(n, itf.xloc.data(), itf.vs.data(), ax);
    float vs_grad = LinearInterp(n, itf.xloc.data(), itf.vs_grad.data(), ax);
    float vs_pow = LinearInterp(n, itf.xloc.data(), itf.vs_pow.data(), ax);
    float rho = LinearInterp(n, itf.xloc.data(), itf.rho.data(), ax);
    float rho_grad =
        LinearInterp(n, itf.xloc.data(), itf.rho_grad.data(), ax);
    float rho_pow = LinearInterp(n, itf.xloc.data(), itf.rho_pow.data(), ax);
    var[1] = vp + fpow(dz, vp_pow) * vp_grad;
    var[2] = vs + fpow(dz, vs_pow) * vs_grad;
    var[0] = rho + fpow(dz, rho_pow) * rho_grad;
    if (isEqual(dz, 0.0f)) {
      int fi = findFirstGreaterEqualIndex(az, elevation) - 1;
      if (fi >= 0) {
        k = internum4elev[fi];
        const LayerInterface& itf2 = lm.interfaces[k];
        n = itf2.npoint;
        vp = LinearInterp(n, itf2.xloc.data(), itf2.vp.data(), ax);
        vp_grad =
            LinearInterp(n, itf2.xloc.data(), itf2.vp_grad.data(), ax);
        vp_pow = LinearInterp(n, itf2.xloc.data(), itf2.vp_pow.data(), ax);
        vs = LinearInterp(n, itf2.xloc.data(), itf2.vs.data(), ax);
        vs_grad =
            LinearInterp(n, itf2.xloc.data(), itf2.vs_grad.data(), ax);
        vs_pow = LinearInterp(n, itf2.xloc.data(), itf2.vs_pow.data(), ax);
        rho = LinearInterp(n, itf2.xloc.data(), itf2.rho.data(), ax);
        rho_grad =
            LinearInterp(n, itf2.xloc.data(), itf2.rho_grad.data(), ax);
        rho_pow =
            LinearInterp(n, itf2.xloc.data(), itf2.rho_pow.data(), ax);
        dz = elevation[fi] - az;
        float vp_top = vp + fpow(dz, vp_pow) * vp_grad;
        float vs_top = vs + fpow(dz, vs_pow) * vs_grad;
        float rho_top = rho + fpow(dz, rho_pow) * rho_grad;
        var[0] = (var[0] + rho_top) / 2.0f;
        var[1] = (var[1] + vp_top) / 2.0f;
        var[2] = (var[2] + vs_top) / 2.0f;
      }
    }
  }
  return isPointOnInter;
}

} // namespace

Medium::Medium(const Grid& g)
    : nx(g.nx), nz(g.nz), siz_iz(g.siz_iz), siz_icmp(g.siz_icmp) {
  rho.assign(siz_icmp, 0.0f);
  lambda.assign(siz_icmp, 0.0f);
  mu.assign(siz_icmp, 0.0f);
}

void Medium::set_code_el_iso() {
  for (int k = 0; k < nz; k++) {
    for (int i = 0; i < nx; i++) {
      size_t iptr = static_cast<size_t>(i) +
                    static_cast<size_t>(k) * siz_iz;
      float Vp = 3000.0;
      float Vs = 2000.0;
      float rho_l = 1500.0f;
      float mu_l = Vs * Vs * rho_l;
      float lam_l = Vp * Vp * rho_l - 2.0 * mu_l;
      lambda[iptr] = lam_l;
      mu[iptr] = mu_l;
      rho[iptr] = rho_l;
    }
  }
}

void Medium::import_el_iso(const Grid& g, const float* rho_phys,
                           const float* lam_phys, const float* mu_phys) {
  auto copy_in = [&](std::vector<float>& dst, const float* src) {
    dst.assign(siz_icmp, 0.0f);
    for (int k = g.nk1; k <= g.nk2; k++) {
      for (int i = g.ni1; i <= g.ni2; i++) {
        size_t iptr = static_cast<size_t>(i) +
                      static_cast<size_t>(k) * siz_iz;
        size_t iptr1 = static_cast<size_t>(i - 3) +
                       static_cast<size_t>(g.ni) * static_cast<size_t>(k - 3);
        dst[iptr] = src[iptr1];
      }
    }
    g.geometric_symmetry(dst);
  };
  copy_in(rho, rho_phys);
  copy_in(lambda, lam_phys);
  copy_in(mu, mu_phys);
}

void Medium::set_layer_el_iso(const Grid& g, const LayerModel& lm) {
  for (int k = 0; k < nz; ++k) {
    for (int i = 0; i < nx; ++i) {
      size_t indx = static_cast<size_t>(i) +
                    static_cast<size_t>(k) * siz_iz;
      float ax = g.x2d[indx];
      float az = g.z2d[indx];
      float var[3] = {0.0f, 0.0f, 0.0f};
      assign_layer_point(i, k, ax, az, lm, var);
      float vp = var[1], vs = var[2], rho_l = var[0];
      float mu_l = vs * vs * rho_l;
      float lam_l = vp * vp * rho_l - 2.0 * mu_l;
      mu[indx] = mu_l;
      lambda[indx] = lam_l;
      rho[indx] = rho_l;
    }
  }
}

void Medium::set_grid_el_iso(const Grid& g, const GridModel& gm) {
  const int NL = gm.NL;
  const int NI = gm.NI;
  const int NX = gm.NX;
  const float MINX = gm.MINX;
  const float DX = gm.DX;
  const float MAXX = MINX + (NX - 1) * DX;

  std::vector<float> xvec(NX);
  for (int i = 0; i < NX; i++) xvec[i] = MINX + DX * static_cast<float>(i);

  std::set<int> layer_indx;
  int indx_cum = 0;
  for (int i = 0; i < NL - 1; i++) {
    indx_cum += gm.NGz[i];
    layer_indx.insert(indx_cum);
  }

  std::vector<float> elevation(NI, -FLT_MAX);
  for (int k = 0; k < nz; k++) {
    for (int i = 0; i < nx; i++) {
      size_t indx = static_cast<size_t>(i) +
                    static_cast<size_t>(k) * siz_iz;
      float ax = g.x2d[indx];
      float az = g.z2d[indx];

      if (ax < MINX || ax > MAXX) {
        throw std::runtime_error(
            "Error: Grid(" + std::to_string(i) + ", " + std::to_string(k) +
            ") = (" + std::to_string(ax) + ", " + std::to_string(az) +
            ") is out of the MEDIA GRID MESH area.");
      }

      for (int ni = 0; ni < NI; ni++) {
        elevation[ni] = LinearInterpolation(
            xvec, gm.elevation.data() + static_cast<size_t>(ni) * NX, ax);
      }

      int mi = findLastGreaterEqualIndex(az, elevation);

      float dis_r = 1.0 / 2.0;
      if (mi >= 0 && mi + 1 < NI) {
        float delev = elevation[mi + 1] - elevation[mi];
        if (std::fabs(delev) > 1e-6) {
          dis_r = (az - elevation[mi]) / (elevation[mi + 1] - elevation[mi]);
        }
      }

      float var[3] = {0.0f, 0.0f, 0.0f};
      if (mi == -1) {
        mi = findLastGreaterEqualIndex(elevation[0], elevation);
        const float* rrow =
            gm.rho.data() + static_cast<size_t>(mi) * NX;
        const float* vrow = gm.vp.data() + static_cast<size_t>(mi) * NX;
        const float* srow = gm.vs.data() + static_cast<size_t>(mi) * NX;
        var[0] = LinearInterpolation(xvec, rrow, ax);
        var[1] = LinearInterpolation(xvec, vrow, ax);
        var[2] = LinearInterpolation(xvec, srow, ax);
      } else if (mi == NI - 1) {
        const float* rrow =
            gm.rho.data() + static_cast<size_t>(mi) * NX;
        const float* vrow = gm.vp.data() + static_cast<size_t>(mi) * NX;
        const float* srow = gm.vs.data() + static_cast<size_t>(mi) * NX;
        var[0] = LinearInterpolation(xvec, rrow, ax);
        var[1] = LinearInterpolation(xvec, vrow, ax);
        var[2] = LinearInterpolation(xvec, srow, ax);
      } else {
        if (mi > 0 && isEqual(elevation[mi], az) &&
            layer_indx.count(mi)) {
          mi--;
          dis_r = 1.0 / 2.0;
        }
        const float* vp0_p =
            gm.vp.data() + static_cast<size_t>(mi) * NX;
        const float* vs0_p =
            gm.vs.data() + static_cast<size_t>(mi) * NX;
        const float* rho0_p =
            gm.rho.data() + static_cast<size_t>(mi) * NX;
        float vp0 = LinearInterpolation(xvec, vp0_p, ax);
        float vs0 = LinearInterpolation(xvec, vs0_p, ax);
        float rho0 = LinearInterpolation(xvec, rho0_p, ax);
        mi += 1;
        const float* vp1_p =
            gm.vp.data() + static_cast<size_t>(mi) * NX;
        const float* vs1_p =
            gm.vs.data() + static_cast<size_t>(mi) * NX;
        const float* rho1_p =
            gm.rho.data() + static_cast<size_t>(mi) * NX;
        float vp1 = LinearInterpolation(xvec, vp1_p, ax);
        float vs1 = LinearInterpolation(xvec, vs1_p, ax);
        float rho1 = LinearInterpolation(xvec, rho1_p, ax);
        var[1] = vp0 + (vp1 - vp0) * dis_r;
        var[2] = vs0 + (vs1 - vs0) * dis_r;
        var[0] = rho0 + (rho1 - rho0) * dis_r;
      }

      float vp = var[1], vs = var[2], rho_l = var[0];
      float mu_l = vs * vs * rho_l;
      float lam_l = vp * vp * rho_l - 2.0 * mu_l;
      mu[indx] = mu_l;
      lambda[indx] = lam_l;
      rho[indx] = rho_l;
    }
  }
}

namespace {
std::vector<float> export_medium_physical(const std::vector<float>& v, int nx,
                                          int nz, size_t siz_iz) {
  int ni = nx - 6;
  int nk = nz - 6;
  std::vector<float> out(static_cast<size_t>(ni) * static_cast<size_t>(nk));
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
} // namespace

std::vector<float> Medium::export_rho() const {
  return export_medium_physical(rho, nx, nz, siz_iz);
}
std::vector<float> Medium::export_lambda() const {
  return export_medium_physical(lambda, nx, nz, siz_iz);
}
std::vector<float> Medium::export_mu() const {
  return export_medium_physical(mu, nx, nz, siz_iz);
}

void Medium::rho_to_slow() {
  for (size_t iptr = 0; iptr < siz_icmp; iptr++) {
    if (rho[iptr] > 1e-10f) {
      rho[iptr] = static_cast<float>(1.0 / rho[iptr]);
    } else {
      rho[iptr] = 0.0f;
    }
  }
}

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
        std::fabs(static_cast<double>(num) / std::sqrt(static_cast<double>(den2))));
    if (L < 1e-6f) {
      fprintf(stderr, "ERROR: L=%g\n", L);
      fprintf(stderr, "   x0=%g,z0=%g,p1=[%g,%g],p2=[%g,%g]\n", x0, z0,
              p1[0], p1[1], p2[0], p2[1]);
      fprintf(stderr, "   A,B,C=%g,%g,%g\n", A, B, C);
    }
    return L;
  };

  for (int k = g.nk1; k <= g.nk2; k++) {
    for (int i = g.ni1; i <= g.ni2; i++) {
      size_t iptr = static_cast<size_t>(i) +
                    static_cast<size_t>(k) * g.siz_iz;

      Vp = static_cast<float>(std::sqrt(
          (lambda[iptr] + 2.0 * mu[iptr]) / rho[iptr]));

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
