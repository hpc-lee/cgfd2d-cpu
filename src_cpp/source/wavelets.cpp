#include "cgfd2d/source.hpp"

#include <cmath>
#include <cstdio>
#include <stdexcept>

namespace cgfd2d {

float fun_ricker(float t, float fc, float t0) {
  float u = (t - t0) * 2.0 * PI_D * fc;
  float v = (1 - u * u / 2.0) * exp(-u * u / 4.0);
  return v;
}

float fun_ricker_deriv(float t, float fc, float t0) {
  float u = (t - t0) * 2.0 * PI_D * fc;
  float v = u * (-3 + 1.0 / 2.0 * u * u) * exp(-u * u / 4) * PI_D * fc;
  return v;
}

float fun_gauss(float t, float a, float t0) {
  float f;
  f = exp(-(t - t0) * (t - t0) / (a * a)) / (sqrtf(static_cast<float>(PI_D)) * a);
  return f;
}

float fun_gauss_deriv(float t, float a, float t0) {
  float f;
  f = exp(-(t - t0) * (t - t0) / (a * a)) /
      (sqrtf(static_cast<float>(PI_D)) * a) * (-2 * (t - t0) / (a * a));
  return f;
}

float src_cal_wavelet(float t, const std::string& wavelet_name,
                      const float* wavelet_coefs) {
  float stf_val;
  if (wavelet_name == "ricker") {
    stf_val = fun_ricker(t, wavelet_coefs[0], wavelet_coefs[1]);
  } else if (wavelet_name == "gaussian") {
    stf_val = fun_gauss(t, wavelet_coefs[0], wavelet_coefs[1]);
  } else if (wavelet_name == "ricker_deriv") {
    stf_val = fun_ricker_deriv(t, wavelet_coefs[0], wavelet_coefs[1]);
  } else if (wavelet_name == "gaussian_deriv") {
    stf_val = fun_gauss_deriv(t, wavelet_coefs[0], wavelet_coefs[1]);
  } else {
    throw std::runtime_error("wavelet_name=" + wavelet_name +
                             " not implemented yet");
  }
  return stf_val;
}

float LagInterp_Piecewise_1d(const float* t, const float* z, int ni, int order,
                             float t_start, float dt, float ti) {
  std::vector<float> Lx(order + 1);
  float Li = 0.0f;
  int indx, inc;
  int lower, upper;
  if (order % 2 == 0) {
    lower = order / 2;
    upper = order / 2;
  } else {
    lower = static_cast<int>(std::floor(order / 2.0));
    upper = static_cast<int>(std::floor(order / 2.0)) + 1;
  }

  indx = static_cast<int>((ti - t_start) / dt + 0.5);
  if (indx > ni - 1) indx = ni - 1;

  if ((indx - lower >= 0) && (indx + upper <= ni - 1)) {
    for (int i = indx - lower; i <= indx + upper; i++) {
      Lx[i - indx + lower] = 1.0f;
      for (int j = indx - lower; j <= indx + upper; j++) {
        if (i == j) continue;
        Lx[i - indx + lower] =
            Lx[i - indx + lower] * (ti - t[j]) / (t[i] - t[j]);
      }
    }
    for (int i = indx - lower; i <= indx + upper; i++) {
      Li = Li + Lx[i - indx + lower] * z[i];
    }
  }

  if (indx - lower < 0) {
    inc = lower - indx;
    for (int i = 0; i <= indx + upper + inc; i++) {
      Lx[i] = 1.0f;
      for (int j = 0; j <= indx + upper + inc; j++) {
        if (i == j) continue;
        Lx[i] = Lx[i] * (ti - t[j]) / (t[i] - t[j]);
      }
    }
    for (int i = 0; i <= indx + upper + inc; i++) {
      Li = Li + Lx[i] * z[i];
    }
  }

  if (indx + upper > ni - 1) {
    inc = indx + upper - (ni - 1);
    for (int i = indx - lower - inc; i <= ni - 1; i++) {
      Lx[i - indx + lower + inc] = 1.0f;
      for (int j = indx - lower - inc; j <= ni - 1; j++) {
        if (i == j) continue;
        Lx[i - indx + lower + inc] =
            Lx[i - indx + lower + inc] * (ti - t[j]) / (t[i] - t[j]);
      }
    }
    for (int i = indx - lower - inc; i <= ni - 1; i++) {
      Li = Li + Lx[i - indx + lower + inc] * z[i];
    }
  }

  return Li;
}

} // namespace cgfd2d
