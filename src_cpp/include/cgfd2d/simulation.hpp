#pragma once

#include <array>
#include <cstddef>
#include <memory>
#include <string>
#include <vector>

#include "cgfd2d/boundary.hpp"
#include "cgfd2d/constants.hpp"
#include "cgfd2d/fd_operators.hpp"
#include "cgfd2d/grid.hpp"
#include "cgfd2d/medium.hpp"
#include "cgfd2d/source.hpp"

namespace cgfd2d {

namespace detail {
struct RunContext;
}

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
  int chunk_steps = 10;
  FdScheme fd;
};

struct ReceiverInfo {
  std::string name;
  float x = 0.0f, z = 0.0f;
  float di = 0.0f, dk = 0.0f;
  int i = 0, k = 0;
  std::array<int, 4> indx1d{};
  float lam0 = 0.0f;
  float mu0 = 0.0f;
};

struct LineInfo {
  std::string name;
  int seq = 0;
  int nr = 0;
  std::vector<int> recv_seq;
  std::vector<int> recv_iptr;
  std::vector<float> recv_x;
  std::vector<float> recv_z;
};

struct SnapshotInfo {
  std::string name;
  int i1 = 0, k1 = 0, ni = 0, nk = 0;
  int di = 1, dk = 1;
  int it1 = 0, dit = 1;
  int i1_to_glob = 0, k1_to_glob = 0;
  int out_vel = 0, out_stress = 0, out_strain = 0;
  int is_acoustic = 0;
};

struct SnapshotChunk {
  int index = 0;
  std::vector<float> times;
  std::vector<float> Vx, Vz;
  std::vector<float> Txx, Tzz, Txz;
  std::vector<float> Tii;
  std::vector<float> Exx, Ezz, Exz;
};

struct SimulationChunk {
  int start_step = 0;
  int nsteps = 0;
  std::vector<float> times;       // one time per chunk step
  std::vector<float> receivers;   // [station][cmp][step]
  std::vector<std::vector<float>> lines; // [line][record][cmp][step]
  std::vector<SnapshotChunk> snapshots;
};

class Simulation {
 public:
  Simulation(Grid& gd, Medium& md, Source& src,
             const SimulationParams& params);
  ~Simulation();

  Simulation(const Simulation&) = delete;
  Simulation& operator=(const Simulation&) = delete;

  int steps() const { return steps_; }
  int ncmp() const { return ncmp_; }
  int medium_type() const { return medium_type_; }
  int visco_type() const { return visco_type_; }
  bool is_acoustic() const { return is_acoustic_; }
  const std::vector<std::string>& cmp_names() const { return cmp_names_; }
  const std::vector<ReceiverInfo>& receivers() const { return receivers_; }
  const std::vector<LineInfo>& lines() const { return lines_; }
  const std::vector<SnapshotInfo>& snapshots() const { return snapshots_; }

  const SimulationChunk& run_chunk(int max_steps);

 private:
  Grid& gd_;
  Medium& md_;
  Source& src_;
  float dt_;
  int steps_;
  float t0_;
  bool is_acoustic_;
  int ncmp_;
  int medium_type_;
  int visco_type_;
  std::vector<std::string> cmp_names_;
  std::vector<ReceiverInfo> receivers_;
  std::vector<LineInfo> lines_;
  std::vector<SnapshotInfo> snapshots_;
  FdScheme fd_;
  std::vector<float> wav_;
  float* w_pre_ = nullptr;
  float* w_tmp_ = nullptr;
  float* w_rhs_ = nullptr;
  float* w_end_ = nullptr;
  std::unique_ptr<detail::RunContext> ctx_;
  int step_cursor_ = 0;
  int chunk_steps_ = 10;
  size_t siz_icmp_ = 0;
  size_t siz_ilevel_ = 0;
  SimulationChunk chunk_;
};

StationResolution resolve_stations(
    const Grid& gd, const std::vector<StationInput>& stations);

} // namespace cgfd2d
