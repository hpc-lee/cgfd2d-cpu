#pragma once

#include <algorithm>
#include <array>
#include <cfloat>
#include <cmath>
#include <stdexcept>
#include <string>
#include <vector>

#include "cgfd2d/grid.hpp"
#include "cgfd2d/medium.hpp"

namespace cgfd2d {
namespace media_detail {

constexpr int MAX_MEDIA_PROPS = 8;

// Small local vector with inline storage for the common small-N cases.
template <typename T, int N>
struct SmallVec {
  std::array<T, N> inline_buf{};
  std::vector<T> heap_buf;
  int count = 0;

  int size() const { return count; }
  bool empty() const { return count == 0; }
  void clear() {
    count = 0;
    heap_buf.clear();
  }
  void assign(int n, const T& value) {
    count = n;
    if (n <= N) {
      for (int i = 0; i < n; i++) inline_buf[i] = value;
      heap_buf.clear();
    } else {
      heap_buf.assign(static_cast<size_t>(n), value);
    }
  }
  T* data() {
    return count <= N ? inline_buf.data() : heap_buf.data();
  }
  const T* data() const {
    return count <= N ? inline_buf.data() : heap_buf.data();
  }
  T& operator[](int i) { return data()[i]; }
  const T& operator[](int i) const { return data()[i]; }
};

struct Point2 {
  double x = 0.0, z = 0.0;
  Point2(double x_ = 0.0, double z_ = 0.0) : x(x_), z(z_) {}
};

struct GridFieldCache {
  int nprop = 0;
  int NI = 0;
  int NX = 0;
  float MINX = 0.0f;
  float DX = 0.0f;
  const float* elevation = nullptr;
  std::array<const float*, MAX_MEDIA_PROPS> field{};
  GridFieldCache(const GridModel& gm, int media_type);
};

bool isEqual(float a, float b);
float LinearInterpolation(const std::vector<float>& x, const float* v,
                          float xq);
int findLastGreaterEqualIndex(float value, const float* x, int n);
void eval_grid_fields(const Point2& A, const std::vector<float>& xvec,
                      const float* elevation, int nelev, int mi, float* var,
                      const GridFieldCache& cache);
void assign_grid_point(size_t ix, size_t iz, const Point2& A,
                       const GridFieldCache& cache,
                       const std::vector<float>& xvec, float* var);
void para2vti(const float* var, int media_type, float& c11_2d,
              float& c33_2d, float& c55_2d, float& c13_2d, float& rho_2d);
void matmul3(const float A[3][3], const float B[3][3], float C[3][3]);
void BondTransform2d(float c11, float c13, float c15, float c33, float c35,
                     float c55, float theta, float& c11_tti, float& c13_tti,
                     float& c15_tti, float& c33_tti, float& c35_tti,
                     float& c55_tti);
void para2tti(const float* var, int media_type, float& c11_2d, float& c13_2d,
              float& c15_2d, float& c33_2d, float& c35_2d, float& c55_2d,
              float& rho_2d);
bool is_vti_format(int mt);
void store_iso_results(Medium& md, size_t indx, float lam, float mu,
                       float rho);
void convert_point_var_to_medium(Medium& md, size_t indx, const float* var,
                                 int media_type);
void grid_loc_medium(Medium& md, const Grid& g, const GridModel& gm,
                     int media_type);

} // namespace media_detail
} // namespace cgfd2d
