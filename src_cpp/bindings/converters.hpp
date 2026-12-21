#pragma once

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
#include "torch_tensor.hpp"

namespace py = pybind11;

namespace cgfd2d {
namespace bindings {

std::vector<float> array_to_vec(const py::handle& obj, const char* name);
void check_2d_array(const pybind11::handle& arr, int rows, int cols, const char* name);

LayerModel parse_layer_model(const py::dict& d);
GridModel parse_grid_model(const py::dict& d);
ParsedSource parse_source(const py::dict& d);
Source build_source_py(Grid& gd, const py::dict& source_dict, float t0,
                       float dt, const std::array<float, 4>& rk_rhs_time);
std::vector<StationInput> parse_station_inputs(const py::list& stations);
FdScheme parse_fd_scheme(const py::handle& obj);
SimulationParams parse_params(const py::dict& d);
py::dict simulation_metadata_to_dict(const Simulation& sim);
py::dict simulation_chunk_to_dict(const Simulation& sim,
                                  const SimulationChunk& chunk);

} // namespace bindings
} // namespace cgfd2d
