#include "cgfd2d/grid.hpp"


namespace cgfd2d {

void Grid::geometric_symmetry(std::vector<float>& v) const {
  auto at = [&](int i, int k) -> float& {
    return v[static_cast<size_t>(i) + static_cast<size_t>(k) * siz_iz];
  };
  // Physical outer sides use geometric symmetry; split sides receive
  // neighbor values and are deliberately left untouched here.
  // x1
  if (physical_left) {
    for (int k = 0; k < nz; k++) {
      for (int i = 0; i < ni1; i++) {
        at(i, k) = 2.0f * at(ni1, k) - at(2 * ni1 - i, k);
      }
    }
  }
  // x2
  if (physical_right) {
    for (int k = 0; k < nz; k++) {
      for (int i = ni2 + 1; i < nx; i++) {
        at(i, k) = 2.0f * at(ni2, k) - at(2 * ni2 - i, k);
      }
    }
  }
  // z1
  if (physical_bottom) {
    for (int k = 0; k < nk1; k++) {
      for (int i = 0; i < nx; i++) {
        at(i, k) = 2.0f * at(i, nk1) - at(i, 2 * nk1 - k);
      }
    }
  }
  // z2
  if (physical_top) {
    for (int k = nk2 + 1; k < nz; k++) {
      for (int i = 0; i < nx; i++) {
        at(i, k) = 2.0f * at(i, nk2) - at(i, 2 * nk2 - k);
      }
    }
  }
}

} // namespace cgfd2d
