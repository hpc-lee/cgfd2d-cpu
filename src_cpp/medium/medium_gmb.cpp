#include "cgfd2d/medium.hpp"

#include <cstdio>

#include <cmath>
#include <vector>

namespace cgfd2d {

namespace {

constexpr int VISCO_LS_MAXSIZE = 20;

void visco_LS_mat_inv(float matrix[][VISCO_LS_MAXSIZE],
                      float inverse[][VISCO_LS_MAXSIZE], int n) {
  float tmp;
  int j = 0;
  for (int k = 0; k < n; k++) {
    if (matrix[k][k] == 0) {
      for (int jj = k + 1; jj < n; jj++) {
        j = jj;
        if (matrix[j][k] != 0) break;
      }
      if (j == n) {
        throw std::runtime_error(
            "Error: Matrix is not inversible(Cal of visco coef)");
      }
      for (int i = 0; i < n; i++) {
        tmp = matrix[k][i];
        matrix[k][i] = matrix[j][i];
        matrix[j][i] = tmp;
        tmp = inverse[k][i];
        inverse[k][i] = inverse[j][i];
        inverse[j][i] = tmp;
      }
    }
    tmp = matrix[k][k];
    for (int j2 = 0; j2 < n; j2++) {
      matrix[k][j2] = matrix[k][j2] / tmp;
      inverse[k][j2] = inverse[k][j2] / tmp;
    }
    for (int i = 0; i < n; i++) {
      tmp = matrix[i][k];
      for (j = 0; j < n; j++) {
        if (i == k) break;
        matrix[i][j] = matrix[i][j] - matrix[k][j] * tmp;
        inverse[i][j] = inverse[i][j] - inverse[k][j] * tmp;
      }
    }
  }
}

void visco_LS(std::vector<std::vector<float>>& input,
              std::vector<float>& output, float d, int m, int n) {
  float trans[VISCO_LS_MAXSIZE][VISCO_LS_MAXSIZE];
  float multi[VISCO_LS_MAXSIZE][VISCO_LS_MAXSIZE];
  float inver[VISCO_LS_MAXSIZE][VISCO_LS_MAXSIZE];

  for (int i = 0; i < n; i++) {
    for (int j = 0; j < n; j++) {
      inver[i][j] = (i == j) ? 1.0f : 0.0f;
    }
  }
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < m; j++) {
      trans[i][j] = input[j][i];
    }
  }
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < n; j++) {
      multi[i][j] = 0.0f;
      for (int k = 0; k < m; k++) {
        multi[i][j] = multi[i][j] + trans[i][k] * input[k][j];
      }
    }
  }
  visco_LS_mat_inv(multi, inver, n);
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < m; j++) {
      multi[i][j] = 0.0f;
      for (int k = 0; k < n; k++) {
        multi[i][j] = multi[i][j] + inver[i][k] * trans[k][j];
      }
    }
  }
  for (int i = 0; i < n; i++) {
    float sum = 0.0f;
    for (int j = 0; j < m; j++) {
      sum = sum + multi[i][j] * d;
    }
    output[i] = sum;
  }
}

} // namespace

void Medium::cal_gmb_coeffs(float freq, float fmin, float fmax) {
  visco_GMB_freq = freq;
  visco_GMB_fmin = fmin;
  visco_GMB_fmax = fmax;
  int kmax = 2 * nmaxwell - 1;
  float wr = static_cast<float>(2 * PI_D * visco_GMB_freq);
  float wmin = static_cast<float>(2 * PI_D * visco_GMB_fmin);
  float wmax = static_cast<float>(2 * PI_D * visco_GMB_fmax);
  float wratio = wmax / wmin;

  std::vector<float> wk(kmax, 0.0f);
  std::vector<float> YP(nmaxwell, 0.0f);
  std::vector<float> YS(nmaxwell, 0.0f);
  std::vector<std::vector<float>> GP(kmax,
                                     std::vector<float>(nmaxwell, 0.0f));
  std::vector<std::vector<float>> GS(kmax,
                                     std::vector<float>(nmaxwell, 0.0f));
  for (int k = 0; k < kmax; k++) {
    float expo = static_cast<float>(k) / static_cast<float>(kmax - 1);
    wk[k] = static_cast<float>(static_cast<double>(wmin) *
                               std::pow(static_cast<double>(wratio),
                                        static_cast<double>(expo)));
  }
  for (int n = 0; n < nmaxwell; n++) {
    wl[n] = wk[2 * n];
  }

  for (int k = 0; k < nz; k++) {
    for (int i = 0; i < nx; i++) {
      size_t iptr = static_cast<size_t>(i) +
                    static_cast<size_t>(k) * siz_iz;
      float QP1 = static_cast<float>(1.0 / static_cast<double>(Qp[iptr]));
      float QS1 = static_cast<float>(1.0 / static_cast<double>(Qs[iptr]));
      float lam = lambda[iptr];
      float muu = mu[iptr];
      for (int m = 0; m < kmax; m++) {
        for (int n = 0; n < nmaxwell; n++) {
          float prod_f = wl[n] * wk[m];
          double wl2 = std::pow(static_cast<double>(wl[n]), 2.0);
          double wk2 = std::pow(static_cast<double>(wk[m]), 2.0);
          double den = wl2 + wk2;
          GP[m][n] = static_cast<float>(
              (static_cast<double>(prod_f) + wl2 * static_cast<double>(QP1)) /
              den);
          GS[m][n] = static_cast<float>(
              (static_cast<double>(prod_f) + wl2 * static_cast<double>(QS1)) /
              den);
        }
      }

      visco_LS(GP, YP, QP1, kmax, nmaxwell);
      visco_LS(GS, YS, QS1, kmax, nmaxwell);

      // P
      float theta1 = 0.0f, theta2 = 0.0f, thetatmp = 0.0f;
      for (int n = 0; n < nmaxwell; n++) {
        float ratio = wr / wl[n];
        thetatmp = static_cast<float>(
            static_cast<double>(thetatmp) +
            static_cast<double>(YP[n]) /
                (1.0 + std::pow(static_cast<double>(ratio), 2.0)));
      }
      theta1 = 1 - thetatmp;
      thetatmp = 0.0f;
      for (int n = 0; n < nmaxwell; n++) {
        float ratio = wr / wl[n];
        float prod_f = YP[n] * wr / wl[n];
        thetatmp = static_cast<float>(
            static_cast<double>(thetatmp) +
            static_cast<double>(prod_f) /
                (1.0 + std::pow(static_cast<double>(ratio), 2.0)));
      }
      theta2 = thetatmp;
      float R = static_cast<float>(std::sqrt(
          std::pow(static_cast<double>(theta1), 2.0) +
          std::pow(static_cast<double>(theta2), 2.0)));
      float num_k = (lam + 2 * muu) * (R + theta1);
      float kappa_l = static_cast<float>(
          static_cast<double>(num_k) /
          (2.0 * std::pow(static_cast<double>(R), 2.0)));

      // S
      theta1 = 0.0f;
      theta2 = 0.0f;
      thetatmp = 0.0f;
      for (int n = 0; n < nmaxwell; n++) {
        float ratio = wr / wl[n];
        thetatmp = static_cast<float>(
            static_cast<double>(thetatmp) +
            static_cast<double>(YS[n]) /
                (1.0 + std::pow(static_cast<double>(ratio), 2.0)));
      }
      theta1 = 1 - thetatmp;
      thetatmp = 0.0f;
      for (int n = 0; n < nmaxwell; n++) {
        float ratio = wr / wl[n];
        float prod_f = YS[n] * wr / wl[n];
        thetatmp = static_cast<float>(
            static_cast<double>(thetatmp) +
            static_cast<double>(prod_f) /
                (1.0 + std::pow(static_cast<double>(ratio), 2.0)));
      }
      theta2 = thetatmp;
      R = static_cast<float>(std::sqrt(
          std::pow(static_cast<double>(theta1), 2.0) +
          std::pow(static_cast<double>(theta2), 2.0)));
      float num_m = muu * (R + theta1);
      float muunrelax = static_cast<float>(
          static_cast<double>(num_m) /
          (2.0 * std::pow(static_cast<double>(R), 2.0)));

      mu[iptr] = muunrelax;
      lambda[iptr] = kappa_l - 2 * muunrelax;
      for (int n = 0; n < nmaxwell; n++) {
        float ratio_coef = 2 * mu[iptr] / lambda[iptr];
        Ylam[n][iptr] = (1 + ratio_coef) * YP[n] - ratio_coef * YS[n];
        Ymu[n][iptr] = YS[n];
        if (Ylam[n][iptr] > 1 || Ymu[n][iptr] > 1) {
          std::fprintf(stderr,
                       "Warning: GMB coefficient out of normal range: "
                       "Ylam[%d][%d][%d]=%f, Ymu[%d][%d][%d]=%f\n",
                       n, i, k, Ylam[n][iptr], n, i, k, Ymu[n][iptr]);
        }
      }
    }
  }
}

} // namespace cgfd2d
