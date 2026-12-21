#include "media_internal.hpp"

namespace cgfd2d {
namespace media_detail {

namespace {

// Legacy coordinate/elevation matching tolerance inherited from the original
// media discretization. Values within 1.0 model unit are treated as
// coincident when snapping to x interpolation nodes and detecting
// duplicated-elevation interfaces; kept unchanged to preserve loc numerics.
constexpr float kLegacyMatchTolerance = 1.0f;

} // namespace

bool isEqual(float a, float b) {
  return std::fabs(a - b) < kLegacyMatchTolerance;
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
