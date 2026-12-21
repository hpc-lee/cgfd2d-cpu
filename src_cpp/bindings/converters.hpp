#pragma once

#include <pybind11/pybind11.h>
#include <pybind11/stl.h>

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

LayerModel parse_layer_model(const py::dict& d);
GridModel parse_grid_model(const py::dict& d);
Grid read_grid(const py::handle& inputs);
Source parse_source_data(const py::handle& data);
Medium build_medium_py(const Grid& gd, const py::dict& params);
FdScheme parse_fd_scheme(const py::handle& obj);
SimulationParams parse_params(const py::dict& d);
py::dict simulation_metadata_to_dict(const Simulation& sim);
py::dict simulation_chunk_to_dict(const Simulation& sim,
                                  const SimulationChunk& chunk);

} // namespace bindings
} // namespace cgfd2d
