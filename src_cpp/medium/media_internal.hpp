#pragma once

#include <algorithm>
#include <cfloat>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <numeric>
#include <set>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>

#include "cgfd2d/grid.hpp"
#include "cgfd2d/medium.hpp"

namespace cgfd2d {
namespace media_detail {

constexpr int GRID_CART = 1;
constexpr int GRID_VMAP = 2;
constexpr int GRID_CURV = 3;
constexpr int NG_SUB = 8;

inline constexpr int edgeTable[16] = {
    0b0000, 0b1001, 0b0011, 0b1010,
    0b0110, 0b0000, 0b0101, 0b1100,
    0b1100, 0b0101, 0b0000, 0b0110,
    0b1010, 0b0011, 0b1001, 0b0000};

struct Point2 {
  double x = 0.0, z = 0.0;
  Point2(double x_ = 0.0, double z_ = 0.0) : x(x_), z(z_) {}
  bool operator<(const Point2& A) const { return x < A.x; }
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
int dcmp(double x);
bool operator==(const Point2& a, const Point2& b);
double Dot(const Vector2& A, const Vector2& B);
double Length(const Vector2& A);
double Cross(const Vector2& A, const Vector2& B);
bool SegmentProperIntersection(const Point2& a1, const Point2& a2, const Point2& b1, const Point2& b2);
Point2 GetLineIntersection(const Point2& P, const Vector2& v, const Point2& Q, const Vector2& w);
bool isPointOnSegment(const Point2& p, const Point2& a1, const Point2& a2);
bool isEqual(float a, float b);
float LinearInterp(int n, const float* x, const float* v, float xq);
float LinearInterpolation(const std::vector<float>& x, const float* v, float xq);
int findLastGreaterEqualIndex(float value, const std::vector<float>& x);
int findFirstGreaterEqualIndex(float value, const std::vector<float>& x);
int NumOfValues(std::vector<int> v, int NI);
void GenerateHalfGrid(size_t nx, size_t nz, int grid_type, const float* Gx, const float* Gz, std::vector<float>& Hx, std::vector<float>& Hz);
Mesh2 GenerateHalfMesh(int grid_type, size_t ix, size_t iz, size_t indx, size_t nx, size_t siz_slice, const std::vector<float>& Hx, const std::vector<float>& Hz);
std::vector<Point2> MeshSubdivide(const Mesh2& M);
void para2vti(const float* var, int media_type, float& c11_2d, float& c33_2d, float& c55_2d, float& c13_2d, float& rho_2d);
void matmul3(const float A[3][3], const float B[3][3], float C[3][3]);
void BondTransform2d(float c11, float c13, float c15, float c33, float c35, float c55, float theta, float& c11_tti, float& c13_tti, float& c15_tti, float& c33_tti, float& c35_tti, float& c55_tti);
void para2tti(const float* var, int media_type, float& c11_2d, float& c13_2d, float& c15_2d, float& c33_2d, float& c35_2d, float& c55_2d, float& rho_2d);
void eval_layer_fields(int media_type, const LayerModel& lm, const Point2& A, const std::vector<float>& elevation, const std::vector<int>& internum, int mi, float* var);
int assign_layer_point(size_t ix, size_t iz, const Point2& A, const LayerModel& lm, int media_type, float* var);
void eval_grid_fields(int media_type, const GridModel& gm, const Point2& A, const std::vector<float>& xvec, const std::vector<float>& elevation, const std::set<int>& layer_indx, int mi, float* var);
int assign_grid_point(size_t ix, size_t iz, const Point2& A, const GridModel& gm, int media_type, const std::vector<float>& xvec, const std::set<int>& layer_indx, float* var);
void MarkInterfaceNumber(int grid_type, const std::vector<float>& Hx, const std::vector<float>& Hz, size_t nx, size_t nz, int* MaterNum, const LayerModel& lm);
int LayerNumberAtPoint(const Point2& A, int NL, const std::vector<int>& NGz, const GridModel& gm);
void MarkLayerNumber(int grid_type, const std::vector<float>& Hx, const std::vector<float>& Hz, size_t nx, size_t nz, int NL, const std::vector<int>& NGz, int* MaterNum, const GridModel& gm);
void getInterfaceIntersection_layer(int npoint, const float* x, const float* z, const Point2& v1, const Point2& v2, std::set<Point2>& intersectionList);
void getInterfaceIntersection_grid(const std::vector<float>& x, const float* z, const Point2& v1, const Point2& v2, std::set<Point2>& intersectionList);
bool is_vti_format(int mt);
bool is_direct_tti_format(int mt);
void store_iso_results(Medium& md, size_t indx, float lam, float mu, float rho);
void convert_point_var_to_medium(Medium& md, size_t indx, const float* var, int media_type);
void layer_loc_medium(Medium& md, const Grid& g, const LayerModel& lm, int media_type);
void layer_ac_iso_har(Medium& md, const Grid& g, const LayerModel& lm, int media_type);
void layer_ac_iso_ari(Medium& md, const Grid& g, const LayerModel& lm, int media_type);
void layer_el_iso_har(Medium& md, const Grid& g, const LayerModel& lm, int media_type);
void layer_el_iso_ari(Medium& md, const Grid& g, const LayerModel& lm, int media_type);
void layer_el_vti_har(Medium& md, const Grid& g, const LayerModel& lm, int media_type);
void layer_el_vti_ari(Medium& md, const Grid& g, const LayerModel& lm, int media_type);
void layer_el_aniso_har(Medium& md, const Grid& g, const LayerModel& lm, int media_type);
void layer_el_aniso_ari(Medium& md, const Grid& g, const LayerModel& lm, int media_type);
void layer_el_iso_tti(Medium& md, const Grid& g, const LayerModel& lm, int media_type);
void layer_el_vti_tti(Medium& md, const Grid& g, const LayerModel& lm, int media_type);
void grid_loc_medium(Medium& md, const Grid& g, const GridModel& gm, int media_type);
void grid_ac_iso_har(Medium& md, const Grid& g, const GridModel& gm, int media_type);
void grid_ac_iso_ari(Medium& md, const Grid& g, const GridModel& gm, int media_type);
void grid_el_iso_har(Medium& md, const Grid& g, const GridModel& gm, int media_type);
void grid_el_iso_ari(Medium& md, const Grid& g, const GridModel& gm, int media_type);
void grid_el_vti_har(Medium& md, const Grid& g, const GridModel& gm, int media_type);
void grid_el_vti_ari(Medium& md, const Grid& g, const GridModel& gm, int media_type);
void grid_el_aniso_har(Medium& md, const Grid& g, const GridModel& gm, int media_type);
void grid_el_aniso_ari(Medium& md, const Grid& g, const GridModel& gm, int media_type);
void grid_el_iso_tti(Medium& md, const Grid& g, const GridModel& gm, int media_type);
void grid_el_vti_tti(Medium& md, const Grid& g, const GridModel& gm, int media_type);

template <typename PointEval, typename Finalize>
void run_layer_submesh(size_t nx, size_t nz, const LayerModel& lm,
                       const float* Gridx, const float* Gridz,
                       PointEval point_eval, Finalize finalize) {
  int grid_type = GRID_CURV;
  std::vector<float> Hx, Hz;
  GenerateHalfGrid(nx, nz, grid_type, Gridx, Gridz, Hx, Hz);
  std::vector<int> MaterNum(nx * nz, 0);
  MarkInterfaceNumber(grid_type, Hx, Hz, nx, nz, MaterNum.data(), lm);
  int NI = lm.NI;
  for (size_t k = 1; k < nz - 1; k++) {
    for (size_t i = 1; i < nx - 1; i++) {
      size_t indx = i + k * nx;
      std::vector<int> v(4);
      v[0] = MaterNum[indx - 1 - nx];
      v[1] = MaterNum[indx - nx];
      v[2] = MaterNum[indx];
      v[3] = MaterNum[indx - 1];
      if (NumOfValues(v, NI) > 1) {
        Mesh2 M = GenerateHalfMesh(grid_type, i, k, indx, nx, nx * nz, Hx, Hz);
        std::vector<Point2> SubGrid = MeshSubdivide(M);
        int nsg = (NG_SUB + 1) * (NG_SUB + 1);
        int num_dis = nsg;
        for (int isg = 0; isg < nsg; isg++) {
          int on = point_eval(i, k, SubGrid[isg]);
          if (on == 1) num_dis--;
        }
        finalize(i, k, indx, num_dis);
      }
    }
  }
}


template <typename PointEval, typename Finalize>
void run_grid_submesh(size_t nx, size_t nz, int NL, const GridModel& gm,
                      const float* Gridx, const float* Gridz, PointEval pe,
                      Finalize fin) {
  int grid_type = GRID_CURV;
  std::vector<float> Hx, Hz;
  GenerateHalfGrid(nx, nz, grid_type, Gridx, Gridz, Hx, Hz);
  std::vector<int> MaterNum(nx * nz, 0);
  MarkLayerNumber(grid_type, Hx, Hz, nx, nz, NL, gm.NGz, MaterNum.data(), gm);
  for (size_t k = 1; k < nz - 1; k++) {
    for (size_t i = 1; i < nx - 1; i++) {
      size_t indx = i + k * nx;
      std::vector<int> v(4);
      v[0] = MaterNum[indx - 1 - nx];
      v[1] = MaterNum[indx - nx];
      v[2] = MaterNum[indx];
      v[3] = MaterNum[indx - 1];
      if (NumOfValues(v, NL) > 1) {
        Mesh2 M = GenerateHalfMesh(grid_type, i, k, indx, nx, nx * nz, Hx, Hz);
        std::vector<Point2> SubGrid = MeshSubdivide(M);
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
