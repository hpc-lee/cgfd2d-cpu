#pragma once

#include <algorithm>
#include <array>
#include <cfloat>
#include <cmath>
#include <set>
#include <stdexcept>
#include <string>
#include <vector>

#include "cgfd2d/grid.hpp"
#include "cgfd2d/medium.hpp"

namespace cgfd2d {
namespace media_detail {

constexpr int GRID_CART = 1;
constexpr int GRID_VMAP = 2;
constexpr int GRID_CURV = 3;
constexpr int NG_SUB = 8;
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

using Vector2 = Point2;

struct Mesh2 {
  Point2 v[4];
  Mesh2(Point2 A, Point2 B, Point2 C, Point2 D) {
    v[0] = A;
    v[1] = B;
    v[2] = C;
    v[3] = D;
  }
};

Vector2 operator+(const Vector2& A, const Vector2& B);
Vector2 operator-(const Vector2& A, const Vector2& B);
Vector2 operator*(const Vector2& A, double p);
Vector2 operator/(const Vector2& A, double p);
int NumOfValues(const int* v, int n, int NI);
void GenerateHalfGrid(size_t nx, size_t nz, int grid_type, const float* Gx,
                      const float* Gz, std::vector<float>& Hx,
                      std::vector<float>& Hz);
Mesh2 GenerateHalfMesh(int grid_type, size_t ix, size_t iz, size_t indx,
                       size_t nx, size_t siz_slice,
                       const std::vector<float>& Hx,
                       const std::vector<float>& Hz);
void MeshSubdivide(const Mesh2& M, Point2* gd);

const char* const* media_field_names(int media_type, int& n);
GridModel read_grid_file(const std::string& path, float xmin, float xmax);
void read_import_medium(Medium& md, const Grid& gd,
                        const std::string& directory);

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
int assign_grid_point(size_t ix, size_t iz, const Point2& A,
                      const GridFieldCache& cache,
                      const std::vector<float>& xvec,
                      const std::set<int>& layer_indx, float* var);
int LayerNumberAtPoint(const Point2& A, int NL, const std::vector<int>& NGz,
                       const GridModel& gm);
void MarkLayerNumber(int grid_type, const std::vector<float>& Hx,
                     const std::vector<float>& Hz, size_t nx, size_t nz,
                     int NL, const std::vector<int>& NGz, int* MaterNum,
                     const GridModel& gm);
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
void grid_equiv_har_medium(Medium& md, const Grid& g, const GridModel& gm,
                           int media_type);
void grid_equiv_ari_medium(Medium& md, const Grid& g, const GridModel& gm,
                           int media_type);

template <typename PointEval, typename Finalize>
void run_grid_submesh(size_t nx, size_t nz, int NL, const GridModel& gm,
                      const float* Gridx, const float* Gridz, PointEval pe,
                      Finalize fin) {
  int grid_type = GRID_CURV;
  std::vector<float> Hx, Hz;
  GenerateHalfGrid(nx, nz, grid_type, Gridx, Gridz, Hx, Hz);
  std::vector<int> MaterNum(nx * nz, 0);
  MarkLayerNumber(grid_type, Hx, Hz, nx, nz, NL, gm.NGz, MaterNum.data(), gm);
  const size_t nz_lim = (nz > 0 ? nz - 1 : 0);
  const size_t nx_lim = (nx > 0 ? nx - 1 : 0);
  for (size_t k = 1; k < nz_lim; k++) {
    for (size_t i = 1; i < nx_lim; i++) {
      size_t indx = i + k * nx;
      int v[4];
      v[0] = MaterNum[indx - 1 - nx];
      v[1] = MaterNum[indx - nx];
      v[2] = MaterNum[indx];
      v[3] = MaterNum[indx - 1];
      if (NumOfValues(v, 4, NL) > 1) {
        Mesh2 M = GenerateHalfMesh(grid_type, i, k, indx, nx, nx * nz, Hx, Hz);
        Point2 SubGrid[(NG_SUB + 1) * (NG_SUB + 1)];
        MeshSubdivide(M, SubGrid);
        int nsg = (NG_SUB + 1) * (NG_SUB + 1);
        int num_dis = nsg;
        for (int isg = 0; isg < nsg; isg++) {
          int on = pe(i, k, SubGrid[isg]);
          if (on == 1) num_dis--;
        }
        fin(i, k, indx, num_dis);
      }
    }
  }
}

} // namespace media_detail
} // namespace cgfd2d
