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

#ifdef CGFD2D_HAVE_MPI
#include <mpi.h>
#endif

namespace cgfd2d {

namespace detail {
struct RunContext;
}

struct StationLocation {
  std::string name;
  float x = 0.0f, z = 0.0f;
  float di = 0.0f, dk = 0.0f;
  int i = 0, k = 0;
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
  BoundaryData boundary_data;
  std::vector<StationLocation> stations;
  std::vector<LineInput> lines;
  std::vector<SnapshotInput> snapshots;
  int chunk_steps = 10;
  FdScheme fd;
};

struct ReceiverInfo {
  std::string name;
  int global_index = 0;
  bool owned = false;
  float x = 0.0f, z = 0.0f;
  float di = 0.0f, dk = 0.0f;
  int i = 0, k = 0;
  std::array<int, 4> indx1d{};
  float lam0 = 0.0f;
  float mu0 = 0.0f;
};

struct LocalLineSample {
  int slot = 0;
  int iptr = 0;
};

struct LineInfo {
  std::string name;
  int seq = 0;
  int nr = 0;
  std::vector<int> recv_seq;
  std::vector<int> recv_iptr;
  std::vector<float> recv_x;
  std::vector<float> recv_z;
  // Global physical grid indices (without ghost offset) per global slot.
  std::vector<int> recv_gi;
  std::vector<int> recv_gk;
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

struct LocalSnapBlock {
  int active = 0;
  int lni = 0, lnk = 0;
  int out_i0 = 0, out_k0 = 0;
  int i1 = 0, k1 = 0;  // local array index of first local sample
  int di = 1, dk = 1;
};

struct SnapshotChunk {
  int index = 0;
  int ni = 0, nk = 0;
  std::vector<float> times;
  std::vector<float> Vx, Vz;
  std::vector<float> Txx, Tzz, Txz;
  std::vector<float> Tii;
  std::vector<float> Exx, Ezz, Exz;
};

struct SimulationChunk {
  int start_step = 0;
  int nsteps = 0;
  int receiver_count = 0;
  std::vector<int> line_nr;
  std::vector<float> times;       // one time per chunk step
  std::vector<float> receivers;   // [station][cmp][step]
  std::vector<std::vector<float>> lines; // [line][record][cmp][step]
  std::vector<SnapshotChunk> snapshots;
};

class Simulation {
 public:
#ifdef CGFD2D_HAVE_MPI
  Simulation(Grid gd, Medium& md, Source src,
             const SimulationParams& params, MPI_Comm comm = MPI_COMM_NULL);
#else
  Simulation(Grid gd, Medium& md, Source src,
             const SimulationParams& params, int comm = 0);
#endif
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

  // Time-stepping operators (no internal time/step loop).  Wavefields are
  // owned by Simulation; Python passes only integers/coefficients.
  // stage_kind: 0=first RK stage, 1=middle RK stage, 2=final RK stage.
  void exchange_halo_begin();
  void onestage(int it, int istage);
  void rk_combine(float coef_a, float coef_b, int stage_kind);
  void exchange_halo_send(int stage_kind);
  void exchange_halo_finish(int stage_kind);
  void apply_ablexp();
  void zero_edge();
  void rotate_levels();
  void sample_step(int it);
  const SimulationChunk& finish_chunk();

  const SimulationChunk& run_chunk(int max_steps);
  // Test-only copy of one level (0=pre, 1=tmp, 2=rhs, 3=end).
  std::vector<float> debug_wavefield(int level) const;

 private:
  void init_medium_metadata();
  void init_receivers(const SimulationParams& params);
  void init_lines(const SimulationParams& params);
  void init_snapshots(const SimulationParams& params);
  void init_output_gather_maps();
  LocalSnapBlock snap_block_for(const SnapshotInfo& snap, int rank) const;
  void block_for_rank(int rank, int& gi0, int& gk0, int& ni, int& nk) const;
  void gather_chunk_outputs();
  Boundary init_boundary(const SimulationParams& params) const;
  void init_wavefield(Boundary&& boundary);
  void init_chunk_storage();
  void open_chunk(int start);
  void exchange_halo_async_begin();
  void exchange_halo_async_send(float* w_level);
  void exchange_halo_async_finish(float* w_level);

  Grid gd_;
  Medium& md_;
  Source src_;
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
  bool chunk_open_ = false;
  int chunk_start_ = 0;
  int chunk_len_ = 0;
  size_t siz_icmp_ = 0;
  size_t siz_ilevel_ = 0;
  SimulationChunk chunk_;
#ifdef CGFD2D_HAVE_MPI
  MPI_Comm comm_ = MPI_COMM_NULL;
  MPI_Request halo_req_[8];
  int halo_req_count_ = 0;
#endif
  std::vector<float> halo_send_[4];
  std::vector<float> halo_recv_[4];
  std::vector<size_t> halo_count_;
  bool halo_active_ = false;
  std::vector<int> owned_receiver_indices_;
  std::vector<std::vector<LocalLineSample>> local_line_samples_;
  std::vector<LocalSnapBlock> local_snap_blocks_;
  std::vector<SnapshotChunk> local_snap_chunks_;
  std::vector<std::vector<int>> receiver_global_by_rank_;
  std::vector<std::vector<std::vector<int>>> line_slots_by_rank_;
  std::vector<std::vector<LocalSnapBlock>> snap_blocks_by_rank_;
  std::vector<int> gather_line_counts_;
};

} // namespace cgfd2d
