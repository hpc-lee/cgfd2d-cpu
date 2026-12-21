#pragma once

#include <pybind11/numpy.h>
#include <pybind11/pybind11.h>
#include <pybind11/stl.h>

#include <cstring>
#include <stdexcept>
#include <string>
#include <vector>

#include "cgfd2d/boundary.hpp"
#include "cgfd2d/fd_operators.hpp"
#include "cgfd2d/grid.hpp"
#include "cgfd2d/medium.hpp"
#include "cgfd2d/source.hpp"
#include "cgfd2d/solver.hpp"

namespace py = pybind11;

namespace cgfd2d {
namespace bindings {

template <typename T>
py::array_t<float> vec_to_array(const std::vector<float>& v,
                                const std::vector<py::ssize_t>& shape) {
  py::array_t<float> arr(shape);
  if (!v.empty()) {
    std::memcpy(arr.mutable_data(), v.data(), v.size() * sizeof(float));
  }
  return arr;
}


std::vector<float> array_to_vec(const py::handle& obj, const char* name);
void check_2d_array(const py::array_t<float, py::array::c_style |
                                           py::array::forcecast>& arr,
                    int rows, int cols, const char* name);
LayerModel parse_layer_model(const py::dict& d);
GridModel parse_grid_model(const py::dict& d);
ParsedSource parse_source(const py::dict& d);
Source build_source_py(Grid& gd, const py::dict& source_dict, float t0,
                       float dt, const std::array<float, 4>& rk_rhs_time);
std::vector<StationInput> parse_station_inputs(const py::list& stations);
SimulationParams parse_params(const py::dict& d);
py::dict simulation_metadata_to_dict(const Simulation& sim);
py::dict simulation_chunk_to_dict(const Simulation& sim,
                                  const SimulationChunk& chunk);

} // namespace bindings
} // namespace cgfd2d
