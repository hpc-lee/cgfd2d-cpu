#include "media_internal.hpp"

#include <string>
#include <utility>
#include <vector>

namespace cgfd2d {
namespace media_detail {

const std::vector<std::pair<std::string, int>>& media_type_table() {
  static const std::vector<std::pair<std::string, int>> kTable = {
      {"one_component", ONE_COMPONENT},
      {"acoustic_isotropic", ACOUSTIC_ISOTROPIC},
      {"elastic_isotropic", ELASTIC_ISOTROPIC},
      {"elastic_vti_prem", ELASTIC_VTI_PREM},
      {"elastic_vti_thomsen", ELASTIC_VTI_THOMSEN},
      {"elastic_vti_cij", ELASTIC_VTI_CIJ},
      {"elastic_tti_thomsen", ELASTIC_TTI_THOMSEN},
      {"elastic_tti_bond", ELASTIC_TTI_BOND},
      {"elastic_aniso_cij", ELASTIC_ANISO_CIJ},
  };
  return kTable;
}

} // namespace media_detail
} // namespace cgfd2d
