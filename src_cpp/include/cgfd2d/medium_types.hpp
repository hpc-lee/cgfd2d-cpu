#pragma once

#include <cstddef>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>

#include "cgfd2d/constants.hpp"

namespace cgfd2d {

// Media-type codes for the media file format.
enum MediaFileType {
  ONE_COMPONENT = 0,
  ACOUSTIC_ISOTROPIC = 10,
  ELASTIC_ISOTROPIC = 21,
  ELASTIC_VTI_PREM = 22,
  ELASTIC_VTI_THOMSEN = 23,
  ELASTIC_VTI_CIJ = 24,
  ELASTIC_TTI_THOMSEN = 25,
  ELASTIC_TTI_BOND = 26,
  ELASTIC_ANISO_CIJ = 27
};

enum class MediumKind : int {
  AcousticIso = 1,
  ElasticIso = 2,
  ElasticVti = 3,
  ElasticAniso = 4,
  ViscoelasticIso = 5
};

enum class ViscoKind : int { None = 0, Graves = 1, GMB = 2 };

struct GridModel {
  int media_type_code = -1;
  int NL = 0;
  std::vector<int> NGz;
  int NI = 0;
  int NX = 0;
  int COL0 = 0;       // global table column index of the first stored column
  float MINX = 0.0f;
  float DX = 0.0f;
  // Origin used by the full-grid table context (to reproduce serial FP32
  // interpolation values when only a local column window is stored).
  int CONTEXT_IX0 = 0;
  float CONTEXT_MINX = 0.0f;
  // Fields flattened as (NI, NX), keyed by field name (elevation, rho, vp, ...).
  std::unordered_map<std::string, std::vector<float>> fields;

  const std::vector<float>& get(const std::string& name) const {
    auto it = fields.find(name);
    if (it == fields.end()) {
      throw std::runtime_error("missing grid media field: " + name);
    }
    return it->second;
  }
  bool has(const std::string& name) const {
    return fields.find(name) != fields.end();
  }
};

struct DtEstimate {
  float dtmax = 0.0f;
  float Vp = 0.0f;
  float L = 0.0f;
  int i = 0;
  int k = 0;
};

} // namespace cgfd2d
