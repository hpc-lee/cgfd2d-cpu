#pragma once

#include <array>
#include <cstddef>
#include <string>
#include <vector>

#include "cgfd2d/boundary.hpp"
#include "cgfd2d/constants.hpp"
#include "cgfd2d/fd_operators.hpp"
#include "cgfd2d/grid.hpp"
#include "cgfd2d/medium.hpp"
#include "cgfd2d/source.hpp"

namespace cgfd2d {

struct StationInput {
  std::string name;
  int is_coord = 1;
  int is_depth = 0;
  float x = 0.0f;
  float z = 0.0f;
};

struct StationLocation {
  std::string name;
  float x = 0.0f, z = 0.0f;
  float di = 0.0f, dk = 0.0f;
  int i = 0, k = 0;
};

struct StationResolution {
  std::vector<StationLocation> located;
  std::vector<std::string> skipped;
};

struct LineInput {
  std::string name;
  int start_i = 0, start_k = 0;
  int inc_i = 0, inc_k = 0;
  int count = 0;
};

struct SnapshotInput {
  std::string name;
  int start_i = 0, start_k = 0;
  int count_i = 0, count_k = 0;
  int inc_i = 1, inc_k = 1;
  int time_start = 0;
  int time_incre = 1;
  int save_velocity = 0;
  int save_stress = 0;
  int save_strain = 0;
};

struct SimulationParams {
  float dt = 0.0f;
  int steps = 0;
  float t0 = 0.0f;
  BoundaryConfig boundary;
  std::vector<StationLocation> stations;
  std::vector<LineInput> lines;
  std::vector<SnapshotInput> snapshots;
};

struct ReceiverResult {
  std::string name;
  float x = 0.0f, z = 0.0f;
  float di = 0.0f, dk = 0.0f;
  int i = 0, k = 0;
  std::array<int, 4> indx1d{};
  float lam0 = 0.0f;
  float mu0 = 0.0f;
  std::vector<float> seismo; // ncmp * max_nt
};

struct LineResult {
  std::string name;
  int seq = 0;
  int nr = 0;
  std::vector<int> recv_seq;
  std::vector<int> recv_iptr;
  std::vector<float> recv_x;
  std::vector<float> recv_z;
  std::vector<float> seismo; // nr * ncmp * max_nt
};

struct SnapshotResult {
  std::string name;
  int i1 = 0, k1 = 0, ni = 0, nk = 0;
  int di = 1, dk = 1;
  int it1 = 0, dit = 1;
  int i1_to_glob = 0, k1_to_glob = 0;
  int out_vel = 0, out_stress = 0, out_strain = 0;
  int is_acoustic = 0;
  std::vector<float> times;
  std::vector<float> Vx, Vz;
  std::vector<float> Txx, Tzz, Txz;
  std::vector<float> Tii, Eii;
  std::vector<float> Exx, Ezz, Exz;
};

struct SimResult {
  int ncmp = NCMP;
  int steps = 0;
  int active_snapshots = 0;
  int medium_type = 0;
  int visco_type = 0;
  std::vector<std::string> cmp_names;
  std::vector<ReceiverResult> receivers;
  std::vector<LineResult> lines;
  std::vector<SnapshotResult> snapshots; // only active snapshots
};

StationResolution resolve_stations(
    const Grid& gd, const std::vector<StationInput>& stations);

} // namespace cgfd2d
