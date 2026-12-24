#include <pybind11/pybind11.h>
#include <pybind11/stl.h>

#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

#include "converters.hpp"
#include "../solver/constitutive.hpp"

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

// One shared pointwise constitutive-rate evaluation interface used by the
// consistency tests; directional=false evaluates the interior update,
// directional=true evaluates the x/z PML directional update.
py::dict policy_rates(int medium_kind, const py::dict& coeffs,
                      const py::object& packed_obj, bool directional) {
  TensorView arr(packed_obj, "packed");
  const int width = directional ? 8 : 16;
  if (arr.ndim() != 2 || arr.shape(1) != width) {
    throw std::runtime_error(
        "packed rate input must have shape (n, 16) for interior or "
        "(n, 8) for directional");
  }
  const int n = static_cast<int>(arr.shape(0));
  std::vector<std::vector<float>> storage(10);
  const char* keys[10] = {"lam", "mu", "slw", "kappa", "c11",
                          "c13", "c15", "c33", "c35", "c55"};
  cgfd2d::detail::PolicyPoint mat;
  const float** slots[10] = {
      &mat.lam, &mat.mu, &mat.slw, &mat.kappa, &mat.c11,
      &mat.c13, &mat.c15, &mat.c33, &mat.c35, &mat.c55};
  for (int k = 0; k < 10; k++) {
    if (coeffs.contains(keys[k])) {
      storage[k] = cgfd2d::bindings::tensor_to_vec(coeffs[keys[k]], keys[k]);
      if (static_cast<int>(storage[k].size()) != n) {
        throw std::runtime_error(
            std::string("coefficient array size mismatch: ") + keys[k]);
      }
      *slots[k] = storage[k].data();
    }
  }
  std::vector<float> hVx(n), hVz(n), hTxx(n), hTzz(n), hTxz(n), hP(n);
  const float* p = arr.data();
  auto mk = static_cast<cgfd2d::MediumKind>(medium_kind);
  for (int i = 0; i < n; i++) {
    const float* row = p + static_cast<size_t>(i) * width;
    if (!directional) {
      cgfd2d::detail::PointInputs in;
      in.xix = row[0];
      in.xiz = row[1];
      in.ztx = row[2];
      in.ztz = row[3];
      in.DxVx = row[4];
      in.DzVx = row[5];
      in.DxVz = row[6];
      in.DzVz = row[7];
      in.DxTxx = row[8];
      in.DzTxx = row[9];
      in.DxTzz = row[10];
      in.DzTzz = row[11];
      in.DxTxz = row[12];
      in.DzTxz = row[13];
      in.DxP = row[14];
      in.DzP = row[15];
      auto out = cgfd2d::detail::evaluate_interior_rates(mk, mat, i, in);
      hVx[i] = out.hVx;
      hVz[i] = out.hVz;
      hTxx[i] = out.hTxx;
      hTzz[i] = out.hTzz;
      hTxz[i] = out.hTxz;
      hP[i] = out.hP;
    } else {
      cgfd2d::detail::DirectionalInputs in;
      in.m1 = row[0];
      in.m2 = row[1];
      in.D1Vx = row[2];
      in.D1Vz = row[3];
      in.D1Txx = row[4];
      in.D1Tzz = row[5];
      in.D1Txz = row[6];
      in.D1P = row[7];
      auto out = cgfd2d::detail::evaluate_directional_rates(mk, mat, i, in);
      hVx[i] = out.hVx;
      hVz[i] = out.hVz;
      hTxx[i] = out.hTxx;
      hTzz[i] = out.hTzz;
      hTxz[i] = out.hTxz;
      hP[i] = out.hP;
    }
  }
  py::dict out;
  out["hVx"] = cgfd2d::bindings::vec_to_tensor(hVx, {n});
  out["hVz"] = cgfd2d::bindings::vec_to_tensor(hVz, {n});
  out["hTxx"] = cgfd2d::bindings::vec_to_tensor(hTxx, {n});
  out["hTzz"] = cgfd2d::bindings::vec_to_tensor(hTzz, {n});
  out["hTxz"] = cgfd2d::bindings::vec_to_tensor(hTxz, {n});
  out["hP"] = cgfd2d::bindings::vec_to_tensor(hP, {n});
  return out;
}

} // namespace

constexpr int kSimulationAbiVersion = 1;

PYBIND11_MODULE(_core, m) {
  m.doc() = "C++ kernels for the cgfd2d curvilinear-grid elastic wave solver";
  m.attr("ABI_VERSION") = kSimulationAbiVersion;

  m.def("build_medium",
        [](const py::object& inputs, const py::dict& params) {
          py::object mod = py::module_::import("cgfd2d.medium");
          return mod.attr("build_medium")(inputs, params);
        },
        py::arg("inputs"), py::arg("params"));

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
           })
      .def("_debug_wavefield",
           [](const Simulation& s, int level) {
             std::vector<float> v = s.debug_wavefield(level);
             return vec_to_tensor(
                 v, {static_cast<py::ssize_t>(v.size())});
           },
           py::arg("level") = 0);

  m.def("_policy_rates", &policy_rates, py::arg("medium_kind"),
        py::arg("coeffs"), py::arg("packed"),
        py::arg("directional") = false);

}
