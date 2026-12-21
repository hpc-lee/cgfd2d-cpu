#include "media_internal.hpp"

namespace cgfd2d {
namespace media_detail {

bool isEqual(float a, float b) {
  // Kept from the original media discretization for numerical consistency at
  // interfaces and interpolation nodes.
  return std::fabs(a - b) < 1.0f;
}

float LinearInterpolation(const std::vector<float>& x, const float* v,
                          float xq) {
  int n = static_cast<int>(x.size());
  int i = static_cast<int>(std::lower_bound(x.begin(), x.end(), xq) -
                           x.begin());
  if (i == n) return v[n - 1];
  if (i == 0) return v[i];
  if (isEqual(xq, x[i])) return v[i];
  return v[i - 1] + (v[i] - v[i - 1]) / (x[i] - x[i - 1]) *
                        (xq - x[i - 1]);
}

int findLastGreaterEqualIndex(float value, const float* x, int n) {
  if (value > x[0]) return -1;
  float dist = FLT_MAX, newDist;
  int indx = -1;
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

} // namespace media_detail
} // namespace cgfd2d
