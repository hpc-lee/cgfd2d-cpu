#include "media_internal.hpp"

#include <netcdf.h>

#include <algorithm>
#include <cerrno>
#include <cmath>
#include <cstdlib>
#include <fstream>
#include <sstream>
#include <string>
#include <unordered_map>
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

namespace {

class TokenReader {
 public:
  explicit TokenReader(const std::string& path) : in_(path) {
    if (!in_) {
      throw std::invalid_argument("Error: cannot open media file: " + path);
    }
  }

  bool next(std::string& out) {
    while (true) {
      if (line_stream_ >> out) return true;
      std::string line;
      if (!std::getline(in_, line)) return false;
      if (!line.empty() && line[0] == '#') continue;
      line_stream_.clear();
      line_stream_.str(line);
    }
  }

  std::string require(const std::string& path, const std::string& what) {
    std::string tok;
    if (!next(tok)) {
      throw std::invalid_argument(
          "Error: insufficient data in " + path + " while reading " + what);
    }
    return tok;
  }

 private:
  std::ifstream in_;
  std::istringstream line_stream_;
};

int parse_int(const std::string& tok, const std::string& path,
              const std::string& what) {
  char* end = nullptr;
  errno = 0;
  long value = std::strtol(tok.c_str(), &end, 10);
  if (end == tok.c_str() || *end != '\0' || errno == ERANGE) {
    throw std::invalid_argument(
        "Error: invalid integer '" + tok + "' in " + path + " (" + what + ")");
  }
  return static_cast<int>(value);
}

float parse_float(const std::string& tok, const std::string& path,
                  const std::string& what) {
  char* end = nullptr;
  errno = 0;
  double value = std::strtod(tok.c_str(), &end);
  if (end == tok.c_str() || *end != '\0' || errno == ERANGE) {
    throw std::invalid_argument(
        "Error: invalid number '" + tok + "' in " + path + " (" + what + ")");
  }
  return static_cast<float>(value);
}

int media_type_code(const std::string& name) {
  for (const auto& entry : media_type_table()) {
    if (entry.first == name) return entry.second;
  }
  return -1;
}

class NcFileGuard {
 public:
  explicit NcFileGuard(int ncid) : ncid_(ncid) {}
  ~NcFileGuard() {
    if (ncid_ >= 0) nc_close(ncid_);
  }
  NcFileGuard(const NcFileGuard&) = delete;
  NcFileGuard& operator=(const NcFileGuard&) = delete;

 private:
  int ncid_;
};

} // namespace

GridModel read_grid_file(const std::string& path, float xmin_req,
                         float xmax_req, float global_xmin,
                         float global_xmax) {
  TokenReader reader(path);
  std::string media_type = reader.require(path, "media type");
  int mt = media_type_code(media_type);
  if (mt < 0) {
    throw std::invalid_argument(
        "Error: media_type=" + media_type +
        " is not supported, please check " + path);
  }
  GridModel gm;
  gm.media_type_code = mt;

  int NL = parse_int(reader.require(path, "number of layers"), path,
                     "number of layers");
  if (NL < 1) {
    throw std::invalid_argument("Error: No enough layers (minimum is 1)!");
  }
  gm.NL = NL;
  gm.NGz.resize(static_cast<size_t>(NL));
  long ni_sum = 0;
  for (int i = 0; i < NL; i++) {
    std::string tok = reader.require(
        path, "number of grids in layer " + std::to_string(i));
    int n = parse_int(tok, path, "layer row count");
    if (n < 1) {
      throw std::invalid_argument(
          "Error: each layer must have at least one row (" + path + ")");
    }
    gm.NGz[static_cast<size_t>(i)] = n;
    ni_sum += n;
  }
  if (ni_sum > 0x7fffffffL) {
    throw std::invalid_argument("Error: grid media table is too large");
  }
  int NI = static_cast<int>(ni_sum);
  int NX = parse_int(reader.require(path, "NX"), path, "NX");
  if (NX < 2) {
    throw std::invalid_argument("Error: No enough point (NX >= 2)!");
  }
  float MINX = parse_float(reader.require(path, "MINX"), path, "MINX");
  float DX = parse_float(reader.require(path, "DX"), path, "DX");
  if (DX <= 0.0f) {
    throw std::invalid_argument("Error: grid media DX must be > 0!");
  }

  // Direct FP32 arithmetic matches the former Python f32(...) conversions
  // bit-for-bit for these float operands.
  float diff0 = xmin_req - MINX;
  float ratio0 = diff0 / DX;
  int ix0 = static_cast<int>(ratio0);
  float diff1 = xmax_req - MINX;
  float ratio1 = diff1 / DX;
  int ix1 = static_cast<int>(std::ceil(ratio1));
  int nx = ix1 - ix0 + 1;
  float minx = static_cast<float>(ix0) * DX + MINX;
  if (ix0 < 0 || ix1 >= NX || nx <= 0) {
    throw std::invalid_argument(
        "Error: The given media range is smaller than the calculation grid "
        "range in x-direction!");
  }
  // The reference full-grid selection starts at ix0_glob.  Keep that origin
  // so local-window interpolation evaluates the exact same FP32 xvec values
  // as the serial path.
  int ix0_glob = ix0;
  if (global_xmax > global_xmin) {
    float gdiff0 = global_xmin - MINX;
    float gr0 = gdiff0 / DX;
    ix0_glob = static_cast<int>(gr0);
  }
  float minx_glob = static_cast<float>(ix0_glob) * DX + MINX;

  int nprop = 0;
  const char* const* names = media_field_names(mt, nprop);
  std::vector<std::string> field_names;
  field_names.emplace_back("elevation");
  for (int p = 0; p < nprop; p++) field_names.emplace_back(names[p]);
  int ncol = static_cast<int>(field_names.size());
  const size_t nsel = static_cast<size_t>(NI) * static_cast<size_t>(nx);
  std::vector<std::vector<float>*> ptrs(static_cast<size_t>(ncol));
  for (int c = 0; c < ncol; c++) {
    auto inserted = gm.fields.emplace(
        field_names[static_cast<size_t>(c)], std::vector<float>(nsel, 0.0f));
    ptrs[static_cast<size_t>(c)] = &inserted.first->second;
  }

  int next_boundary = (NL >= 2) ? gm.NGz[0] : -1;
  int boundary_layer = 0;
  std::vector<float> prev_elev(static_cast<size_t>(NX), 0.0f);
  std::vector<float> curr_elev(static_cast<size_t>(NX), 0.0f);
  std::string tok;
  for (int ni = 0; ni < NI; ni++) {
    for (int ix = 0; ix < NX; ix++) {
      for (int c = 0; c < ncol; c++) {
        if (!reader.next(tok)) {
          throw std::invalid_argument("Error: Insufficient data in " + path);
        }
        float value = parse_float(tok, path, "grid value");
        if (c == 0) curr_elev[static_cast<size_t>(ix)] = value;
        if (ix >= ix0 && ix <= ix1) {
          size_t ip = static_cast<size_t>(ni) *
                          static_cast<size_t>(nx) +
                      static_cast<size_t>(ix - ix0);
          (*ptrs[static_cast<size_t>(c)])[ip] = value;
        }
      }
    }
    if (ni == next_boundary) {
      for (int ix = 0; ix < NX; ix++) {
        if (curr_elev[static_cast<size_t>(ix)] !=
            prev_elev[static_cast<size_t>(ix)]) {
          throw std::invalid_argument(
              "Error: The last elevations of #" +
              std::to_string(boundary_layer) +
              " layer should equal to the first elevations of #" +
              std::to_string(boundary_layer + 1) +
              " layer!, please check " + path + "!");
        }
      }
      boundary_layer++;
      if (boundary_layer < NL - 1) {
        next_boundary += gm.NGz[static_cast<size_t>(boundary_layer)];
      } else {
        next_boundary = -1;
      }
    }
    prev_elev.swap(curr_elev);
  }

  gm.NI = NI;
  gm.NX = nx;
  gm.COL0 = ix0;
  gm.MINX = minx;
  gm.DX = DX;
  gm.CONTEXT_IX0 = ix0_glob;
  gm.CONTEXT_MINX = minx_glob;
  return gm;
}

void read_import_medium(Medium& md, const Grid& gd,
                        const std::string& directory) {
  std::string path = directory + "/media_px0_pz0.nc";
  int ncid = -1;
  int status = nc_open(path.c_str(), NC_NOWRITE, &ncid);
  if (status != NC_NOERR) {
    throw std::runtime_error("Error: cannot open media file " + path + ": " +
                             nc_strerror(status));
  }
  NcFileGuard guard(ncid);
  const int global_ni = gd.global_ni > 0 ? gd.global_ni : gd.ni;
  const int global_nk = gd.global_nk > 0 ? gd.global_nk : gd.nk;
  int gi_first = std::max(0, gd.gi0 - gd.fdx_nghosts);
  int gi_end = std::min(global_ni, gd.gi0 + gd.ni + gd.fdx_nghosts);
  int gk_first = std::max(0, gd.gk0 - gd.fdz_nghosts);
  int gk_end = std::min(global_nk, gd.gk0 + gd.nk + gd.fdz_nghosts);
  int data_ni = gi_end - gi_first;
  int data_nk = gk_end - gk_first;
  for (const std::string& name : md.component_names()) {
    int varid = -1;
    status = nc_inq_varid(ncid, name.c_str(), &varid);
    if (status != NC_NOERR) {
      throw std::runtime_error("missing imported medium component: " + name);
    }
    int ndims = 0;
    status = nc_inq_varndims(ncid, varid, &ndims);
    if (status != NC_NOERR || ndims != 2) {
      throw std::runtime_error(
          "imported medium component shape mismatch: " + name);
    }
    int dimids[2] = {0, 0};
    status = nc_inq_vardimid(ncid, varid, dimids);
    if (status != NC_NOERR) {
      throw std::runtime_error(
          "imported medium component shape mismatch: " + name);
    }
    size_t dim0 = 0, dim1 = 0;
    if (nc_inq_dimlen(ncid, dimids[0], &dim0) != NC_NOERR ||
        nc_inq_dimlen(ncid, dimids[1], &dim1) != NC_NOERR ||
        dim0 != static_cast<size_t>(global_nk) ||
        dim1 != static_cast<size_t>(global_ni)) {
      throw std::runtime_error(
          "imported medium component shape mismatch: " + name);
    }
    if (data_ni <= 0 || data_nk <= 0) {
      throw std::runtime_error(
          "imported medium local region is empty: " + name);
    }
    std::vector<float> data(static_cast<size_t>(data_nk) *
                            static_cast<size_t>(data_ni));
    size_t start[2] = {static_cast<size_t>(gk_first),
                       static_cast<size_t>(gi_first)};
    size_t count[2] = {static_cast<size_t>(data_nk),
                       static_cast<size_t>(data_ni)};
    status = nc_get_vara_float(ncid, varid, start, count, data.data());
    if (status != NC_NOERR) {
      throw std::runtime_error(
          "cannot read imported medium component " + name + ": " +
          nc_strerror(status));
    }
    md.set_component_physical_region(gd, name, data.data(), data_nk, data_ni,
                                     gi_first, gk_first);
  }
}

} // namespace media_detail
} // namespace cgfd2d
