#include <pybind11/pybind11.h>
#include <pybind11/stl.h>

#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

#include "converters.hpp"

using namespace cgfd2d;
using namespace cgfd2d::bindings;

namespace {

template <typename View>
void check_halo_buffer_sizes(const View& first, const View& second,
                             int64_t need, const char* message) {
  if (first.size() < need || second.size() < need) {
    throw std::runtime_error(message);
  }
}

} // namespace

constexpr int kSimulationAbiVersion = 1;

PYBIND11_MODULE(_core, m) {
  m.doc() = "C++ kernels for the cgfd2d curvilinear-grid elastic wave solver";
  m.attr("ABI_VERSION") = kSimulationAbiVersion;

  py::class_<Simulation>(m, "Simulation")
      .def(py::init([](const py::object& inputs, const py::object& md_obj,
                       const py::dict& params, int abi_version) {
             if (abi_version != kSimulationAbiVersion) {
               throw std::runtime_error(
                   "Simulation ABI version mismatch: Python abi_version=" +
                   std::to_string(abi_version) + ", extension expects " +
                   std::to_string(kSimulationAbiVersion) +
                   "; rebuild the extension with "
                   "`python3 setup.py build_ext --inplace`");
             }
             Grid g = read_grid(inputs);
             Medium md = medium_from_py(md_obj);
             Source src = parse_source_data(
                 py::getattr(inputs, "source").cast<py::dict>());
             SimulationParams p = parse_params(params);
             p.fd = parse_fd_scheme(py::getattr(inputs, "fd"));
             return std::make_unique<Simulation>(g, std::move(md), src, p);
           }),
           py::arg("inputs"), py::arg("medium"), py::arg("params"),
           py::arg("abi_version") = kSimulationAbiVersion,
           py::keep_alive<1, 2>(), py::keep_alive<1, 3>())
      .def("metadata",
           [](const Simulation& s) {
             return simulation_metadata_to_dict(s);
           })
      .def("halo_plan",
           [](const Simulation& s) {
             const Grid& g = s.grid();
             py::dict d;
             d["active"] = s.halo_active();
             d["ncmp"] = s.ncmp();
             d["neighbors"] = py::make_tuple(
                 g.neigh_x_low, g.neigh_x_high,
                 g.neigh_z_low, g.neigh_z_high);
             d["nx"] = g.nx;
             d["nz"] = g.nz;
             d["xcount"] = s.ncmp() * g.nz * 3;
             d["zcount"] = s.ncmp() * 3 * g.nx;
             return d;
           })
      .def("halo_pack_x",
           [](const Simulation& s, int stage_kind, const py::object& left,
              const py::object& right) {
             const Grid& g = s.grid();
             const int64_t need = static_cast<int64_t>(s.ncmp()) *
                                  static_cast<int64_t>(g.nz) * 3;
             FloatTensorViewMut lbuf(left, "halo.left");
             FloatTensorViewMut rbuf(right, "halo.right");
             check_halo_buffer_sizes(
                 lbuf, rbuf, need,
                 "halo x send buffer is smaller than required");
             s.halo_pack_x(stage_kind, lbuf.data(), rbuf.data());
           },
           py::arg("stage_kind"), py::arg("left"), py::arg("right"))
      .def("halo_unpack_x",
           [](Simulation& s, int stage_kind, const py::object& left,
              const py::object& right) {
             const Grid& g = s.grid();
             const int64_t need = static_cast<int64_t>(s.ncmp()) *
                                  static_cast<int64_t>(g.nz) * 3;
             TensorView lbuf(left, "halo.left");
             TensorView rbuf(right, "halo.right");
             check_halo_buffer_sizes(
                 lbuf, rbuf, need,
                 "halo x receive buffer is smaller than required");
             s.halo_unpack_x(stage_kind, lbuf.data(), rbuf.data());
           },
           py::arg("stage_kind"), py::arg("left"), py::arg("right"))
      .def("halo_pack_z",
           [](const Simulation& s, int stage_kind, const py::object& low,
              const py::object& high) {
             const Grid& g = s.grid();
             const int64_t need = static_cast<int64_t>(s.ncmp()) * 3 *
                                  static_cast<int64_t>(g.nx);
             FloatTensorViewMut lbuf(low, "halo.low");
             FloatTensorViewMut hbuf(high, "halo.high");
             check_halo_buffer_sizes(
                 lbuf, hbuf, need,
                 "halo z send buffer is smaller than required");
             s.halo_pack_z(stage_kind, lbuf.data(), hbuf.data());
           },
           py::arg("stage_kind"), py::arg("low"), py::arg("high"))
      .def("halo_unpack_z",
           [](Simulation& s, int stage_kind, const py::object& low,
              const py::object& high) {
             const Grid& g = s.grid();
             const int64_t need = static_cast<int64_t>(s.ncmp()) * 3 *
                                  static_cast<int64_t>(g.nx);
             TensorView lbuf(low, "halo.low");
             TensorView hbuf(high, "halo.high");
             check_halo_buffer_sizes(
                 lbuf, hbuf, need,
                 "halo z receive buffer is smaller than required");
             s.halo_unpack_z(stage_kind, lbuf.data(), hbuf.data());
           },
           py::arg("stage_kind"), py::arg("low"), py::arg("high"))
      .def("onestage", &Simulation::onestage,
           py::arg("it"), py::arg("istage"))
      .def("rk_combine", &Simulation::rk_combine,
           py::arg("coef_a"), py::arg("coef_b"), py::arg("stage_kind"))
      .def("apply_ablexp", &Simulation::apply_ablexp)
      .def("zero_edge", &Simulation::zero_edge)
      .def("rotate_levels", &Simulation::rotate_levels)
      .def("sample_step", &Simulation::sample_step, py::arg("it"))
      .def("finish_chunk",
           [](Simulation& s) {
             const SimulationChunk& chunk = s.finish_chunk();
             return simulation_chunk_to_dict(s, chunk);
           });
}
