#include "run_context.hpp"

#include <cmath>
#include <cstdio>
#include <stdexcept>

namespace cgfd2d {
namespace detail {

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

} // namespace detail
} // namespace cgfd2d
