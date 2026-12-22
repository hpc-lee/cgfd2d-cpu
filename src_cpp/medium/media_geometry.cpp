#include "media_internal.hpp"

namespace cgfd2d {
namespace media_detail {

namespace {

// Matching tolerance scales with the local grid spacing instead of using a
// fixed length. A small fraction of the relevant spacing (horizontal spacing
// for x-node snapping, vertical spacing for interface detection) is used,
// with a small absolute floor to absorb FP32 round-off.
constexpr float kMatchToleranceFraction = 1e-4f;
constexpr float kMatchToleranceFloor = 1e-6f;

} // namespace

bool isEqual(float a, float b, float spacing) {
  float tolerance = std::max(
      kMatchToleranceFloor, kMatchToleranceFraction * std::fabs(spacing));
  return std::fabs(a - b) < tolerance;
}

float LinearInterpolation(const std::vector<float>& x, const float* v,
                          float xq) {
  int n = static_cast<int>(x.size());
  int i = static_cast<int>(std::lower_bound(x.begin(), x.end(), xq) -
                           x.begin());
  if (i == n) return v[n - 1];
  if (i == 0) return v[i];
  if (isEqual(xq, x[i], x[i] - x[i - 1])) return v[i];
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

Vector2 operator+(const Vector2& A, const Vector2& B) {
  return Vector2(A.x + B.x, A.z + B.z);
}
Vector2 operator-(const Vector2& A, const Vector2& B) {
  return Vector2(A.x - B.x, A.z - B.z);
}
Vector2 operator*(const Vector2& A, double p) {
  return Vector2(A.x * p, A.z * p);
}
Vector2 operator/(const Vector2& A, double p) {
  return Vector2(A.x / p, A.z / p);
}

int NumOfValues(const int* v, int n, int NI) {
  (void)NI;
  int num = 0;
  for (int i = 0; i < n; i++) {
    if (v[i] == -1) return 0;
    bool seen = false;
    for (int j = 0; j < i; j++) {
      if (v[j] == v[i]) {
        seen = true;
        break;
      }
    }
    if (!seen) num++;
  }
  return num;
}

void GenerateHalfGrid(size_t nx, size_t nz, int grid_type, const float* Gx,
                      const float* Gz, std::vector<float>& Hx,
                      std::vector<float>& Hz) {
  size_t siz_slice = nx * nz;
  if (grid_type == GRID_CART) {
    Hx.assign(nx, 0.0f);
    Hz.assign(nz, 0.0f);
    for (size_t i = 0; i < nx - 1; i++) Hx[i] = (Gx[i + 1] + Gx[i]) / 2.0;
    Hx[nx - 1] = Gx[nx - 1];
    for (size_t i = 0; i < nz - 1; i++) Hz[i] = (Gz[i + 1] + Gz[i]) / 2.0;
    Hz[nz - 1] = Gz[nz - 1];
  } else if (grid_type == GRID_VMAP) {
    Hx.assign(nx, 0.0f);
    Hz.assign(siz_slice, 0.0f);
    for (size_t i = 0; i < nx - 1; i++) Hx[i] = (Gx[i + 1] + Gx[i]) / 2.0;
    Hx[nx - 1] = Gx[nx - 1];
    for (size_t i = 0; i < siz_slice; ++i) Hz[i] = Gz[i];
    for (size_t k = 0; k < nz - 1; k++) {
      for (size_t i = 0; i < nx - 1; i++) {
        size_t indx = i + k * nx;
        Hz[indx] = (Gz[indx] + Gz[indx + 1] + Gz[indx + nx + 1] +
                    Gz[indx + nx]) / 4.0;
      }
    }
  } else {
    Hx.assign(siz_slice, 0.0f);
    Hz.assign(siz_slice, 0.0f);
    for (size_t i = 0; i < siz_slice; i++) {
      Hx[i] = Gx[i];
      Hz[i] = Gz[i];
    }
    for (size_t k = 0; k < nz - 1; k++) {
      for (size_t i = 0; i < nx - 1; i++) {
        size_t indx = i + k * nx;
        Hx[indx] = (Gx[indx] + Gx[indx + 1] + Gx[indx + nx + 1] +
                    Gx[indx + nx]) / 4.0;
        Hz[indx] = (Gz[indx] + Gz[indx + 1] + Gz[indx + nx + 1] +
                    Gz[indx + nx]) / 4.0;
      }
    }
  }
}

Mesh2 GenerateHalfMesh(int grid_type, size_t ix, size_t iz, size_t indx,
                       size_t nx, size_t siz_slice,
                       const std::vector<float>& Hx,
                       const std::vector<float>& Hz) {
  (void)iz;
  (void)siz_slice;
  Mesh2 M(Point2(Hx[ix - 1], Hz[ix - 1]), Point2(Hx[ix], Hz[ix - 1]),
          Point2(Hx[ix], Hz[ix]), Point2(Hx[ix - 1], Hz[ix]));
  if (grid_type == GRID_VMAP) {
    size_t indx0 = indx - 1 - nx;
    size_t indx1 = indx - nx;
    size_t indx2 = indx;
    size_t indx3 = indx - 1;
    return Mesh2(Point2(Hx[ix - 1], Hz[indx0]), Point2(Hx[ix], Hz[indx1]),
                 Point2(Hx[ix], Hz[indx2]), Point2(Hx[ix - 1], Hz[indx3]));
  } else if (grid_type == GRID_CURV) {
    size_t indx0 = indx - 1 - nx;
    size_t indx1 = indx - nx;
    size_t indx2 = indx;
    size_t indx3 = indx - 1;
    return Mesh2(Point2(Hx[indx0], Hz[indx0]), Point2(Hx[indx1], Hz[indx1]),
                 Point2(Hx[indx2], Hz[indx2]), Point2(Hx[indx3], Hz[indx3]));
  }
  return M;
}

void MeshSubdivide(const Mesh2& M, Point2* gd) {
  int siz_line = NG_SUB + 1;
  for (int k = 0; k <= NG_SUB; k++) {
    for (int i = 0; i <= NG_SUB; i++) {
      int indx = i + k * siz_line;
      Point2 Lx0 = M.v[0] + (M.v[1] - M.v[0]) / NG_SUB * i;
      Point2 Lx1 = M.v[3] + (M.v[2] - M.v[3]) / NG_SUB * i;
      gd[indx] = Lx0 + (Lx1 - Lx0) / NG_SUB * k;
    }
  }
}

} // namespace media_detail
} // namespace cgfd2d
