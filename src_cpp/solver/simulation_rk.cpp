#include "run_context.hpp"
#include "cgfd2d/constants.hpp"

#include <cmath>
#include <stdexcept>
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

} // namespace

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

} // namespace cgfd2d
