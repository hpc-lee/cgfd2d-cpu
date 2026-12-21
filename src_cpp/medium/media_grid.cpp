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
} // namespace cgfd2d
