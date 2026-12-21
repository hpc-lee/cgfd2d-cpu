#include "media_internal.hpp"

namespace cgfd2d {
namespace media_detail {

void grid_loc_medium(Medium& md, const Grid& g, const GridModel& gm,
                     int media_type) {
  GridFieldCache cache(gm, media_type);
  std::vector<float> xvec(static_cast<size_t>(gm.NX));
  for (int i = 0; i < gm.NX; i++) {
    xvec[static_cast<size_t>(i)] = gm.MINX + gm.DX * i;
  }
  for (int k = 0; k < g.nz; k++) {
    for (int i = 0; i < g.nx; i++) {
      size_t indx = static_cast<size_t>(i) +
                    static_cast<size_t>(k) * g.siz_iz;
      Point2 A(g.x2d[indx], g.z2d[indx]);
      float var[MAX_MEDIA_PROPS] = {0};
      assign_grid_point(static_cast<size_t>(i), static_cast<size_t>(k), A,
                        cache, xvec, var);
      convert_point_var_to_medium(md, indx, var, media_type);
    }
  }
}

} // namespace media_detail

void Medium::build_grid_medium(const Grid& g, const GridModel& gm) {
  int mt = gm.media_type_code;
  if (kind == MediumKind::ViscoelasticIso) {
    throw std::runtime_error(
        "viscoelastic_iso grid media input is not supported");
  }
  if (kind == MediumKind::AcousticIso && mt != ACOUSTIC_ISOTROPIC) {
    throw std::runtime_error("grid media_type is not acoustic_isotropic");
  }
  if (kind == MediumKind::ElasticIso && mt != ELASTIC_ISOTROPIC) {
    throw std::runtime_error("grid media_type is not elastic_isotropic");
  }
  if (kind == MediumKind::ElasticVti &&
      !(mt == ELASTIC_VTI_PREM || mt == ELASTIC_VTI_THOMSEN ||
        mt == ELASTIC_VTI_CIJ)) {
    throw std::runtime_error("grid media_type is not a VTI format");
  }
  if (kind == MediumKind::ElasticAniso) {
    if (!(mt == ELASTIC_ISOTROPIC || mt == ELASTIC_VTI_PREM ||
          mt == ELASTIC_VTI_THOMSEN || mt == ELASTIC_VTI_CIJ ||
          mt == ELASTIC_TTI_THOMSEN || mt == ELASTIC_TTI_BOND ||
          mt == ELASTIC_ANISO_CIJ)) {
      throw std::runtime_error("grid media_type is not supported for aniso");
    }
  }
  media_detail::grid_loc_medium(*this, g, gm, mt);
  if (kind == MediumKind::ElasticAniso) {
    if (mt == ELASTIC_ISOTROPIC) {
      for (int k = 0; k < g.nz; k++) {
        for (int i = 0; i < g.nx; i++) {
          size_t indx = static_cast<size_t>(i) +
                        static_cast<size_t>(k) * g.siz_iz;
          c11[indx] = c13[indx] + 2.0 * c55[indx];
          c33[indx] = c11[indx];
          c15[indx] = 0.0f;
          c35[indx] = 0.0f;
        }
      }
    } else if (media_detail::is_vti_format(mt)) {
      for (size_t indx = 0; indx < g.siz_icmp; indx++) {
        c15[indx] = 0.0f;
        c35[indx] = 0.0f;
      }
    }
  }
}

} // namespace cgfd2d
