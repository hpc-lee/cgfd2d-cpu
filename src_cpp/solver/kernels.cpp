#include "run_context.hpp"

#include <cmath>
#include <cstdio>
#include <stdexcept>

#include "media_policy.hpp"

namespace cgfd2d {
namespace detail {
namespace {

// ---------------------------------------------------------------------------
// Free-surface boundary helpers (boundary geometry and branches only; media
// constitutive behavior is supplied by Policy where coefficients are needed).
// ---------------------------------------------------------------------------
void free_surface_pressure_mirror(RunContext& ctx,
                                  float* __restrict__ w_cur) {
  const Grid& g = ctx.gd;
  const int ni1 = g.ni1, ni2 = g.ni2, nk2 = g.nk2;
  const size_t siz_iz = g.siz_iz;
  float* P = ctx.wavefield(w_cur).p;
  size_t iptr = static_cast<size_t>(nk2) * siz_iz + static_cast<size_t>(ni1);
  for (int i = ni1; i <= ni2; i++) {
    P[iptr] = 0.0f;
    iptr += 1;
  }
  for (int k = nk2 + 1; k < g.nz; k++) {
    int k_phy = nk2 - (k - nk2);
    size_t iptr_gho = static_cast<size_t>(k) * siz_iz +
                      static_cast<size_t>(ni1);
    size_t iptr_phy = static_cast<size_t>(k_phy) * siz_iz +
                      static_cast<size_t>(ni1);
    for (int i = ni1; i <= ni2; i++) {
      P[iptr_gho] = -P[iptr_phy];
      iptr_gho += 1;
      iptr_phy += 1;
    }
  }
}

void free_surface_velocity_correction(RunContext& ctx,
                                      float* __restrict__ w_cur,
                                      const FdOp& fdx_inn,
                                      const FdOp& fdz_inn) {
  const Grid& g = ctx.gd;
  const int ni1 = g.ni1, ni2 = g.ni2, nk2 = g.nk2;
  const size_t siz_iz = g.siz_iz;
  const WavefieldView view = ctx.wavefield(w_cur);
  const float* Txx = view.txx;
  const float* Tzz = view.tzz;
  const float* Txz = view.txz;
  float* hVx = view.rhs_vx;
  float* hVz = view.rhs_vz;
  const float* slw = ctx.slw;
  const float* jac = ctx.jac;
  const float* xi_x = ctx.xi_x;
  const float* xi_z = ctx.xi_z;
  const float* zt_x = ctx.zt_x;
  const float* zt_z = ctx.zt_z;
  const int fdx_len = fdx_inn.total_len;
  const int fdz_len = fdz_inn.total_len;
  const int* fdx_indx = fdx_inn.indx.data();
  const int* fdz_indx = fdz_inn.indx.data();
  const float* lfdx_coef = fdx_inn.coef.data();
  const float* lfdz_coef = fdz_inn.coef.data();

  float vecxi[kMaxStencil];
  float veczt[kMaxStencil];
  int k_min = nk2 - fdz_indx[fdz_len - 1];

  for (int k = k_min; k <= nk2; k++) {
    int n_free = nk2 - k - fdz_indx[0];
    size_t iptr = static_cast<size_t>(k) * siz_iz + static_cast<size_t>(ni1);
    for (int i = ni1; i <= ni2; i++, iptr++) {
      float slwjac = slw[iptr] / jac[iptr];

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
    }
  }
}

// ---------------------------------------------------------------------------
// Shared interior hot loops.  All elastic media use one implementation and
// obtain stress rates from Policy; acoustic uses the scalar policy update.
// Each row is passed to a helper with restrict-qualified pointer parameters
// so the compiler can vectorize the inner loop without a pragma.
// ---------------------------------------------------------------------------
template <typename Policy>
__attribute__((noinline)) void interior_acoustic_row(
    const float* __restrict__ kappa, const float* __restrict__ slw,
    const float* __restrict__ Vx, const float* __restrict__ Vz,
    const float* __restrict__ P, float* __restrict__ hVx,
    float* __restrict__ hVz, float* __restrict__ hP,
    const float* __restrict__ xi_x, const float* __restrict__ xi_z,
    const float* __restrict__ zt_x, const float* __restrict__ zt_z,
    const int* __restrict__ lfdx_shift, const int* __restrict__ lfdz_shift,
    const float* __restrict__ lfdx_coef, const float* __restrict__ lfdz_coef,
    int count) {
  PolicyPoint mat;
  mat.kappa = kappa;
  mat.slw = slw;
  for (int i = 0; i < count; i++) {
    float DxVx = fd_macdrp_ptr<kMaxStencil>(Vx, i, lfdx_shift, lfdx_coef);
    float DzVx = fd_macdrp_ptr<kMaxStencil>(Vx, i, lfdz_shift, lfdz_coef);
    float DxVz = fd_macdrp_ptr<kMaxStencil>(Vz, i, lfdx_shift, lfdx_coef);
    float DzVz = fd_macdrp_ptr<kMaxStencil>(Vz, i, lfdz_shift, lfdz_coef);
    float DxP = fd_macdrp_ptr<kMaxStencil>(P, i, lfdx_shift, lfdx_coef);
    float DzP = fd_macdrp_ptr<kMaxStencil>(P, i, lfdz_shift, lfdz_coef);
    float xix = xi_x[i];
    float xiz = xi_z[i];
    float ztx = zt_x[i];
    float ztz = zt_z[i];
    float hVx_l = 0.0f, hVz_l = 0.0f, hP_l = 0.0f;
    Policy::acoustic_update(mat, i, xix, xiz, ztx, ztz, DxVx, DzVx, DxVz,
                            DzVz, DxP, DzP, hVx_l, hVz_l, hP_l);
    hVx[i] = hVx_l;
    hVz[i] = hVz_l;
    hP[i] = hP_l;
  }
}

template <typename Policy>
__attribute__((noinline)) void interior_elastic_row(
    const float* __restrict__ lam, const float* __restrict__ mu,
    const float* __restrict__ c11, const float* __restrict__ c13,
    const float* __restrict__ c15, const float* __restrict__ c33,
    const float* __restrict__ c35, const float* __restrict__ c55,
    const float* __restrict__ slw, const float* __restrict__ Vx,
    const float* __restrict__ Vz, const float* __restrict__ Txx,
    const float* __restrict__ Tzz, const float* __restrict__ Txz,
    float* __restrict__ hVx, float* __restrict__ hVz,
    float* __restrict__ hTxx, float* __restrict__ hTzz,
    float* __restrict__ hTxz, const float* __restrict__ xi_x,
    const float* __restrict__ xi_z, const float* __restrict__ zt_x,
    const float* __restrict__ zt_z, const int* __restrict__ lfdx_shift,
    const int* __restrict__ lfdz_shift, const float* __restrict__ lfdx_coef,
    const float* __restrict__ lfdz_coef, int count) {
  PolicyPoint mat;
  mat.lam = lam;
  mat.mu = mu;
  mat.c11 = c11;
  mat.c13 = c13;
  mat.c15 = c15;
  mat.c33 = c33;
  mat.c35 = c35;
  mat.c55 = c55;
  mat.slw = slw;
  for (int i = 0; i < count; i++) {
    float DxVx = fd_macdrp_ptr<kMaxStencil>(Vx, i, lfdx_shift, lfdx_coef);
    float DzVx = fd_macdrp_ptr<kMaxStencil>(Vx, i, lfdz_shift, lfdz_coef);
    float DxVz = fd_macdrp_ptr<kMaxStencil>(Vz, i, lfdx_shift, lfdx_coef);
    float DzVz = fd_macdrp_ptr<kMaxStencil>(Vz, i, lfdz_shift, lfdz_coef);
    float DxTxx = fd_macdrp_ptr<kMaxStencil>(Txx, i, lfdx_shift, lfdx_coef);
    float DzTxx = fd_macdrp_ptr<kMaxStencil>(Txx, i, lfdz_shift, lfdz_coef);
    float DxTzz = fd_macdrp_ptr<kMaxStencil>(Tzz, i, lfdx_shift, lfdx_coef);
    float DzTzz = fd_macdrp_ptr<kMaxStencil>(Tzz, i, lfdz_shift, lfdz_coef);
    float DxTxz = fd_macdrp_ptr<kMaxStencil>(Txz, i, lfdx_shift, lfdx_coef);
    float DzTxz = fd_macdrp_ptr<kMaxStencil>(Txz, i, lfdz_shift, lfdz_coef);
    float xix = xi_x[i];
    float xiz = xi_z[i];
    float ztx = zt_x[i];
    float ztz = zt_z[i];
    float slw_l = slw[i];
    hVx[i] = slw_l * (xix * DxTxx + xiz * DxTxz + ztx * DzTxx +
                      ztz * DzTxz);
    hVz[i] = slw_l * (xix * DxTxz + xiz * DxTzz + ztx * DzTxz +
                      ztz * DzTzz);
    float hTxx_l = 0.0f, hTzz_l = 0.0f, hTxz_l = 0.0f;
    Policy::stress_rates(mat, i, xix, xiz, ztx, ztz, DxVx, DzVx, DxVz, DzVz,
                         hTxx_l, hTzz_l, hTxz_l);
    hTxx[i] = hTxx_l;
    hTzz[i] = hTzz_l;
    hTxz[i] = hTxz_l;
  }
}

template <typename Policy>
void interior_kernel(RunContext& ctx, float* __restrict__ w_cur,
                     const FdOp& fdx_inn, const FdOp* fdz_ops) {
  const Grid& g = ctx.gd;
  const int ni1 = g.ni1, ni2 = g.ni2, nk1 = g.nk1, nk2 = g.nk2;
  const size_t siz_iz = g.siz_iz;
  const int fdx_len = fdx_inn.total_len;
  const int fdz_len = fdz_ops[3].total_len;
  int lfdx_shift[kMaxStencil], lfdz_shift[kMaxStencil];
  float lfdx_coef[kMaxStencil], lfdz_coef[kMaxStencil];
  for (int n = 0; n < fdx_len; n++) {
    lfdx_shift[n] = fdx_inn.indx[n];
    lfdx_coef[n] = fdx_inn.coef[n];
  }
  for (int n = 0; n < fdz_len; n++) {
    lfdz_shift[n] = static_cast<int>(
        static_cast<long>(fdz_ops[3].indx[n]) * static_cast<long>(siz_iz));
    lfdz_coef[n] = fdz_ops[3].coef[n];
  }

  const WavefieldView view = ctx.wavefield(w_cur);
  const int count = ni2 - ni1 + 1;
  for (int k = nk1; k <= nk2; k++) {
    size_t off = static_cast<size_t>(k) * siz_iz + static_cast<size_t>(ni1);
    if constexpr (Policy::kIsAcoustic) {
      interior_acoustic_row<Policy>(
          ctx.kappa + off, ctx.slw + off, view.vx + off, view.vz + off,
          view.p + off, view.rhs_vx + off, view.rhs_vz + off,
          view.rhs_p + off, ctx.xi_x + off, ctx.xi_z + off, ctx.zt_x + off,
          ctx.zt_z + off, lfdx_shift, lfdz_shift, lfdx_coef, lfdz_coef,
          count);
    } else {
      interior_elastic_row<Policy>(
          ctx.lam + off, ctx.mu + off, ctx.c11 + off, ctx.c13 + off,
          ctx.c15 + off, ctx.c33 + off, ctx.c35 + off, ctx.c55 + off,
          ctx.slw + off, view.vx + off, view.vz + off, view.txx + off,
          view.tzz + off, view.txz + off, view.rhs_vx + off, view.rhs_vz + off,
          view.rhs_txx + off, view.rhs_tzz + off, view.rhs_txz + off,
          ctx.xi_x + off, ctx.xi_z + off, ctx.zt_x + off, ctx.zt_z + off,
          lfdx_shift, lfdz_shift, lfdx_coef, lfdz_coef, count);
    }
  }
}

// ---------------------------------------------------------------------------
// Shared CFSPML boundary kernel.
// ---------------------------------------------------------------------------
template <typename Policy>
void cfspml_kernel(RunContext& ctx, float* __restrict__ w_cur,
                   const FdOp& fdx_inn,
                   const FdOp& fdz_inn, int istage) {
  const Grid& g = ctx.gd;
  const size_t siz_iz = g.siz_iz;
  const int fdx_len = fdx_inn.total_len;
  const int fdz_len = fdz_inn.total_len;
  int lfdx_shift[kMaxStencil], lfdz_shift[kMaxStencil];
  float lfdx_coef[kMaxStencil], lfdz_coef[kMaxStencil];
  for (int n = 0; n < fdx_len; n++) {
    lfdx_shift[n] = fdx_inn.indx[n];
    lfdx_coef[n] = fdx_inn.coef[n];
  }
  for (int n = 0; n < fdz_len; n++) {
    lfdz_shift[n] = static_cast<int>(
        static_cast<long>(fdz_inn.indx[n]) * static_cast<long>(siz_iz));
    lfdz_coef[n] = fdz_inn.coef[n];
  }
  const WavefieldView view = ctx.wavefield(w_cur);
  const float* vecVx2Vz = ctx.bdry.vecVx2Vz.data();
  const PolicyPoint mat = ctx.policy_point();

  float* Vx = view.vx;
  float* Vz = view.vz;
  float* hVx = view.rhs_vx;
  float* hVz = view.rhs_vz;
  float* Txx = view.txx;
  float* Tzz = view.tzz;
  float* Txz = view.txz;
  float* P = view.p;
  float* hTxx = view.rhs_txx;
  float* hTzz = view.rhs_tzz;
  float* hTxz = view.rhs_txz;
  float* hP = view.rhs_p;
  const float* slw = ctx.slw;
  const float* xi_x = ctx.xi_x;
  const float* xi_z = ctx.xi_z;
  const float* zt_x = ctx.zt_x;
  const float* zt_z = ctx.zt_z;

  for (int idim = 0; idim < 2; idim++) {
    for (int iside = 0; iside < 2; iside++) {
      if (ctx.bdry.is_sides_pml[idim][iside] == 0) continue;
      PmlSide& ps = ctx.bdry.pml[idim][iside];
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
      float* pml_S0 = abs_vars_cur + ps.aux_pos[2];
      float* pml_hVx = abs_vars_rhs + ps.aux_pos[0];
      float* pml_hVz = abs_vars_rhs + ps.aux_pos[1];
      float* pml_hS0 = abs_vars_rhs + ps.aux_pos[2];
      float* pml_S1 = nullptr;
      float* pml_S2 = nullptr;
      float* pml_hS1 = nullptr;
      float* pml_hS2 = nullptr;
      if constexpr (!Policy::kIsAcoustic) {
        pml_S1 = abs_vars_cur + ps.aux_pos[3];
        pml_S2 = abs_vars_cur + ps.aux_pos[4];
        pml_hS1 = abs_vars_rhs + ps.aux_pos[3];
        pml_hS2 = abs_vars_rhs + ps.aux_pos[4];
      }

      if (idim == 0) {
        long iptr_a = 0;
        if constexpr (Policy::kIsAcoustic) {
          for (int k = abs_nk1; k <= abs_nk2; k++) {
            size_t iptr = static_cast<size_t>(k) * siz_iz +
                          static_cast<size_t>(abs_ni1);
            for (int i = abs_ni1; i <= abs_ni2; i++, iptr++, iptr_a++) {
              int abs_i = i - abs_ni1;
              float coef_D = ptr_coef_D[abs_i];
              float coef_A = ptr_coef_A[abs_i];
              float coef_B = ptr_coef_B[abs_i];
              float coef_B_minus_1 = coef_B - 1.0f;
              float m1 = xi_x[iptr];
              float m2 = xi_z[iptr];
              float DxVx = fd_shift(Vx, static_cast<long>(iptr), fdx_len,
                                    lfdx_shift, lfdx_coef);
              float DxVz = fd_shift(Vz, static_cast<long>(iptr), fdx_len,
                                    lfdx_shift, lfdx_coef);
              float DxP = fd_shift(P, static_cast<long>(iptr), fdx_len,
                                   lfdx_shift, lfdx_coef);
              float hVx_rhs = 0.0f, hVz_rhs = 0.0f, hP_rhs = 0.0f;
              Policy::acoustic_directional(mat, iptr, m1, m2, DxVx, DxVz,
                                           DxP, hVx_rhs, hVz_rhs, hP_rhs);
              hVx[iptr] += coef_B_minus_1 * hVx_rhs - coef_B * pml_Vx[iptr_a];
              hVz[iptr] += coef_B_minus_1 * hVz_rhs - coef_B * pml_Vz[iptr_a];
              hP[iptr] += coef_B_minus_1 * hP_rhs - coef_B * pml_S0[iptr_a];
              pml_hVx[iptr_a] = coef_D * hVx_rhs - coef_A * pml_Vx[iptr_a];
              pml_hVz[iptr_a] = coef_D * hVz_rhs - coef_A * pml_Vz[iptr_a];
              pml_hS0[iptr_a] = coef_D * hP_rhs - coef_A * pml_S0[iptr_a];
            }
          }
        } else {
          const bool has_free_top = ctx.bdry.is_sides_free[1][1] == 1;
          const long row_len = static_cast<long>(abs_ni2 - abs_ni1 + 1);
          for (int k = abs_nk1; k <= abs_nk2; k++) {
            size_t row = static_cast<size_t>(k) * siz_iz +
                         static_cast<size_t>(abs_ni1);
            size_t iptr = row;
            for (int i = abs_ni1; i <= abs_ni2; i++, iptr++, iptr_a++) {
              int abs_i = i - abs_ni1;
              float coef_D = ptr_coef_D[abs_i];
              float coef_A = ptr_coef_A[abs_i];
              float coef_B = ptr_coef_B[abs_i];
              float coef_B_minus_1 = coef_B - 1.0f;
              float m1 = xi_x[iptr];
              float m2 = xi_z[iptr];
              float slw_l = slw[iptr];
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
              float hVx_rhs = slw_l * (m1 * DxTxx + m2 * DxTxz);
              float hVz_rhs = slw_l * (m1 * DxTxz + m2 * DxTzz);
              float hTxx_rhs = 0.0f, hTzz_rhs = 0.0f, hTxz_rhs = 0.0f;
              Policy::directional_stress_rates(
                  mat, iptr, m1, m2, DxVx, DxVz, hTxx_rhs, hTzz_rhs,
                  hTxz_rhs);

              hVx[iptr] += coef_B_minus_1 * hVx_rhs - coef_B * pml_Vx[iptr_a];
              hVz[iptr] += coef_B_minus_1 * hVz_rhs - coef_B * pml_Vz[iptr_a];
              hTxx[iptr] +=
                  coef_B_minus_1 * hTxx_rhs - coef_B * pml_S0[iptr_a];
              hTzz[iptr] +=
                  coef_B_minus_1 * hTzz_rhs - coef_B * pml_S1[iptr_a];
              hTxz[iptr] +=
                  coef_B_minus_1 * hTxz_rhs - coef_B * pml_S2[iptr_a];
              pml_hVx[iptr_a] = coef_D * hVx_rhs - coef_A * pml_Vx[iptr_a];
              pml_hVz[iptr_a] = coef_D * hVz_rhs - coef_A * pml_Vz[iptr_a];
              pml_hS0[iptr_a] = coef_D * hTxx_rhs - coef_A * pml_S0[iptr_a];
              pml_hS1[iptr_a] = coef_D * hTzz_rhs - coef_A * pml_S1[iptr_a];
              pml_hS2[iptr_a] = coef_D * hTxz_rhs - coef_A * pml_S2[iptr_a];
            }

            if (has_free_top && k == g.nk2) {
              long iptr_a_free = iptr_a - row_len;
              size_t iptr_free = row;
              for (int i = abs_ni1; i <= abs_ni2;
                   i++, iptr_free++, iptr_a_free++) {
                int abs_i = i - abs_ni1;
                float coef_D = ptr_coef_D[abs_i];
                float coef_B = ptr_coef_B[abs_i];
                float DxVx = fd_shift(Vx, static_cast<long>(iptr_free),
                                      fdx_len, lfdx_shift, lfdx_coef);
                float DxVz = fd_shift(Vz, static_cast<long>(iptr_free),
                                      fdx_len, lfdx_shift, lfdx_coef);
                size_t ij = static_cast<size_t>(i) * 4;
                float Dx_DzVx = vecVx2Vz[ij + 2 * 0 + 0] * DxVx +
                                vecVx2Vz[ij + 2 * 0 + 1] * DxVz;
                float Dx_DzVz = vecVx2Vz[ij + 2 * 1 + 0] * DxVx +
                                vecVx2Vz[ij + 2 * 1 + 1] * DxVz;
                float ztx = zt_x[iptr_free];
                float ztz = zt_z[iptr_free];
                float cTxx = 0.0f, cTzz = 0.0f, cTxz = 0.0f;
                Policy::directional_stress_rates(
                    mat, iptr_free, ztx, ztz, Dx_DzVx, Dx_DzVz, cTxx, cTzz,
                    cTxz);
                hTxx[iptr_free] += (coef_B - 1.0f) * cTxx;
                hTzz[iptr_free] += (coef_B - 1.0f) * cTzz;
                hTxz[iptr_free] += (coef_B - 1.0f) * cTxz;
                pml_hS0[iptr_a_free] += coef_D * cTxx;
                pml_hS1[iptr_a_free] += coef_D * cTzz;
                pml_hS2[iptr_a_free] += coef_D * cTxz;
              }
            }
          }
        }
      } else {
        long iptr_a = 0;
        if constexpr (Policy::kIsAcoustic) {
          for (int k = abs_nk1; k <= abs_nk2; k++) {
            int abs_k = k - abs_nk1;
            float coef_D = ptr_coef_D[abs_k];
            float coef_A = ptr_coef_A[abs_k];
            float coef_B = ptr_coef_B[abs_k];
            float coef_B_minus_1 = coef_B - 1.0f;
            size_t iptr = static_cast<size_t>(k) * siz_iz +
                          static_cast<size_t>(abs_ni1);
            for (int i = abs_ni1; i <= abs_ni2; i++, iptr++, iptr_a++) {
              float m1 = zt_x[iptr];
              float m2 = zt_z[iptr];
              float DzVx = fd_shift(Vx, static_cast<long>(iptr), fdz_len,
                                    lfdz_shift, lfdz_coef);
              float DzVz = fd_shift(Vz, static_cast<long>(iptr), fdz_len,
                                    lfdz_shift, lfdz_coef);
              float DzP = fd_shift(P, static_cast<long>(iptr), fdz_len,
                                   lfdz_shift, lfdz_coef);
              float hVx_rhs = 0.0f, hVz_rhs = 0.0f, hP_rhs = 0.0f;
              Policy::acoustic_directional(mat, iptr, m1, m2, DzVx, DzVz,
                                           DzP, hVx_rhs, hVz_rhs, hP_rhs);
              hVx[iptr] += coef_B_minus_1 * hVx_rhs - coef_B * pml_Vx[iptr_a];
              hVz[iptr] += coef_B_minus_1 * hVz_rhs - coef_B * pml_Vz[iptr_a];
              hP[iptr] += coef_B_minus_1 * hP_rhs - coef_B * pml_S0[iptr_a];
              pml_hVx[iptr_a] = coef_D * hVx_rhs - coef_A * pml_Vx[iptr_a];
              pml_hVz[iptr_a] = coef_D * hVz_rhs - coef_A * pml_Vz[iptr_a];
              pml_hS0[iptr_a] = coef_D * hP_rhs - coef_A * pml_S0[iptr_a];
            }
          }
        } else {
          for (int k = abs_nk1; k <= abs_nk2; k++) {
            int abs_k = k - abs_nk1;
            float coef_D = ptr_coef_D[abs_k];
            float coef_A = ptr_coef_A[abs_k];
            float coef_B = ptr_coef_B[abs_k];
            float coef_B_minus_1 = coef_B - 1.0f;
            size_t iptr = static_cast<size_t>(k) * siz_iz +
                          static_cast<size_t>(abs_ni1);
            for (int i = abs_ni1; i <= abs_ni2; i++, iptr++, iptr_a++) {
              float m1 = zt_x[iptr];
              float m2 = zt_z[iptr];
              float slw_l = slw[iptr];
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
              float hVx_rhs = slw_l * (m1 * DzTxx + m2 * DzTxz);
              float hVz_rhs = slw_l * (m1 * DzTxz + m2 * DzTzz);
              float hTxx_rhs = 0.0f, hTzz_rhs = 0.0f, hTxz_rhs = 0.0f;
              Policy::directional_stress_rates(
                  mat, iptr, m1, m2, DzVx, DzVz, hTxx_rhs, hTzz_rhs,
                  hTxz_rhs);
              hVx[iptr] += coef_B_minus_1 * hVx_rhs - coef_B * pml_Vx[iptr_a];
              hVz[iptr] += coef_B_minus_1 * hVz_rhs - coef_B * pml_Vz[iptr_a];
              hTxx[iptr] +=
                  coef_B_minus_1 * hTxx_rhs - coef_B * pml_S0[iptr_a];
              hTzz[iptr] +=
                  coef_B_minus_1 * hTzz_rhs - coef_B * pml_S1[iptr_a];
              hTxz[iptr] +=
                  coef_B_minus_1 * hTxz_rhs - coef_B * pml_S2[iptr_a];
              pml_hVx[iptr_a] = coef_D * hVx_rhs - coef_A * pml_Vx[iptr_a];
              pml_hVz[iptr_a] = coef_D * hVz_rhs - coef_A * pml_Vz[iptr_a];
              pml_hS0[iptr_a] = coef_D * hTxx_rhs - coef_A * pml_S0[iptr_a];
              pml_hS1[iptr_a] = coef_D * hTzz_rhs - coef_A * pml_S1[iptr_a];
              pml_hS2[iptr_a] = coef_D * hTxz_rhs - coef_A * pml_S2[iptr_a];
            }
          }
        }
      }
    }
  }
}

template <typename Policy>
void free_surface_stress_kernel(RunContext& ctx,
                                float* __restrict__ w_cur,
                                const FdOp& fdx_inn, const FdOp* fdz_ops) {
  const Grid& g = ctx.gd;
  const int ni1 = g.ni1, ni2 = g.ni2, nk2 = g.nk2;
  const size_t siz_iz = g.siz_iz;
  const int fdx_len = fdx_inn.total_len;
  int lfdx_shift[kMaxStencil];
  float lfdx_coef[kMaxStencil];
  for (int i = 0; i < fdx_len; i++) {
    lfdx_coef[i] = fdx_inn.coef[i];
    lfdx_shift[i] = fdx_inn.indx[i];
  }
  const WavefieldView view = ctx.wavefield(w_cur);
  const float* vecVx2Vz = ctx.bdry.vecVx2Vz.data();
  const float* Vx = view.vx;
  const float* Vz = view.vz;
  const float* xi_x = ctx.xi_x;
  const float* xi_z = ctx.xi_z;
  const float* zt_x = ctx.zt_x;
  const float* zt_z = ctx.zt_z;
  const PolicyPoint mat = ctx.policy_point();

  for (int n = 0; n < ctx.fd.num_of_fdz_op - 1; n++) {
    int k = nk2 - n;
    int lfdz_len = fdz_ops[n].total_len;
    int lfdz_shift[kMaxStencil];
    float lfdz_coef[kMaxStencil];
    for (int n_fd = 0; n_fd < lfdz_len; n_fd++) {
      lfdz_shift[n_fd] = static_cast<int>(
          static_cast<long>(fdz_ops[n].indx[n_fd]) *
          static_cast<long>(siz_iz));
      lfdz_coef[n_fd] = fdz_ops[n].coef[n_fd];
    }
    size_t iptr = static_cast<size_t>(k) * siz_iz +
                  static_cast<size_t>(ni1);
    for (int i = ni1; i <= ni2; i++, iptr++) {
      float xix = xi_x[iptr];
      float xiz = xi_z[iptr];
      float ztx = zt_x[iptr];
      float ztz = zt_z[iptr];
      float DxVx = fd_shift(Vx, static_cast<long>(iptr), fdx_len, lfdx_shift,
                            lfdx_coef);
      float DxVz = fd_shift(Vz, static_cast<long>(iptr), fdx_len, lfdx_shift,
                            lfdx_coef);
      if constexpr (Policy::kIsAcoustic) {
        float* hP = view.rhs_p;
        if (k == nk2) {
          hP[iptr] = 0.0f;
        } else {
          float DzVx = fd_shift(Vx, static_cast<long>(iptr), lfdz_len,
                                lfdz_shift, lfdz_coef);
          float DzVz = fd_shift(Vz, static_cast<long>(iptr), lfdz_len,
                                lfdz_shift, lfdz_coef);
          Policy::acoustic_free_surface_pressure(
              ctx.kappa, iptr, xix, xiz, ztx, ztz, DxVx, DzVx, DxVz, DzVz,
              hP[iptr]);
        }
      } else {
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
        float* hTxx = view.rhs_txx;
        float* hTzz = view.rhs_tzz;
        float* hTxz = view.rhs_txz;
        Policy::stress_rates(mat, iptr, xix, xiz, ztx, ztz, DxVx, DzVx, DxVz,
                             DzVz, hTxx[iptr], hTzz[iptr], hTxz[iptr]);
      }
    }
  }
}

template <typename Policy>
void source_kernel(RunContext& ctx) {
  const Source& src = ctx.src;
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
        if constexpr (Policy::kIsAcoustic) {
          Mxx = src.Mxx[iptr_cur_stage];
        } else {
          Mxx = src.Mxx[iptr_cur_stage];
          Mzz = src.Mzz[iptr_cur_stage];
          Mxz = src.Mxz[iptr_cur_stage];
        }
      }
      for (int i_ext = 0; i_ext < src.ext_num[is]; i_ext++) {
        int iptr = ptr_ext_indx[i_ext];
        float coef = ptr_ext_coef[i_ext];
        if (src.force_actived == 1) {
          float V = coef * ctx.slw[iptr] / ctx.jac[iptr];
          Policy::source_force(ctx, iptr, V, fx, fz);
        }
        if (src.moment_actived == 1) {
          float rjac = coef / ctx.jac[iptr];
          if constexpr (Policy::kIsAcoustic) {
            Policy::source_moment(ctx, iptr, rjac, Mxx, 0.0f, 0.0f);
          } else {
            Policy::source_moment(ctx, iptr, rjac, Mxx, Mzz, Mxz);
          }
        }
      }
    }
  }
}

void visco_gmb_attenuation(RunContext& ctx, float* __restrict__ w_cur) {
  const Grid& g = ctx.gd;
  const int ni1 = g.ni1, ni2 = g.ni2, nk1 = g.nk1, nk2 = g.nk2;
  const size_t siz_iz = g.siz_iz;
  const size_t siz_icmp = ctx.siz_icmp;
  const int nmaxwell = ctx.md.nmaxwell;
  const WavefieldView view = ctx.wavefield(w_cur);
  float* hTxx = view.rhs_txx;
  float* hTzz = view.rhs_tzz;
  float* hTxz = view.rhs_txz;
  std::vector<float*> Jxx(nmaxwell), Jzz(nmaxwell), Jxz(nmaxwell);
  std::vector<float*> hJxx(nmaxwell), hJzz(nmaxwell), hJxz(nmaxwell);
  constexpr int kFirstMemoryComponent = 5;
  for (int n = 0; n < nmaxwell; n++) {
    size_t off =
        static_cast<size_t>(kFirstMemoryComponent + 3 * n) * siz_icmp;
    Jxx[n] = w_cur + off;
    Jzz[n] = w_cur + off + siz_icmp;
    Jxz[n] = w_cur + off + 2 * siz_icmp;
    hJxx[n] = ctx.w_rhs + off;
    hJzz[n] = ctx.w_rhs + off + siz_icmp;
    hJxz[n] = ctx.w_rhs + off + 2 * siz_icmp;
  }
  const float* lam = ctx.lam;
  const float* mu = ctx.mu;
  const float* wl = ctx.md.wl.data();
  for (int k = nk1; k <= nk2; k++) {
    size_t iptr = static_cast<size_t>(k) * siz_iz +
                  static_cast<size_t>(ni1);
    for (int i = ni1; i <= ni2; i++, iptr++) {
      float lam_l = lam[iptr];
      float mu_l = mu[iptr];
      float sum_hxz = (hTxx[iptr] + hTzz[iptr]) / (3 * lam_l + 2 * mu_l);
      float EVxx = ((2.0f * hTxx[iptr] - hTzz[iptr]) / (2 * mu_l) + sum_hxz) / 3;
      float EVzz = ((2.0f * hTzz[iptr] - hTxx[iptr]) / (2 * mu_l) + sum_hxz) / 3;
      float EVxz = hTxz[iptr] / mu_l * 0.5f;

      for (int n = 0; n < nmaxwell; n++) {
        hJxx[n][iptr] = wl[n] * (EVxx - Jxx[n][iptr]);
        hJzz[n][iptr] = wl[n] * (EVzz - Jzz[n][iptr]);
        hJxz[n][iptr] = wl[n] * (EVxz - Jxz[n][iptr]);
      }
      float sum_Jxx = 0.0f, sum_Jzz = 0.0f, sum_Jxz = 0.0f, sum_Jxxzz = 0.0f;
      for (int n = 0; n < nmaxwell; n++) {
        sum_Jxxzz += ctx.md.Ylam[n][iptr] * (Jxx[n][iptr] + Jzz[n][iptr]);
        sum_Jxx += ctx.md.Ymu[n][iptr] * Jxx[n][iptr];
        sum_Jzz += ctx.md.Ymu[n][iptr] * Jzz[n][iptr];
        sum_Jxz += ctx.md.Ymu[n][iptr] * Jxz[n][iptr];
      }
      float mem_Txx = lam_l * sum_Jxxzz + 2.0f * mu_l * sum_Jxx;
      float mem_Tzz = lam_l * sum_Jxxzz + 2.0f * mu_l * sum_Jzz;
      float mem_Txz = 2.0f * mu_l * sum_Jxz;
      hTxx[iptr] -= mem_Txx;
      hTzz[iptr] -= mem_Tzz;
      hTxz[iptr] -= mem_Txz;
    }
  }
}

template <typename Policy>
void onestage_for_policy(RunContext& ctx, float* __restrict__ w_cur,
                         const FdOp& fdx_inn,
                         const FdOp* fdz_ops, int istage) {
  if constexpr (Policy::kIsAcoustic) {
    if (ctx.bdry.is_sides_free[1][1] == 1) {
      free_surface_pressure_mirror(ctx, w_cur);
    }
    interior_kernel<Policy>(ctx, w_cur, fdx_inn, fdz_ops);
    if (ctx.bdry.is_sides_free[1][1] == 1) {
      free_surface_stress_kernel<Policy>(ctx, w_cur, fdx_inn, fdz_ops);
    }
  } else {
    interior_kernel<Policy>(ctx, w_cur, fdx_inn, fdz_ops);
    if (ctx.bdry.is_sides_free[1][1] == 1) {
      free_surface_velocity_correction(ctx, w_cur, fdx_inn, fdz_ops[3]);
      free_surface_stress_kernel<Policy>(ctx, w_cur, fdx_inn, fdz_ops);
    }
  }
  if (ctx.bdry.is_enable_pml == 1) {
    cfspml_kernel<Policy>(ctx, w_cur, fdx_inn, fdz_ops[3], istage);
  }
  if constexpr (!Policy::kIsAcoustic) {
    if (ctx.md.kind == MediumKind::ViscoelasticIso &&
        ctx.md.visco_kind == ViscoKind::GMB) {
      visco_gmb_attenuation(ctx, w_cur);
    }
  }
  if (ctx.src.total_number > 0) {
    source_kernel<Policy>(ctx);
  }
}

} // namespace

void RunContext::onestage(float* __restrict__ w_cur, const FdOp& fdx_inn,
                          const FdOp* fdz_ops, int istage) {
  visit_medium_policy(md.kind, [&](auto policy) {
    using Policy = decltype(policy);
    onestage_for_policy<Policy>(*this, w_cur, fdx_inn, fdz_ops, istage);
  });
}

void RunContext::zero_edge(float* __restrict__ w4d) {
  const Grid& g = gd;
  for (int icmp = 0; icmp < ncmp; icmp++) {
    float* var = w4d + static_cast<size_t>(icmp) * siz_icmp;
    for (int k = 0; k < g.nk1; k++) {
      size_t iptr = static_cast<size_t>(k) * g.siz_iz;
      for (int i = 0; i < g.nx; i++, iptr++) {
        var[iptr] = 0.0f;
      }
    }
    for (int k = g.nk2 + 1; k < g.nz; k++) {
      size_t iptr = static_cast<size_t>(k) * g.siz_iz;
      for (int i = 0; i < g.nx; i++, iptr++) {
        var[iptr] = 0.0f;
      }
    }
    for (int k = g.nk1; k <= g.nk2; k++) {
      size_t iptr = static_cast<size_t>(k) * g.siz_iz;
      for (int i = 0; i < g.ni1; i++, iptr++) {
        var[iptr] = 0.0f;
      }
      iptr = static_cast<size_t>(k) * g.siz_iz +
             static_cast<size_t>(g.ni2 + 1);
      for (int i = g.ni2 + 1; i < g.nx; i++, iptr++) {
        var[iptr] = 0.0f;
      }
    }
  }
}

} // namespace detail
} // namespace cgfd2d
