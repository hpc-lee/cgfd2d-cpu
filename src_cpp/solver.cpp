#include "cgfd2d/solver.hpp"

#include <cmath>
#include <cstdio>
#include <stdexcept>

namespace cgfd2d {

namespace {

inline float fd_shift(const float* var, long iptr, int len,
                      const int* shift, const float* coef) {
  float deriv = coef[0] * var[iptr + shift[0]];
  for (int n = 1; n < len; n++) {
    deriv += coef[n] * var[iptr + shift[n]];
  }
  return deriv;
}

inline float fd_noshift(const float* var, int len, const float* coef) {
  float deriv = coef[0] * var[0];
  for (int n = 1; n < len; n++) {
    deriv += coef[n] * var[n];
  }
  return deriv;
}

inline float fd_macdrp_ptr(const float* var_ptr, const int* shift,
                           const float* coef) {
  return coef[0] * var_ptr[shift[0]] + coef[1] * var_ptr[shift[1]] +
         coef[2] * var_ptr[shift[2]] + coef[3] * var_ptr[shift[3]] +
         coef[4] * var_ptr[shift[4]];
}

struct RunContext {
  Grid& gd;
  Medium& md;
  Source& src;
  Boundary bdry;
  const FdScheme& fd;
  const SimulationParams& par;
  float dt;
  int nt_total;
  float t0;
  float* w_pre;
  float* w_tmp;
  float* w_rhs;
  float* w_end;
  int ncmp;
  size_t siz_icmp;
  size_t siz_ilevel;
  const float* lam;
  const float* mu;
  const float* slw;
  const float* kappa;
  const float* c11;
  const float* c13;
  const float* c15;
  const float* c33;
  const float* c35;
  const float* c55;
  const float* Qs;
  const float* jac;
  const float* xi_x;
  const float* xi_z;
  const float* zt_x;
  const float* zt_z;

  RunContext(Grid& g, Medium& m, Source& s, const FdScheme& f,
             const SimulationParams& p, Boundary&& b, float* pre, float* tmp,
             float* rhs, float* end, int ncmp_)
      : gd(g),
        md(m),
        src(s),
        bdry(std::move(b)),
        fd(f),
        par(p),
        dt(p.dt),
        nt_total(p.nt_total),
        t0(p.t0),
        w_pre(pre),
        w_tmp(tmp),
        w_rhs(rhs),
        w_end(end),
        ncmp(ncmp_),
        siz_icmp(g.siz_icmp),
        siz_ilevel(static_cast<size_t>(ncmp_) * g.siz_icmp),
        lam(m.lambda.empty() ? nullptr : m.lambda.data()),
        mu(m.mu.empty() ? nullptr : m.mu.data()),
        slw(m.rho.data()),
        kappa(m.kappa.empty() ? nullptr : m.kappa.data()),
        c11(m.c11.empty() ? nullptr : m.c11.data()),
        c13(m.c13.empty() ? nullptr : m.c13.data()),
        c15(m.c15.empty() ? nullptr : m.c15.data()),
        c33(m.c33.empty() ? nullptr : m.c33.data()),
        c35(m.c35.empty() ? nullptr : m.c35.data()),
        c55(m.c55.empty() ? nullptr : m.c55.data()),
        Qs(m.Qs.empty() ? nullptr : m.Qs.data()),
        jac(g.jac.data()),
        xi_x(g.xi_x.data()),
        xi_z(g.xi_z.data()),
        zt_x(g.zeta_x.data()),
        zt_z(g.zeta_z.data()) {}

  void rhs_timg_z2(float* Txx, float* Tzz, float* Txz, float* hVx,
                   float* hVz, const FdOp& fdx_inn, const FdOp& fdz_inn);
  void rhs_ac_timg_z2(float* P);
  void rhs_vlow_z2(float* Vx, float* Vz, float* hTxx, float* hTzz,
                   float* hTxz, const FdOp& fdx_inn, const FdOp* fdz_ops);
  void rhs_vlow_z2_vti(float* Vx, float* Vz, float* hTxx, float* hTzz,
                       float* hTxz, const FdOp& fdx_inn,
                       const FdOp* fdz_ops);
  void rhs_vlow_z2_aniso(float* Vx, float* Vz, float* hTxx, float* hTzz,
                         float* hTxz, const FdOp& fdx_inn,
                         const FdOp* fdz_ops);
  void rhs_vlow_z2_ac(float* Vx, float* Vz, float* hP, const FdOp& fdx_inn,
                      const FdOp* fdz_ops);
  void rhs_cfspml(float* Vx, float* Vz, float* Txx, float* Tzz, float* Txz,
                  float* hVx, float* hVz, float* hTxx, float* hTzz,
                  float* hTxz, const FdOp& fdx_inn, const FdOp& fdz_inn,
                  int istage);
  void rhs_cfspml_vti(float* Vx, float* Vz, float* Txx, float* Tzz,
                      float* Txz, float* hVx, float* hVz, float* hTxx,
                      float* hTzz, float* hTxz, const FdOp& fdx_inn,
                      const FdOp& fdz_inn, int istage);
  void rhs_cfspml_aniso(float* Vx, float* Vz, float* Txx, float* Tzz,
                        float* Txz, float* hVx, float* hVz, float* hTxx,
                        float* hTzz, float* hTxz, const FdOp& fdx_inn,
                        const FdOp& fdz_inn, int istage);
  void rhs_cfspml_ac(float* Vx, float* Vz, float* P, float* hVx, float* hVz,
                     float* hP, const FdOp& fdx_inn, const FdOp& fdz_inn,
                     int istage);
  void rhs_source(float* hVx, float* hVz, float* hTxx, float* hTzz,
                  float* hTxz);
  void rhs_source_ac(float* hVx, float* hVz, float* hP);
  void rhs_vis_atten(float* w_cur, float* hTxx, float* hTzz, float* hTxz);
  void onestage(float* w_cur, const FdOp& fdx_inn, const FdOp* fdz_ops,
                int istage);
  void zero_edge(float* w4d);
};

void RunContext::rhs_timg_z2(float* Txx, float* Tzz, float* Txz, float* hVx,
                             float* hVz, const FdOp& fdx_inn,
                             const FdOp& fdz_inn) {
  const Grid& g = gd;
  const int ni1 = g.ni1, ni2 = g.ni2, nk2 = g.nk2;
  const size_t siz_iz = g.siz_iz;
  const int fdx_len = fdx_inn.total_len;
  const int fdz_len = fdz_inn.total_len;
  const int* fdx_indx = fdx_inn.indx.data();
  const int* fdz_indx = fdz_inn.indx.data();
  const float* lfdx_coef = fdx_inn.coef.data();
  const float* lfdz_coef = fdz_inn.coef.data();

  float vecxi[5];
  float veczt[5];

  int k_min = nk2 - fdz_indx[fdz_len - 1];

  for (int k = k_min; k <= nk2; k++) {
    int n_free = nk2 - k - fdz_indx[0];
    size_t iptr_k = static_cast<size_t>(k) * siz_iz;
    size_t iptr = iptr_k + static_cast<size_t>(ni1);
    for (int i = ni1; i <= ni2; i++) {
      float slwjac = slw[iptr] / jac[iptr];

      // hVx
      for (int n = 0; n < fdx_len; n++) {
        size_t iptr4vec =
            static_cast<size_t>(static_cast<long>(iptr) + fdx_indx[n]);
        vecxi[n] = jac[iptr4vec] * (xi_x[iptr4vec] * Txx[iptr4vec] +
                                    xi_z[iptr4vec] * Txz[iptr4vec]);
      }
      for (int n = 0; n < n_free; n++) {
        size_t iptr4vec = static_cast<size_t>(
            static_cast<long>(iptr) +
            static_cast<long>(fdz_indx[n]) * static_cast<long>(siz_iz));
        veczt[n] = jac[iptr4vec] * (zt_x[iptr4vec] * Txx[iptr4vec] +
                                    zt_z[iptr4vec] * Txz[iptr4vec]);
      }
      veczt[n_free] = 0.0f;
      for (int n = n_free + 1; n < fdz_len; n++) {
        int n_img = fdz_indx[n] - 2 * (n - n_free);
        size_t iptr4vec = static_cast<size_t>(
            static_cast<long>(iptr) +
            static_cast<long>(n_img) * static_cast<long>(siz_iz));
        veczt[n] = -jac[iptr4vec] * (zt_x[iptr4vec] * Txx[iptr4vec] +
                                     zt_z[iptr4vec] * Txz[iptr4vec]);
      }
      float DxTx = fd_noshift(vecxi, fdx_len, lfdx_coef);
      float DzTz = fd_noshift(veczt, fdz_len, lfdz_coef);
      hVx[iptr] = (DxTx + DzTz) * slwjac;

      // hVz
      for (int n = 0; n < fdx_len; n++) {
        size_t iptr4vec =
            static_cast<size_t>(static_cast<long>(iptr) + fdx_indx[n]);
        vecxi[n] = jac[iptr4vec] * (xi_x[iptr4vec] * Txz[iptr4vec] +
                                    xi_z[iptr4vec] * Tzz[iptr4vec]);
      }
      for (int n = 0; n < n_free; n++) {
        size_t iptr4vec = static_cast<size_t>(
            static_cast<long>(iptr) +
            static_cast<long>(fdz_indx[n]) * static_cast<long>(siz_iz));
        veczt[n] = jac[iptr4vec] * (zt_x[iptr4vec] * Txz[iptr4vec] +
                                    zt_z[iptr4vec] * Tzz[iptr4vec]);
      }
      veczt[n_free] = 0.0f;
      for (int n = n_free + 1; n < fdz_len; n++) {
        int n_img = fdz_indx[n] - 2 * (n - n_free);
        size_t iptr4vec = static_cast<size_t>(
            static_cast<long>(iptr) +
            static_cast<long>(n_img) * static_cast<long>(siz_iz));
        veczt[n] = -jac[iptr4vec] * (zt_x[iptr4vec] * Txz[iptr4vec] +
                                     zt_z[iptr4vec] * Tzz[iptr4vec]);
      }
      DxTx = fd_noshift(vecxi, fdx_len, lfdx_coef);
      DzTz = fd_noshift(veczt, fdz_len, lfdz_coef);
      hVz[iptr] = (DxTx + DzTz) * slwjac;

      iptr += 1;
    }
  }
}

void RunContext::rhs_ac_timg_z2(float* P) {
  const Grid& g = gd;
  const int ni1 = g.ni1, ni2 = g.ni2, nk2 = g.nk2;
  const size_t siz_iz = g.siz_iz;
  size_t iptr = static_cast<size_t>(nk2) * siz_iz + static_cast<size_t>(ni1);
  for (int i = ni1; i <= ni2; i++) {
    P[iptr] = 0.0f;
    iptr += 1;
  }
  for (int k = nk2 + 1; k < g.nz; k++) {
    int k_phy = nk2 - (k - nk2);
    for (int i = ni1; i <= ni2; i++) {
      size_t iptr_gho = static_cast<size_t>(i) +
                        static_cast<size_t>(k) * siz_iz;
      size_t iptr_phy = static_cast<size_t>(i) +
                        static_cast<size_t>(k_phy) * siz_iz;
      P[iptr_gho] = -P[iptr_phy];
    }
  }
}

void RunContext::rhs_vlow_z2(float* Vx, float* Vz, float* hTxx, float* hTzz,
                             float* hTxz, const FdOp& fdx_inn,
                             const FdOp* fdz_ops) {
  const Grid& g = gd;
  const int ni1 = g.ni1, ni2 = g.ni2, nk2 = g.nk2;
  const size_t siz_iz = g.siz_iz;
  const int fdx_len = fdx_inn.total_len;
  int lfdx_shift[5];
  float lfdx_coef[5];
  for (int n = 0; n < fdx_len; n++) {
    lfdx_shift[n] = fdx_inn.indx[n];
    lfdx_coef[n] = fdx_inn.coef[n];
  }
  const float* vecVx2Vz = bdry.vecVx2Vz.data();

  for (int n = 0; n < fd.num_of_fdz_op - 1; n++) {
    int k = nk2 - n;
    int lfdz_len = fdz_ops[n].total_len;
    int lfdz_shift[5];
    float lfdz_coef[5];
    for (int n_fd = 0; n_fd < lfdz_len; n_fd++) {
      lfdz_shift[n_fd] = static_cast<int>(
          static_cast<long>(fdz_ops[n].indx[n_fd]) *
          static_cast<long>(siz_iz));
      lfdz_coef[n_fd] = fdz_ops[n].coef[n_fd];
    }
    size_t iptr_k = static_cast<size_t>(k) * siz_iz;
    size_t iptr = iptr_k + static_cast<size_t>(ni1);
    for (int i = ni1; i <= ni2; i++) {
      float xix = xi_x[iptr];
      float xiz = xi_z[iptr];
      float ztx = zt_x[iptr];
      float ztz = zt_z[iptr];
      float lam_l = lam[iptr];
      float mu_l = mu[iptr];
      float slw_l = slw[iptr];
      float lam2mu = lam_l + 2.0f * mu_l;

      float DxVx = fd_shift(Vx, static_cast<long>(iptr), fdx_len, lfdx_shift,
                            lfdx_coef);
      float DxVz = fd_shift(Vz, static_cast<long>(iptr), fdx_len, lfdx_shift,
                            lfdx_coef);
      float DzVx, DzVz;
      if (k == nk2) {
        size_t ij = static_cast<size_t>(i) * 4;
        DzVx = vecVx2Vz[ij + 2 * 0 + 0] * DxVx +
               vecVx2Vz[ij + 2 * 0 + 1] * DxVz;
        DzVz = vecVx2Vz[ij + 2 * 1 + 0] * DxVx +
               vecVx2Vz[ij + 2 * 1 + 1] * DxVz;
      } else {
        DzVx = fd_shift(Vx, static_cast<long>(iptr), lfdz_len, lfdz_shift,
                        lfdz_coef);
        DzVz = fd_shift(Vz, static_cast<long>(iptr), lfdz_len, lfdz_shift,
                        lfdz_coef);
      }
      (void)slw_l;

      hTxx[iptr] = lam2mu * (xix * DxVx + ztx * DzVx) +
                   lam_l * (xiz * DxVz + ztz * DzVz);
      hTzz[iptr] = lam2mu * (xiz * DxVz + ztz * DzVz) +
                   lam_l * (xix * DxVx + ztx * DzVx);
      hTxz[iptr] = mu_l * (xiz * DxVx + xix * DxVz + ztz * DzVx +
                           ztx * DzVz);
      iptr += 1;
    }
  }
}

void RunContext::rhs_vlow_z2_vti(float* Vx, float* Vz, float* hTxx,
                                 float* hTzz, float* hTxz,
                                 const FdOp& fdx_inn, const FdOp* fdz_ops) {
  const Grid& g = gd;
  const int ni1 = g.ni1, ni2 = g.ni2, nk2 = g.nk2;
  const size_t siz_iz = g.siz_iz;
  const int fdx_len = fdx_inn.total_len;
  int lfdx_shift[5];
  float lfdx_coef[5];
  for (int n = 0; n < fdx_len; n++) {
    lfdx_shift[n] = fdx_inn.indx[n];
    lfdx_coef[n] = fdx_inn.coef[n];
  }
  const float* vecVx2Vz = bdry.vecVx2Vz.data();

  for (int n = 0; n < fd.num_of_fdz_op - 1; n++) {
    int k = nk2 - n;
    int lfdz_len = fdz_ops[n].total_len;
    int lfdz_shift[5];
    float lfdz_coef[5];
    for (int n_fd = 0; n_fd < lfdz_len; n_fd++) {
      lfdz_shift[n_fd] = static_cast<int>(
          static_cast<long>(fdz_ops[n].indx[n_fd]) *
          static_cast<long>(siz_iz));
      lfdz_coef[n_fd] = fdz_ops[n].coef[n_fd];
    }
    size_t iptr_k = static_cast<size_t>(k) * siz_iz;
    size_t iptr = iptr_k + static_cast<size_t>(ni1);
    for (int i = ni1; i <= ni2; i++) {
      float xix = xi_x[iptr];
      float xiz = xi_z[iptr];
      float ztx = zt_x[iptr];
      float ztz = zt_z[iptr];
      float c11_l = c11[iptr];
      float c13_l = c13[iptr];
      float c33_l = c33[iptr];
      float c55_l = c55[iptr];

      float DxVx = fd_shift(Vx, static_cast<long>(iptr), fdx_len, lfdx_shift,
                            lfdx_coef);
      float DxVz = fd_shift(Vz, static_cast<long>(iptr), fdx_len, lfdx_shift,
                            lfdx_coef);
      float DzVx, DzVz;
      if (k == nk2) {
        size_t ij = static_cast<size_t>(i) * 4;
        DzVx = vecVx2Vz[ij + 2 * 0 + 0] * DxVx +
               vecVx2Vz[ij + 2 * 0 + 1] * DxVz;
        DzVz = vecVx2Vz[ij + 2 * 1 + 0] * DxVx +
               vecVx2Vz[ij + 2 * 1 + 1] * DxVz;
      } else {
        DzVx = fd_shift(Vx, static_cast<long>(iptr), lfdz_len, lfdz_shift,
                        lfdz_coef);
        DzVz = fd_shift(Vz, static_cast<long>(iptr), lfdz_len, lfdz_shift,
                        lfdz_coef);
      }

      hTxx[iptr] = (c11_l * xix) * DxVx + (c13_l * xiz) * DxVz +
                   (c11_l * ztx) * DzVx + (c13_l * ztz) * DzVz;
      hTzz[iptr] = (c13_l * xix) * DxVx + (c33_l * xiz) * DxVz +
                   (c13_l * ztx) * DzVx + (c33_l * ztz) * DzVz;
      hTxz[iptr] = (c55_l * xiz) * DxVx + (c55_l * xix) * DxVz +
                   (c55_l * ztz) * DzVx + (c55_l * ztx) * DzVz;
      iptr += 1;
    }
  }
}

void RunContext::rhs_vlow_z2_aniso(float* Vx, float* Vz, float* hTxx,
                                   float* hTzz, float* hTxz,
                                   const FdOp& fdx_inn,
                                   const FdOp* fdz_ops) {
  const Grid& g = gd;
  const int ni1 = g.ni1, ni2 = g.ni2, nk2 = g.nk2;
  const size_t siz_iz = g.siz_iz;
  const int fdx_len = fdx_inn.total_len;
  int lfdx_shift[5];
  float lfdx_coef[5];
  for (int n = 0; n < fdx_len; n++) {
    lfdx_shift[n] = fdx_inn.indx[n];
    lfdx_coef[n] = fdx_inn.coef[n];
  }
  const float* vecVx2Vz = bdry.vecVx2Vz.data();

  for (int n = 0; n < fd.num_of_fdz_op - 1; n++) {
    int k = nk2 - n;
    int lfdz_len = fdz_ops[n].total_len;
    int lfdz_shift[5];
    float lfdz_coef[5];
    for (int n_fd = 0; n_fd < lfdz_len; n_fd++) {
      lfdz_shift[n_fd] = static_cast<int>(
          static_cast<long>(fdz_ops[n].indx[n_fd]) *
          static_cast<long>(siz_iz));
      lfdz_coef[n_fd] = fdz_ops[n].coef[n_fd];
    }
    size_t iptr_k = static_cast<size_t>(k) * siz_iz;
    size_t iptr = iptr_k + static_cast<size_t>(ni1);
    for (int i = ni1; i <= ni2; i++) {
      float xix = xi_x[iptr];
      float xiz = xi_z[iptr];
      float ztx = zt_x[iptr];
      float ztz = zt_z[iptr];
      float c11_l = c11[iptr];
      float c13_l = c13[iptr];
      float c15_l = c15[iptr];
      float c33_l = c33[iptr];
      float c35_l = c35[iptr];
      float c55_l = c55[iptr];

      float DxVx = fd_shift(Vx, static_cast<long>(iptr), fdx_len, lfdx_shift,
                            lfdx_coef);
      float DxVz = fd_shift(Vz, static_cast<long>(iptr), fdx_len, lfdx_shift,
                            lfdx_coef);
      float DzVx, DzVz;
      if (k == nk2) {
        size_t ij = static_cast<size_t>(i) * 4;
        DzVx = vecVx2Vz[ij + 2 * 0 + 0] * DxVx +
               vecVx2Vz[ij + 2 * 0 + 1] * DxVz;
        DzVz = vecVx2Vz[ij + 2 * 1 + 0] * DxVx +
               vecVx2Vz[ij + 2 * 1 + 1] * DxVz;
      } else {
        DzVx = fd_shift(Vx, static_cast<long>(iptr), lfdz_len, lfdz_shift,
                        lfdz_coef);
        DzVz = fd_shift(Vz, static_cast<long>(iptr), lfdz_len, lfdz_shift,
                        lfdz_coef);
      }

      hTxx[iptr] = (c11_l * xix + c15_l * xiz) * DxVx +
                   (c15_l * xix + c13_l * xiz) * DxVz +
                   (c11_l * ztx + c15_l * ztz) * DzVx +
                   (c15_l * ztx + c13_l * ztz) * DzVz;
      hTzz[iptr] = (c13_l * xix + c35_l * xiz) * DxVx +
                   (c35_l * xix + c33_l * xiz) * DxVz +
                   (c13_l * ztx + c35_l * ztz) * DzVx +
                   (c35_l * ztx + c33_l * ztz) * DzVz;
      hTxz[iptr] = (c15_l * xix + c55_l * xiz) * DxVx +
                   (c55_l * xix + c35_l * xiz) * DxVz +
                   (c15_l * ztx + c55_l * ztz) * DzVx +
                   (c55_l * ztx + c35_l * ztz) * DzVz;
      iptr += 1;
    }
  }
}

void RunContext::rhs_vlow_z2_ac(float* Vx, float* Vz, float* hP,
                                const FdOp& fdx_inn, const FdOp* fdz_ops) {
  const Grid& g = gd;
  const int ni1 = g.ni1, ni2 = g.ni2, nk2 = g.nk2;
  const size_t siz_iz = g.siz_iz;
  const int fdx_len = fdx_inn.total_len;
  int lfdx_shift[5];
  float lfdx_coef[5];
  for (int i = 0; i < fdx_len; i++) {
    lfdx_coef[i] = fdx_inn.coef[i];
    lfdx_shift[i] = fdx_inn.indx[i];
  }
  for (int n = 0; n < fd.num_of_fdz_op - 1; n++) {
    int k = nk2 - n;
    int lfdz_len = fdz_ops[n].total_len;
    int lfdz_shift[5];
    float lfdz_coef[5];
    for (int n_fd = 0; n_fd < lfdz_len; n_fd++) {
      lfdz_shift[n_fd] = static_cast<int>(
          static_cast<long>(fdz_ops[n].indx[n_fd]) *
          static_cast<long>(siz_iz));
      lfdz_coef[n_fd] = fdz_ops[n].coef[n_fd];
    }
    size_t iptr_k = static_cast<size_t>(k) * siz_iz;
    size_t iptr = iptr_k + static_cast<size_t>(ni1);
    for (int i = ni1; i <= ni2; i++) {
      float xix = xi_x[iptr];
      float xiz = xi_z[iptr];
      float ztx = zt_x[iptr];
      float ztz = zt_z[iptr];
      float kappa_l = kappa[iptr];

      float DxVx = fd_shift(Vx, static_cast<long>(iptr), fdx_len, lfdx_shift,
                            lfdx_coef);
      float DxVz = fd_shift(Vz, static_cast<long>(iptr), fdx_len, lfdx_shift,
                            lfdx_coef);
      if (k == nk2) {
        hP[iptr] = 0.0f;
      } else {
        float DzVx = fd_shift(Vx, static_cast<long>(iptr), lfdz_len,
                              lfdz_shift, lfdz_coef);
        float DzVz = fd_shift(Vz, static_cast<long>(iptr), lfdz_len,
                              lfdz_shift, lfdz_coef);
        hP[iptr] = -kappa_l * (xix * DxVx + ztx * DzVx + xiz * DxVz +
                               ztz * DzVz);
      }
      iptr += 1;
    }
  }
}

void RunContext::rhs_cfspml(float* Vx, float* Vz, float* Txx, float* Tzz,
                            float* Txz, float* hVx, float* hVz, float* hTxx,
                            float* hTzz, float* hTxz, const FdOp& fdx_inn,
                            const FdOp& fdz_inn, int istage) {
  const Grid& g = gd;
  const size_t siz_iz = g.siz_iz;
  const int fdx_len = fdx_inn.total_len;
  const int fdz_len = fdz_inn.total_len;
  int lfdx_shift[5], lfdz_shift[5];
  float lfdx_coef[5], lfdz_coef[5];
  for (int n = 0; n < fdx_len; n++) {
    lfdx_shift[n] = fdx_inn.indx[n];
    lfdx_coef[n] = fdx_inn.coef[n];
  }
  for (int n = 0; n < fdz_len; n++) {
    lfdz_shift[n] = static_cast<int>(
        static_cast<long>(fdz_inn.indx[n]) * static_cast<long>(siz_iz));
    lfdz_coef[n] = fdz_inn.coef[n];
  }
  const float* vecVx2Vz = bdry.vecVx2Vz.data();

  for (int idim = 0; idim < 2; idim++) {
    for (int iside = 0; iside < 2; iside++) {
      if (bdry.is_sides_pml[idim][iside] == 0) continue;
      PmlSide& ps = bdry.pml[idim][iside];
      int abs_ni1 = ps.ni1, abs_ni2 = ps.ni2;
      int abs_nk1 = ps.nk1, abs_nk2 = ps.nk2;
      const float* ptr_coef_A = ps.A.data();
      const float* ptr_coef_B = ps.B.data();
      const float* ptr_coef_D = ps.D.data();

      int cur_lvl = (istage == 0) ? ps.pre_lvl : 1;
      const int rhs_lvl = 2;
      float* abs_vars_cur = ps.aux_level(cur_lvl);
      float* abs_vars_rhs = ps.aux_level(rhs_lvl);

      float* pml_Vx = abs_vars_cur + ps.aux_pos[0];
      float* pml_Vz = abs_vars_cur + ps.aux_pos[1];
      float* pml_Txx = abs_vars_cur + ps.aux_pos[2];
      float* pml_Tzz = abs_vars_cur + ps.aux_pos[3];
      float* pml_Txz = abs_vars_cur + ps.aux_pos[4];
      float* pml_hVx = abs_vars_rhs + ps.aux_pos[0];
      float* pml_hVz = abs_vars_rhs + ps.aux_pos[1];
      float* pml_hTxx = abs_vars_rhs + ps.aux_pos[2];
      float* pml_hTzz = abs_vars_rhs + ps.aux_pos[3];
      float* pml_hTxz = abs_vars_rhs + ps.aux_pos[4];

      if (idim == 0) {
        long iptr_a = 0;
        for (int k = abs_nk1; k <= abs_nk2; k++) {
          size_t iptr_k = static_cast<size_t>(k) * siz_iz;
          size_t iptr = iptr_k + static_cast<size_t>(abs_ni1);
          for (int i = abs_ni1; i <= abs_ni2; i++) {
            int abs_i = i - abs_ni1;
            float coef_D = ptr_coef_D[abs_i];
            float coef_A = ptr_coef_A[abs_i];
            float coef_B = ptr_coef_B[abs_i];
            float coef_B_minus_1 = coef_B - 1.0;

            float xix = xi_x[iptr];
            float xiz = xi_z[iptr];
            float lam_l = lam[iptr];
            float mu_l = mu[iptr];
            float slw_l = slw[iptr];
            float lam2mu = lam_l + 2.0f * mu_l;

            float DxVx = fd_shift(Vx, static_cast<long>(iptr), fdx_len,
                                  lfdx_shift, lfdx_coef);
            float DxVz = fd_shift(Vz, static_cast<long>(iptr), fdx_len,
                                  lfdx_shift, lfdx_coef);
            float DxTxx = fd_shift(Txx, static_cast<long>(iptr), fdx_len,
                                   lfdx_shift, lfdx_coef);
            float DxTzz = fd_shift(Tzz, static_cast<long>(iptr), fdx_len,
                                   lfdx_shift, lfdx_coef);
            float DxTxz = fd_shift(Txz, static_cast<long>(iptr), fdx_len,
                                   lfdx_shift, lfdx_coef);

            float hVx_rhs = slw_l * (xix * DxTxx + xiz * DxTxz);
            float hVz_rhs = slw_l * (xix * DxTxz + xiz * DxTzz);
            float hTxx_rhs = lam2mu * xix * DxVx + lam_l * xiz * DxVz;
            float hTzz_rhs = lam_l * xix * DxVx + lam2mu * xiz * DxVz;
            float hTxz_rhs = mu_l * (xiz * DxVx + xix * DxVz);

            hVx[iptr] += coef_B_minus_1 * hVx_rhs - coef_B * pml_Vx[iptr_a];
            hVz[iptr] += coef_B_minus_1 * hVz_rhs - coef_B * pml_Vz[iptr_a];
            hTxx[iptr] +=
                coef_B_minus_1 * hTxx_rhs - coef_B * pml_Txx[iptr_a];
            hTzz[iptr] +=
                coef_B_minus_1 * hTzz_rhs - coef_B * pml_Tzz[iptr_a];
            hTxz[iptr] +=
                coef_B_minus_1 * hTxz_rhs - coef_B * pml_Txz[iptr_a];

            pml_hVx[iptr_a] = coef_D * hVx_rhs - coef_A * pml_Vx[iptr_a];
            pml_hVz[iptr_a] = coef_D * hVz_rhs - coef_A * pml_Vz[iptr_a];
            pml_hTxx[iptr_a] = coef_D * hTxx_rhs - coef_A * pml_Txx[iptr_a];
            pml_hTzz[iptr_a] = coef_D * hTzz_rhs - coef_A * pml_Tzz[iptr_a];
            pml_hTxz[iptr_a] = coef_D * hTxz_rhs - coef_A * pml_Txz[iptr_a];

            if (bdry.is_sides_free[1][1] == 1 && k == g.nk2) {
              size_t ij = static_cast<size_t>(i) * 4;
              float Dx_DzVx = vecVx2Vz[ij + 2 * 0 + 0] * DxVx +
                              vecVx2Vz[ij + 2 * 0 + 1] * DxVz;
              float Dx_DzVz = vecVx2Vz[ij + 2 * 1 + 0] * DxVx +
                              vecVx2Vz[ij + 2 * 1 + 1] * DxVz;
              float ztx = zt_x[iptr];
              float ztz = zt_z[iptr];

              hTxx_rhs =
                  lam2mu * (ztx * Dx_DzVx) + lam_l * (ztz * Dx_DzVz);
              hTzz_rhs =
                  lam2mu * (ztz * Dx_DzVz) + lam_l * (ztx * Dx_DzVx);
              hTxz_rhs = mu_l * (ztz * Dx_DzVx + ztx * Dx_DzVz);

              hTxx[iptr] += (coef_B - 1.0) * hTxx_rhs;
              hTzz[iptr] += (coef_B - 1.0) * hTzz_rhs;
              hTxz[iptr] += (coef_B - 1.0) * hTxz_rhs;

              pml_hTxx[iptr_a] += coef_D * hTxx_rhs;
              pml_hTzz[iptr_a] += coef_D * hTzz_rhs;
              pml_hTxz[iptr_a] += coef_D * hTxz_rhs;
            }

            iptr += 1;
            iptr_a += 1;
          }
        }
      } else {
        long iptr_a = 0;
        for (int k = abs_nk1; k <= abs_nk2; k++) {
          size_t iptr_k = static_cast<size_t>(k) * siz_iz;
          int abs_k = k - abs_nk1;
          float coef_D = ptr_coef_D[abs_k];
          float coef_A = ptr_coef_A[abs_k];
          float coef_B = ptr_coef_B[abs_k];
          float coef_B_minus_1 = coef_B - 1.0;

          size_t iptr = iptr_k + static_cast<size_t>(abs_ni1);
          for (int i = abs_ni1; i <= abs_ni2; i++) {
            float ztx = zt_x[iptr];
            float ztz = zt_z[iptr];
            float lam_l = lam[iptr];
            float mu_l = mu[iptr];
            float slw_l = slw[iptr];
            float lam2mu = lam_l + 2.0f * mu_l;

            float DzVx = fd_shift(Vx, static_cast<long>(iptr), fdz_len,
                                  lfdz_shift, lfdz_coef);
            float DzVz = fd_shift(Vz, static_cast<long>(iptr), fdz_len,
                                  lfdz_shift, lfdz_coef);
            float DzTxx = fd_shift(Txx, static_cast<long>(iptr), fdz_len,
                                   lfdz_shift, lfdz_coef);
            float DzTzz = fd_shift(Tzz, static_cast<long>(iptr), fdz_len,
                                   lfdz_shift, lfdz_coef);
            float DzTxz = fd_shift(Txz, static_cast<long>(iptr), fdz_len,
                                   lfdz_shift, lfdz_coef);

            float hVx_rhs = slw_l * (ztx * DzTxx + ztz * DzTxz);
            float hVz_rhs = slw_l * (ztx * DzTxz + ztz * DzTzz);
            float hTxx_rhs = lam2mu * ztx * DzVx + lam_l * ztz * DzVz;
            float hTzz_rhs = lam_l * ztx * DzVx + lam2mu * ztz * DzVz;
            float hTxz_rhs = mu_l * (ztz * DzVx + ztx * DzVz);

            hVx[iptr] += coef_B_minus_1 * hVx_rhs - coef_B * pml_Vx[iptr_a];
            hVz[iptr] += coef_B_minus_1 * hVz_rhs - coef_B * pml_Vz[iptr_a];
            hTxx[iptr] +=
                coef_B_minus_1 * hTxx_rhs - coef_B * pml_Txx[iptr_a];
            hTzz[iptr] +=
                coef_B_minus_1 * hTzz_rhs - coef_B * pml_Tzz[iptr_a];
            hTxz[iptr] +=
                coef_B_minus_1 * hTxz_rhs - coef_B * pml_Txz[iptr_a];

            pml_hVx[iptr_a] = coef_D * hVx_rhs - coef_A * pml_Vx[iptr_a];
            pml_hVz[iptr_a] = coef_D * hVz_rhs - coef_A * pml_Vz[iptr_a];
            pml_hTxx[iptr_a] = coef_D * hTxx_rhs - coef_A * pml_Txx[iptr_a];
            pml_hTzz[iptr_a] = coef_D * hTzz_rhs - coef_A * pml_Tzz[iptr_a];
            pml_hTxz[iptr_a] = coef_D * hTxz_rhs - coef_A * pml_Txz[iptr_a];

            iptr += 1;
            iptr_a += 1;
          }
        }
      }
    }
  }
}

void RunContext::rhs_cfspml_vti(float* Vx, float* Vz, float* Txx, float* Tzz,
                                float* Txz, float* hVx, float* hVz,
                                float* hTxx, float* hTzz, float* hTxz,
                                const FdOp& fdx_inn, const FdOp& fdz_inn,
                                int istage) {
  const Grid& g = gd;
  const size_t siz_iz = g.siz_iz;
  const int fdx_len = fdx_inn.total_len;
  const int fdz_len = fdz_inn.total_len;
  int lfdx_shift[5], lfdz_shift[5];
  float lfdx_coef[5], lfdz_coef[5];
  for (int i = 0; i < fdx_len; i++) {
    lfdx_coef[i] = fdx_inn.coef[i];
    lfdx_shift[i] = fdx_inn.indx[i];
  }
  for (int k = 0; k < fdz_len; k++) {
    lfdz_coef[k] = fdz_inn.coef[k];
    lfdz_shift[k] = static_cast<int>(
        static_cast<long>(fdz_inn.indx[k]) * static_cast<long>(siz_iz));
  }
  const float* vecVx2Vz = bdry.vecVx2Vz.data();

  for (int idim = 0; idim < 2; idim++) {
    for (int iside = 0; iside < 2; iside++) {
      if (bdry.is_sides_pml[idim][iside] == 0) continue;
      PmlSide& ps = bdry.pml[idim][iside];
      int abs_ni1 = ps.ni1, abs_ni2 = ps.ni2;
      int abs_nk1 = ps.nk1, abs_nk2 = ps.nk2;
      const float* ptr_coef_A = ps.A.data();
      const float* ptr_coef_B = ps.B.data();
      const float* ptr_coef_D = ps.D.data();
      int cur_lvl = (istage == 0) ? ps.pre_lvl : 1;
      const int rhs_lvl = 2;
      float* abs_vars_cur = ps.aux_level(cur_lvl);
      float* abs_vars_rhs = ps.aux_level(rhs_lvl);
      float* pml_Vx = abs_vars_cur + ps.aux_pos[0];
      float* pml_Vz = abs_vars_cur + ps.aux_pos[1];
      float* pml_Txx = abs_vars_cur + ps.aux_pos[2];
      float* pml_Tzz = abs_vars_cur + ps.aux_pos[3];
      float* pml_Txz = abs_vars_cur + ps.aux_pos[4];
      float* pml_hVx = abs_vars_rhs + ps.aux_pos[0];
      float* pml_hVz = abs_vars_rhs + ps.aux_pos[1];
      float* pml_hTxx = abs_vars_rhs + ps.aux_pos[2];
      float* pml_hTzz = abs_vars_rhs + ps.aux_pos[3];
      float* pml_hTxz = abs_vars_rhs + ps.aux_pos[4];

      if (idim == 0) {
        long iptr_a = 0;
        for (int k = abs_nk1; k <= abs_nk2; k++) {
          size_t iptr_k = static_cast<size_t>(k) * siz_iz;
          size_t iptr = iptr_k + static_cast<size_t>(abs_ni1);
          for (int i = abs_ni1; i <= abs_ni2; i++) {
            int abs_i = i - abs_ni1;
            float coef_D = ptr_coef_D[abs_i];
            float coef_A = ptr_coef_A[abs_i];
            float coef_B = ptr_coef_B[abs_i];
            float coef_B_minus_1 = coef_B - 1.0;
            float xix = xi_x[iptr];
            float xiz = xi_z[iptr];
            float slw_l = slw[iptr];
            float c11_l = c11[iptr];
            float c13_l = c13[iptr];
            float c33_l = c33[iptr];
            float c55_l = c55[iptr];

            float DxVx = fd_shift(Vx, static_cast<long>(iptr), fdx_len,
                                  lfdx_shift, lfdx_coef);
            float DxVz = fd_shift(Vz, static_cast<long>(iptr), fdx_len,
                                  lfdx_shift, lfdx_coef);
            float DxTxx = fd_shift(Txx, static_cast<long>(iptr), fdx_len,
                                   lfdx_shift, lfdx_coef);
            float DxTzz = fd_shift(Tzz, static_cast<long>(iptr), fdx_len,
                                   lfdx_shift, lfdx_coef);
            float DxTxz = fd_shift(Txz, static_cast<long>(iptr), fdx_len,
                                   lfdx_shift, lfdx_coef);

            float hVx_rhs = slw_l * (xix * DxTxx + xiz * DxTxz);
            float hVz_rhs = slw_l * (xix * DxTxz + xiz * DxTzz);
            float hTxx_rhs = (c11_l * xix) * DxVx + (c13_l * xiz) * DxVz;
            float hTzz_rhs = (c13_l * xix) * DxVx + (c33_l * xiz) * DxVz;
            float hTxz_rhs = (c55_l * xiz) * DxVx + (c55_l * xix) * DxVz;

            hVx[iptr] += coef_B_minus_1 * hVx_rhs - coef_B * pml_Vx[iptr_a];
            hVz[iptr] += coef_B_minus_1 * hVz_rhs - coef_B * pml_Vz[iptr_a];
            hTxx[iptr] +=
                coef_B_minus_1 * hTxx_rhs - coef_B * pml_Txx[iptr_a];
            hTzz[iptr] +=
                coef_B_minus_1 * hTzz_rhs - coef_B * pml_Tzz[iptr_a];
            hTxz[iptr] +=
                coef_B_minus_1 * hTxz_rhs - coef_B * pml_Txz[iptr_a];

            pml_hVx[iptr_a] = coef_D * hVx_rhs - coef_A * pml_Vx[iptr_a];
            pml_hVz[iptr_a] = coef_D * hVz_rhs - coef_A * pml_Vz[iptr_a];
            pml_hTxx[iptr_a] = coef_D * hTxx_rhs - coef_A * pml_Txx[iptr_a];
            pml_hTzz[iptr_a] = coef_D * hTzz_rhs - coef_A * pml_Tzz[iptr_a];
            pml_hTxz[iptr_a] = coef_D * hTxz_rhs - coef_A * pml_Txz[iptr_a];

            if (bdry.is_sides_free[1][1] == 1 && k == g.nk2) {
              size_t ij = static_cast<size_t>(i) * 4;
              float Dx_DzVx = vecVx2Vz[ij + 2 * 0 + 0] * DxVx +
                              vecVx2Vz[ij + 2 * 0 + 1] * DxVz;
              float Dx_DzVz = vecVx2Vz[ij + 2 * 1 + 0] * DxVx +
                              vecVx2Vz[ij + 2 * 1 + 1] * DxVz;
              float ztx = zt_x[iptr];
              float ztz = zt_z[iptr];

              hTxx_rhs = (c11_l * ztx) * Dx_DzVx + (c13_l * ztz) * Dx_DzVz;
              hTzz_rhs = (c13_l * ztx) * Dx_DzVx + (c33_l * ztz) * Dx_DzVz;
              hTxz_rhs = (c55_l * ztz) * Dx_DzVx + (c55_l * ztx) * Dx_DzVz;

              hTxx[iptr] += (coef_B - 1.0) * hTxx_rhs;
              hTzz[iptr] += (coef_B - 1.0) * hTzz_rhs;
              hTxz[iptr] += (coef_B - 1.0) * hTxz_rhs;

              pml_hTxx[iptr_a] += coef_D * hTxx_rhs;
              pml_hTzz[iptr_a] += coef_D * hTzz_rhs;
              pml_hTxz[iptr_a] += coef_D * hTxz_rhs;
            }
            iptr += 1;
            iptr_a += 1;
          }
        }
      } else {
        long iptr_a = 0;
        for (int k = abs_nk1; k <= abs_nk2; k++) {
          size_t iptr_k = static_cast<size_t>(k) * siz_iz;
          int abs_k = k - abs_nk1;
          float coef_D = ptr_coef_D[abs_k];
          float coef_A = ptr_coef_A[abs_k];
          float coef_B = ptr_coef_B[abs_k];
          float coef_B_minus_1 = coef_B - 1.0;
          size_t iptr = iptr_k + static_cast<size_t>(abs_ni1);
          for (int i = abs_ni1; i <= abs_ni2; i++) {
            float ztx = zt_x[iptr];
            float ztz = zt_z[iptr];
            float slw_l = slw[iptr];
            float c11_l = c11[iptr];
            float c13_l = c13[iptr];
            float c33_l = c33[iptr];
            float c55_l = c55[iptr];

            float DzVx = fd_shift(Vx, static_cast<long>(iptr), fdz_len,
                                  lfdz_shift, lfdz_coef);
            float DzVz = fd_shift(Vz, static_cast<long>(iptr), fdz_len,
                                  lfdz_shift, lfdz_coef);
            float DzTxx = fd_shift(Txx, static_cast<long>(iptr), fdz_len,
                                   lfdz_shift, lfdz_coef);
            float DzTzz = fd_shift(Tzz, static_cast<long>(iptr), fdz_len,
                                   lfdz_shift, lfdz_coef);
            float DzTxz = fd_shift(Txz, static_cast<long>(iptr), fdz_len,
                                   lfdz_shift, lfdz_coef);

            float hVx_rhs = slw_l * (ztx * DzTxx + ztz * DzTxz);
            float hVz_rhs = slw_l * (ztx * DzTxz + ztz * DzTzz);
            float hTxx_rhs = (c11_l * ztx) * DzVx + (c13_l * ztz) * DzVz;
            float hTzz_rhs = (c13_l * ztx) * DzVx + (c33_l * ztz) * DzVz;
            float hTxz_rhs = (c55_l * ztz) * DzVx + (c55_l * ztx) * DzVz;

            hVx[iptr] += coef_B_minus_1 * hVx_rhs - coef_B * pml_Vx[iptr_a];
            hVz[iptr] += coef_B_minus_1 * hVz_rhs - coef_B * pml_Vz[iptr_a];
            hTxx[iptr] +=
                coef_B_minus_1 * hTxx_rhs - coef_B * pml_Txx[iptr_a];
            hTzz[iptr] +=
                coef_B_minus_1 * hTzz_rhs - coef_B * pml_Tzz[iptr_a];
            hTxz[iptr] +=
                coef_B_minus_1 * hTxz_rhs - coef_B * pml_Txz[iptr_a];

            pml_hVx[iptr_a] = coef_D * hVx_rhs - coef_A * pml_Vx[iptr_a];
            pml_hVz[iptr_a] = coef_D * hVz_rhs - coef_A * pml_Vz[iptr_a];
            pml_hTxx[iptr_a] = coef_D * hTxx_rhs - coef_A * pml_Txx[iptr_a];
            pml_hTzz[iptr_a] = coef_D * hTzz_rhs - coef_A * pml_Tzz[iptr_a];
            pml_hTxz[iptr_a] = coef_D * hTxz_rhs - coef_A * pml_Txz[iptr_a];

            iptr += 1;
            iptr_a += 1;
          }
        }
      }
    }
  }
}

void RunContext::rhs_cfspml_aniso(float* Vx, float* Vz, float* Txx,
                                  float* Tzz, float* Txz, float* hVx,
                                  float* hVz, float* hTxx, float* hTzz,
                                  float* hTxz, const FdOp& fdx_inn,
                                  const FdOp& fdz_inn, int istage) {
  const Grid& g = gd;
  const size_t siz_iz = g.siz_iz;
  const int fdx_len = fdx_inn.total_len;
  const int fdz_len = fdz_inn.total_len;
  int lfdx_shift[5], lfdz_shift[5];
  float lfdx_coef[5], lfdz_coef[5];
  for (int i = 0; i < fdx_len; i++) {
    lfdx_coef[i] = fdx_inn.coef[i];
    lfdx_shift[i] = fdx_inn.indx[i];
  }
  for (int k = 0; k < fdz_len; k++) {
    lfdz_coef[k] = fdz_inn.coef[k];
    lfdz_shift[k] = static_cast<int>(
        static_cast<long>(fdz_inn.indx[k]) * static_cast<long>(siz_iz));
  }
  const float* vecVx2Vz = bdry.vecVx2Vz.data();

  for (int idim = 0; idim < 2; idim++) {
    for (int iside = 0; iside < 2; iside++) {
      if (bdry.is_sides_pml[idim][iside] == 0) continue;
      PmlSide& ps = bdry.pml[idim][iside];
      int abs_ni1 = ps.ni1, abs_ni2 = ps.ni2;
      int abs_nk1 = ps.nk1, abs_nk2 = ps.nk2;
      const float* ptr_coef_A = ps.A.data();
      const float* ptr_coef_B = ps.B.data();
      const float* ptr_coef_D = ps.D.data();
      int cur_lvl = (istage == 0) ? ps.pre_lvl : 1;
      const int rhs_lvl = 2;
      float* abs_vars_cur = ps.aux_level(cur_lvl);
      float* abs_vars_rhs = ps.aux_level(rhs_lvl);
      float* pml_Vx = abs_vars_cur + ps.aux_pos[0];
      float* pml_Vz = abs_vars_cur + ps.aux_pos[1];
      float* pml_Txx = abs_vars_cur + ps.aux_pos[2];
      float* pml_Tzz = abs_vars_cur + ps.aux_pos[3];
      float* pml_Txz = abs_vars_cur + ps.aux_pos[4];
      float* pml_hVx = abs_vars_rhs + ps.aux_pos[0];
      float* pml_hVz = abs_vars_rhs + ps.aux_pos[1];
      float* pml_hTxx = abs_vars_rhs + ps.aux_pos[2];
      float* pml_hTzz = abs_vars_rhs + ps.aux_pos[3];
      float* pml_hTxz = abs_vars_rhs + ps.aux_pos[4];

      if (idim == 0) {
        long iptr_a = 0;
        for (int k = abs_nk1; k <= abs_nk2; k++) {
          size_t iptr_k = static_cast<size_t>(k) * siz_iz;
          size_t iptr = iptr_k + static_cast<size_t>(abs_ni1);
          for (int i = abs_ni1; i <= abs_ni2; i++) {
            int abs_i = i - abs_ni1;
            float coef_D = ptr_coef_D[abs_i];
            float coef_A = ptr_coef_A[abs_i];
            float coef_B = ptr_coef_B[abs_i];
            float coef_B_minus_1 = coef_B - 1.0;
            float xix = xi_x[iptr];
            float xiz = xi_z[iptr];
            float slw_l = slw[iptr];
            float c11_l = c11[iptr];
            float c13_l = c13[iptr];
            float c15_l = c15[iptr];
            float c33_l = c33[iptr];
            float c35_l = c35[iptr];
            float c55_l = c55[iptr];

            float DxVx = fd_shift(Vx, static_cast<long>(iptr), fdx_len,
                                  lfdx_shift, lfdx_coef);
            float DxVz = fd_shift(Vz, static_cast<long>(iptr), fdx_len,
                                  lfdx_shift, lfdx_coef);
            float DxTxx = fd_shift(Txx, static_cast<long>(iptr), fdx_len,
                                   lfdx_shift, lfdx_coef);
            float DxTzz = fd_shift(Tzz, static_cast<long>(iptr), fdx_len,
                                   lfdx_shift, lfdx_coef);
            float DxTxz = fd_shift(Txz, static_cast<long>(iptr), fdx_len,
                                   lfdx_shift, lfdx_coef);

            float hVx_rhs = slw_l * (xix * DxTxx + xiz * DxTxz);
            float hVz_rhs = slw_l * (xix * DxTxz + xiz * DxTzz);
            float hTxx_rhs = (c11_l * xix + c15_l * xiz) * DxVx +
                             (c15_l * xix + c13_l * xiz) * DxVz;
            float hTzz_rhs = (c13_l * xix + c35_l * xiz) * DxVx +
                             (c35_l * xix + c33_l * xiz) * DxVz;
            float hTxz_rhs = (c15_l * xix + c55_l * xiz) * DxVx +
                             (c55_l * xix + c35_l * xiz) * DxVz;

            hVx[iptr] += coef_B_minus_1 * hVx_rhs - coef_B * pml_Vx[iptr_a];
            hVz[iptr] += coef_B_minus_1 * hVz_rhs - coef_B * pml_Vz[iptr_a];
            hTxx[iptr] +=
                coef_B_minus_1 * hTxx_rhs - coef_B * pml_Txx[iptr_a];
            hTzz[iptr] +=
                coef_B_minus_1 * hTzz_rhs - coef_B * pml_Tzz[iptr_a];
            hTxz[iptr] +=
                coef_B_minus_1 * hTxz_rhs - coef_B * pml_Txz[iptr_a];

            pml_hVx[iptr_a] = coef_D * hVx_rhs - coef_A * pml_Vx[iptr_a];
            pml_hVz[iptr_a] = coef_D * hVz_rhs - coef_A * pml_Vz[iptr_a];
            pml_hTxx[iptr_a] = coef_D * hTxx_rhs - coef_A * pml_Txx[iptr_a];
            pml_hTzz[iptr_a] = coef_D * hTzz_rhs - coef_A * pml_Tzz[iptr_a];
            pml_hTxz[iptr_a] = coef_D * hTxz_rhs - coef_A * pml_Txz[iptr_a];

            if (bdry.is_sides_free[1][1] == 1 && k == g.nk2) {
              size_t ij = static_cast<size_t>(i) * 4;
              float Dx_DzVx = vecVx2Vz[ij + 2 * 0 + 0] * DxVx +
                              vecVx2Vz[ij + 2 * 0 + 1] * DxVz;
              float Dx_DzVz = vecVx2Vz[ij + 2 * 1 + 0] * DxVx +
                              vecVx2Vz[ij + 2 * 1 + 1] * DxVz;
              float ztx = zt_x[iptr];
              float ztz = zt_z[iptr];

              hTxx_rhs = (c11_l * ztx + c15_l * ztz) * Dx_DzVx +
                         (c15_l * ztx + c13_l * ztz) * Dx_DzVz;
              hTzz_rhs = (c13_l * ztx + c35_l * ztz) * Dx_DzVx +
                         (c35_l * ztx + c33_l * ztz) * Dx_DzVz;
              hTxz_rhs = (c15_l * ztx + c55_l * ztz) * Dx_DzVx +
                         (c55_l * ztx + c35_l * ztz) * Dx_DzVz;

              hTxx[iptr] += (coef_B - 1.0) * hTxx_rhs;
              hTzz[iptr] += (coef_B - 1.0) * hTzz_rhs;
              hTxz[iptr] += (coef_B - 1.0) * hTxz_rhs;

              pml_hTxx[iptr_a] += coef_D * hTxx_rhs;
              pml_hTzz[iptr_a] += coef_D * hTzz_rhs;
              pml_hTxz[iptr_a] += coef_D * hTxz_rhs;
            }
            iptr += 1;
            iptr_a += 1;
          }
        }
      } else {
        long iptr_a = 0;
        for (int k = abs_nk1; k <= abs_nk2; k++) {
          size_t iptr_k = static_cast<size_t>(k) * siz_iz;
          int abs_k = k - abs_nk1;
          float coef_D = ptr_coef_D[abs_k];
          float coef_A = ptr_coef_A[abs_k];
          float coef_B = ptr_coef_B[abs_k];
          float coef_B_minus_1 = coef_B - 1.0;
          size_t iptr = iptr_k + static_cast<size_t>(abs_ni1);
          for (int i = abs_ni1; i <= abs_ni2; i++) {
            float ztx = zt_x[iptr];
            float ztz = zt_z[iptr];
            float slw_l = slw[iptr];
            float c11_l = c11[iptr];
            float c13_l = c13[iptr];
            float c15_l = c15[iptr];
            float c33_l = c33[iptr];
            float c35_l = c35[iptr];
            float c55_l = c55[iptr];

            float DzVx = fd_shift(Vx, static_cast<long>(iptr), fdz_len,
                                  lfdz_shift, lfdz_coef);
            float DzVz = fd_shift(Vz, static_cast<long>(iptr), fdz_len,
                                  lfdz_shift, lfdz_coef);
            float DzTxx = fd_shift(Txx, static_cast<long>(iptr), fdz_len,
                                   lfdz_shift, lfdz_coef);
            float DzTzz = fd_shift(Tzz, static_cast<long>(iptr), fdz_len,
                                   lfdz_shift, lfdz_coef);
            float DzTxz = fd_shift(Txz, static_cast<long>(iptr), fdz_len,
                                   lfdz_shift, lfdz_coef);

            float hVx_rhs = slw_l * (ztx * DzTxx + ztz * DzTxz);
            float hVz_rhs = slw_l * (ztx * DzTxz + ztz * DzTzz);
            float hTxx_rhs = (c11_l * ztx + c15_l * ztz) * DzVx +
                             (c15_l * ztx + c13_l * ztz) * DzVz;
            float hTzz_rhs = (c13_l * ztx + c35_l * ztz) * DzVx +
                             (c35_l * ztx + c33_l * ztz) * DzVz;
            float hTxz_rhs = (c15_l * ztx + c55_l * ztz) * DzVx +
                             (c55_l * ztx + c35_l * ztz) * DzVz;

            hVx[iptr] += coef_B_minus_1 * hVx_rhs - coef_B * pml_Vx[iptr_a];
            hVz[iptr] += coef_B_minus_1 * hVz_rhs - coef_B * pml_Vz[iptr_a];
            hTxx[iptr] +=
                coef_B_minus_1 * hTxx_rhs - coef_B * pml_Txx[iptr_a];
            hTzz[iptr] +=
                coef_B_minus_1 * hTzz_rhs - coef_B * pml_Tzz[iptr_a];
            hTxz[iptr] +=
                coef_B_minus_1 * hTxz_rhs - coef_B * pml_Txz[iptr_a];

            pml_hVx[iptr_a] = coef_D * hVx_rhs - coef_A * pml_Vx[iptr_a];
            pml_hVz[iptr_a] = coef_D * hVz_rhs - coef_A * pml_Vz[iptr_a];
            pml_hTxx[iptr_a] = coef_D * hTxx_rhs - coef_A * pml_Txx[iptr_a];
            pml_hTzz[iptr_a] = coef_D * hTzz_rhs - coef_A * pml_Tzz[iptr_a];
            pml_hTxz[iptr_a] = coef_D * hTxz_rhs - coef_A * pml_Txz[iptr_a];

            iptr += 1;
            iptr_a += 1;
          }
        }
      }
    }
  }
}

void RunContext::rhs_cfspml_ac(float* Vx, float* Vz, float* P, float* hVx,
                               float* hVz, float* hP, const FdOp& fdx_inn,
                               const FdOp& fdz_inn, int istage) {
  const Grid& g = gd;
  const size_t siz_iz = g.siz_iz;
  const int fdx_len = fdx_inn.total_len;
  const int fdz_len = fdz_inn.total_len;
  int lfdx_shift[5], lfdz_shift[5];
  float lfdx_coef[5], lfdz_coef[5];
  for (int i = 0; i < fdx_len; i++) {
    lfdx_coef[i] = fdx_inn.coef[i];
    lfdx_shift[i] = fdx_inn.indx[i];
  }
  for (int k = 0; k < fdz_len; k++) {
    lfdz_coef[k] = fdz_inn.coef[k];
    lfdz_shift[k] = static_cast<int>(
        static_cast<long>(fdz_inn.indx[k]) * static_cast<long>(siz_iz));
  }

  for (int idim = 0; idim < 2; idim++) {
    for (int iside = 0; iside < 2; iside++) {
      if (bdry.is_sides_pml[idim][iside] == 0) continue;
      PmlSide& ps = bdry.pml[idim][iside];
      int abs_ni1 = ps.ni1, abs_ni2 = ps.ni2;
      int abs_nk1 = ps.nk1, abs_nk2 = ps.nk2;
      const float* ptr_coef_A = ps.A.data();
      const float* ptr_coef_B = ps.B.data();
      const float* ptr_coef_D = ps.D.data();
      int cur_lvl = (istage == 0) ? ps.pre_lvl : 1;
      const int rhs_lvl = 2;
      float* abs_vars_cur = ps.aux_level(cur_lvl);
      float* abs_vars_rhs = ps.aux_level(rhs_lvl);
      float* pml_Vx = abs_vars_cur + ps.aux_pos[0];
      float* pml_Vz = abs_vars_cur + ps.aux_pos[1];
      float* pml_P = abs_vars_cur + ps.aux_pos[2];
      float* pml_hVx = abs_vars_rhs + ps.aux_pos[0];
      float* pml_hVz = abs_vars_rhs + ps.aux_pos[1];
      float* pml_hP = abs_vars_rhs + ps.aux_pos[2];

      if (idim == 0) {
        long iptr_a = 0;
        for (int k = abs_nk1; k <= abs_nk2; k++) {
          size_t iptr_k = static_cast<size_t>(k) * siz_iz;
          size_t iptr = iptr_k + static_cast<size_t>(abs_ni1);
          for (int i = abs_ni1; i <= abs_ni2; i++) {
            int abs_i = i - abs_ni1;
            float coef_D = ptr_coef_D[abs_i];
            float coef_A = ptr_coef_A[abs_i];
            float coef_B = ptr_coef_B[abs_i];
            float coef_B_minus_1 = coef_B - 1.0;
            float xix = xi_x[iptr];
            float xiz = xi_z[iptr];
            float kappa_l = kappa[iptr];
            float slw_l = slw[iptr];

            float DxVx = fd_shift(Vx, static_cast<long>(iptr), fdx_len,
                                  lfdx_shift, lfdx_coef);
            float DxVz = fd_shift(Vz, static_cast<long>(iptr), fdx_len,
                                  lfdx_shift, lfdx_coef);
            float DxP = fd_shift(P, static_cast<long>(iptr), fdx_len,
                                 lfdx_shift, lfdx_coef);

            float hVx_rhs = -slw_l * (xix * DxP);
            float hVz_rhs = -slw_l * (xiz * DxP);
            float hP_rhs = -kappa_l * (xix * DxVx + xiz * DxVz);

            hVx[iptr] += coef_B_minus_1 * hVx_rhs - coef_B * pml_Vx[iptr_a];
            hVz[iptr] += coef_B_minus_1 * hVz_rhs - coef_B * pml_Vz[iptr_a];
            hP[iptr] += coef_B_minus_1 * hP_rhs - coef_B * pml_P[iptr_a];

            pml_hVx[iptr_a] = coef_D * hVx_rhs - coef_A * pml_Vx[iptr_a];
            pml_hVz[iptr_a] = coef_D * hVz_rhs - coef_A * pml_Vz[iptr_a];
            pml_hP[iptr_a] = coef_D * hP_rhs - coef_A * pml_P[iptr_a];

            iptr += 1;
            iptr_a += 1;
          }
        }
      } else {
        long iptr_a = 0;
        for (int k = abs_nk1; k <= abs_nk2; k++) {
          size_t iptr_k = static_cast<size_t>(k) * siz_iz;
          int abs_k = k - abs_nk1;
          float coef_D = ptr_coef_D[abs_k];
          float coef_A = ptr_coef_A[abs_k];
          float coef_B = ptr_coef_B[abs_k];
          float coef_B_minus_1 = coef_B - 1.0;
          size_t iptr = iptr_k + static_cast<size_t>(abs_ni1);
          for (int i = abs_ni1; i <= abs_ni2; i++) {
            float ztx = zt_x[iptr];
            float ztz = zt_z[iptr];
            float kappa_l = kappa[iptr];
            float slw_l = slw[iptr];

            float DzVx = fd_shift(Vx, static_cast<long>(iptr), fdz_len,
                                  lfdz_shift, lfdz_coef);
            float DzVz = fd_shift(Vz, static_cast<long>(iptr), fdz_len,
                                  lfdz_shift, lfdz_coef);
            float DzP = fd_shift(P, static_cast<long>(iptr), fdz_len,
                                 lfdz_shift, lfdz_coef);

            float hVx_rhs = -slw_l * (ztx * DzP);
            float hVz_rhs = -slw_l * (ztz * DzP);
            float hP_rhs = -kappa_l * (ztx * DzVx + ztz * DzVz);

            hVx[iptr] += coef_B_minus_1 * hVx_rhs - coef_B * pml_Vx[iptr_a];
            hVz[iptr] += coef_B_minus_1 * hVz_rhs - coef_B * pml_Vz[iptr_a];
            hP[iptr] += coef_B_minus_1 * hP_rhs - coef_B * pml_P[iptr_a];

            pml_hVx[iptr_a] = coef_D * hVx_rhs - coef_A * pml_Vx[iptr_a];
            pml_hVz[iptr_a] = coef_D * hVz_rhs - coef_A * pml_Vz[iptr_a];
            pml_hP[iptr_a] = coef_D * hP_rhs - coef_A * pml_P[iptr_a];

            iptr += 1;
            iptr_a += 1;
          }
        }
      }
    }
  }
}

void RunContext::rhs_source(float* hVx, float* hVz, float* hTxx, float* hTzz,
                            float* hTxz) {
  int it = src.it;
  int istage = src.istage;
  int max_ext = src.max_ext;
  for (int is = 0; is < src.total_number; is++) {
    int it_start = src.it_begin[is];
    int it_end = src.it_end[is];
    if (it >= it_start && it <= it_end) {
      const int* ptr_ext_indx =
          src.ext_indx.data() + static_cast<size_t>(is) * max_ext;
      const float* ptr_ext_coef =
          src.ext_coef.data() + static_cast<size_t>(is) * max_ext;
      int it_to_it_start = it - it_start;
      size_t iptr_cur_stage =
          static_cast<size_t>(is) * src.max_nt * src.max_stage +
          static_cast<size_t>(it_to_it_start) * src.max_stage +
          static_cast<size_t>(istage);
      float fx = 0.0f, fz = 0.0f;
      float Mxx = 0.0f, Mzz = 0.0f, Mxz = 0.0f;
      if (src.force_actived == 1) {
        fx = src.Fx[iptr_cur_stage];
        fz = src.Fz[iptr_cur_stage];
      }
      if (src.moment_actived == 1) {
        Mxx = src.Mxx[iptr_cur_stage];
        Mzz = src.Mzz[iptr_cur_stage];
        Mxz = src.Mxz[iptr_cur_stage];
      }
      for (int i_ext = 0; i_ext < src.ext_num[is]; i_ext++) {
        int iptr = ptr_ext_indx[i_ext];
        float coef = ptr_ext_coef[i_ext];
        if (src.force_actived == 1) {
          float V = coef * slw[iptr] / jac[iptr];
          hVx[iptr] += fx * V;
          hVz[iptr] += fz * V;
        }
        if (src.moment_actived == 1) {
          float rjac = coef / jac[iptr];
          hTxx[iptr] -= Mxx * rjac;
          hTzz[iptr] -= Mzz * rjac;
          hTxz[iptr] -= Mxz * rjac;
        }
      }
    }
  }
}

void RunContext::rhs_source_ac(float* hVx, float* hVz, float* hP) {
  int it = src.it;
  int istage = src.istage;
  int max_ext = src.max_ext;
  for (int is = 0; is < src.total_number; is++) {
    int it_start = src.it_begin[is];
    int it_end = src.it_end[is];
    if (it >= it_start && it <= it_end) {
      const int* ptr_ext_indx =
          src.ext_indx.data() + static_cast<size_t>(is) * max_ext;
      const float* ptr_ext_coef =
          src.ext_coef.data() + static_cast<size_t>(is) * max_ext;
      int it_to_it_start = it - it_start;
      size_t iptr_cur_stage =
          static_cast<size_t>(is) * src.max_nt * src.max_stage +
          static_cast<size_t>(it_to_it_start) * src.max_stage +
          static_cast<size_t>(istage);
      float fx = 0.0f, fz = 0.0f, Mii = 0.0f;
      if (src.force_actived == 1) {
        fx = src.Fx[iptr_cur_stage];
        fz = src.Fz[iptr_cur_stage];
      }
      if (src.moment_actived == 1) {
        Mii = src.Mxx[iptr_cur_stage];
      }
      for (int i_ext = 0; i_ext < src.ext_num[is]; i_ext++) {
        int iptr = ptr_ext_indx[i_ext];
        float coef = ptr_ext_coef[i_ext];
        if (src.force_actived == 1) {
          float V = coef * slw[iptr] / jac[iptr];
          hVx[iptr] += fx * V;
          hVz[iptr] += fz * V;
        }
        if (src.moment_actived == 1) {
          float rjac = coef / jac[iptr];
          hP[iptr] -= Mii * rjac;
        }
      }
    }
  }
}

void RunContext::rhs_vis_atten(float* w_cur, float* hTxx, float* hTzz,
                               float* hTxz) {
  const Grid& g = gd;
  const int ni1 = g.ni1, ni2 = g.ni2, nk1 = g.nk1, nk2 = g.nk2;
  const size_t siz_iz = g.siz_iz;
  const int nmaxwell = md.nmaxwell;
  std::vector<float*> Jxx(nmaxwell), Jzz(nmaxwell), Jxz(nmaxwell);
  std::vector<float*> hJxx(nmaxwell), hJzz(nmaxwell), hJxz(nmaxwell);
  for (int n = 0; n < nmaxwell; n++) {
    size_t off = static_cast<size_t>(5 + 3 * n) * siz_icmp;
    Jxx[n] = w_cur + off;
    Jzz[n] = w_cur + off + siz_icmp;
    Jxz[n] = w_cur + off + 2 * siz_icmp;
    hJxx[n] = w_rhs + off;
    hJzz[n] = w_rhs + off + siz_icmp;
    hJxz[n] = w_rhs + off + 2 * siz_icmp;
  }
  const float* wl = md.wl.data();
  for (int k = nk1; k <= nk2; k++) {
    for (int i = ni1; i <= ni2; i++) {
      size_t iptr = static_cast<size_t>(i) +
                    static_cast<size_t>(k) * siz_iz;
      float lam_l = lam[iptr];
      float mu_l = mu[iptr];
      float sum_hxz = (hTxx[iptr] + hTzz[iptr]) / (3 * lam_l + 2 * mu_l);
      float EVxx = ((2.0 * hTxx[iptr] - hTzz[iptr]) / (2 * mu_l) + sum_hxz) / 3;
      float EVzz = ((2.0 * hTzz[iptr] - hTxx[iptr]) / (2 * mu_l) + sum_hxz) / 3;
      float EVxz = hTxz[iptr] / mu_l * 0.5;

      for (int n = 0; n < nmaxwell; n++) {
        hJxx[n][iptr] = wl[n] * (EVxx - Jxx[n][iptr]);
        hJzz[n][iptr] = wl[n] * (EVzz - Jzz[n][iptr]);
        hJxz[n][iptr] = wl[n] * (EVxz - Jxz[n][iptr]);
      }
      float sum_Jxx = 0.0f, sum_Jzz = 0.0f, sum_Jxz = 0.0f, sum_Jxxzz = 0.0f;
      for (int n = 0; n < nmaxwell; n++) {
        sum_Jxxzz += md.Ylam[n][iptr] * (Jxx[n][iptr] + Jzz[n][iptr]);
        sum_Jxx += md.Ymu[n][iptr] * Jxx[n][iptr];
        sum_Jzz += md.Ymu[n][iptr] * Jzz[n][iptr];
        sum_Jxz += md.Ymu[n][iptr] * Jxz[n][iptr];
      }
      float mem_Txx = lam_l * sum_Jxxzz + 2.0 * mu_l * sum_Jxx;
      float mem_Tzz = lam_l * sum_Jxxzz + 2.0 * mu_l * sum_Jzz;
      float mem_Txz = 2.0 * mu_l * sum_Jxz;
      hTxx[iptr] -= mem_Txx;
      hTzz[iptr] -= mem_Tzz;
      hTxz[iptr] -= mem_Txz;
    }
  }
}

void RunContext::onestage(float* w_cur, const FdOp& fdx_inn,
                          const FdOp* fdz_ops, int istage) {
  const Grid& g = gd;
  const int ni1 = g.ni1, ni2 = g.ni2, nk1 = g.nk1, nk2 = g.nk2;
  const size_t siz_iz = g.siz_iz;
  const int fdx_len = fdx_inn.total_len;
  const int fdz_len = fdz_ops[3].total_len;
  int lfdx_shift[5], lfdz_shift[5];
  float lfdx_coef[5], lfdz_coef[5];
  for (int n = 0; n < fdx_len; n++) {
    lfdx_shift[n] = fdx_inn.indx[n];
    lfdx_coef[n] = fdx_inn.coef[n];
  }
  for (int n = 0; n < fdz_len; n++) {
    lfdz_shift[n] = static_cast<int>(
        static_cast<long>(fdz_ops[3].indx[n]) * static_cast<long>(siz_iz));
    lfdz_coef[n] = fdz_ops[3].coef[n];
  }

  if (md.kind == MediumKind::AcousticIso) {
    float* __restrict__ Vx = w_cur + 0 * siz_icmp;
    float* __restrict__ Vz = w_cur + 1 * siz_icmp;
    float* __restrict__ P = w_cur + 2 * siz_icmp;
    float* __restrict__ hVx = w_rhs + 0 * siz_icmp;
    float* __restrict__ hVz = w_rhs + 1 * siz_icmp;
    float* __restrict__ hP = w_rhs + 2 * siz_icmp;

    if (bdry.is_sides_free[1][1] == 1) {
      rhs_ac_timg_z2(P);
    }

    for (int k = nk1; k <= nk2; k++) {
      size_t iptr_k = static_cast<size_t>(k) * siz_iz;
      size_t iptr = iptr_k + static_cast<size_t>(ni1);
#pragma GCC ivdep
      for (int i = ni1; i <= ni2; i++) {
        const float* Vx_ptr = Vx + iptr;
        const float* Vz_ptr = Vz + iptr;
        const float* P_ptr = P + iptr;
        float DxVx = fd_macdrp_ptr(Vx_ptr, lfdx_shift, lfdx_coef);
        float DzVx = fd_macdrp_ptr(Vx_ptr, lfdz_shift, lfdz_coef);
        float DxVz = fd_macdrp_ptr(Vz_ptr, lfdx_shift, lfdx_coef);
        float DzVz = fd_macdrp_ptr(Vz_ptr, lfdz_shift, lfdz_coef);
        float DxP = fd_macdrp_ptr(P_ptr, lfdx_shift, lfdx_coef);
        float DzP = fd_macdrp_ptr(P_ptr, lfdz_shift, lfdz_coef);
        float xix = xi_x[iptr];
        float xiz = xi_z[iptr];
        float ztx = zt_x[iptr];
        float ztz = zt_z[iptr];
        float kappa_l = kappa[iptr];
        float slw_l = slw[iptr];
        hVx[iptr] = -slw_l * (xix * DxP + ztx * DzP);
        hVz[iptr] = -slw_l * (xiz * DxP + ztz * DzP);
        hP[iptr] = -kappa_l * (xix * DxVx + ztx * DzVx + xiz * DxVz +
                               ztz * DzVz);
        iptr += 1;
      }
    }
    if (bdry.is_sides_free[1][1] == 1) {
      rhs_vlow_z2_ac(Vx, Vz, hP, fdx_inn, fdz_ops);
    }
    if (bdry.is_enable_pml == 1) {
      rhs_cfspml_ac(Vx, Vz, P, hVx, hVz, hP, fdx_inn, fdz_ops[3], istage);
    }
    if (src.total_number > 0) {
      rhs_source_ac(hVx, hVz, hP);
    }
    return;
  }

  float* __restrict__ Vx = w_cur + 0 * siz_icmp;
  float* __restrict__ Vz = w_cur + 1 * siz_icmp;
  float* __restrict__ Txx = w_cur + 2 * siz_icmp;
  float* __restrict__ Tzz = w_cur + 3 * siz_icmp;
  float* __restrict__ Txz = w_cur + 4 * siz_icmp;
  float* __restrict__ hVx = w_rhs + 0 * siz_icmp;
  float* __restrict__ hVz = w_rhs + 1 * siz_icmp;
  float* __restrict__ hTxx = w_rhs + 2 * siz_icmp;
  float* __restrict__ hTzz = w_rhs + 3 * siz_icmp;
  float* __restrict__ hTxz = w_rhs + 4 * siz_icmp;

  if (md.kind == MediumKind::ElasticIso ||
      md.kind == MediumKind::ViscoelasticIso) {
    const float* __restrict__ xi_x_r = xi_x;
    const float* __restrict__ xi_z_r = xi_z;
    const float* __restrict__ zt_x_r = zt_x;
    const float* __restrict__ zt_z_r = zt_z;
    const float* __restrict__ lam_r = lam;
    const float* __restrict__ mu_r = mu;
    const float* __restrict__ slw_r = slw;

    for (int k = nk1; k <= nk2; k++) {
      size_t iptr_k = static_cast<size_t>(k) * siz_iz;
      size_t iptr = iptr_k + static_cast<size_t>(ni1);
#pragma GCC ivdep
      for (int i = ni1; i <= ni2; i++) {
        const float* Vx_ptr = Vx + iptr;
        const float* Vz_ptr = Vz + iptr;
        const float* Txx_ptr = Txx + iptr;
        const float* Tzz_ptr = Tzz + iptr;
        const float* Txz_ptr = Txz + iptr;

        float DxVx = fd_macdrp_ptr(Vx_ptr, lfdx_shift, lfdx_coef);
        float DzVx = fd_macdrp_ptr(Vx_ptr, lfdz_shift, lfdz_coef);
        float DxVz = fd_macdrp_ptr(Vz_ptr, lfdx_shift, lfdx_coef);
        float DzVz = fd_macdrp_ptr(Vz_ptr, lfdz_shift, lfdz_coef);
        float DxTxx = fd_macdrp_ptr(Txx_ptr, lfdx_shift, lfdx_coef);
        float DzTxx = fd_macdrp_ptr(Txx_ptr, lfdz_shift, lfdz_coef);
        float DxTzz = fd_macdrp_ptr(Tzz_ptr, lfdx_shift, lfdx_coef);
        float DzTzz = fd_macdrp_ptr(Tzz_ptr, lfdz_shift, lfdz_coef);
        float DxTxz = fd_macdrp_ptr(Txz_ptr, lfdx_shift, lfdx_coef);
        float DzTxz = fd_macdrp_ptr(Txz_ptr, lfdz_shift, lfdz_coef);

        float xix = xi_x_r[iptr];
        float xiz = xi_z_r[iptr];
        float ztx = zt_x_r[iptr];
        float ztz = zt_z_r[iptr];

        float lam_l = lam_r[iptr];
        float mu_l = mu_r[iptr];
        float slw_l = slw_r[iptr];
        float lam2mu = lam_l + 2.0f * mu_l;

        hVx[iptr] = slw_l * (xix * DxTxx + xiz * DxTxz + ztx * DzTxx +
                             ztz * DzTxz);
        hVz[iptr] = slw_l * (xix * DxTxz + xiz * DxTzz + ztx * DzTxz +
                             ztz * DzTzz);

        hTxx[iptr] = lam2mu * (xix * DxVx + ztx * DzVx) +
                     lam_l * (xiz * DxVz + ztz * DzVz);
        hTzz[iptr] = lam2mu * (xiz * DxVz + ztz * DzVz) +
                     lam_l * (xix * DxVx + ztx * DzVx);
        hTxz[iptr] = mu_l * (xiz * DxVx + xix * DxVz + ztz * DzVx +
                             ztx * DzVz);
        iptr += 1;
      }
    }
  } else if (md.kind == MediumKind::ElasticVti) {
    const float* __restrict__ c11_r = c11;
    const float* __restrict__ c13_r = c13;
    const float* __restrict__ c33_r = c33;
    const float* __restrict__ c55_r = c55;
    const float* __restrict__ slw_r = slw;
    for (int k = nk1; k <= nk2; k++) {
      size_t iptr_k = static_cast<size_t>(k) * siz_iz;
      size_t iptr = iptr_k + static_cast<size_t>(ni1);
#pragma GCC ivdep
      for (int i = ni1; i <= ni2; i++) {
        const float* Vx_ptr = Vx + iptr;
        const float* Vz_ptr = Vz + iptr;
        const float* Txx_ptr = Txx + iptr;
        const float* Tzz_ptr = Tzz + iptr;
        const float* Txz_ptr = Txz + iptr;
        float DxVx = fd_macdrp_ptr(Vx_ptr, lfdx_shift, lfdx_coef);
        float DzVx = fd_macdrp_ptr(Vx_ptr, lfdz_shift, lfdz_coef);
        float DxVz = fd_macdrp_ptr(Vz_ptr, lfdx_shift, lfdx_coef);
        float DzVz = fd_macdrp_ptr(Vz_ptr, lfdz_shift, lfdz_coef);
        float DxTxx = fd_macdrp_ptr(Txx_ptr, lfdx_shift, lfdx_coef);
        float DzTxx = fd_macdrp_ptr(Txx_ptr, lfdz_shift, lfdz_coef);
        float DxTzz = fd_macdrp_ptr(Tzz_ptr, lfdx_shift, lfdx_coef);
        float DzTzz = fd_macdrp_ptr(Tzz_ptr, lfdz_shift, lfdz_coef);
        float DxTxz = fd_macdrp_ptr(Txz_ptr, lfdx_shift, lfdx_coef);
        float DzTxz = fd_macdrp_ptr(Txz_ptr, lfdz_shift, lfdz_coef);
        float xix = xi_x[iptr];
        float xiz = xi_z[iptr];
        float ztx = zt_x[iptr];
        float ztz = zt_z[iptr];
        float slw_l = slw_r[iptr];
        float c11_l = c11_r[iptr];
        float c13_l = c13_r[iptr];
        float c33_l = c33_r[iptr];
        float c55_l = c55_r[iptr];
        hVx[iptr] = slw_l * (xix * DxTxx + xiz * DxTxz + ztx * DzTxx +
                             ztz * DzTxz);
        hVz[iptr] = slw_l * (xix * DxTxz + xiz * DxTzz + ztx * DzTxz +
                             ztz * DzTzz);
        hTxx[iptr] = (c11_l * xix) * DxVx + (c13_l * xiz) * DxVz +
                     (c11_l * ztx) * DzVx + (c13_l * ztz) * DzVz;
        hTzz[iptr] = (c13_l * xix) * DxVx + (c33_l * xiz) * DxVz +
                     (c13_l * ztx) * DzVx + (c33_l * ztz) * DzVz;
        hTxz[iptr] = (c55_l * xiz) * DxVx + (c55_l * xix) * DxVz +
                     (c55_l * ztz) * DzVx + (c55_l * ztx) * DzVz;
        iptr += 1;
      }
    }
  } else if (md.kind == MediumKind::ElasticAniso) {
    const float* __restrict__ c11_r = c11;
    const float* __restrict__ c13_r = c13;
    const float* __restrict__ c15_r = c15;
    const float* __restrict__ c33_r = c33;
    const float* __restrict__ c35_r = c35;
    const float* __restrict__ c55_r = c55;
    const float* __restrict__ slw_r = slw;
    for (int k = nk1; k <= nk2; k++) {
      size_t iptr_k = static_cast<size_t>(k) * siz_iz;
      size_t iptr = iptr_k + static_cast<size_t>(ni1);
#pragma GCC ivdep
      for (int i = ni1; i <= ni2; i++) {
        const float* Vx_ptr = Vx + iptr;
        const float* Vz_ptr = Vz + iptr;
        const float* Txx_ptr = Txx + iptr;
        const float* Tzz_ptr = Tzz + iptr;
        const float* Txz_ptr = Txz + iptr;
        float DxVx = fd_macdrp_ptr(Vx_ptr, lfdx_shift, lfdx_coef);
        float DzVx = fd_macdrp_ptr(Vx_ptr, lfdz_shift, lfdz_coef);
        float DxVz = fd_macdrp_ptr(Vz_ptr, lfdx_shift, lfdx_coef);
        float DzVz = fd_macdrp_ptr(Vz_ptr, lfdz_shift, lfdz_coef);
        float DxTxx = fd_macdrp_ptr(Txx_ptr, lfdx_shift, lfdx_coef);
        float DzTxx = fd_macdrp_ptr(Txx_ptr, lfdz_shift, lfdz_coef);
        float DxTzz = fd_macdrp_ptr(Tzz_ptr, lfdx_shift, lfdx_coef);
        float DzTzz = fd_macdrp_ptr(Tzz_ptr, lfdz_shift, lfdz_coef);
        float DxTxz = fd_macdrp_ptr(Txz_ptr, lfdx_shift, lfdx_coef);
        float DzTxz = fd_macdrp_ptr(Txz_ptr, lfdz_shift, lfdz_coef);
        float xix = xi_x[iptr];
        float xiz = xi_z[iptr];
        float ztx = zt_x[iptr];
        float ztz = zt_z[iptr];
        float slw_l = slw_r[iptr];
        float c11_l = c11_r[iptr];
        float c13_l = c13_r[iptr];
        float c15_l = c15_r[iptr];
        float c33_l = c33_r[iptr];
        float c35_l = c35_r[iptr];
        float c55_l = c55_r[iptr];
        hVx[iptr] = slw_l * (xix * DxTxx + xiz * DxTxz + ztx * DzTxx +
                             ztz * DzTxz);
        hVz[iptr] = slw_l * (xix * DxTxz + xiz * DxTzz + ztx * DzTxz +
                             ztz * DzTzz);
        hTxx[iptr] = (c11_l * xix + c15_l * xiz) * DxVx +
                     (c15_l * xix + c13_l * xiz) * DxVz +
                     (c11_l * ztx + c15_l * ztz) * DzVx +
                     (c15_l * ztx + c13_l * ztz) * DzVz;
        hTzz[iptr] = (c13_l * xix + c35_l * xiz) * DxVx +
                     (c35_l * xix + c33_l * xiz) * DxVz +
                     (c13_l * ztx + c35_l * ztz) * DzVx +
                     (c35_l * ztx + c33_l * ztz) * DzVz;
        hTxz[iptr] = (c15_l * xix + c55_l * xiz) * DxVx +
                     (c55_l * xix + c35_l * xiz) * DxVz +
                     (c15_l * ztx + c55_l * ztz) * DzVx +
                     (c55_l * ztx + c35_l * ztz) * DzVz;
        iptr += 1;
      }
    }
  }

  // Free surface at z2
  if (bdry.is_sides_free[1][1] == 1) {
    rhs_timg_z2(Txx, Tzz, Txz, hVx, hVz, fdx_inn, fdz_ops[3]);
    if (md.kind == MediumKind::ElasticVti) {
      rhs_vlow_z2_vti(Vx, Vz, hTxx, hTzz, hTxz, fdx_inn, fdz_ops);
    } else if (md.kind == MediumKind::ElasticAniso) {
      rhs_vlow_z2_aniso(Vx, Vz, hTxx, hTzz, hTxz, fdx_inn, fdz_ops);
    } else {
      rhs_vlow_z2(Vx, Vz, hTxx, hTzz, hTxz, fdx_inn, fdz_ops);
    }
  }

  // CFS-PML
  if (bdry.is_enable_pml == 1) {
    if (md.kind == MediumKind::ElasticVti) {
      rhs_cfspml_vti(Vx, Vz, Txx, Tzz, Txz, hVx, hVz, hTxx, hTzz, hTxz,
                     fdx_inn, fdz_ops[3], istage);
    } else if (md.kind == MediumKind::ElasticAniso) {
      rhs_cfspml_aniso(Vx, Vz, Txx, Tzz, Txz, hVx, hVz, hTxx, hTzz, hTxz,
                       fdx_inn, fdz_ops[3], istage);
    } else {
      rhs_cfspml(Vx, Vz, Txx, Tzz, Txz, hVx, hVz, hTxx, hTzz, hTxz, fdx_inn,
                 fdz_ops[3], istage);
    }
  }

  // Viscoelastic GMB attenuation memory variables
  if (md.kind == MediumKind::ViscoelasticIso &&
      md.visco_kind == ViscoKind::GMB) {
    rhs_vis_atten(w_cur, hTxx, hTzz, hTxz);
  }

  // Source term
  if (src.total_number > 0) {
    rhs_source(hVx, hVz, hTxx, hTzz, hTxz);
  }
}

void RunContext::zero_edge(float* w4d) {
  const Grid& g = gd;
  for (int icmp = 0; icmp < ncmp; icmp++) {
    float* var = w4d + static_cast<size_t>(icmp) * siz_icmp;
    for (int k = 0; k < g.nk1; k++) {
      size_t iptr_k = static_cast<size_t>(k) * g.siz_iz;
      for (int i = 0; i < g.nx; i++) {
        var[iptr_k + static_cast<size_t>(i)] = 0.0f;
      }
    }
    for (int k = g.nk2 + 1; k < g.nz; k++) {
      size_t iptr_k = static_cast<size_t>(k) * g.siz_iz;
      for (int i = 0; i < g.nx; i++) {
        var[iptr_k + static_cast<size_t>(i)] = 0.0f;
      }
    }
    for (int k = g.nk1; k <= g.nk2; k++) {
      size_t iptr_k = static_cast<size_t>(k) * g.siz_iz;
      for (int i = 0; i < g.ni1; i++) {
        var[iptr_k + static_cast<size_t>(i)] = 0.0f;
      }
    }
    for (int k = g.nk1; k <= g.nk2; k++) {
      size_t iptr_k = static_cast<size_t>(k) * g.siz_iz;
      for (int i = g.ni2 + 1; i < g.nx; i++) {
        var[iptr_k + static_cast<size_t>(i)] = 0.0f;
      }
    }
  }
}

} // namespace

SimResult run_simulation(Grid& gd, Medium& md, Source& src,
                         const SimulationParams& params,
                         const FdScheme& fd) {
  SimResult res;
  const bool is_acoustic = (md.kind == MediumKind::AcousticIso);
  int ncmp = 5;
  if (is_acoustic) {
    ncmp = 3;
  } else if (md.kind == MediumKind::ViscoelasticIso &&
             md.visco_kind == ViscoKind::GMB) {
    ncmp = 5 + 3 * md.nmaxwell;
  }
  res.ncmp = ncmp;
  res.medium_type = static_cast<int>(md.kind);
  res.visco_type = static_cast<int>(md.visco_kind);
  res.nt_total = params.nt_total;
  res.cmp_names.clear();
  res.cmp_names.push_back("Vx");
  res.cmp_names.push_back("Vz");
  if (is_acoustic) {
    res.cmp_names.push_back("P");
  } else {
    res.cmp_names.push_back("Txx");
    res.cmp_names.push_back("Tzz");
    res.cmp_names.push_back("Txz");
    if (md.kind == MediumKind::ViscoelasticIso &&
        md.visco_kind == ViscoKind::GMB) {
      for (int n = 0; n < md.nmaxwell; n++) {
        std::string suf = std::to_string(n + 1);
        res.cmp_names.push_back("Jxx" + suf);
        res.cmp_names.push_back("Jzz" + suf);
        res.cmp_names.push_back("Jxz" + suf);
      }
    }
  }

  const float dt = params.dt;
  const int nt_total = params.nt_total;
  const float t0 = params.t0;
  const size_t siz_icmp = gd.siz_icmp;
  const size_t siz_ilevel = static_cast<size_t>(ncmp) * siz_icmp;
  const int max_nt = nt_total;
  const bool has_strain_sac =
      (md.kind == MediumKind::ElasticIso);

  // Setup receivers
  for (size_t ir = 0; ir < params.stations.size(); ir++) {
    const StationInput& st = params.stations[ir];
    float rx = st.x;
    float rz = st.z;
    int is_coord = st.is_coord;
    int is_depth = st.is_depth;
    int ix = 0, iz = 0;
    float rx_inc = 0.0f, rz_inc = 0.0f;

    if (is_coord == 0) {
      rx = rx + static_cast<float>(gd.fdx_nghosts);
      rz = rz + static_cast<float>(gd.fdz_nghosts);
      if (is_depth == 1) {
        rz = static_cast<float>(gd.nk2) - rz +
             static_cast<float>(gd.fdz_nghosts);
      }
      ix = static_cast<int>(rx + 0.0);
      iz = static_cast<int>(rz + 0.0);
      rx_inc = rx - ix;
      rz_inc = rz - iz;
    } else {
      if (is_depth == 1) {
        gd.depth_to_axis(rx, rz);
      }
      gd.coord_to_local_indx(rx, rz, ix, iz, rx_inc, rz_inc);
      if (rx_inc < 0.0f) {
        rx_inc = 1.0f + rx_inc;
        ix -= 1;
      }
      if (rz_inc < 0.0f) {
        rz_inc = 1.0f + rz_inc;
        iz -= 1;
      }
    }

    if (gd.lindx_is_inner(ix, iz) == 1) {
      if (is_coord == 0) {
        rx = gd.coord_get_x(ix, iz);
        rz = gd.coord_get_z(ix, iz);
      }
      ReceiverResult one;
      one.name = st.name;
      one.x = rx;
      one.z = rz;
      one.i = ix;
      one.k = iz;
      one.di = rx_inc;
      one.dk = rz_inc;
      one.indx1d[0] = ix + iz * static_cast<int>(gd.siz_iz);
      one.indx1d[1] = ix + 1 + iz * static_cast<int>(gd.siz_iz);
      one.indx1d[2] = ix + (iz + 1) * static_cast<int>(gd.siz_iz);
      one.indx1d[3] = ix + 1 + (iz + 1) * static_cast<int>(gd.siz_iz);
      one.seismo.assign(static_cast<size_t>(ncmp) * max_nt, 0.0f);
      if (md.kind == MediumKind::ElasticIso ||
          md.kind == MediumKind::ViscoelasticIso) {
        one.lam0 = md.lambda[one.indx1d[0]];
        one.mu0 = md.mu[one.indx1d[0]];
      } else {
        one.lam0 = 0.0f;
        one.mu0 = 0.0f;
      }
      res.receivers.push_back(std::move(one));
    } else {
      std::printf("#########         ########\n");
      std::printf("######### Warning ########\n");
      std::printf("#########         ########\n");
      std::printf(
          "recv number %d physical coordinates are outside calculation area "
          "!\n",
          static_cast<int>(ir));
    }
  }

  // Setup lines
  for (size_t n = 0; n < params.lines.size(); n++) {
    const LineInput& li = params.lines[n];
    int nr = 0;
    for (int ipt = 0; ipt < li.count; ipt++) {
      int gi = li.start_i + ipt * li.inc_i;
      int gk = li.start_k + ipt * li.inc_k;
      if (gd.pindx_is_inner(gi, gk)) nr++;
    }
    if (nr > 0) {
      LineResult line;
      line.name = li.name;
      line.seq = static_cast<int>(n);
      line.nr = nr;
      line.recv_seq.assign(nr, 0);
      line.recv_iptr.assign(nr, 0);
      line.recv_x.assign(nr, 0.0f);
      line.recv_z.assign(nr, 0.0f);
      line.seismo.assign(static_cast<size_t>(nr) * ncmp * max_nt, 0.0f);
      int ir_line = 0;
      for (int ipt = 0; ipt < li.count; ipt++) {
        int gi = li.start_i + ipt * li.inc_i;
        int gk = li.start_k + ipt * li.inc_k;
        if (gd.pindx_is_inner(gi, gk)) {
          int i = gi + gd.fdx_nghosts;
          int k = gk + gd.fdz_nghosts;
          int iptr = i + k * static_cast<int>(gd.siz_iz);
          line.recv_seq[ir_line] = ipt;
          line.recv_iptr[ir_line] = iptr;
          line.recv_x[ir_line] = gd.coord_get_x(i, k);
          line.recv_z[ir_line] = gd.coord_get_z(i, k);
          ir_line++;
        }
      }
      res.lines.push_back(std::move(line));
    }
  }

  // Setup snapshots
  for (size_t n = 0; n < params.snapshots.size(); n++) {
    const SnapshotInput& si = params.snapshots[n];
    if (si.save_strain == 1 &&
        (md.kind == MediumKind::ElasticVti ||
         md.kind == MediumKind::ElasticAniso)) {
      throw std::runtime_error(
          "snapshot save_strain is not supported for VTI/anisotropic media");
    }
    int gk1 = -1, ngk = 0, k_in_nc = 0;
    for (int n3 = 0; n3 < si.count_k; n3++) {
      int gk = si.start_k + n3 * si.inc_k;
      if (gd.pindx_is_inner_k(gk) == 1) {
        if (gk1 == -1) {
          gk1 = gk;
          k_in_nc = n3;
        }
        ngk++;
      }
      if (gk > gd.nk - 1) break;
    }
    int gi1 = -1, ngi = 0, i_in_nc = 0;
    for (int n1 = 0; n1 < si.count_i; n1++) {
      int gi = si.start_i + n1 * si.inc_i;
      if (gd.pindx_is_inner_i(gi) == 1) {
        if (gi1 == -1) {
          gi1 = gi;
          i_in_nc = n1;
        }
        ngi++;
      }
      if (gi > gd.ni - 1) break;
    }
    if (ngi > 0 && ngk > 0) {
      SnapshotResult snap;
      snap.name = si.name;
      snap.i1 = gi1 + gd.fdx_nghosts;
      snap.k1 = gk1 + gd.fdz_nghosts;
      snap.ni = ngi;
      snap.nk = ngk;
      snap.di = si.inc_i;
      snap.dk = si.inc_k;
      snap.it1 = si.time_start;
      snap.dit = si.time_incre;
      snap.out_vel = si.save_velocity;
      snap.out_stress = si.save_stress;
      snap.out_strain = si.save_strain;
      snap.is_acoustic = is_acoustic ? 1 : 0;
      snap.i1_to_glob = i_in_nc;
      snap.k1_to_glob = k_in_nc;
      res.snapshots.push_back(std::move(snap));
    }
  }
  res.active_snapshots = static_cast<int>(res.snapshots.size());

  // Boundaries
  Boundary bdry_holder;
  bdry_holder.init(gd, params.boundary, dt, is_acoustic ? 3 : 5);
  if (bdry_holder.is_sides_free[1][1] == 1 && !is_acoustic) {
    bdry_holder.calc_free_matrix(gd, md);
  }

  md.rho_to_slow();

  // Allocate wavefield: pre/tmp/rhs/end levels
  std::vector<float> wav(4 * siz_ilevel, 0.0f);
  float* w_pre = wav.data();
  float* w_tmp = wav.data() + siz_ilevel;
  float* w_rhs = wav.data() + 2 * siz_ilevel;
  float* w_end = wav.data() + 3 * siz_ilevel;

  RunContext ctx(gd, md, src, fd, params, std::move(bdry_holder), w_pre,
                 w_tmp, w_rhs, w_end, ncmp);

  // Time loop
  for (int it = 0; it < nt_total; it++) {
    float t_cur = it * dt + t0;
    float t_end = t_cur + dt;
    int ipair = it % fd.num_of_pairs;

    for (int istage = 0; istage < fd.num_rk_stages; istage++) {
      float* w_cur;
      if (istage == 0) {
        w_cur = w_pre;
      } else {
        w_cur = w_tmp;
      }

      src.set_time(it, istage);

      const FdOp& fdx_op = fd.pair_fdx_op[ipair][istage][0];
      const FdOp* fdz_ops = fd.pair_fdz_op[ipair][istage];
      ctx.onestage(w_cur, fdx_op, fdz_ops, istage);

      if (istage == 0) {
        float coef_a = fd.rk_a[istage] * dt;
        float coef_b = fd.rk_b[istage] * dt;
        for (size_t iptr = 0; iptr < siz_ilevel; iptr++) {
          w_tmp[iptr] = w_pre[iptr] + coef_a * w_rhs[iptr];
        }
        if (ctx.bdry.is_enable_pml == 1) {
          for (int idim = 0; idim < 2; idim++) {
            for (int iside = 0; iside < 2; iside++) {
              if (ctx.bdry.is_sides_pml[idim][iside] == 1) {
                PmlSide& ps = ctx.bdry.pml[idim][iside];
                float* pre = ps.aux_level(ps.pre_lvl);
                float* tmp = ps.aux_level(1);
                float* rhs = ps.aux_level(2);
                for (size_t iptr = 0; iptr < ps.aux_siz_ilevel; iptr++) {
                  tmp[iptr] = pre[iptr] + coef_a * rhs[iptr];
                }
              }
            }
          }
        }
        for (size_t iptr = 0; iptr < siz_ilevel; iptr++) {
          w_end[iptr] = w_pre[iptr] + coef_b * w_rhs[iptr];
        }
        if (ctx.bdry.is_enable_pml == 1) {
          for (int idim = 0; idim < 2; idim++) {
            for (int iside = 0; iside < 2; iside++) {
              if (ctx.bdry.is_sides_pml[idim][iside] == 1) {
                PmlSide& ps = ctx.bdry.pml[idim][iside];
                float* pre = ps.aux_level(ps.pre_lvl);
                float* rhs = ps.aux_level(2);
                float* end = ps.aux_level(ps.end_lvl);
                for (size_t iptr = 0; iptr < ps.aux_siz_ilevel; iptr++) {
                  end[iptr] = pre[iptr] + coef_b * rhs[iptr];
                }
              }
            }
          }
        }
      } else if (istage < fd.num_rk_stages - 1) {
        float coef_a = fd.rk_a[istage] * dt;
        float coef_b = fd.rk_b[istage] * dt;
        for (size_t iptr = 0; iptr < siz_ilevel; iptr++) {
          w_tmp[iptr] = w_pre[iptr] + coef_a * w_rhs[iptr];
        }
        if (ctx.bdry.is_enable_pml == 1) {
          for (int idim = 0; idim < 2; idim++) {
            for (int iside = 0; iside < 2; iside++) {
              if (ctx.bdry.is_sides_pml[idim][iside] == 1) {
                PmlSide& ps = ctx.bdry.pml[idim][iside];
                float* pre = ps.aux_level(ps.pre_lvl);
                float* tmp = ps.aux_level(1);
                float* rhs = ps.aux_level(2);
                for (size_t iptr = 0; iptr < ps.aux_siz_ilevel; iptr++) {
                  tmp[iptr] = pre[iptr] + coef_a * rhs[iptr];
                }
              }
            }
          }
        }
        for (size_t iptr = 0; iptr < siz_ilevel; iptr++) {
          w_end[iptr] += coef_b * w_rhs[iptr];
        }
        if (ctx.bdry.is_enable_pml == 1) {
          for (int idim = 0; idim < 2; idim++) {
            for (int iside = 0; iside < 2; iside++) {
              if (ctx.bdry.is_sides_pml[idim][iside] == 1) {
                PmlSide& ps = ctx.bdry.pml[idim][iside];
                float* rhs = ps.aux_level(2);
                float* end = ps.aux_level(ps.end_lvl);
                for (size_t iptr = 0; iptr < ps.aux_siz_ilevel; iptr++) {
                  end[iptr] += coef_b * rhs[iptr];
                }
              }
            }
          }
        }
      } else {
        float coef_b = fd.rk_b[istage] * dt;
        for (size_t iptr = 0; iptr < siz_ilevel; iptr++) {
          w_end[iptr] += coef_b * w_rhs[iptr];
        }
        if (md.kind == MediumKind::ViscoelasticIso &&
            md.visco_kind == ViscoKind::Graves) {
          float coef = -static_cast<float>(
              PI_D * static_cast<double>(md.visco_Qs_freq) *
              static_cast<double>(dt));
          for (int icmp = 0; icmp < ncmp; icmp++) {
            float* var = w_end + static_cast<size_t>(icmp) * siz_icmp;
            for (int k = gd.nk1; k <= gd.nk2; k++) {
              for (int i = gd.ni1; i <= gd.ni2; i++) {
                size_t iptr = static_cast<size_t>(i) +
                              static_cast<size_t>(k) * gd.siz_iz;
                float Qatt = expf(coef / ctx.Qs[iptr]);
                var[iptr] *= Qatt;
              }
            }
          }
        }
        if (ctx.bdry.is_enable_pml == 1) {
          for (int idim = 0; idim < 2; idim++) {
            for (int iside = 0; iside < 2; iside++) {
              if (ctx.bdry.is_sides_pml[idim][iside] == 1) {
                PmlSide& ps = ctx.bdry.pml[idim][iside];
                float* rhs = ps.aux_level(2);
                float* end = ps.aux_level(ps.end_lvl);
                for (size_t iptr = 0; iptr < ps.aux_siz_ilevel; iptr++) {
                  end[iptr] += coef_b * rhs[iptr];
                }
              }
            }
          }
        }
      }
    }

    // Apply ABLEXP damping
    if (ctx.bdry.is_enable_ablexp == 1) {
      ctx.bdry.apply_ablexp(w_end, ncmp, siz_icmp);
    }

    // Receiver sampling
    for (size_t ir = 0; ir < res.receivers.size(); ir++) {
      ReceiverResult& r = res.receivers[ir];
      float Lx2 = r.di;
      float Lx1 = 1.0f - Lx2;
      float Lz2 = r.dk;
      float Lz1 = 1.0f - Lz2;
      for (int icmp = 0; icmp < ncmp; icmp++) {
        int iptr_sta = icmp * max_nt + it;
        size_t iptr_cmp = static_cast<size_t>(icmp) * siz_icmp;
        r.seismo[iptr_sta] =
            w_end[iptr_cmp + r.indx1d[0]] * Lx1 * Lz1 +
            w_end[iptr_cmp + r.indx1d[1]] * Lx2 * Lz1 +
            w_end[iptr_cmp + r.indx1d[2]] * Lx1 * Lz2 +
            w_end[iptr_cmp + r.indx1d[3]] * Lx2 * Lz2;
      }
    }

    // Line sampling
    for (size_t n = 0; n < res.lines.size(); n++) {
      LineResult& line = res.lines[n];
      for (int ir = 0; ir < line.nr; ir++) {
        int iptr = line.recv_iptr[ir];
        float* this_seismo =
            line.seismo.data() +
            static_cast<size_t>(ir) * ncmp * max_nt;
        for (int icmp = 0; icmp < ncmp; icmp++) {
          int iptr_seismo = icmp * max_nt + it;
          this_seismo[iptr_seismo] =
              w_end[static_cast<size_t>(icmp) * siz_icmp + iptr];
        }
      }
    }

    // Snapshots
    for (size_t n = 0; n < res.snapshots.size(); n++) {
      SnapshotResult& snap = res.snapshots[n];
      int snap_it1 = snap.it1;
      int snap_dit = snap.dit;
      int snap_it_mod = (it - snap_it1) % snap_dit;
      int snap_it_num = (it - snap_it1) / snap_dit;
      int snap_nt_total = (nt_total - snap_it1) / snap_dit;
      if (it >= snap_it1 && snap_it_num <= snap_nt_total &&
          snap_it_mod == 0) {
        snap.times.push_back(t_end);
        size_t frame_elems =
            static_cast<size_t>(snap.ni) * static_cast<size_t>(snap.nk);
        auto pack_frame = [&](const float* comp, std::vector<float>& out) {
          size_t old = out.size();
          out.resize(old + frame_elems);
          float* dst = out.data() + old;
          size_t idx = 0;
          for (int n3 = 0; n3 < snap.nk; n3++) {
            int k = snap.k1 + n3 * snap.dk;
            for (int n1 = 0; n1 < snap.ni; n1++) {
              int i = snap.i1 + n1 * snap.di;
              size_t iptr = static_cast<size_t>(i) +
                            static_cast<size_t>(k) * gd.siz_iz;
              dst[idx++] = comp[iptr];
            }
          }
        };
        const float* Vx_p = w_end + 0 * siz_icmp;
        const float* Vz_p = w_end + 1 * siz_icmp;
        const float* Txx_p = w_end + 2 * siz_icmp;
        const float* Tzz_p = (is_acoustic ? w_end + 2 * siz_icmp
                                          : w_end + 3 * siz_icmp);
        const float* Txz_p = (is_acoustic ? w_end + 2 * siz_icmp
                                          : w_end + 4 * siz_icmp);
        if (snap.out_vel == 1) {
          pack_frame(Vx_p, snap.Vx);
          pack_frame(Vz_p, snap.Vz);
        }
        if (snap.out_stress == 1) {
          if (is_acoustic) {
            pack_frame(Txx_p, snap.Tii);
          } else {
            pack_frame(Txx_p, snap.Txx);
            pack_frame(Tzz_p, snap.Tzz);
            pack_frame(Txz_p, snap.Txz);
          }
        }
        if (snap.out_strain == 1 && !is_acoustic) {
          size_t old = snap.Exx.size();
          snap.Exx.resize(old + frame_elems);
          snap.Ezz.resize(old + frame_elems);
          snap.Exz.resize(old + frame_elems);
          float* dst_exx = snap.Exx.data() + old;
          float* dst_ezz = snap.Ezz.data() + old;
          float* dst_exz = snap.Exz.data() + old;
          size_t idx = 0;
          for (int n3 = 0; n3 < snap.nk; n3++) {
            int k = snap.k1 + n3 * snap.dk;
            for (int n1 = 0; n1 < snap.ni; n1++) {
              int i = snap.i1 + n1 * snap.di;
              size_t iptr = static_cast<size_t>(i) +
                            static_cast<size_t>(k) * gd.siz_iz;
              float lam_l = ctx.lam[iptr];
              float mu_l = ctx.mu[iptr];
              float E1 = (lam_l + mu_l) /
                         (mu_l * (3.0 * lam_l + 2.0f * mu_l));
              float E2 = -lam_l /
                         (2.0 * mu_l * (3.0 * lam_l + 2.0f * mu_l));
              float E3 = 1.0 / mu_l;
              float E0 = E2 * (Txx_p[iptr] + Tzz_p[iptr]);
              dst_exx[idx] = E0 - (E2 - E1) * Txx_p[iptr];
              dst_ezz[idx] = E0 - (E2 - E1) * Tzz_p[iptr];
              dst_exz[idx] = 0.5 * E3 * Txz_p[iptr];
              idx++;
            }
          }
        }
      }
    }

    ctx.zero_edge(w_rhs);

    float* tmp_swap = w_pre;
    w_pre = w_end;
    w_end = tmp_swap;

    if (ctx.bdry.is_enable_pml == 1) {
      for (int idim = 0; idim < 2; idim++) {
        for (int iside = 0; iside < 2; iside++) {
          if (ctx.bdry.is_sides_pml[idim][iside] == 1) {
            PmlSide& ps = ctx.bdry.pml[idim][iside];
            int t = ps.pre_lvl;
            ps.pre_lvl = ps.end_lvl;
            ps.end_lvl = t;
          }
        }
      }
    }
  }

  (void)has_strain_sac;
  return res;
}

} // namespace cgfd2d
