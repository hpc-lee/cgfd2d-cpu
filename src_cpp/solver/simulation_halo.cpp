#include "cgfd2d/simulation.hpp"

#include <stdexcept>

namespace cgfd2d {

float* Simulation::halo_level(int stage_kind) {
  if (stage_kind < 0 || stage_kind > 2) {
    throw std::runtime_error("halo invalid stage_kind");
  }
  return (stage_kind == 2) ? w_end_ : w_tmp_;
}

const float* Simulation::halo_level(int stage_kind) const {
  if (stage_kind < 0 || stage_kind > 2) {
    throw std::runtime_error("halo invalid stage_kind");
  }
  return (stage_kind == 2) ? w_end_ : w_tmp_;
}

void Simulation::halo_pack_x(int stage_kind, float* left, float* right) const {
  if (!halo_active_ || gd_.mpi_size <= 1) return;
  const float* w_level = halo_level(stage_kind);
  const int ncmp = ncmp_;
  const int ni1 = gd_.ni1, ni2 = gd_.ni2;
  const int nz = gd_.nz;
  const size_t siz_iz = gd_.siz_iz;
  const size_t siz_icmp = gd_.siz_icmp;
  if (gd_.neigh_x_low >= 0) {
    size_t pos = 0;
    for (int ic = 0; ic < ncmp; ic++) {
      const float* base = w_level + static_cast<size_t>(ic) * siz_icmp;
      for (int k = 0; k < nz; k++) {
        const float* p = base + static_cast<size_t>(k) * siz_iz + ni1;
        left[pos++] = p[0];
        left[pos++] = p[1];
        left[pos++] = p[2];
      }
    }
  }
  if (gd_.neigh_x_high >= 0) {
    size_t pos = 0;
    for (int ic = 0; ic < ncmp; ic++) {
      const float* base = w_level + static_cast<size_t>(ic) * siz_icmp;
      for (int k = 0; k < nz; k++) {
        const float* p = base + static_cast<size_t>(k) * siz_iz +
                         (ni2 - 2);
        right[pos++] = p[0];
        right[pos++] = p[1];
        right[pos++] = p[2];
      }
    }
  }
}

void Simulation::halo_unpack_x(int stage_kind, const float* left,
                               const float* right) {
  if (!halo_active_ || gd_.mpi_size <= 1) return;
  float* w_level = halo_level(stage_kind);
  const int ncmp = ncmp_;
  const int nx = gd_.nx, nz = gd_.nz;
  const size_t siz_iz = gd_.siz_iz;
  const size_t siz_icmp = gd_.siz_icmp;
  if (gd_.neigh_x_low >= 0) {
    size_t pos = 0;
    for (int ic = 0; ic < ncmp; ic++) {
      float* base = w_level + static_cast<size_t>(ic) * siz_icmp;
      for (int k = 0; k < nz; k++) {
        float* p = base + static_cast<size_t>(k) * siz_iz;
        p[0] = left[pos++];
        p[1] = left[pos++];
        p[2] = left[pos++];
      }
    }
  }
  if (gd_.neigh_x_high >= 0) {
    size_t pos = 0;
    for (int ic = 0; ic < ncmp; ic++) {
      float* base = w_level + static_cast<size_t>(ic) * siz_icmp;
      for (int k = 0; k < nz; k++) {
        float* p = base + static_cast<size_t>(k) * siz_iz + (nx - 3);
        p[0] = right[pos++];
        p[1] = right[pos++];
        p[2] = right[pos++];
      }
    }
  }
}

void Simulation::halo_pack_z(int stage_kind, float* low, float* high) const {
  if (!halo_active_ || gd_.mpi_size <= 1) return;
  const float* w_level = halo_level(stage_kind);
  const int ncmp = ncmp_;
  const int nk1 = gd_.nk1, nk2 = gd_.nk2;
  const int nx = gd_.nx;
  const size_t siz_iz = gd_.siz_iz;
  const size_t siz_icmp = gd_.siz_icmp;
  if (gd_.neigh_z_low >= 0) {
    size_t pos = 0;
    for (int ic = 0; ic < ncmp; ic++) {
      const float* base = w_level + static_cast<size_t>(ic) * siz_icmp;
      for (int r = 0; r < 3; r++) {
        const float* row = base + static_cast<size_t>(nk1 + r) * siz_iz;
        for (int i = 0; i < nx; i++) low[pos++] = row[i];
      }
    }
  }
  if (gd_.neigh_z_high >= 0) {
    size_t pos = 0;
    for (int ic = 0; ic < ncmp; ic++) {
      const float* base = w_level + static_cast<size_t>(ic) * siz_icmp;
      for (int r = 0; r < 3; r++) {
        const float* row =
            base + static_cast<size_t>(nk2 - 2 + r) * siz_iz;
        for (int i = 0; i < nx; i++) high[pos++] = row[i];
      }
    }
  }
}

void Simulation::halo_unpack_z(int stage_kind, const float* low,
                               const float* high) {
  if (!halo_active_ || gd_.mpi_size <= 1) return;
  float* w_level = halo_level(stage_kind);
  const int ncmp = ncmp_;
  const int nx = gd_.nx, nz = gd_.nz;
  const size_t siz_iz = gd_.siz_iz;
  const size_t siz_icmp = gd_.siz_icmp;
  if (gd_.neigh_z_low >= 0) {
    size_t pos = 0;
    for (int ic = 0; ic < ncmp; ic++) {
      float* base = w_level + static_cast<size_t>(ic) * siz_icmp;
      for (int r = 0; r < 3; r++) {
        float* row = base + static_cast<size_t>(r) * siz_iz;
        for (int i = 0; i < nx; i++) row[i] = low[pos++];
      }
    }
  }
  if (gd_.neigh_z_high >= 0) {
    size_t pos = 0;
    for (int ic = 0; ic < ncmp; ic++) {
      float* base = w_level + static_cast<size_t>(ic) * siz_icmp;
      for (int r = 0; r < 3; r++) {
        float* row = base + static_cast<size_t>(nz - 3 + r) * siz_iz;
        for (int i = 0; i < nx; i++) row[i] = high[pos++];
      }
    }
  }
}

} // namespace cgfd2d
