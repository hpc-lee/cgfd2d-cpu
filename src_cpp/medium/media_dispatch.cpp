#include "media_internal.hpp"

namespace cgfd2d {
namespace media_detail {

} // namespace media_detail

using namespace media_detail;

void Medium::set_grid(const Grid& g, const GridModel& gm) {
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
  grid_loc_medium(*this, g, gm, mt);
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
    } else if (is_vti_format(mt)) {
      for (size_t indx = 0; indx < g.siz_icmp; indx++) {
        c15[indx] = 0.0f;
        c35[indx] = 0.0f;
      }
    }
  }
}

} // namespace cgfd2d
