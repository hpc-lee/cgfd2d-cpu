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

Simulation::Simulation(Grid gd, Medium& md, Source src,
                       const SimulationParams& params)
    : gd_(gd),
      md_(md),
      src_(src),
      dt_(params.dt),
      steps_(params.steps),
      t0_(params.t0),
      fd_(params.fd),
      chunk_steps_(params.chunk_steps) {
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

Boundary Simulation::init_boundary(const SimulationParams& params) const {
  Boundary bdry_holder;
  bdry_holder.load(gd_, params.boundary, params.boundary_data,
                   is_acoustic_ ? 3 : 5);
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
}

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

Simulation::~Simulation() = default;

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
  auto copy_local_snapshots = [&]() {
    for (size_t sn = 0; sn < snapshots_.size(); sn++) {
      SnapshotChunk& sc = local_snap_chunks_[sn];
      sc.index = static_cast<int>(sn);
      sc.ni = local_snap_blocks_[sn].lni;
      sc.nk = local_snap_blocks_[sn].lnk;
      chunk_.snapshots[sn] = sc;
      chunk_.snapshots[sn].index = static_cast<int>(sn);
      chunk_.snapshots[sn].ni = sc.ni;
      chunk_.snapshots[sn].nk = sc.nk;
    }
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
      clear_snapshot(local_snap_chunks_[sn]);
      clear_snapshot(chunk_.snapshots[sn]);
    }
    copy_local_snapshots();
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
  copy_local_snapshots();
  chunk_open_ = false;
  chunk_len_ = 0;
  return chunk_;
}

const SimulationChunk& Simulation::run_chunk(int max_steps) {
  if (chunk_open_) {
    throw std::runtime_error("run_chunk called while a chunk is open");
  }
  if (halo_active_) {
    throw std::runtime_error(
        "run_chunk is only supported for serial grids; use the Python "
        "orchestration loop for distributed grids");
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
    }
    sample_step(it);
    zero_edge();
    rotate_levels();
  }
  return finish_chunk();
}

} // namespace cgfd2d
