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

} // namespace cgfd2d
