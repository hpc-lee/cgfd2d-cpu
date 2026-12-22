#include "run_context.hpp"
#include "media_policy.hpp"

#include <algorithm>
#include <cstring>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace cgfd2d {

namespace {

template <bool AccumulateEnd>
void update_pml_tmp_rk(detail::RunContext& ctx, float coef_a, float coef_b) {
  if (ctx.bdry.is_enable_pml != 1) return;
  for (int idim = 0; idim < 2; idim++) {
    for (int iside = 0; iside < 2; iside++) {
      if (ctx.bdry.is_sides_pml[idim][iside] == 0) continue;
      PmlSide& ps = ctx.bdry.pml[idim][iside];
      const float* __restrict__ pre = ps.aux_level(ps.pre_lvl);
      const float* __restrict__ rhs = ps.aux_level(2);
      float* __restrict__ tmp = ps.aux_level(1);
      for (size_t iptr = 0; iptr < ps.aux_siz_ilevel; iptr++) {
        tmp[iptr] = pre[iptr] + coef_a * rhs[iptr];
      }
      float* __restrict__ end = ps.aux_level(ps.end_lvl);
      if constexpr (AccumulateEnd) {
        for (size_t iptr = 0; iptr < ps.aux_siz_ilevel; iptr++) {
          end[iptr] += coef_b * rhs[iptr];
        }
      } else {
        for (size_t iptr = 0; iptr < ps.aux_siz_ilevel; iptr++) {
          end[iptr] = pre[iptr] + coef_b * rhs[iptr];
        }
      }
    }
  }
}

void update_pml_end_rk(detail::RunContext& ctx, float coef_b) {
  if (ctx.bdry.is_enable_pml != 1) return;
  for (int idim = 0; idim < 2; idim++) {
    for (int iside = 0; iside < 2; iside++) {
      if (ctx.bdry.is_sides_pml[idim][iside] == 0) continue;
      PmlSide& ps = ctx.bdry.pml[idim][iside];
      const float* __restrict__ rhs = ps.aux_level(2);
      float* __restrict__ end = ps.aux_level(ps.end_lvl);
      for (size_t iptr = 0; iptr < ps.aux_siz_ilevel; iptr++) {
        end[iptr] += coef_b * rhs[iptr];
      }
    }
  }
}

int mpi_neighbor(int n) {
#ifdef CGFD2D_HAVE_MPI
  return (n < 0) ? MPI_PROC_NULL : n;
#else
  (void)n;
  return -1;
#endif
}

LocalSnapBlock compute_local_snap_block(const SnapshotInfo& snap,
                                        int gi0, int gk0, int ni, int nk) {
  LocalSnapBlock lb;
  if (snap.ni <= 0 || snap.nk <= 0) return lb;
  int cfirst = -1, clast = -1;
  for (int c = 0; c < snap.ni; c++) {
    int gi = (snap.i1 - 3) + c * snap.di;
    if (gi >= gi0 && gi < gi0 + ni) {
      if (cfirst < 0) cfirst = c;
      clast = c;
    }
  }
  int kfirst = -1, klast = -1;
  for (int c = 0; c < snap.nk; c++) {
    int gk = (snap.k1 - 3) + c * snap.dk;
    if (gk >= gk0 && gk < gk0 + nk) {
      if (kfirst < 0) kfirst = c;
      klast = c;
    }
  }
  if (cfirst < 0 || kfirst < 0) return lb;
  lb.active = 1;
  lb.lni = clast - cfirst + 1;
  lb.lnk = klast - kfirst + 1;
  lb.out_i0 = cfirst;
  lb.out_k0 = kfirst;
  lb.i1 = snap.i1 + cfirst * snap.di - gi0;
  lb.k1 = snap.k1 + kfirst * snap.dk - gk0;
  lb.di = snap.di;
  lb.dk = snap.dk;
  return lb;
}

} // namespace

#ifdef CGFD2D_HAVE_MPI
Simulation::Simulation(Grid gd, Medium& md, Source src,
                       const SimulationParams& params, MPI_Comm comm)
#else
Simulation::Simulation(Grid gd, Medium& md, Source src,
                       const SimulationParams& params, int comm)
#endif
    : gd_(gd),
      md_(md),
      src_(src),
      dt_(params.dt),
      steps_(params.steps),
      t0_(params.t0),
      fd_(params.fd),
      chunk_steps_(params.chunk_steps) {
#ifdef CGFD2D_HAVE_MPI
  comm_ = comm;
#else
  (void)comm;
#endif
  halo_active_ = gd_.mpi_size > 1;
  if (chunk_steps_ < 1) {
    throw std::runtime_error("chunk_steps must be >= 1");
  }
  init_medium_metadata();
  init_receivers(params);
  init_lines(params);
  init_snapshots(params);
  init_output_gather_maps();
  init_wavefield(init_boundary(params));
  init_chunk_storage();
}

void Simulation::init_medium_metadata() {
  is_acoustic_ = detail::medium_is_acoustic(md_);
  ncmp_ = detail::medium_ncmp(md_);
  medium_type_ = static_cast<int>(md_.kind);
  visco_type_ = static_cast<int>(md_.visco_kind);
  detail::medium_component_names(md_, cmp_names_);
  siz_icmp_ = gd_.siz_icmp;
  siz_ilevel_ = static_cast<size_t>(ncmp_) * siz_icmp_;
}

void Simulation::init_receivers(const SimulationParams& params) {
  owned_receiver_indices_.clear();
  const size_t nsta = params.stations.size();
  receivers_.assign(nsta, ReceiverInfo());
  for (size_t gi_st = 0; gi_st < nsta; gi_st++) {
    const StationLocation& loc = params.stations[gi_st];
    ReceiverInfo one;
    one.name = loc.name;
    one.global_index = static_cast<int>(gi_st);
    one.x = loc.x;
    one.z = loc.z;
    one.i = loc.i;
    one.k = loc.k;
    one.di = loc.di;
    one.dk = loc.dk;
    one.owned = false;
    int gphy_i = loc.i - gd_.fdx_nghosts;
    int gphy_k = loc.k - gd_.fdz_nghosts;
    bool owned = (gphy_i >= gd_.gi0 &&
                  gphy_i < gd_.gi0 + gd_.ni &&
                  gphy_k >= gd_.gk0 &&
                  gphy_k < gd_.gk0 + gd_.nk);
    if (owned) {
      int li = loc.i - gd_.gi0;
      int lk = loc.k - gd_.gk0;
      one.owned = true;
      one.indx1d[0] = li + lk * static_cast<int>(gd_.siz_iz);
      one.indx1d[1] = li + 1 + lk * static_cast<int>(gd_.siz_iz);
      one.indx1d[2] = li + (lk + 1) * static_cast<int>(gd_.siz_iz);
      one.indx1d[3] = li + 1 + (lk + 1) * static_cast<int>(gd_.siz_iz);
      detail::medium_receiver_stiffness(md_, one.indx1d[0], one.lam0,
                                        one.mu0);
      owned_receiver_indices_.push_back(static_cast<int>(gi_st));
    }
    receivers_[gi_st] = one;
  }
#ifdef CGFD2D_HAVE_MPI
  if (gd_.mpi_size > 1 && comm_ != MPI_COMM_NULL && nsta > 0) {
    std::vector<float> local(2 * nsta, 0.0f), global(2 * nsta, 0.0f);
    for (int idx : owned_receiver_indices_) {
      local[static_cast<size_t>(2 * idx)] = receivers_[idx].lam0;
      local[static_cast<size_t>(2 * idx + 1)] = receivers_[idx].mu0;
    }
    MPI_Allreduce(local.data(), global.data(),
                  static_cast<int>(2 * nsta), MPI_FLOAT, MPI_SUM, comm_);
    for (size_t idx = 0; idx < nsta; idx++) {
      receivers_[idx].lam0 = global[2 * idx];
      receivers_[idx].mu0 = global[2 * idx + 1];
    }
  }
#endif
}

void Simulation::init_lines(const SimulationParams& params) {
  lines_.clear();
  local_line_samples_.clear();
  for (size_t n = 0; n < params.lines.size(); n++) {
    const LineInput& li = params.lines[n];
    std::vector<int> seqs, gi_list, gk_list;
    for (int ipt = 0; ipt < li.count; ipt++) {
      int gi = li.start_i + ipt * li.inc_i;
      int gk = li.start_k + ipt * li.inc_k;
      if (gi < 0 || gi >= gd_.global_ni ||
          gk < 0 || gk >= gd_.global_nk) {
        continue;
      }
      seqs.push_back(ipt);
      gi_list.push_back(gi);
      gk_list.push_back(gk);
    }
    int nr = static_cast<int>(seqs.size());
    if (nr == 0) continue;
    LineInfo line;
    line.name = li.name;
    line.seq = static_cast<int>(n);
    line.nr = nr;
    line.recv_seq = seqs;
    line.recv_gi = gi_list;
    line.recv_gk = gk_list;
    line.recv_x.assign(static_cast<size_t>(nr), 0.0f);
    line.recv_z.assign(static_cast<size_t>(nr), 0.0f);
    std::vector<LocalLineSample> local;
    for (int s = 0; s < nr; s++) {
      int gi = gi_list[static_cast<size_t>(s)];
      int gk = gk_list[static_cast<size_t>(s)];
      if (gi >= gd_.gi0 && gi < gd_.gi0 + gd_.ni &&
          gk >= gd_.gk0 && gk < gd_.gk0 + gd_.nk) {
        int i = gi - gd_.gi0 + gd_.fdx_nghosts;
        int k = gk - gd_.gk0 + gd_.fdz_nghosts;
        local.push_back(LocalLineSample{
            s, i + k * static_cast<int>(gd_.siz_iz)});
        line.recv_x[static_cast<size_t>(s)] = gd_.coord_get_x(i, k);
        line.recv_z[static_cast<size_t>(s)] = gd_.coord_get_z(i, k);
      }
    }
#ifdef CGFD2D_HAVE_MPI
    if (gd_.mpi_size > 1 && comm_ != MPI_COMM_NULL) {
      std::vector<float> gx(static_cast<size_t>(nr), 0.0f);
      std::vector<float> gz(static_cast<size_t>(nr), 0.0f);
      MPI_Allreduce(line.recv_x.data(), gx.data(), nr, MPI_FLOAT, MPI_SUM,
                    comm_);
      MPI_Allreduce(line.recv_z.data(), gz.data(), nr, MPI_FLOAT, MPI_SUM,
                    comm_);
      line.recv_x.swap(gx);
      line.recv_z.swap(gz);
    }
#endif
    lines_.push_back(std::move(line));
    local_line_samples_.push_back(std::move(local));
  }
}

void Simulation::init_snapshots(const SimulationParams& params) {
  snapshots_.clear();
  local_snap_blocks_.clear();
  local_snap_chunks_.clear();
  for (size_t n = 0; n < params.snapshots.size(); n++) {
    const SnapshotInput& si = params.snapshots[n];
    if (si.save_strain == 1 &&
        !detail::medium_snapshot_strain_supported(md_)) {
      throw std::runtime_error(
          "snapshot save_strain is not supported for this medium");
    }
    int gk1 = -1, ngk = 0, k_in_nc = 0;
    for (int n3 = 0; n3 < si.count_k; n3++) {
      int gk = si.start_k + n3 * si.inc_k;
      if (gk >= 0 && gk < gd_.global_nk) {
        if (gk1 == -1) {
          gk1 = gk;
          k_in_nc = n3;
        }
        ngk++;
      }
      if (gk > gd_.global_nk - 1) break;
    }
    int gi1 = -1, ngi = 0, i_in_nc = 0;
    for (int n1 = 0; n1 < si.count_i; n1++) {
      int gi = si.start_i + n1 * si.inc_i;
      if (gi >= 0 && gi < gd_.global_ni) {
        if (gi1 == -1) {
          gi1 = gi;
          i_in_nc = n1;
        }
        ngi++;
      }
      if (gi > gd_.global_ni - 1) break;
    }
    if (ngi > 0 && ngk > 0) {
      SnapshotInfo snap;
      snap.name = si.name;
      snap.i1 = gi1 + gd_.fdx_nghosts;
      snap.k1 = gk1 + gd_.fdz_nghosts;
      snap.ni = ngi;
      snap.nk = ngk;
      snap.di = si.inc_i;
      snap.dk = si.inc_k;
      snap.it1 = si.time_start;
      snap.dit = si.time_incre;
      snap.out_vel = si.save_velocity;
      snap.out_stress = si.save_stress;
      snap.out_strain = si.save_strain;
      snap.is_acoustic = is_acoustic_ ? 1 : 0;
      snap.i1_to_glob = i_in_nc;
      snap.k1_to_glob = k_in_nc;
      LocalSnapBlock lb = compute_local_snap_block(
          snap, gd_.gi0, gd_.gk0, gd_.ni, gd_.nk);
      snapshots_.push_back(std::move(snap));
      local_snap_blocks_.push_back(lb);
    }
  }
  local_snap_chunks_.resize(snapshots_.size());
  for (size_t n = 0; n < snapshots_.size(); n++) {
    local_snap_chunks_[n].index = static_cast<int>(n);
    local_snap_chunks_[n].ni = local_snap_blocks_[n].lni;
    local_snap_chunks_[n].nk = local_snap_blocks_[n].lnk;
  }
}

void Simulation::block_for_rank(int rank, int& gi0, int& gk0, int& ni,
                                int& nk) const {
  int npx = gd_.npx > 0 ? gd_.npx : 1;
  int npz = gd_.npz > 0 ? gd_.npz : 1;
  int ix = rank / npz;
  int iz = rank % npz;
  if (ix < 0 || ix >= npx || iz < 0 || iz >= npz ||
      static_cast<int>(gd_.x_part_starts.size()) < npx ||
      static_cast<int>(gd_.z_part_starts.size()) < npz) {
    throw std::runtime_error("missing partition metadata for output gather");
  }
  gi0 = gd_.x_part_starts[ix];
  ni = gd_.x_part_sizes[ix];
  gk0 = gd_.z_part_starts[iz];
  nk = gd_.z_part_sizes[iz];
}

LocalSnapBlock Simulation::snap_block_for(const SnapshotInfo& snap,
                                          int rank) const {
  int gi0, gk0, ni, nk;
  block_for_rank(rank, gi0, gk0, ni, nk);
  return compute_local_snap_block(snap, gi0, gk0, ni, nk);
}

void Simulation::init_output_gather_maps() {
  receiver_global_by_rank_.clear();
  line_slots_by_rank_.clear();
  snap_blocks_by_rank_.clear();
  if (gd_.mpi_size <= 1) return;
  if (gd_.mpi_rank != 0) return;
  const int nranks = gd_.mpi_size;
  receiver_global_by_rank_.assign(static_cast<size_t>(nranks), {});
  for (size_t i = 0; i < receivers_.size(); i++) {
    const ReceiverInfo& r = receivers_[i];
    int gi = r.i - gd_.fdx_nghosts;
    int gk = r.k - gd_.fdz_nghosts;
    int owner = -1;
    for (int rank = 0; rank < nranks; rank++) {
      int gi0, gk0, ni, nk;
      block_for_rank(rank, gi0, gk0, ni, nk);
      if (gi >= gi0 && gi < gi0 + ni && gk >= gk0 && gk < gk0 + nk) {
        owner = rank;
        break;
      }
    }
    if (owner < 0) {
      throw std::runtime_error("receiver owner rank not found");
    }
    receiver_global_by_rank_[static_cast<size_t>(owner)].push_back(
        static_cast<int>(i));
  }
  line_slots_by_rank_.resize(lines_.size());
  for (size_t l = 0; l < lines_.size(); l++) {
    line_slots_by_rank_[l].assign(static_cast<size_t>(nranks), {});
    for (int s = 0; s < lines_[l].nr; s++) {
      int gi = lines_[l].recv_gi[static_cast<size_t>(s)];
      int gk = lines_[l].recv_gk[static_cast<size_t>(s)];
      int owner = -1;
      for (int rank = 0; rank < nranks; rank++) {
        int gi0, gk0, ni, nk;
        block_for_rank(rank, gi0, gk0, ni, nk);
        if (gi >= gi0 && gi < gi0 + ni && gk >= gk0 && gk < gk0 + nk) {
          owner = rank;
          break;
        }
      }
      if (owner < 0) {
        throw std::runtime_error("line point owner rank not found");
      }
      line_slots_by_rank_[l][static_cast<size_t>(owner)].push_back(s);
    }
  }
  snap_blocks_by_rank_.resize(snapshots_.size());
  for (size_t n = 0; n < snapshots_.size(); n++) {
    snap_blocks_by_rank_[n].resize(static_cast<size_t>(nranks));
    for (int rank = 0; rank < nranks; rank++) {
      snap_blocks_by_rank_[n][static_cast<size_t>(rank)] =
          snap_block_for(snapshots_[n], rank);
    }
  }
}

Boundary Simulation::init_boundary(const SimulationParams& params) const {
  Boundary bdry_holder;
  bdry_holder.init(gd_, params.boundary, dt_, is_acoustic_ ? 3 : 5, comm_);
  if (bdry_holder.is_sides_free[1][1] == 1 && !is_acoustic_) {
    bdry_holder.calc_free_matrix(gd_, md_);
  }
  return bdry_holder;
}

void Simulation::init_wavefield(Boundary&& boundary) {
  md_.prepare_for_time_stepping();

  wav_.assign(4 * siz_ilevel_, 0.0f);
  w_pre_ = wav_.data();
  w_tmp_ = wav_.data() + siz_ilevel_;
  w_rhs_ = wav_.data() + 2 * siz_ilevel_;
  w_end_ = wav_.data() + 3 * siz_ilevel_;

  ctx_ = std::make_unique<detail::RunContext>(
      gd_, md_, src_, fd_, std::move(boundary), w_rhs_, ncmp_);
}

void Simulation::init_chunk_storage() {
  // Preallocate reusable storage for one chunk.
  chunk_.times.reserve(static_cast<size_t>(chunk_steps_));
  chunk_.receivers.reserve(
      owned_receiver_indices_.size() * static_cast<size_t>(ncmp_) *
      static_cast<size_t>(chunk_steps_));
  chunk_.lines.resize(lines_.size());
  chunk_.line_nr.resize(lines_.size(), 0);
  for (size_t l = 0; l < lines_.size(); l++) {
    size_t local_nr = local_line_samples_[l].size();
    chunk_.line_nr[l] = static_cast<int>(local_nr);
    chunk_.lines[l].reserve(local_nr * static_cast<size_t>(ncmp_) *
                            static_cast<size_t>(chunk_steps_));
  }
  chunk_.snapshots.resize(snapshots_.size());
  for (size_t sn = 0; sn < snapshots_.size(); sn++) {
    chunk_.snapshots[sn].index = static_cast<int>(sn);
    chunk_.snapshots[sn].ni = snapshots_[sn].ni;
    chunk_.snapshots[sn].nk = snapshots_[sn].nk;
  }
  if (halo_active_ && gd_.mpi_size > 1) {
    size_t cand = static_cast<size_t>(ncmp_) * 3u;
    // Full rows/columns are exchanged (see exchange_halo_async_finish).
    size_t cap_x = cand * static_cast<size_t>(gd_.nz);
    size_t cap_z = cand * static_cast<size_t>(gd_.nx);
    size_t cap = cap_x > cap_z ? cap_x : cap_z;
    for (int q = 0; q < 4; q++) {
      halo_send_[q].assign(cap, 0.0f);
      halo_recv_[q].assign(cap, 0.0f);
    }
  }
}

void Simulation::exchange_halo_async_begin() {
  if (!halo_active_ || gd_.mpi_size <= 1) return;
#ifdef CGFD2D_HAVE_MPI
  const int ncmp = ncmp_;
  const int gx0 = mpi_neighbor(gd_.neigh_x_low);
  const int gx1 = mpi_neighbor(gd_.neigh_x_high);
  const int xcount = ncmp * gd_.nz * 3;
  halo_req_count_ = 0;
  auto post_recv = [&](int buf, int src, int count, int tag) {
    if (src == MPI_PROC_NULL) return;
    MPI_Irecv(halo_recv_[buf].data(), count, MPI_FLOAT, src, tag, comm_,
              &halo_req_[halo_req_count_++]);
  };
  // x-face receives are registered before the stage kernel.  z-face
  // receives are posted in finish() after the x ghost columns (including
  // diagonal corner values) have been unpacked.
  post_recv(0, gx0, xcount, 101);  // left ghost <- left neighbor right cols
  post_recv(1, gx1, xcount, 102);  // right ghost <- right neighbor left cols
#endif
}

void Simulation::exchange_halo_async_send(float* w_level) {
  if (!halo_active_ || gd_.mpi_size <= 1) return;
#ifdef CGFD2D_HAVE_MPI
  // x faces exchange full z rows so the later z-face exchange can see
  // updated x-ghost values at interior rows.  z faces are exchanged after
  // x unpack in finish(); together they populate the diagonal corner ghosts
  // needed by bilinear station interpolation.
  const int ncmp = ncmp_;
  const int ni1 = gd_.ni1, ni2 = gd_.ni2;
  const int nz = gd_.nz;
  const size_t siz_iz = gd_.siz_iz;
  const size_t siz_icmp = gd_.siz_icmp;
  const int gx0 = mpi_neighbor(gd_.neigh_x_low);
  const int gx1 = mpi_neighbor(gd_.neigh_x_high);
  const int xcount = ncmp * nz * 3;

  auto pack_x_left = [&](std::vector<float>& buf) {
    size_t pos = 0;
    for (int ic = 0; ic < ncmp; ic++) {
      const float* base = w_level + static_cast<size_t>(ic) * siz_icmp;
      for (int k = 0; k < nz; k++) {
        const float* p = base + static_cast<size_t>(k) * siz_iz + ni1;
        buf[pos++] = p[0];
        buf[pos++] = p[1];
        buf[pos++] = p[2];
      }
    }
  };
  auto pack_x_right = [&](std::vector<float>& buf) {
    size_t pos = 0;
    for (int ic = 0; ic < ncmp; ic++) {
      const float* base = w_level + static_cast<size_t>(ic) * siz_icmp;
      for (int k = 0; k < nz; k++) {
        const float* p = base + static_cast<size_t>(k) * siz_iz +
                         (ni2 - 2);
        buf[pos++] = p[0];
        buf[pos++] = p[1];
        buf[pos++] = p[2];
      }
    }
  };
  auto post_send = [&](int buf, int dest, int count, int tag) {
    if (dest == MPI_PROC_NULL) return;
    MPI_Isend(halo_send_[buf].data(), count, MPI_FLOAT, dest, tag, comm_,
              &halo_req_[halo_req_count_++]);
  };
  if (gx0 != MPI_PROC_NULL) pack_x_left(halo_send_[0]);
  post_send(0, gx0, xcount, 102);
  if (gx1 != MPI_PROC_NULL) pack_x_right(halo_send_[1]);
  post_send(1, gx1, xcount, 101);
#else
  (void)w_level;
#endif
}

void Simulation::exchange_halo_async_finish(float* w_level) {
  if (!halo_active_ || gd_.mpi_size <= 1) return;
#ifdef CGFD2D_HAVE_MPI
  const int ncmp = ncmp_;
  const int nk1 = gd_.nk1, nk2 = gd_.nk2;
  const int nx = gd_.nx, nz = gd_.nz;
  const size_t siz_iz = gd_.siz_iz;
  const size_t siz_icmp = gd_.siz_icmp;
  const int gx0 = mpi_neighbor(gd_.neigh_x_low);
  const int gx1 = mpi_neighbor(gd_.neigh_x_high);
  const int gz0 = mpi_neighbor(gd_.neigh_z_low);
  const int gz1 = mpi_neighbor(gd_.neigh_z_high);

  // Complete the x-face exchange first and unpack all z rows into the x
  // ghost columns.
  if (halo_req_count_ > 0) {
    MPI_Waitall(halo_req_count_, halo_req_, MPI_STATUSES_IGNORE);
    halo_req_count_ = 0;
  }
  auto unpack_x_left = [&](const std::vector<float>& buf) {
    size_t pos = 0;
    for (int ic = 0; ic < ncmp; ic++) {
      float* base = w_level + static_cast<size_t>(ic) * siz_icmp;
      for (int k = 0; k < nz; k++) {
        float* p = base + static_cast<size_t>(k) * siz_iz;
        p[0] = buf[pos++];
        p[1] = buf[pos++];
        p[2] = buf[pos++];
      }
    }
  };
  auto unpack_x_right = [&](const std::vector<float>& buf) {
    size_t pos = 0;
    for (int ic = 0; ic < ncmp; ic++) {
      float* base = w_level + static_cast<size_t>(ic) * siz_icmp;
      for (int k = 0; k < nz; k++) {
        float* p = base + static_cast<size_t>(k) * siz_iz + (nx - 3);
        p[0] = buf[pos++];
        p[1] = buf[pos++];
        p[2] = buf[pos++];
      }
    }
  };
  if (gx0 != MPI_PROC_NULL) unpack_x_left(halo_recv_[0]);
  if (gx1 != MPI_PROC_NULL) unpack_x_right(halo_recv_[1]);

  // Then exchange z faces across all nx columns (including the just-updated
  // x ghost columns) so diagonal corner ghosts receive neighbor values.
  const int zcount = ncmp * 3 * nx;
  halo_req_count_ = 0;
  auto post_recv = [&](int buf, int src, int count, int tag) {
    if (src == MPI_PROC_NULL) return;
    MPI_Irecv(halo_recv_[buf].data(), count, MPI_FLOAT, src, tag, comm_,
              &halo_req_[halo_req_count_++]);
  };
  auto post_send = [&](int buf, int dest, int count, int tag) {
    if (dest == MPI_PROC_NULL) return;
    MPI_Isend(halo_send_[buf].data(), count, MPI_FLOAT, dest, tag, comm_,
              &halo_req_[halo_req_count_++]);
  };
  post_recv(2, gz0, zcount, 104);  // bottom ghost <- bottom neighbor top rows
  post_recv(3, gz1, zcount, 103);  // top ghost <- top neighbor bottom rows
  auto pack_z_low = [&](std::vector<float>& buf) {
    size_t pos = 0;
    for (int ic = 0; ic < ncmp; ic++) {
      const float* base = w_level + static_cast<size_t>(ic) * siz_icmp;
      for (int r = 0; r < 3; r++) {
        const float* row = base + static_cast<size_t>(nk1 + r) * siz_iz;
        for (int i = 0; i < nx; i++) buf[pos++] = row[i];
      }
    }
  };
  auto pack_z_high = [&](std::vector<float>& buf) {
    size_t pos = 0;
    for (int ic = 0; ic < ncmp; ic++) {
      const float* base = w_level + static_cast<size_t>(ic) * siz_icmp;
      for (int r = 0; r < 3; r++) {
        const float* row = base + static_cast<size_t>(nk2 - 2 + r) * siz_iz;
        for (int i = 0; i < nx; i++) buf[pos++] = row[i];
      }
    }
  };
  if (gz0 != MPI_PROC_NULL) pack_z_low(halo_send_[2]);
  post_send(2, gz0, zcount, 103);
  if (gz1 != MPI_PROC_NULL) pack_z_high(halo_send_[3]);
  post_send(3, gz1, zcount, 104);
  if (halo_req_count_ > 0) {
    MPI_Waitall(halo_req_count_, halo_req_, MPI_STATUSES_IGNORE);
    halo_req_count_ = 0;
  }
  auto unpack_z_low = [&](const std::vector<float>& buf) {
    size_t pos = 0;
    for (int ic = 0; ic < ncmp; ic++) {
      float* base = w_level + static_cast<size_t>(ic) * siz_icmp;
      for (int r = 0; r < 3; r++) {
        float* row = base + static_cast<size_t>(r) * siz_iz;
        for (int i = 0; i < nx; i++) row[i] = buf[pos++];
      }
    }
  };
  auto unpack_z_high = [&](const std::vector<float>& buf) {
    size_t pos = 0;
    for (int ic = 0; ic < ncmp; ic++) {
      float* base = w_level + static_cast<size_t>(ic) * siz_icmp;
      for (int r = 0; r < 3; r++) {
        float* row = base + static_cast<size_t>(nz - 3 + r) * siz_iz;
        for (int i = 0; i < nx; i++) row[i] = buf[pos++];
      }
    }
  };
  if (gz0 != MPI_PROC_NULL) unpack_z_low(halo_recv_[2]);
  if (gz1 != MPI_PROC_NULL) unpack_z_high(halo_recv_[3]);
#else
  (void)w_level;
#endif
}

Simulation::~Simulation() = default;

void Simulation::gather_chunk_outputs() {
  SimulationChunk& chunk = chunk_;
  const int n = chunk.nsteps;
  if (n <= 0) return;
  const int ncmp = ncmp_;
  const int rec_size = ncmp * n;
  bool distributed = false;
#ifdef CGFD2D_HAVE_MPI
  distributed = gd_.mpi_size > 1 && comm_ != MPI_COMM_NULL;
#endif
  if (!distributed) {
    chunk.receiver_count = static_cast<int>(receivers_.size());
    for (size_t l = 0; l < lines_.size(); l++) {
      chunk.line_nr[l] = lines_[l].nr;
    }
    for (size_t sn = 0; sn < snapshots_.size(); sn++) {
      chunk.snapshots[sn] = local_snap_chunks_[sn];
      chunk.snapshots[sn].index = static_cast<int>(sn);
      chunk.snapshots[sn].ni = snapshots_[sn].ni;
      chunk.snapshots[sn].nk = snapshots_[sn].nk;
    }
    return;
  }
#ifdef CGFD2D_HAVE_MPI
  const int rank = gd_.mpi_rank;
  const int nranks = gd_.mpi_size;
  const bool is_root = rank == 0;
  float dummy = 0.0f;

  // Receivers
  {
    int local_count = static_cast<int>(
        owned_receiver_indices_.size()) * rec_size;
    if (is_root) {
      std::vector<int> counts(static_cast<size_t>(nranks), 0);
      std::vector<int> displs(static_cast<size_t>(nranks), 0);
      int cursor = 0;
      for (int r = 0; r < nranks; r++) {
        counts[static_cast<size_t>(r)] =
            static_cast<int>(
                receiver_global_by_rank_[static_cast<size_t>(r)].size()) *
            rec_size;
        displs[static_cast<size_t>(r)] = cursor;
        cursor += counts[static_cast<size_t>(r)];
      }
      std::vector<float> gathered(static_cast<size_t>(cursor), 0.0f);
      const float* sendptr =
          chunk.receivers.empty() ? &dummy : chunk.receivers.data();
      float* recvptr = gathered.empty() ? &dummy : gathered.data();
      MPI_Gatherv(sendptr, local_count, MPI_FLOAT, recvptr, counts.data(),
                  displs.data(), MPI_FLOAT, 0, comm_);
      std::vector<float> global(
          receivers_.size() * static_cast<size_t>(rec_size), 0.0f);
      for (int r = 0; r < nranks; r++) {
        const auto& slots = receiver_global_by_rank_[static_cast<size_t>(r)];
        for (size_t j = 0; j < slots.size(); j++) {
          size_t gslot = static_cast<size_t>(slots[j]);
          std::memcpy(global.data() + gslot * static_cast<size_t>(rec_size),
                      gathered.data() + static_cast<size_t>(displs[static_cast<size_t>(r)]) +
                          j * static_cast<size_t>(rec_size),
                      static_cast<size_t>(rec_size) * sizeof(float));
        }
      }
      chunk.receivers.swap(global);
      chunk.receiver_count = static_cast<int>(receivers_.size());
    } else {
      const float* sendptr =
          chunk.receivers.empty() ? &dummy : chunk.receivers.data();
      MPI_Gatherv(sendptr, local_count, MPI_FLOAT, nullptr, nullptr, nullptr,
                  MPI_FLOAT, 0, comm_);
      chunk.receiver_count = static_cast<int>(owned_receiver_indices_.size());
    }
  }

  // Receiver lines
  for (size_t l = 0; l < lines_.size(); l++) {
    int local_nr = chunk.line_nr[l];
    int local_count = local_nr * rec_size;
    const float* sendptr =
        chunk.lines[l].empty() ? &dummy : chunk.lines[l].data();
    if (is_root) {
      std::vector<int> counts(static_cast<size_t>(nranks), 0);
      std::vector<int> displs(static_cast<size_t>(nranks), 0);
      int cursor = 0;
      for (int r = 0; r < nranks; r++) {
        counts[static_cast<size_t>(r)] = static_cast<int>(
            line_slots_by_rank_[l][static_cast<size_t>(r)].size()) * rec_size;
        displs[static_cast<size_t>(r)] = cursor;
        cursor += counts[static_cast<size_t>(r)];
      }
      std::vector<float> gathered(static_cast<size_t>(cursor), 0.0f);
      float* recvptr = gathered.empty() ? &dummy : gathered.data();
      MPI_Gatherv(sendptr, local_count, MPI_FLOAT, recvptr, counts.data(),
                  displs.data(), MPI_FLOAT, 0, comm_);
      std::vector<float> global(
          static_cast<size_t>(lines_[l].nr) * static_cast<size_t>(rec_size),
          0.0f);
      for (int r = 0; r < nranks; r++) {
        const auto& slots = line_slots_by_rank_[l][static_cast<size_t>(r)];
        for (size_t j = 0; j < slots.size(); j++) {
          size_t slot = static_cast<size_t>(slots[j]);
          std::memcpy(
              global.data() + slot * static_cast<size_t>(rec_size),
              gathered.data() +
                  static_cast<size_t>(displs[static_cast<size_t>(r)]) +
                  j * static_cast<size_t>(rec_size),
              static_cast<size_t>(rec_size) * sizeof(float));
        }
      }
      chunk.lines[l].swap(global);
      chunk.line_nr[l] = lines_[l].nr;
    } else {
      MPI_Gatherv(sendptr, local_count, MPI_FLOAT, nullptr, nullptr, nullptr,
                  MPI_FLOAT, 0, comm_);
    }
  }

  // Snapshots
  for (size_t sn = 0; sn < snapshots_.size(); sn++) {
    const SnapshotInfo& info = snapshots_[sn];
    SnapshotChunk& loc = local_snap_chunks_[sn];
    const int nframes = static_cast<int>(loc.times.size());
    if (is_root) {
      SnapshotChunk& out = chunk.snapshots[sn];
      out = SnapshotChunk();
      out.index = static_cast<int>(sn);
      out.ni = info.ni;
      out.nk = info.nk;
      out.times = loc.times;
    }
    if (nframes > 0) {
      auto gather_field = [&](const std::vector<float>& local_vec,
                              std::vector<float>& out_vec) {
        const int local_count = static_cast<int>(local_vec.size());
        const float* sendptr =
            local_vec.empty() ? &dummy : local_vec.data();
        if (is_root) {
          const int gframe = info.nk * info.ni;
          std::vector<int> counts(static_cast<size_t>(nranks), 0);
          std::vector<int> displs(static_cast<size_t>(nranks), 0);
          int cursor = 0;
          for (int r = 0; r < nranks; r++) {
            const LocalSnapBlock& lb =
                snap_blocks_by_rank_[sn][static_cast<size_t>(r)];
            int lcount = lb.active ? nframes * lb.lnk * lb.lni : 0;
            counts[static_cast<size_t>(r)] = lcount;
            displs[static_cast<size_t>(r)] = cursor;
            cursor += lcount;
          }
          std::vector<float> gathered(static_cast<size_t>(cursor), 0.0f);
          float* recvptr = gathered.empty() ? &dummy : gathered.data();
          MPI_Gatherv(sendptr, local_count, MPI_FLOAT, recvptr, counts.data(),
                      displs.data(), MPI_FLOAT, 0, comm_);
          out_vec.assign(
              static_cast<size_t>(nframes) * static_cast<size_t>(gframe),
              0.0f);
          for (int r = 0; r < nranks; r++) {
            const LocalSnapBlock& lb =
                snap_blocks_by_rank_[sn][static_cast<size_t>(r)];
            if (!lb.active || lb.lni <= 0 || lb.lnk <= 0) continue;
            const int lframe = lb.lnk * lb.lni;
            const float* seg =
                gathered.data() + static_cast<size_t>(displs[static_cast<size_t>(r)]);
            for (int f = 0; f < nframes; f++) {
              const float* src = seg + static_cast<size_t>(f * lframe);
              float* dst = out_vec.data() +
                           static_cast<size_t>(f) * static_cast<size_t>(gframe);
              for (int kk = 0; kk < lb.lnk; kk++) {
                std::memcpy(
                    dst + static_cast<size_t>(lb.out_k0 + kk) *
                              static_cast<size_t>(info.ni) +
                        static_cast<size_t>(lb.out_i0),
                    src + static_cast<size_t>(kk) * static_cast<size_t>(lb.lni),
                    static_cast<size_t>(lb.lni) * sizeof(float));
              }
            }
          }
        } else {
          MPI_Gatherv(sendptr, local_count, MPI_FLOAT, nullptr, nullptr,
                      nullptr, MPI_FLOAT, 0, comm_);
        }
      };
      if (info.out_vel == 1) {
        if (is_root) {
          gather_field(loc.Vx, chunk.snapshots[sn].Vx);
          gather_field(loc.Vz, chunk.snapshots[sn].Vz);
        } else {
          std::vector<float> scratch;
          gather_field(loc.Vx, scratch);
          gather_field(loc.Vz, scratch);
        }
      }
      if (info.out_stress == 1) {
        if (info.is_acoustic == 1) {
          if (is_root) {
            gather_field(loc.Tii, chunk.snapshots[sn].Tii);
          } else {
            std::vector<float> scratch;
            gather_field(loc.Tii, scratch);
          }
        } else {
          if (is_root) {
            gather_field(loc.Txx, chunk.snapshots[sn].Txx);
            gather_field(loc.Tzz, chunk.snapshots[sn].Tzz);
            gather_field(loc.Txz, chunk.snapshots[sn].Txz);
          } else {
            std::vector<float> scratch;
            gather_field(loc.Txx, scratch);
            gather_field(loc.Tzz, scratch);
            gather_field(loc.Txz, scratch);
          }
        }
      }
      if (info.out_strain == 1 && info.is_acoustic == 0) {
        if (is_root) {
          gather_field(loc.Exx, chunk.snapshots[sn].Exx);
          gather_field(loc.Ezz, chunk.snapshots[sn].Ezz);
          gather_field(loc.Exz, chunk.snapshots[sn].Exz);
        } else {
          std::vector<float> scratch;
          gather_field(loc.Exx, scratch);
          gather_field(loc.Ezz, scratch);
          gather_field(loc.Exz, scratch);
        }
      }
    }
    if (!is_root) {
      SnapshotChunk& out = chunk.snapshots[sn];
      out = local_snap_chunks_[sn];
      out.index = static_cast<int>(sn);
      out.ni = local_snap_blocks_[sn].lni;
      out.nk = local_snap_blocks_[sn].lnk;
    }
  }
#endif
}

void Simulation::onestage(int it, int istage) {
  if (it < 0 || it >= steps_) {
    throw std::runtime_error("onestage step index out of range");
  }
  if (istage < 0 || istage >= fd_.num_rk_stages) {
    throw std::runtime_error("onestage RK stage index out of range");
  }
  int ipair = it % fd_.num_of_pairs;
  float* w_cur = (istage == 0) ? w_pre_ : w_tmp_;
  src_.set_time(it, istage);
  const FdOp& fdx_op = fd_.pair_fdx_op[ipair][istage][0];
  const FdOp* fdz_ops = fd_.pair_fdz_op[ipair][istage];
  ctx_->onestage(w_cur, fdx_op, fdz_ops, istage);
}

void Simulation::rk_combine(float coef_a, float coef_b, int stage_kind) {
  float* w_pre = w_pre_;
  float* w_tmp = w_tmp_;
  float* w_rhs = w_rhs_;
  float* w_end = w_end_;
  detail::RunContext& ctx = *ctx_;
  const size_t siz_icmp = siz_icmp_;
  const size_t siz_ilevel = siz_ilevel_;
  const int ncmp = ncmp_;

  if (stage_kind == 0) {
    // First RK stage: initialise both the intermediate and end levels.
    for (size_t iptr = 0; iptr < siz_ilevel; iptr++) {
      w_tmp[iptr] = w_pre[iptr] + coef_a * w_rhs[iptr];
    }
    for (size_t iptr = 0; iptr < siz_ilevel; iptr++) {
      w_end[iptr] = w_pre[iptr] + coef_b * w_rhs[iptr];
    }
    update_pml_tmp_rk<false>(ctx, coef_a, coef_b);
  } else if (stage_kind == 1) {
    // Middle RK stage: update intermediate and accumulate end level.
    for (size_t iptr = 0; iptr < siz_ilevel; iptr++) {
      w_tmp[iptr] = w_pre[iptr] + coef_a * w_rhs[iptr];
    }
    for (size_t iptr = 0; iptr < siz_ilevel; iptr++) {
      w_end[iptr] += coef_b * w_rhs[iptr];
    }
    update_pml_tmp_rk<true>(ctx, coef_a, coef_b);
  } else if (stage_kind == 2) {
    // Final RK stage: accumulate end level, Graves attenuation, final PML.
    for (size_t iptr = 0; iptr < siz_ilevel; iptr++) {
      w_end[iptr] += coef_b * w_rhs[iptr];
    }
    if (md_.kind == MediumKind::ViscoelasticIso &&
        md_.visco_kind == ViscoKind::Graves) {
      constexpr float kPi = static_cast<float>(PI_D);
      float coef = -(kPi * md_.visco_Qs_freq * dt_);
      for (int icmp = 0; icmp < ncmp; icmp++) {
        float* var = w_end + static_cast<size_t>(icmp) * siz_icmp;
        for (int k = gd_.nk1; k <= gd_.nk2; k++) {
          for (int i = gd_.ni1; i <= gd_.ni2; i++) {
            size_t iptr = static_cast<size_t>(i) +
                          static_cast<size_t>(k) * gd_.siz_iz;
            float Qatt = expf(coef / ctx.Qs[iptr]);
            var[iptr] *= Qatt;
          }
        }
      }
    }
    update_pml_end_rk(ctx, coef_b);
  } else {
    throw std::runtime_error("rk_combine invalid stage_kind");
  }
}

std::vector<float> Simulation::debug_wavefield(int level) const {
  const float* p = nullptr;
  switch (level) {
    case 0: p = w_pre_; break;
    case 1: p = w_tmp_; break;
    case 2: p = w_rhs_; break;
    case 3: p = w_end_; break;
    default: throw std::runtime_error("debug_wavefield invalid level");
  }
  return std::vector<float>(p, p + siz_ilevel_);
}

void Simulation::exchange_halo_begin() {
  exchange_halo_async_begin();
}

void Simulation::exchange_halo_send(int stage_kind) {
  if (stage_kind < 0 || stage_kind > 2) {
    throw std::runtime_error("exchange_halo_send invalid stage_kind");
  }
  float* w_level = (stage_kind == 2) ? w_end_ : w_tmp_;
  exchange_halo_async_send(w_level);
}

void Simulation::exchange_halo_finish(int stage_kind) {
  if (stage_kind < 0 || stage_kind > 2) {
    throw std::runtime_error("exchange_halo_finish invalid stage_kind");
  }
  float* w_level = (stage_kind == 2) ? w_end_ : w_tmp_;
  exchange_halo_async_finish(w_level);
}

void Simulation::apply_ablexp() {
  if (ctx_->bdry.is_enable_ablexp == 1) {
    ctx_->bdry.apply_ablexp(w_end_, ncmp_, siz_icmp_);
  }
}

void Simulation::zero_edge() {
  ctx_->zero_edge(w_rhs_);
}

void Simulation::rotate_levels() {
  float* tmp = w_pre_;
  w_pre_ = w_end_;
  w_end_ = tmp;
  if (ctx_->bdry.is_enable_pml == 1) {
    for (int idim = 0; idim < 2; idim++) {
      for (int iside = 0; iside < 2; iside++) {
        if (ctx_->bdry.is_sides_pml[idim][iside] == 1) {
          PmlSide& ps = ctx_->bdry.pml[idim][iside];
          int t = ps.pre_lvl;
          ps.pre_lvl = ps.end_lvl;
          ps.end_lvl = t;
        }
      }
    }
  }
}

void Simulation::open_chunk(int start) {
  if (chunk_open_) return;
  chunk_open_ = true;
  chunk_start_ = start;
  chunk_len_ = 0;
  const size_t cap = static_cast<size_t>(chunk_steps_);
  chunk_.start_step = start;
  chunk_.nsteps = 0;
  chunk_.receiver_count = static_cast<int>(owned_receiver_indices_.size());
  chunk_.times.clear();
  chunk_.times.reserve(cap);
  chunk_.receivers.resize(
      owned_receiver_indices_.size() * static_cast<size_t>(ncmp_) * cap);
  for (size_t l = 0; l < lines_.size(); l++) {
    size_t local_nr = local_line_samples_[l].size();
    chunk_.line_nr[l] = static_cast<int>(local_nr);
    chunk_.lines[l].resize(local_nr * static_cast<size_t>(ncmp_) * cap);
  }
  auto clear_snapshot = [](SnapshotChunk& sc) {
    sc.times.clear();
    sc.Vx.clear();
    sc.Vz.clear();
    sc.Txx.clear();
    sc.Tzz.clear();
    sc.Txz.clear();
    sc.Tii.clear();
    sc.Exx.clear();
    sc.Ezz.clear();
    sc.Exz.clear();
  };
  for (size_t sn = 0; sn < snapshots_.size(); sn++) {
    SnapshotChunk& sc = local_snap_chunks_[sn];
    sc.index = static_cast<int>(sn);
    sc.ni = local_snap_blocks_[sn].lni;
    sc.nk = local_snap_blocks_[sn].lnk;
    clear_snapshot(sc);
    clear_snapshot(chunk_.snapshots[sn]);
  }
}

void Simulation::sample_step(int it) {
  if (it < 0 || it >= steps_) {
    throw std::runtime_error("sample_step step index out of range");
  }
  if (it != step_cursor_) {
    throw std::runtime_error("sample_step called out of sequence");
  }
  if (!chunk_open_) open_chunk(it);
  if (it != chunk_start_ + chunk_len_) {
    throw std::runtime_error("sample_step chunk sequence mismatch");
  }
  if (chunk_len_ >= chunk_steps_) {
    throw std::runtime_error("sample_step exceeds preallocated chunk_steps");
  }
  const int local = chunk_len_;
  const size_t cap = static_cast<size_t>(chunk_steps_);
  float t_cur = it * dt_ + t0_;
  float t_end = t_cur + dt_;
  chunk_.times.push_back(t_end);
  detail::RunContext& ctx = *ctx_;
  float* w_end = w_end_;
  const int ncmp = ncmp_;
  const size_t siz_icmp = siz_icmp_;

  // Receiver sampling (locally owned stations only).
  for (size_t ir = 0; ir < owned_receiver_indices_.size(); ir++) {
    const ReceiverInfo& r =
        receivers_[static_cast<size_t>(owned_receiver_indices_[ir])];
    float Lx2 = r.di;
    float Lx1 = 1.0f - Lx2;
    float Lz2 = r.dk;
    float Lz1 = 1.0f - Lz2;
    for (int icmp = 0; icmp < ncmp; icmp++) {
      size_t out_idx = (ir * ncmp + icmp) * cap + local;
      size_t iptr_cmp = static_cast<size_t>(icmp) * siz_icmp;
      chunk_.receivers[out_idx] =
          w_end[iptr_cmp + r.indx1d[0]] * Lx1 * Lz1 +
          w_end[iptr_cmp + r.indx1d[1]] * Lx2 * Lz1 +
          w_end[iptr_cmp + r.indx1d[2]] * Lx1 * Lz2 +
          w_end[iptr_cmp + r.indx1d[3]] * Lx2 * Lz2;
    }
  }

  // Line sampling (locally owned line points only).
  for (size_t ln = 0; ln < lines_.size(); ln++) {
    const auto& samples = local_line_samples_[ln];
    std::vector<float>& dst = chunk_.lines[ln];
    for (size_t ir = 0; ir < samples.size(); ir++) {
      int iptr = samples[ir].iptr;
      for (int icmp = 0; icmp < ncmp; icmp++) {
        size_t out_idx = (ir * ncmp + icmp) * cap + local;
        dst[out_idx] =
            w_end[static_cast<size_t>(icmp) * siz_icmp + iptr];
      }
    }
  }

  // Snapshots (local intersection block only).
  for (size_t sn = 0; sn < snapshots_.size(); sn++) {
    const SnapshotInfo& snap = snapshots_[sn];
    const LocalSnapBlock& lb = local_snap_blocks_[sn];
    int snap_it1 = snap.it1;
    int snap_dit = snap.dit;
    int snap_it_mod = (it - snap_it1) % snap_dit;
    int snap_it_num = (it - snap_it1) / snap_dit;
    int snap_steps = (steps_ - snap_it1) / snap_dit;
    if (it >= snap_it1 && snap_it_num <= snap_steps &&
        snap_it_mod == 0) {
      SnapshotChunk& sc = local_snap_chunks_[sn];
      sc.times.push_back(t_end);
      if (!lb.active || lb.lni <= 0 || lb.lnk <= 0) continue;
      size_t frame_elems =
          static_cast<size_t>(lb.lni) * static_cast<size_t>(lb.lnk);
      auto pack_frame = [&](const float* comp, std::vector<float>& out) {
        size_t old = out.size();
        out.resize(old + frame_elems);
        float* dst = out.data() + old;
        size_t idx = 0;
        for (int n3 = 0; n3 < lb.lnk; n3++) {
          int k = lb.k1 + n3 * lb.dk;
          for (int n1 = 0; n1 < lb.lni; n1++) {
            int i = lb.i1 + n1 * lb.di;
            size_t iptr = static_cast<size_t>(i) +
                          static_cast<size_t>(k) * gd_.siz_iz;
            dst[idx++] = comp[iptr];
          }
        }
      };
      const detail::WavefieldView view = ctx.wavefield(w_end);
      if (snap.out_vel == 1) {
        pack_frame(view.vx, sc.Vx);
        pack_frame(view.vz, sc.Vz);
      }
      if (snap.out_stress == 1) {
        if (is_acoustic_) {
          pack_frame(view.p, sc.Tii);
        } else {
          pack_frame(view.txx, sc.Txx);
          pack_frame(view.tzz, sc.Tzz);
          pack_frame(view.txz, sc.Txz);
        }
      }
      if (snap.out_strain == 1 && !is_acoustic_) {
        size_t old = sc.Exx.size();
        sc.Exx.resize(old + frame_elems);
        sc.Ezz.resize(old + frame_elems);
        sc.Exz.resize(old + frame_elems);
        float* dst_exx = sc.Exx.data() + old;
        float* dst_ezz = sc.Ezz.data() + old;
        float* dst_exz = sc.Exz.data() + old;
        size_t idx = 0;
        for (int n3 = 0; n3 < lb.lnk; n3++) {
          int k = lb.k1 + n3 * lb.dk;
          for (int n1 = 0; n1 < lb.lni; n1++) {
            int i = lb.i1 + n1 * lb.di;
            size_t iptr = static_cast<size_t>(i) +
                          static_cast<size_t>(k) * gd_.siz_iz;
            float lam_l = ctx.lam[iptr];
            float mu_l = ctx.mu[iptr];
            float E1 = (lam_l + mu_l) /
                       (mu_l * (3.0f * lam_l + 2.0f * mu_l));
            float E2 = -lam_l /
                       (2.0f * mu_l * (3.0f * lam_l + 2.0f * mu_l));
            float E3 = 1.0f / mu_l;
            float E0 = E2 * (view.txx[iptr] + view.tzz[iptr]);
            dst_exx[idx] = E0 - (E2 - E1) * view.txx[iptr];
            dst_ezz[idx] = E0 - (E2 - E1) * view.tzz[iptr];
            dst_exz[idx] = 0.5f * E3 * view.txz[iptr];
            idx++;
          }
        }
      }
    }
  }

  chunk_len_++;
  step_cursor_ = it + 1;
}

const SimulationChunk& Simulation::finish_chunk() {
  auto clear_snapshot = [](SnapshotChunk& sc) {
    sc.times.clear();
    sc.Vx.clear();
    sc.Vz.clear();
    sc.Txx.clear();
    sc.Tzz.clear();
    sc.Txz.clear();
    sc.Tii.clear();
    sc.Exx.clear();
    sc.Ezz.clear();
    sc.Exz.clear();
  };
  if (!chunk_open_) {
    chunk_.start_step = step_cursor_;
    chunk_.nsteps = 0;
    chunk_.receiver_count = static_cast<int>(owned_receiver_indices_.size());
    chunk_.times.clear();
    chunk_.receivers.clear();
    for (size_t l = 0; l < lines_.size(); l++) {
      chunk_.line_nr[l] =
          static_cast<int>(local_line_samples_[l].size());
      chunk_.lines[l].clear();
    }
    for (size_t sn = 0; sn < snapshots_.size(); sn++) {
      SnapshotChunk& sc = local_snap_chunks_[sn];
      sc.index = static_cast<int>(sn);
      sc.ni = local_snap_blocks_[sn].lni;
      sc.nk = local_snap_blocks_[sn].lnk;
      clear_snapshot(sc);
      clear_snapshot(chunk_.snapshots[sn]);
    }
    return chunk_;
  }
  const int n = chunk_len_;
  const size_t cap = static_cast<size_t>(chunk_steps_);
  chunk_.start_step = chunk_start_;
  chunk_.nsteps = n;
  chunk_.receiver_count = static_cast<int>(owned_receiver_indices_.size());
  if (n != chunk_steps_) {
    const size_t recv_slots =
        owned_receiver_indices_.size() * static_cast<size_t>(ncmp_);
    std::vector<float> recv_compact(
        recv_slots * static_cast<size_t>(n));
    for (size_t slot = 0; slot < recv_slots; slot++) {
      if (n > 0) {
        std::memcpy(
            recv_compact.data() + slot * static_cast<size_t>(n),
            chunk_.receivers.data() + slot * cap,
            static_cast<size_t>(n) * sizeof(float));
      }
    }
    chunk_.receivers.swap(recv_compact);
    for (size_t l = 0; l < lines_.size(); l++) {
      const size_t ln_slots =
          local_line_samples_[l].size() * static_cast<size_t>(ncmp_);
      std::vector<float> line_compact(
          ln_slots * static_cast<size_t>(n));
      for (size_t slot = 0; slot < ln_slots; slot++) {
        if (n > 0) {
          std::memcpy(
              line_compact.data() + slot * static_cast<size_t>(n),
              chunk_.lines[l].data() + slot * cap,
              static_cast<size_t>(n) * sizeof(float));
        }
      }
      chunk_.lines[l].swap(line_compact);
    }
  }
  gather_chunk_outputs();
  chunk_open_ = false;
  chunk_len_ = 0;
  return chunk_;
}

const SimulationChunk& Simulation::run_chunk(int max_steps) {
  if (chunk_open_) {
    throw std::runtime_error("run_chunk called while a chunk is open");
  }
  const int start = step_cursor_;
  int n = 0;
  if (max_steps > 0 && start < steps_) {
    n = std::min(max_steps, steps_ - start);
  }
  if (n > chunk_steps_) {
    throw std::runtime_error("run_chunk exceeds preallocated chunk_steps");
  }
  if (n == 0) {
    return finish_chunk();
  }
  for (int local = 0; local < n; local++) {
    const int it = start + local;
    for (int istage = 0; istage < fd_.num_rk_stages; istage++) {
      exchange_halo_begin();
      onestage(it, istage);
      const int stage_kind =
          (istage == 0) ? 0
                        : ((istage == fd_.num_rk_stages - 1) ? 2 : 1);
      if (stage_kind == 0) {
        float coef_a = fd_.rk_a[istage] * dt_;
        float coef_b = fd_.rk_b[istage] * dt_;
        rk_combine(coef_a, coef_b, 0);
      } else if (stage_kind == 1) {
        float coef_a = fd_.rk_a[istage] * dt_;
        float coef_b = fd_.rk_b[istage] * dt_;
        rk_combine(coef_a, coef_b, 1);
      } else {
        float coef_b = fd_.rk_b[istage] * dt_;
        rk_combine(0.0f, coef_b, 2);
        apply_ablexp();
      }
      exchange_halo_send(stage_kind);
      exchange_halo_finish(stage_kind);
    }
    sample_step(it);
    zero_edge();
    rotate_levels();
  }
  return finish_chunk();
}

} // namespace cgfd2d
