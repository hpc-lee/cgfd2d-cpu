#include "run_context.hpp"
#include "cgfd2d/simulation.hpp"

#include <cstring>
#include <stdexcept>
#include <vector>

namespace cgfd2d {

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

} // namespace cgfd2d
