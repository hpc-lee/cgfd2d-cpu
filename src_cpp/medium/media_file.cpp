#include "media_internal.hpp"

#include <netcdf.h>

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
  if (name == "one_component") return ONE_COMPONENT;
  if (name == "acoustic_isotropic") return ACOUSTIC_ISOTROPIC;
  if (name == "elastic_isotropic") return ELASTIC_ISOTROPIC;
  if (name == "elastic_vti_prem") return ELASTIC_VTI_PREM;
  if (name == "elastic_vti_thomsen") return ELASTIC_VTI_THOMSEN;
  if (name == "elastic_vti_cij") return ELASTIC_VTI_CIJ;
  if (name == "elastic_tti_thomsen") return ELASTIC_TTI_THOMSEN;
  if (name == "elastic_tti_bond") return ELASTIC_TTI_BOND;
  if (name == "elastic_aniso_cij") return ELASTIC_ANISO_CIJ;
  return -1;
}

std::string nc_message(int status) {
  return std::string(nc_strerror(status));
}

} // namespace

GridModel read_grid_file(const std::string& path, float xmin_req,
                         float xmax_req) {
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
  if (static_cast<double>(DX) <= 0.0) {
    throw std::invalid_argument("Error: grid media DX must be > 0!");
  }

  float Xmin32 = xmin_req;
  float Xmax32 = xmax_req;
  float diff0 = static_cast<float>(
      static_cast<double>(Xmin32) - static_cast<double>(MINX));
  float ratio0 = static_cast<float>(
      static_cast<double>(diff0) / static_cast<double>(DX));
  int ix0 = static_cast<int>(static_cast<double>(ratio0));
  float diff1 = static_cast<float>(
      static_cast<double>(Xmax32) - static_cast<double>(MINX));
  float ratio1 = static_cast<float>(
      static_cast<double>(diff1) / static_cast<double>(DX));
  int ix1 = static_cast<int>(std::ceil(static_cast<double>(ratio1)));
  int nx = ix1 - ix0 + 1;
  float ix0f = static_cast<float>(static_cast<double>(ix0));
  float prod = static_cast<float>(
      static_cast<double>(ix0f) * static_cast<double>(DX));
  float minx = static_cast<float>(
      static_cast<double>(prod) + static_cast<double>(MINX));
  if (ix0 < 0 || ix1 >= NX || nx <= 0) {
    throw std::invalid_argument(
        "Error: The given media range is smaller than the calculation grid "
        "range in x-direction!");
  }

  int nprop = 0;
  const char* const* names = media_field_names(mt, nprop);
  if (names == nullptr) {
    throw std::invalid_argument("Error: Unknow media");
  }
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
          size_t ip = static_cast<size_t>(ni - 0) *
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
  gm.MINX = minx;
  gm.DX = DX;
  return gm;
}

void read_import_medium(Medium& md, const Grid& gd,
                        const std::string& directory) {
  std::string path = directory + "/media_px0_pz0.nc";
  int ncid = -1;
  int status = nc_open(path.c_str(), NC_NOWRITE, &ncid);
  if (status != NC_NOERR) {
    throw std::runtime_error("Error: cannot open media file " + path + ": " +
                             nc_message(status));
  }
  try {
    for (const std::string& name : md.component_names()) {
      int varid = -1;
      status = nc_inq_varid(ncid, name.c_str(), &varid);
      if (status != NC_NOERR) {
        throw std::runtime_error("missing imported medium component: " +
                                 name);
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
          dim0 != static_cast<size_t>(gd.nk) ||
          dim1 != static_cast<size_t>(gd.ni)) {
        throw std::runtime_error(
            "imported medium component shape mismatch: " + name);
      }
      std::vector<float> data(static_cast<size_t>(gd.nk) *
                              static_cast<size_t>(gd.ni));
      status = nc_get_var_float(ncid, varid, data.data());
      if (status != NC_NOERR) {
        throw std::runtime_error(
            "cannot read imported medium component " + name + ": " +
            nc_message(status));
      }
      md.set_component_physical(gd, name, data.data());
    }
  } catch (...) {
    nc_close(ncid);
    throw;
  }
  nc_close(ncid);
}

} // namespace media_detail
} // namespace cgfd2d
