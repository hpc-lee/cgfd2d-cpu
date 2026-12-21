#pragma once

#include <cmath>
#include <cstdio>
#include <stdexcept>
#include <utility>

#include "cgfd2d/solver.hpp"

namespace cgfd2d {
namespace detail {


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

} // namespace detail
} // namespace cgfd2d
