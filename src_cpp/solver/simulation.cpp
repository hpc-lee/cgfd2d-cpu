#include "run_context.hpp"

#include <cstdio>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace cgfd2d {

SimResult run_simulation(Grid& gd, Medium& md, Source& src,
                         const SimulationParams& params,
                         const FdScheme& fd) {
  SimResult res;
  const bool is_acoustic = (md.kind == MediumKind::AcousticIso);
  int ncmp = 5;
  if (is_acoustic) {
    ncmp = 3;
  } else if (md.kind == MediumKind::ViscoelasticIso &&
             md.visco_kind == ViscoKind::GMB) {
    ncmp = 5 + 3 * md.nmaxwell;
  }
  res.ncmp = ncmp;
  res.medium_type = static_cast<int>(md.kind);
  res.visco_type = static_cast<int>(md.visco_kind);
  res.nt_total = params.nt_total;
  res.cmp_names.clear();
  res.cmp_names.push_back("Vx");
  res.cmp_names.push_back("Vz");
  if (is_acoustic) {
    res.cmp_names.push_back("P");
  } else {
    res.cmp_names.push_back("Txx");
    res.cmp_names.push_back("Tzz");
    res.cmp_names.push_back("Txz");
    if (md.kind == MediumKind::ViscoelasticIso &&
        md.visco_kind == ViscoKind::GMB) {
      for (int n = 0; n < md.nmaxwell; n++) {
        std::string suf = std::to_string(n + 1);
        res.cmp_names.push_back("Jxx" + suf);
        res.cmp_names.push_back("Jzz" + suf);
        res.cmp_names.push_back("Jxz" + suf);
      }
    }
  }

  const float dt = params.dt;
  const int nt_total = params.nt_total;
  const float t0 = params.t0;
  const size_t siz_icmp = gd.siz_icmp;
  const size_t siz_ilevel = static_cast<size_t>(ncmp) * siz_icmp;
  const int max_nt = nt_total;

  // Setup receivers
  for (size_t ir = 0; ir < params.stations.size(); ir++) {
    const StationInput& st = params.stations[ir];
    float rx = st.x;
    float rz = st.z;
    int is_coord = st.is_coord;
    int is_depth = st.is_depth;
    int ix = 0, iz = 0;
    float rx_inc = 0.0f, rz_inc = 0.0f;

    if (is_coord == 0) {
      rx = rx + static_cast<float>(gd.fdx_nghosts);
      rz = rz + static_cast<float>(gd.fdz_nghosts);
      if (is_depth == 1) {
        rz = static_cast<float>(gd.nk2) - rz +
             static_cast<float>(gd.fdz_nghosts);
      }
      ix = static_cast<int>(rx + 0.0);
      iz = static_cast<int>(rz + 0.0);
      rx_inc = rx - ix;
      rz_inc = rz - iz;
    } else {
      if (is_depth == 1) {
        gd.depth_to_axis(rx, rz);
      }
      gd.coord_to_local_indx(rx, rz, ix, iz, rx_inc, rz_inc);
      if (rx_inc < 0.0f) {
        rx_inc = 1.0f + rx_inc;
        ix -= 1;
      }
      if (rz_inc < 0.0f) {
        rz_inc = 1.0f + rz_inc;
        iz -= 1;
      }
    }

    if (gd.lindx_is_inner(ix, iz) == 1) {
      if (is_coord == 0) {
        rx = gd.coord_get_x(ix, iz);
        rz = gd.coord_get_z(ix, iz);
      }
      ReceiverResult one;
      one.name = st.name;
      one.x = rx;
      one.z = rz;
      one.i = ix;
      one.k = iz;
      one.di = rx_inc;
      one.dk = rz_inc;
      one.indx1d[0] = ix + iz * static_cast<int>(gd.siz_iz);
      one.indx1d[1] = ix + 1 + iz * static_cast<int>(gd.siz_iz);
      one.indx1d[2] = ix + (iz + 1) * static_cast<int>(gd.siz_iz);
      one.indx1d[3] = ix + 1 + (iz + 1) * static_cast<int>(gd.siz_iz);
      one.seismo.assign(static_cast<size_t>(ncmp) * max_nt, 0.0f);
      if (md.kind == MediumKind::ElasticIso ||
          md.kind == MediumKind::ViscoelasticIso) {
        one.lam0 = md.lambda[one.indx1d[0]];
        one.mu0 = md.mu[one.indx1d[0]];
      } else {
        one.lam0 = 0.0f;
        one.mu0 = 0.0f;
      }
      res.receivers.push_back(std::move(one));
    } else {
      std::printf("#########         ########\n");
      std::printf("######### Warning ########\n");
      std::printf("#########         ########\n");
      std::printf(
          "recv number %d physical coordinates are outside calculation area "
          "!\n",
          static_cast<int>(ir));
    }
  }

  // Setup lines
  for (size_t n = 0; n < params.lines.size(); n++) {
    const LineInput& li = params.lines[n];
    int nr = 0;
    for (int ipt = 0; ipt < li.count; ipt++) {
      int gi = li.start_i + ipt * li.inc_i;
      int gk = li.start_k + ipt * li.inc_k;
      if (gd.pindx_is_inner(gi, gk)) nr++;
    }
    if (nr > 0) {
      LineResult line;
      line.name = li.name;
      line.seq = static_cast<int>(n);
      line.nr = nr;
      line.recv_seq.assign(nr, 0);
      line.recv_iptr.assign(nr, 0);
      line.recv_x.assign(nr, 0.0f);
      line.recv_z.assign(nr, 0.0f);
      line.seismo.assign(static_cast<size_t>(nr) * ncmp * max_nt, 0.0f);
      int ir_line = 0;
      for (int ipt = 0; ipt < li.count; ipt++) {
        int gi = li.start_i + ipt * li.inc_i;
        int gk = li.start_k + ipt * li.inc_k;
        if (gd.pindx_is_inner(gi, gk)) {
          int i = gi + gd.fdx_nghosts;
          int k = gk + gd.fdz_nghosts;
          int iptr = i + k * static_cast<int>(gd.siz_iz);
          line.recv_seq[ir_line] = ipt;
          line.recv_iptr[ir_line] = iptr;
          line.recv_x[ir_line] = gd.coord_get_x(i, k);
          line.recv_z[ir_line] = gd.coord_get_z(i, k);
          ir_line++;
        }
      }
      res.lines.push_back(std::move(line));
    }
  }

  // Setup snapshots
  for (size_t n = 0; n < params.snapshots.size(); n++) {
    const SnapshotInput& si = params.snapshots[n];
    if (si.save_strain == 1 &&
        (md.kind == MediumKind::ElasticVti ||
         md.kind == MediumKind::ElasticAniso)) {
      throw std::runtime_error(
          "snapshot save_strain is not supported for VTI/anisotropic media");
    }
    int gk1 = -1, ngk = 0, k_in_nc = 0;
    for (int n3 = 0; n3 < si.count_k; n3++) {
      int gk = si.start_k + n3 * si.inc_k;
      if (gd.pindx_is_inner_k(gk) == 1) {
        if (gk1 == -1) {
          gk1 = gk;
          k_in_nc = n3;
        }
        ngk++;
      }
      if (gk > gd.nk - 1) break;
    }
    int gi1 = -1, ngi = 0, i_in_nc = 0;
    for (int n1 = 0; n1 < si.count_i; n1++) {
      int gi = si.start_i + n1 * si.inc_i;
      if (gd.pindx_is_inner_i(gi) == 1) {
        if (gi1 == -1) {
          gi1 = gi;
          i_in_nc = n1;
        }
        ngi++;
      }
      if (gi > gd.ni - 1) break;
    }
    if (ngi > 0 && ngk > 0) {
      SnapshotResult snap;
      snap.name = si.name;
      snap.i1 = gi1 + gd.fdx_nghosts;
      snap.k1 = gk1 + gd.fdz_nghosts;
      snap.ni = ngi;
      snap.nk = ngk;
      snap.di = si.inc_i;
      snap.dk = si.inc_k;
      snap.it1 = si.time_start;
      snap.dit = si.time_incre;
      snap.out_vel = si.save_velocity;
      snap.out_stress = si.save_stress;
      snap.out_strain = si.save_strain;
      snap.is_acoustic = is_acoustic ? 1 : 0;
      snap.i1_to_glob = i_in_nc;
      snap.k1_to_glob = k_in_nc;
      res.snapshots.push_back(std::move(snap));
    }
  }
  res.active_snapshots = static_cast<int>(res.snapshots.size());

  // Boundaries
  Boundary bdry_holder;
  bdry_holder.init(gd, params.boundary, dt, is_acoustic ? 3 : 5);
  if (bdry_holder.is_sides_free[1][1] == 1 && !is_acoustic) {
    bdry_holder.calc_free_matrix(gd, md);
  }

  md.rho_to_slow();

  // Allocate wavefield: pre/tmp/rhs/end levels
  std::vector<float> wav(4 * siz_ilevel, 0.0f);
  float* w_pre = wav.data();
  float* w_tmp = wav.data() + siz_ilevel;
  float* w_rhs = wav.data() + 2 * siz_ilevel;
  float* w_end = wav.data() + 3 * siz_ilevel;

  detail::RunContext ctx(gd, md, src, fd, params, std::move(bdry_holder),
                         w_pre, w_tmp, w_rhs, w_end, ncmp);

  // Time loop
  for (int it = 0; it < nt_total; it++) {
    float t_cur = it * dt + t0;
    float t_end = t_cur + dt;
    int ipair = it % fd.num_of_pairs;

    for (int istage = 0; istage < fd.num_rk_stages; istage++) {
      float* w_cur;
      if (istage == 0) {
        w_cur = w_pre;
      } else {
        w_cur = w_tmp;
      }

      src.set_time(it, istage);

      const FdOp& fdx_op = fd.pair_fdx_op[ipair][istage][0];
      const FdOp* fdz_ops = fd.pair_fdz_op[ipair][istage];
      ctx.onestage(w_cur, fdx_op, fdz_ops, istage);

      if (istage == 0) {
        float coef_a = fd.rk_a[istage] * dt;
        float coef_b = fd.rk_b[istage] * dt;
        for (size_t iptr = 0; iptr < siz_ilevel; iptr++) {
          w_tmp[iptr] = w_pre[iptr] + coef_a * w_rhs[iptr];
        }
        if (ctx.bdry.is_enable_pml == 1) {
          for (int idim = 0; idim < 2; idim++) {
            for (int iside = 0; iside < 2; iside++) {
              if (ctx.bdry.is_sides_pml[idim][iside] == 1) {
                PmlSide& ps = ctx.bdry.pml[idim][iside];
                float* pre = ps.aux_level(ps.pre_lvl);
                float* tmp = ps.aux_level(1);
                float* rhs = ps.aux_level(2);
                for (size_t iptr = 0; iptr < ps.aux_siz_ilevel; iptr++) {
                  tmp[iptr] = pre[iptr] + coef_a * rhs[iptr];
                }
              }
            }
          }
        }
        for (size_t iptr = 0; iptr < siz_ilevel; iptr++) {
          w_end[iptr] = w_pre[iptr] + coef_b * w_rhs[iptr];
        }
        if (ctx.bdry.is_enable_pml == 1) {
          for (int idim = 0; idim < 2; idim++) {
            for (int iside = 0; iside < 2; iside++) {
              if (ctx.bdry.is_sides_pml[idim][iside] == 1) {
                PmlSide& ps = ctx.bdry.pml[idim][iside];
                float* pre = ps.aux_level(ps.pre_lvl);
                float* rhs = ps.aux_level(2);
                float* end = ps.aux_level(ps.end_lvl);
                for (size_t iptr = 0; iptr < ps.aux_siz_ilevel; iptr++) {
                  end[iptr] = pre[iptr] + coef_b * rhs[iptr];
                }
              }
            }
          }
        }
      } else if (istage < fd.num_rk_stages - 1) {
        float coef_a = fd.rk_a[istage] * dt;
        float coef_b = fd.rk_b[istage] * dt;
        for (size_t iptr = 0; iptr < siz_ilevel; iptr++) {
          w_tmp[iptr] = w_pre[iptr] + coef_a * w_rhs[iptr];
        }
        if (ctx.bdry.is_enable_pml == 1) {
          for (int idim = 0; idim < 2; idim++) {
            for (int iside = 0; iside < 2; iside++) {
              if (ctx.bdry.is_sides_pml[idim][iside] == 1) {
                PmlSide& ps = ctx.bdry.pml[idim][iside];
                float* pre = ps.aux_level(ps.pre_lvl);
                float* tmp = ps.aux_level(1);
                float* rhs = ps.aux_level(2);
                for (size_t iptr = 0; iptr < ps.aux_siz_ilevel; iptr++) {
                  tmp[iptr] = pre[iptr] + coef_a * rhs[iptr];
                }
              }
            }
          }
        }
        for (size_t iptr = 0; iptr < siz_ilevel; iptr++) {
          w_end[iptr] += coef_b * w_rhs[iptr];
        }
        if (ctx.bdry.is_enable_pml == 1) {
          for (int idim = 0; idim < 2; idim++) {
            for (int iside = 0; iside < 2; iside++) {
              if (ctx.bdry.is_sides_pml[idim][iside] == 1) {
                PmlSide& ps = ctx.bdry.pml[idim][iside];
                float* rhs = ps.aux_level(2);
                float* end = ps.aux_level(ps.end_lvl);
                for (size_t iptr = 0; iptr < ps.aux_siz_ilevel; iptr++) {
                  end[iptr] += coef_b * rhs[iptr];
                }
              }
            }
          }
        }
      } else {
        float coef_b = fd.rk_b[istage] * dt;
        for (size_t iptr = 0; iptr < siz_ilevel; iptr++) {
          w_end[iptr] += coef_b * w_rhs[iptr];
        }
        if (md.kind == MediumKind::ViscoelasticIso &&
            md.visco_kind == ViscoKind::Graves) {
          float coef = -static_cast<float>(
              PI_D * static_cast<double>(md.visco_Qs_freq) *
              static_cast<double>(dt));
          for (int icmp = 0; icmp < ncmp; icmp++) {
            float* var = w_end + static_cast<size_t>(icmp) * siz_icmp;
            for (int k = gd.nk1; k <= gd.nk2; k++) {
              for (int i = gd.ni1; i <= gd.ni2; i++) {
                size_t iptr = static_cast<size_t>(i) +
                              static_cast<size_t>(k) * gd.siz_iz;
                float Qatt = expf(coef / ctx.Qs[iptr]);
                var[iptr] *= Qatt;
              }
            }
          }
        }
        if (ctx.bdry.is_enable_pml == 1) {
          for (int idim = 0; idim < 2; idim++) {
            for (int iside = 0; iside < 2; iside++) {
              if (ctx.bdry.is_sides_pml[idim][iside] == 1) {
                PmlSide& ps = ctx.bdry.pml[idim][iside];
                float* rhs = ps.aux_level(2);
                float* end = ps.aux_level(ps.end_lvl);
                for (size_t iptr = 0; iptr < ps.aux_siz_ilevel; iptr++) {
                  end[iptr] += coef_b * rhs[iptr];
                }
              }
            }
          }
        }
      }
    }

    // Apply ABLEXP damping
    if (ctx.bdry.is_enable_ablexp == 1) {
      ctx.bdry.apply_ablexp(w_end, ncmp, siz_icmp);
    }

    // Receiver sampling
    for (size_t ir = 0; ir < res.receivers.size(); ir++) {
      ReceiverResult& r = res.receivers[ir];
      float Lx2 = r.di;
      float Lx1 = 1.0f - Lx2;
      float Lz2 = r.dk;
      float Lz1 = 1.0f - Lz2;
      for (int icmp = 0; icmp < ncmp; icmp++) {
        int iptr_sta = icmp * max_nt + it;
        size_t iptr_cmp = static_cast<size_t>(icmp) * siz_icmp;
        r.seismo[iptr_sta] =
            w_end[iptr_cmp + r.indx1d[0]] * Lx1 * Lz1 +
            w_end[iptr_cmp + r.indx1d[1]] * Lx2 * Lz1 +
            w_end[iptr_cmp + r.indx1d[2]] * Lx1 * Lz2 +
            w_end[iptr_cmp + r.indx1d[3]] * Lx2 * Lz2;
      }
    }

    // Line sampling
    for (size_t n = 0; n < res.lines.size(); n++) {
      LineResult& line = res.lines[n];
      for (int ir = 0; ir < line.nr; ir++) {
        int iptr = line.recv_iptr[ir];
        float* this_seismo =
            line.seismo.data() +
            static_cast<size_t>(ir) * ncmp * max_nt;
        for (int icmp = 0; icmp < ncmp; icmp++) {
          int iptr_seismo = icmp * max_nt + it;
          this_seismo[iptr_seismo] =
              w_end[static_cast<size_t>(icmp) * siz_icmp + iptr];
        }
      }
    }

    // Snapshots
    for (size_t n = 0; n < res.snapshots.size(); n++) {
      SnapshotResult& snap = res.snapshots[n];
      int snap_it1 = snap.it1;
      int snap_dit = snap.dit;
      int snap_it_mod = (it - snap_it1) % snap_dit;
      int snap_it_num = (it - snap_it1) / snap_dit;
      int snap_nt_total = (nt_total - snap_it1) / snap_dit;
      if (it >= snap_it1 && snap_it_num <= snap_nt_total &&
          snap_it_mod == 0) {
        snap.times.push_back(t_end);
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
                            static_cast<size_t>(k) * gd.siz_iz;
              dst[idx++] = comp[iptr];
            }
          }
        };
        const float* Vx_p = w_end + 0 * siz_icmp;
        const float* Vz_p = w_end + 1 * siz_icmp;
        const float* Txx_p = w_end + 2 * siz_icmp;
        const float* Tzz_p = (is_acoustic ? w_end + 2 * siz_icmp
                                          : w_end + 3 * siz_icmp);
        const float* Txz_p = (is_acoustic ? w_end + 2 * siz_icmp
                                          : w_end + 4 * siz_icmp);
        if (snap.out_vel == 1) {
          pack_frame(Vx_p, snap.Vx);
          pack_frame(Vz_p, snap.Vz);
        }
        if (snap.out_stress == 1) {
          if (is_acoustic) {
            pack_frame(Txx_p, snap.Tii);
          } else {
            pack_frame(Txx_p, snap.Txx);
            pack_frame(Tzz_p, snap.Tzz);
            pack_frame(Txz_p, snap.Txz);
          }
        }
        if (snap.out_strain == 1 && !is_acoustic) {
          size_t old = snap.Exx.size();
          snap.Exx.resize(old + frame_elems);
          snap.Ezz.resize(old + frame_elems);
          snap.Exz.resize(old + frame_elems);
          float* dst_exx = snap.Exx.data() + old;
          float* dst_ezz = snap.Ezz.data() + old;
          float* dst_exz = snap.Exz.data() + old;
          size_t idx = 0;
          for (int n3 = 0; n3 < snap.nk; n3++) {
            int k = snap.k1 + n3 * snap.dk;
            for (int n1 = 0; n1 < snap.ni; n1++) {
              int i = snap.i1 + n1 * snap.di;
              size_t iptr = static_cast<size_t>(i) +
                            static_cast<size_t>(k) * gd.siz_iz;
              float lam_l = ctx.lam[iptr];
              float mu_l = ctx.mu[iptr];
              float E1 = (lam_l + mu_l) /
                         (mu_l * (3.0 * lam_l + 2.0f * mu_l));
              float E2 = -lam_l /
                         (2.0 * mu_l * (3.0 * lam_l + 2.0f * mu_l));
              float E3 = 1.0 / mu_l;
              float E0 = E2 * (Txx_p[iptr] + Tzz_p[iptr]);
              dst_exx[idx] = E0 - (E2 - E1) * Txx_p[iptr];
              dst_ezz[idx] = E0 - (E2 - E1) * Tzz_p[iptr];
              dst_exz[idx] = 0.5 * E3 * Txz_p[iptr];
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

  return res;
}

} // namespace cgfd2d
