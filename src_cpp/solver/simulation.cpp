#include "run_context.hpp"
#include "media_policy.hpp"

#include <algorithm>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace cgfd2d {

namespace {

template <bool UpdateTmp, bool AccumulateEnd>
void update_pml_rk(detail::RunContext& ctx, float coef_a, float coef_b) {
  if (ctx.bdry.is_enable_pml != 1) return;
  for (int idim = 0; idim < 2; idim++) {
    for (int iside = 0; iside < 2; iside++) {
      if (ctx.bdry.is_sides_pml[idim][iside] == 0) continue;
      PmlSide& ps = ctx.bdry.pml[idim][iside];
      const float* __restrict__ pre = ps.aux_level(ps.pre_lvl);
      const float* __restrict__ rhs = ps.aux_level(2);
      if constexpr (UpdateTmp) {
        float* __restrict__ tmp = ps.aux_level(1);
        for (size_t iptr = 0; iptr < ps.aux_siz_ilevel; iptr++) {
          tmp[iptr] = pre[iptr] + coef_a * rhs[iptr];
        }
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

int mpi_neighbor(int n) {
#ifdef CGFD2D_HAVE_MPI
  return (n < 0) ? MPI_PROC_NULL : n;
#else
  (void)n;
  return -1;
#endif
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
  // Setup receivers owned by this local grid block.  Station i/k are global
  // grid-array indices; convert to local array indices only after ownership.
  for (size_t gi_st = 0; gi_st < params.stations.size(); gi_st++) {
    const StationLocation& loc = params.stations[gi_st];
    int gphy_i = loc.i - gd_.ni1;
    int gphy_k = loc.k - gd_.nk1;
    bool owned = (gphy_i >= gd_.gi0 &&
                  gphy_i < gd_.gi0 + gd_.ni &&
                  gphy_k >= gd_.gk0 &&
                  gphy_k < gd_.gk0 + gd_.nk);
    if (!owned) continue;
    ReceiverInfo one;
    one.name = loc.name;
    one.global_index = static_cast<int>(gi_st);
    one.x = loc.x;
    one.z = loc.z;
    one.i = loc.i;
    one.k = loc.k;
    one.di = loc.di;
    one.dk = loc.dk;
    int li = loc.i - gd_.gi0;
    int lk = loc.k - gd_.gk0;
    one.indx1d[0] = li + lk * static_cast<int>(gd_.siz_iz);
    one.indx1d[1] = li + 1 + lk * static_cast<int>(gd_.siz_iz);
    one.indx1d[2] = li + (lk + 1) * static_cast<int>(gd_.siz_iz);
    one.indx1d[3] = li + 1 + (lk + 1) * static_cast<int>(gd_.siz_iz);
    detail::medium_receiver_stiffness(md_, one.indx1d[0], one.lam0,
                                      one.mu0);
    receivers_.push_back(std::move(one));
  }
}

void Simulation::init_lines(const SimulationParams& params) {
  // Setup lines
  for (size_t n = 0; n < params.lines.size(); n++) {
    const LineInput& li = params.lines[n];
    int nr = 0;
    for (int ipt = 0; ipt < li.count; ipt++) {
      int gi = li.start_i + ipt * li.inc_i;
      int gk = li.start_k + ipt * li.inc_k;
      if (gd_.pindx_is_inner(gi, gk)) nr++;
    }
    if (nr > 0) {
      LineInfo line;
      line.name = li.name;
      line.seq = static_cast<int>(n);
      line.nr = nr;
      line.recv_seq.assign(nr, 0);
      line.recv_iptr.assign(nr, 0);
      line.recv_x.assign(nr, 0.0f);
      line.recv_z.assign(nr, 0.0f);
      int ir_line = 0;
      for (int ipt = 0; ipt < li.count; ipt++) {
        int gi = li.start_i + ipt * li.inc_i;
        int gk = li.start_k + ipt * li.inc_k;
        if (gd_.pindx_is_inner(gi, gk)) {
          int i = gi + gd_.fdx_nghosts;
          int k = gk + gd_.fdz_nghosts;
          int iptr = i + k * static_cast<int>(gd_.siz_iz);
          line.recv_seq[ir_line] = ipt;
          line.recv_iptr[ir_line] = iptr;
          line.recv_x[ir_line] = gd_.coord_get_x(i, k);
          line.recv_z[ir_line] = gd_.coord_get_z(i, k);
          ir_line++;
        }
      }
      lines_.push_back(std::move(line));
    }
  }
}

void Simulation::init_snapshots(const SimulationParams& params) {
  // Setup snapshots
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
      if (gd_.pindx_is_inner_k(gk) == 1) {
        if (gk1 == -1) {
          gk1 = gk;
          k_in_nc = n3;
        }
        ngk++;
      }
      if (gk > gd_.nk - 1) break;
    }
    int gi1 = -1, ngi = 0, i_in_nc = 0;
    for (int n1 = 0; n1 < si.count_i; n1++) {
      int gi = si.start_i + n1 * si.inc_i;
      if (gd_.pindx_is_inner_i(gi) == 1) {
        if (gi1 == -1) {
          gi1 = gi;
          i_in_nc = n1;
        }
        ngi++;
      }
      if (gi > gd_.ni - 1) break;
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
      snapshots_.push_back(std::move(snap));
    }
  }
}

Boundary Simulation::init_boundary(const SimulationParams& params) const {
  Boundary bdry_holder;
  bdry_holder.init(gd_, params.boundary, dt_, is_acoustic_ ? 3 : 5);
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
  // Preallocate reusable chunk storage for chunk_steps_ steps.
  chunk_.times.reserve(static_cast<size_t>(chunk_steps_));
  chunk_.receivers.reserve(
      static_cast<size_t>(receivers_.size()) *
      static_cast<size_t>(ncmp_) * static_cast<size_t>(chunk_steps_));
  chunk_.lines.resize(lines_.size());
  for (size_t l = 0; l < lines_.size(); l++) {
    chunk_.lines[l].reserve(
        static_cast<size_t>(lines_[l].nr) * static_cast<size_t>(ncmp_) *
        static_cast<size_t>(chunk_steps_));
  }
  chunk_.snapshots.resize(snapshots_.size());
  for (size_t sn = 0; sn < snapshots_.size(); sn++) {
    const SnapshotInfo& si = snapshots_[sn];
    SnapshotChunk& sc = chunk_.snapshots[sn];
    sc.index = static_cast<int>(sn);
    int max_frames = (chunk_steps_ + si.dit - 1) / si.dit;
    sc.times.reserve(static_cast<size_t>(max_frames));
    size_t cap = static_cast<size_t>(max_frames) *
                 static_cast<size_t>(si.ni) * static_cast<size_t>(si.nk);
    if (si.out_vel == 1) {
      sc.Vx.reserve(cap);
      sc.Vz.reserve(cap);
    }
    if (si.out_stress == 1) {
      if (si.is_acoustic == 1) {
        sc.Tii.reserve(cap);
      } else {
        sc.Txx.reserve(cap);
        sc.Tzz.reserve(cap);
        sc.Txz.reserve(cap);
      }
    }
    if (si.out_strain == 1 && si.is_acoustic == 0) {
      sc.Exx.reserve(cap);
      sc.Ezz.reserve(cap);
      sc.Exz.reserve(cap);
    }
  }
  if (halo_active_ && gd_.mpi_size > 1) {
    size_t cand = static_cast<size_t>(ncmp_) * 3u;
    size_t cap_x = cand * static_cast<size_t>(gd_.nz);
    size_t cap_z = cand * static_cast<size_t>(gd_.nx);
    size_t cap = cap_x > cap_z ? cap_x : cap_z;
    for (int q = 0; q < 4; q++) {
      halo_send_[q].assign(cap, 0.0f);
      halo_recv_[q].assign(cap, 0.0f);
    }
  }
}

void Simulation::exchange_halo_sync(float* w_level) {
  if (!halo_active_ || gd_.mpi_size <= 1) return;
#ifdef CGFD2D_HAVE_MPI
  const int ncmp = ncmp_;
  const int ni1 = gd_.ni1, ni2 = gd_.ni2;
  const int nk1 = gd_.nk1, nk2 = gd_.nk2;
  const int nx = gd_.nx, nz = gd_.nz;
  const size_t siz_iz = gd_.siz_iz;
  const size_t siz_icmp = gd_.siz_icmp;
  const int gx0 = mpi_neighbor(gd_.neigh_x_low);
  const int gx1 = mpi_neighbor(gd_.neigh_x_high);
  const int gz0 = mpi_neighbor(gd_.neigh_z_low);
  const int gz1 = mpi_neighbor(gd_.neigh_z_high);
  constexpr int tag = 101;
  const int tag_x = 102;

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

  const int xcount = ncmp * nz * 3;
  const int zcount = ncmp * 3 * nx;
  std::vector<float>& sx = halo_send_[0];
  std::vector<float>& rx = halo_recv_[1];
  // x call 1: send left interior columns to x_low; recv from x_high into
  // right ghosts.
  if (gx0 != MPI_PROC_NULL) pack_x_left(sx);
  MPI_Sendrecv(sx.data(), xcount, MPI_FLOAT, gx0, tag_x,
               rx.data(), xcount, MPI_FLOAT, gx1, tag_x, comm_,
               MPI_STATUS_IGNORE);
  if (gx1 != MPI_PROC_NULL) unpack_x_right(rx);
  // x call 2: send right interior columns to x_high; recv from x_low into
  // left ghosts.
  std::vector<float>& sx2 = halo_send_[1];
  std::vector<float>& rx2 = halo_recv_[0];
  if (gx1 != MPI_PROC_NULL) pack_x_right(sx2);
  MPI_Sendrecv(sx2.data(), xcount, MPI_FLOAT, gx1, tag,
               rx2.data(), xcount, MPI_FLOAT, gx0, tag, comm_,
               MPI_STATUS_IGNORE);
  if (gx0 != MPI_PROC_NULL) unpack_x_left(rx2);
  // z call 1: send bottom interior rows to z_low; recv from z_high into
  // top ghost rows.
  std::vector<float>& sz = halo_send_[2];
  std::vector<float>& rz = halo_recv_[3];
  if (gz0 != MPI_PROC_NULL) pack_z_low(sz);
  MPI_Sendrecv(sz.data(), zcount, MPI_FLOAT, gz0, tag_x + 1,
               rz.data(), zcount, MPI_FLOAT, gz1, tag_x + 1, comm_,
               MPI_STATUS_IGNORE);
  if (gz1 != MPI_PROC_NULL) unpack_z_high(rz);
  // z call 2: send top interior rows to z_high; recv from z_low into
  // bottom ghost rows.
  std::vector<float>& sz2 = halo_send_[3];
  std::vector<float>& rz2 = halo_recv_[2];
  if (gz1 != MPI_PROC_NULL) pack_z_high(sz2);
  MPI_Sendrecv(sz2.data(), zcount, MPI_FLOAT, gz1, tag,
               rz2.data(), zcount, MPI_FLOAT, gz0, tag, comm_,
               MPI_STATUS_IGNORE);
  if (gz0 != MPI_PROC_NULL) unpack_z_low(rz2);
#endif
}

void Simulation::exchange_halo_async_begin(float*) {}
void Simulation::exchange_halo_async_finish(float*) {}

Simulation::~Simulation() = default;

const SimulationChunk& Simulation::run_chunk(int max_steps) {
  SimulationChunk& chunk = chunk_;
  const int start = step_cursor_;
  int n = 0;
  if (max_steps > 0 && start < steps_) {
    n = std::min(max_steps, steps_ - start);
  }
  if (n > chunk_steps_) {
    throw std::runtime_error("run_chunk exceeds preallocated chunk_steps");
  }
  chunk.start_step = start;
  chunk.nsteps = n;
  chunk.times.resize(static_cast<size_t>(n));
  chunk.receivers.resize(
      static_cast<size_t>(receivers_.size()) * static_cast<size_t>(ncmp_) *
      static_cast<size_t>(n));
  for (size_t l = 0; l < lines_.size(); l++) {
    chunk.lines[l].resize(
        static_cast<size_t>(lines_[l].nr) * static_cast<size_t>(ncmp_) *
        static_cast<size_t>(n));
  }
  for (auto& sc : chunk.snapshots) {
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
  }
  if (n == 0) {
    return chunk;
  }

  float* w_pre = w_pre_;
  float* w_tmp = w_tmp_;
  float* w_rhs = w_rhs_;
  float* w_end = w_end_;
  detail::RunContext& ctx = *ctx_;
  const int ncmp = ncmp_;
  const int steps = steps_;
  const float dt = dt_;
  const float t0 = t0_;
  const size_t siz_icmp = siz_icmp_;
  const size_t siz_ilevel = siz_ilevel_;

  for (int local = 0; local < n; local++) {
    const int it = start + local;
    float t_cur = it * dt + t0;
    float t_end = t_cur + dt;
    chunk.times[local] = t_end;
    int ipair = it % fd_.num_of_pairs;

    for (int istage = 0; istage < fd_.num_rk_stages; istage++) {
      float* w_cur;
      if (istage == 0) {
        w_cur = w_pre;
      } else {
        w_cur = w_tmp;
      }

      src_.set_time(it, istage);

      const FdOp& fdx_op = fd_.pair_fdx_op[ipair][istage][0];
      const FdOp* fdz_ops = fd_.pair_fdz_op[ipair][istage];
      ctx.onestage(w_cur, fdx_op, fdz_ops, istage);

      if (istage == 0) {
        float coef_a = fd_.rk_a[istage] * dt;
        float coef_b = fd_.rk_b[istage] * dt;
        for (size_t iptr = 0; iptr < siz_ilevel; iptr++) {
          w_tmp[iptr] = w_pre[iptr] + coef_a * w_rhs[iptr];
        }
        update_pml_rk<true, false>(ctx, coef_a, coef_b);
        for (size_t iptr = 0; iptr < siz_ilevel; iptr++) {
          w_end[iptr] = w_pre[iptr] + coef_b * w_rhs[iptr];
        }
        if (fd_.num_rk_stages > 1) exchange_halo_sync(w_tmp);
      } else if (istage < fd_.num_rk_stages - 1) {
        float coef_a = fd_.rk_a[istage] * dt;
        float coef_b = fd_.rk_b[istage] * dt;
        for (size_t iptr = 0; iptr < siz_ilevel; iptr++) {
          w_tmp[iptr] = w_pre[iptr] + coef_a * w_rhs[iptr];
        }
        update_pml_rk<true, true>(ctx, coef_a, coef_b);
        for (size_t iptr = 0; iptr < siz_ilevel; iptr++) {
          w_end[iptr] += coef_b * w_rhs[iptr];
        }
        exchange_halo_sync(w_tmp);
      } else {
        float coef_b = fd_.rk_b[istage] * dt;
        for (size_t iptr = 0; iptr < siz_ilevel; iptr++) {
          w_end[iptr] += coef_b * w_rhs[iptr];
        }
        if (md_.kind == MediumKind::ViscoelasticIso &&
            md_.visco_kind == ViscoKind::Graves) {
          constexpr float kPi = static_cast<float>(PI_D);
          float coef = -(kPi * md_.visco_Qs_freq * dt);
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
        update_pml_rk<false, true>(ctx, coef_b, coef_b);
      }
    }

    // Apply ABLEXP damping
    if (ctx.bdry.is_enable_ablexp == 1) {
      ctx.bdry.apply_ablexp(w_end, ncmp, siz_icmp);
    }
    // Publish the final level ghosts (after boundary damping) for neighbors.
    exchange_halo_sync(w_end);

    // Receiver sampling
    for (size_t ir = 0; ir < receivers_.size(); ir++) {
      const ReceiverInfo& r = receivers_[ir];
      float Lx2 = r.di;
      float Lx1 = 1.0f - Lx2;
      float Lz2 = r.dk;
      float Lz1 = 1.0f - Lz2;
      for (int icmp = 0; icmp < ncmp; icmp++) {
        size_t out_idx =
            (static_cast<size_t>(ir) * ncmp + icmp) * n + local;
        size_t iptr_cmp = static_cast<size_t>(icmp) * siz_icmp;
        chunk.receivers[out_idx] =
            w_end[iptr_cmp + r.indx1d[0]] * Lx1 * Lz1 +
            w_end[iptr_cmp + r.indx1d[1]] * Lx2 * Lz1 +
            w_end[iptr_cmp + r.indx1d[2]] * Lx1 * Lz2 +
            w_end[iptr_cmp + r.indx1d[3]] * Lx2 * Lz2;
      }
    }

    // Line sampling
    for (size_t ln = 0; ln < lines_.size(); ln++) {
      const LineInfo& line = lines_[ln];
      std::vector<float>& dst = chunk.lines[ln];
      for (int ir = 0; ir < line.nr; ir++) {
        int iptr = line.recv_iptr[ir];
        for (int icmp = 0; icmp < ncmp; icmp++) {
          size_t out_idx =
              (static_cast<size_t>(ir) * ncmp + icmp) * n + local;
          dst[out_idx] =
              w_end[static_cast<size_t>(icmp) * siz_icmp + iptr];
        }
      }
    }

    // Snapshots
    for (size_t sn = 0; sn < snapshots_.size(); sn++) {
      const SnapshotInfo& snap = snapshots_[sn];
      int snap_it1 = snap.it1;
      int snap_dit = snap.dit;
      int snap_it_mod = (it - snap_it1) % snap_dit;
      int snap_it_num = (it - snap_it1) / snap_dit;
      int snap_steps = (steps - snap_it1) / snap_dit;
      if (it >= snap_it1 && snap_it_num <= snap_steps &&
          snap_it_mod == 0) {
        SnapshotChunk& sc = chunk.snapshots[sn];
        sc.times.push_back(t_end);
        size_t frame_elems =
            static_cast<size_t>(snap.ni) * static_cast<size_t>(snap.nk);
        auto pack_frame = [&](const float* comp, std::vector<float>& out) {
          size_t old = out.size();
          out.resize(old + frame_elems);
          float* dst = out.data() + old;
          size_t idx = 0;
          for (int n3 = 0; n3 < snap.nk; n3++) {
            int k = snap.k1 + n3 * snap.dk;
            for (int n1 = 0; n1 < snap.ni; n1++) {
              int i = snap.i1 + n1 * snap.di;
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
          for (int n3 = 0; n3 < snap.nk; n3++) {
            int k = snap.k1 + n3 * snap.dk;
            for (int n1 = 0; n1 < snap.ni; n1++) {
              int i = snap.i1 + n1 * snap.di;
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

    ctx.zero_edge(w_rhs);

    float* tmp_swap = w_pre;
    w_pre = w_end;
    w_end = tmp_swap;

    if (ctx.bdry.is_enable_pml == 1) {
      for (int idim = 0; idim < 2; idim++) {
        for (int iside = 0; iside < 2; iside++) {
          if (ctx.bdry.is_sides_pml[idim][iside] == 1) {
            PmlSide& ps = ctx.bdry.pml[idim][iside];
            int t = ps.pre_lvl;
            ps.pre_lvl = ps.end_lvl;
            ps.end_lvl = t;
          }
        }
      }
    }
  }

  w_pre_ = w_pre;
  w_tmp_ = w_tmp;
  w_rhs_ = w_rhs;
  w_end_ = w_end;
  step_cursor_ = start + n;
  return chunk;
}

} // namespace cgfd2d
