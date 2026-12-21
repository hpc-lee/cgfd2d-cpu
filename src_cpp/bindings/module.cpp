#include <pybind11/pybind11.h>
#include <pybind11/stl.h>

#include "converters.hpp"
#include "../solver/media_policy.hpp"

using namespace cgfd2d;
using namespace cgfd2d::bindings;

PYBIND11_MODULE(_core, m) {
  m.doc() = "C++ kernels for the cgfd2d curvilinear-grid elastic wave solver";

  py::class_<Grid>(m, "Grid")
      .def(py::init([](const py::object& obj) {
             Grid g;
             g.ni = py::getattr(obj, "ni").cast<int>();
             g.nk = py::getattr(obj, "nk").cast<int>();
             g.fdx_nghosts = 3;
             g.fdz_nghosts = 3;
             g.nx = g.ni + 2 * g.fdx_nghosts;
             g.nz = g.nk + 2 * g.fdz_nghosts;
             g.ni1 = g.fdx_nghosts;
             g.ni2 = g.ni1 + g.ni - 1;
             g.nk1 = g.fdz_nghosts;
             g.nk2 = g.nk1 + g.nk - 1;
             g.siz_iz = static_cast<size_t>(g.nx);
             g.siz_icmp = static_cast<size_t>(g.nx) * static_cast<size_t>(g.nz);
             TensorView x(py::getattr(obj, "x"), "grid.x");
             TensorView z(py::getattr(obj, "z"), "grid.z");
             check_2d_tensor(x, g.nz, g.nx, "grid.x");
             check_2d_tensor(z, g.nz, g.nx, "grid.z");
             g.x2d = x.data();
             g.z2d = z.data();
             auto assign_optional = [&](const char* name, const float** dst) {
               py::object attr = py::getattr(obj, name);
               if (attr.is_none()) {
                 *dst = nullptr;
                 return;
               }
               TensorView tv(attr, name);
               check_2d_tensor(tv, g.nz, g.nx, name);
               *dst = tv.data();
             };
             assign_optional("jac", &g.jac);
             assign_optional("xi_x", &g.xi_x);
             assign_optional("xi_z", &g.xi_z);
             assign_optional("zeta_x", &g.zeta_x);
             assign_optional("zeta_z", &g.zeta_z);
             g.xmin = py::getattr(obj, "xmin").cast<float>();
             g.xmax = py::getattr(obj, "xmax").cast<float>();
             g.zmin = py::getattr(obj, "zmin").cast<float>();
             g.zmax = py::getattr(obj, "zmax").cast<float>();
             return g;
           }),
           py::keep_alive<1, 2>())
      .def_readonly("ni", &Grid::ni)
      .def_readonly("nk", &Grid::nk)
      .def_readonly("nx", &Grid::nx)
      .def_readonly("nz", &Grid::nz)
      .def_readonly("xmin", &Grid::xmin)
      .def_readonly("xmax", &Grid::xmax)
      .def_readonly("zmin", &Grid::zmin)
      .def_readonly("zmax", &Grid::zmax);

  py::class_<Medium>(m, "Medium")
      .def("export",
           [](const Medium& md) {
             int ni = md.nx - 6, nk = md.nz - 6;
             py::dict out;
             out["rho"] = vec_to_tensor(
                 md.export_rho(), {nk, ni});
             out["slowness"] = vec_to_tensor(
                 md.export_slowness(), {nk, ni});
             for (const std::string& name : md.component_names()) {
               if (name == "rho") continue;
               out[py::str(name)] = vec_to_tensor(
                   md.export_component(name), {nk, ni});
             }
             return out;
           })
      .def("estimate_dtmax",
           [](const Medium& md, const Grid& g, float cfl) {
             DtEstimate est = md.estimate_dtmax(g, cfl);
             py::dict d;
             d["dtmax"] = est.dtmax;
             d["Vp"] = est.Vp;
             d["L"] = est.L;
             d["i"] = est.i;
             d["k"] = est.k;
             return d;
           },
           py::arg("grid"), py::arg("cfl") = 1.3f);

  m.def("build_medium", &build_medium_py, py::arg("grid"),
        py::arg("params"));

  py::class_<Source>(m, "Source")
      .def_readonly("total_number", &Source::total_number)
      .def_readonly("max_nt", &Source::max_nt)
      .def_readonly("max_ext", &Source::max_ext)
      .def_readonly("force_actived", &Source::force_actived)
      .def_readonly("moment_actived", &Source::moment_actived);

  m.def("build_source", &build_source_py, py::arg("data"),
        py::keep_alive<0, 1>());

  py::class_<Simulation>(m, "Simulation")
      .def(py::init([](Grid& g, Medium& m_, Source& s,
                       const py::dict& params) {
             SimulationParams p = parse_params(params);
             return std::make_unique<Simulation>(g, m_, s, p);
           }),
           py::arg("grid"), py::arg("medium"), py::arg("source"),
           py::arg("params"), py::keep_alive<1, 2>(),
           py::keep_alive<1, 3>(), py::keep_alive<1, 4>())
      .def("metadata",
           [](const Simulation& s) {
             return simulation_metadata_to_dict(s);
           })
      .def("run_chunk",
           [](Simulation& s, int max_steps) {
             const SimulationChunk& chunk = s.run_chunk(max_steps);
             return simulation_chunk_to_dict(s, chunk);
           },
           py::arg("max_steps"));
  m.def("_policy_interior_rates",
        [](int medium_kind, const py::dict& coeffs,
           const py::object& packed_obj) {
          TensorView arr(packed_obj, "packed");
          if (arr.ndim() != 2 || arr.shape(1) != 16) {
            throw std::runtime_error(
                "_policy_interior_rates expects a (n, 16) float tensor");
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
              storage[k] = cgfd2d::bindings::array_to_vec(coeffs[keys[k]],
                                                           keys[k]);
              if (static_cast<int>(storage[k].size()) != n) {
                throw std::runtime_error(
                    std::string("coefficient array size mismatch: ") +
                    keys[k]);
              }
              *slots[k] = storage[k].data();
            }
          }
          std::vector<float> hVx(n), hVz(n), hTxx(n), hTzz(n), hTxz(n),
              hP(n);
          const float* p = arr.data();
          auto mk = static_cast<cgfd2d::MediumKind>(medium_kind);
          for (int i = 0; i < n; i++) {
            cgfd2d::detail::PointInputs in;
            const float* row = p + static_cast<size_t>(i) * 16;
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
          }
          py::dict out;
          out["hVx"] = cgfd2d::bindings::vec_to_tensor(hVx, {n});
          out["hVz"] = cgfd2d::bindings::vec_to_tensor(hVz, {n});
          out["hTxx"] = cgfd2d::bindings::vec_to_tensor(hTxx, {n});
          out["hTzz"] = cgfd2d::bindings::vec_to_tensor(hTzz, {n});
          out["hTxz"] = cgfd2d::bindings::vec_to_tensor(hTxz, {n});
          out["hP"] = cgfd2d::bindings::vec_to_tensor(hP, {n});
          return out;
        })
      .def("_policy_directional_rates",
           [](int medium_kind, const py::dict& coeffs,
              const py::object& packed_obj) {
             TensorView arr(packed_obj, "packed");
             if (arr.ndim() != 2 || arr.shape(1) != 8) {
               throw std::runtime_error(
                   "_policy_directional_rates expects a (n, 8) float tensor");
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
                 storage[k] = cgfd2d::bindings::array_to_vec(coeffs[keys[k]],
                                                              keys[k]);
                 if (static_cast<int>(storage[k].size()) != n) {
                   throw std::runtime_error(
                       std::string("coefficient array size mismatch: ") +
                       keys[k]);
                 }
                 *slots[k] = storage[k].data();
               }
             }
             std::vector<float> hVx(n), hVz(n), hTxx(n), hTzz(n), hTxz(n),
                 hP(n);
             const float* p = arr.data();
             auto mk = static_cast<cgfd2d::MediumKind>(medium_kind);
             for (int i = 0; i < n; i++) {
               cgfd2d::detail::DirectionalInputs in;
               const float* row = p + static_cast<size_t>(i) * 8;
               in.m1 = row[0];
               in.m2 = row[1];
               in.D1Vx = row[2];
               in.D1Vz = row[3];
               in.D1Txx = row[4];
               in.D1Tzz = row[5];
               in.D1Txz = row[6];
               in.D1P = row[7];
               auto out = cgfd2d::detail::evaluate_directional_rates(
                   mk, mat, i, in);
               hVx[i] = out.hVx;
               hVz[i] = out.hVz;
               hTxx[i] = out.hTxx;
               hTzz[i] = out.hTzz;
               hTxz[i] = out.hTxz;
               hP[i] = out.hP;
             }
             py::dict out;
             out["hVx"] = cgfd2d::bindings::vec_to_tensor(hVx, {n});
             out["hVz"] = cgfd2d::bindings::vec_to_tensor(hVz, {n});
             out["hTxx"] = cgfd2d::bindings::vec_to_tensor(hTxx, {n});
             out["hTzz"] = cgfd2d::bindings::vec_to_tensor(hTzz, {n});
             out["hTxz"] = cgfd2d::bindings::vec_to_tensor(hTxz, {n});
             out["hP"] = cgfd2d::bindings::vec_to_tensor(hP, {n});
             return out;
           });

}
