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

template <int N = kMaxStencil>
inline float fd_macdrp_ptr(const float* __restrict__ var, long idx,
                           const int* __restrict__ shift,
                           const float* __restrict__ coef) {
  static_assert(N >= 1 && N <= kMaxStencil, "stencil length out of range");
  float deriv = coef[0] * var[idx + shift[0]];
  if constexpr (N > 1) deriv += coef[1] * var[idx + shift[1]];
  if constexpr (N > 2) deriv += coef[2] * var[idx + shift[2]];
  if constexpr (N > 3) deriv += coef[3] * var[idx + shift[3]];
  if constexpr (N > 4) deriv += coef[4] * var[idx + shift[4]];
  return deriv;
}

// Named pointers to the wavefield components and their right-hand-side
// buffers.  Component layout in a wavefield level is:
//   elastic: Vx, Vz, Txx, Tzz, Txz [, viscoelastic memory variables...]
//   acoustic: Vx, Vz, P
struct WavefieldView {
  float* vx = nullptr;
  float* vz = nullptr;
  float* txx = nullptr;
  float* tzz = nullptr;
  float* txz = nullptr;
  float* p = nullptr;
  float* rhs_vx = nullptr;
  float* rhs_vz = nullptr;
  float* rhs_txx = nullptr;
  float* rhs_tzz = nullptr;
  float* rhs_txz = nullptr;
  float* rhs_p = nullptr;
};

struct PolicyPoint {
  const float* lam = nullptr;
  const float* mu = nullptr;
  const float* slw = nullptr;
  const float* kappa = nullptr;
  const float* c11 = nullptr;
  const float* c13 = nullptr;
  const float* c15 = nullptr;
  const float* c33 = nullptr;
  const float* c35 = nullptr;
  const float* c55 = nullptr;
};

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
  float* __restrict__ w_rhs;
  float* w_end;
  int ncmp;
  size_t siz_icmp;
  size_t siz_ilevel;
  const float* __restrict__ lam;
  const float* __restrict__ mu;
  const float* __restrict__ slw;
  const float* __restrict__ kappa;
  const float* __restrict__ c11;
  const float* __restrict__ c13;
  const float* __restrict__ c15;
  const float* __restrict__ c33;
  const float* __restrict__ c35;
  const float* __restrict__ c55;
  const float* __restrict__ Qs;
  const float* __restrict__ jac;
  const float* __restrict__ xi_x;
  const float* __restrict__ xi_z;
  const float* __restrict__ zt_x;
  const float* __restrict__ zt_z;
  WavefieldView rhs_view;

  static WavefieldView split_wavefield(float* base, size_t siz_icmp,
                                        int ncmp) {
    WavefieldView v;
    v.vx = base;
    v.vz = base + siz_icmp;
    if (ncmp == 3) {
      v.p = base + 2 * siz_icmp;
    } else {
      v.txx = base + 2 * siz_icmp;
      v.tzz = base + 3 * siz_icmp;
      v.txz = base + 4 * siz_icmp;
    }
    return v;
  }

  WavefieldView wavefield(float* base) const {
    WavefieldView v = split_wavefield(base, siz_icmp, ncmp);
    v.rhs_vx = rhs_view.vx;
    v.rhs_vz = rhs_view.vz;
    v.rhs_txx = rhs_view.txx;
    v.rhs_tzz = rhs_view.tzz;
    v.rhs_txz = rhs_view.txz;
    v.rhs_p = rhs_view.p;
    return v;
  }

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
        slw(m.slowness.data()),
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
        zt_z(g.zeta_z.data()) {
    rhs_view = split_wavefield(w_rhs, siz_icmp, ncmp);
  }

  PolicyPoint policy_point() const {
    PolicyPoint p;
    p.lam = lam;
    p.mu = mu;
    p.slw = slw;
    p.kappa = kappa;
    p.c11 = c11;
    p.c13 = c13;
    p.c15 = c15;
    p.c33 = c33;
    p.c35 = c35;
    p.c55 = c55;
    return p;
  }

  void onestage(float* __restrict__ w_cur, const FdOp& fdx_inn,
                const FdOp* fdz_ops, int istage);
  void zero_edge(float* __restrict__ w4d);
};

} // namespace detail
} // namespace cgfd2d
