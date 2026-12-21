#pragma once

#include <cstddef>

namespace cgfd2d {

// Borrowed view of Python-prepared source injection arrays.  The Python
// caller keeps the owning tensors alive for the lifetime of this object.
struct Source {
  int total_number = 0;
  int max_nt = 0;
  int max_stage = 4;
  int max_ext = 0;

  int it = 0;
  int istage = 0;

  const int* it_begin = nullptr;
  const int* it_end = nullptr;
  const int* ext_num = nullptr;
  const int* ext_indx = nullptr;
  const float* ext_coef = nullptr;

  int force_actived = 0;
  int moment_actived = 0;

  const float* Fx = nullptr;
  const float* Fz = nullptr;
  const float* Mxx = nullptr;
  const float* Mzz = nullptr;
  const float* Mxz = nullptr;

  void set_time(int it_, int istage_) {
    it = it_;
    istage = istage_;
  }
};

} // namespace cgfd2d
