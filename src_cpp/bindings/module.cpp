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
      .def(py::init([](const Grid& g, int kind, int visco_kind, int nmaxwell) {
             return Medium(g, static_cast<MediumKind>(kind),
                           static_cast<ViscoKind>(visco_kind), nmaxwell);
           }),
           py::arg("grid"), py::arg("kind") = 2, py::arg("visco_kind") = 0,
           py::arg("nmaxwell") = 0)
      .def("set_code", &Medium::set_code)
      .def("set_code_el_iso", &Medium::set_code_el_iso)
      .def("set_visco_Qs_freq", &Medium::set_visco_Qs_freq)
      .def("cal_gmb_coeffs",
           [](Medium& md, float fr, float fmin, float fmax) {
             md.cal_gmb_coeffs(fr, fmin, fmax);
           })
      .def("component_names", &Medium::component_names)
      .def("export_component",
           [](const Medium& md, const std::string& name) {
             int ni = md.nx - 6, nk = md.nz - 6;
             return vec_to_tensor(md.export_component(name), {nk, ni});
           })
      .def("set_component_physical",
           [](Medium& md, const Grid& g, const std::string& name,
              const py::object& arr_obj) {
             TensorView arr(arr_obj, name.c_str());
             check_2d_tensor(arr, g.nk, g.ni, name.c_str());
             md.set_component_physical(g, name, arr.data());
           })
      .def("import_el_iso",
           [](Medium& md, const Grid& g, const py::object& rho_obj,
              const py::object& lam_obj, const py::object& mu_obj) {
             TensorView rho(rho_obj, "rho");
             TensorView lam(lam_obj, "lambda");
             TensorView mu(mu_obj, "mu");
             check_2d_tensor(rho, g.nk, g.ni, "rho");
             check_2d_tensor(lam, g.nk, g.ni, "lambda");
             check_2d_tensor(mu, g.nk, g.ni, "mu");
             md.import_el_iso(g, rho.data(), lam.data(), mu.data());
           })
      .def("set_layer",
           [](Medium& md, const Grid& g, const py::dict& d,
              const std::string& method) {
             LayerModel lm = parse_layer_model(d);
             md.set_layer(g, lm, method);
           },
           py::arg("grid"), py::arg("layer"), py::arg("method") = "loc")
      .def("set_grid",
           [](Medium& md, const Grid& g, const py::dict& d,
              const std::string& method) {
             GridModel gm = parse_grid_model(d);
             md.set_grid(g, gm, method);
           },
           py::arg("grid"), py::arg("grid_model"), py::arg("method") = "loc")
      .def("set_layer_el_iso",
           [](Medium& md, const Grid& g, const py::dict& d) {
             LayerModel lm = parse_layer_model(d);
             md.set_layer_el_iso(g, lm);
           })
      .def("set_grid_el_iso",
           [](Medium& md, const Grid& g, const py::dict& d) {
             GridModel gm = parse_grid_model(d);
             md.set_grid_el_iso(g, gm);
           })
      .def("export_rho",
           [](const Medium& md) {
             int ni = md.nx - 6, nk = md.nz - 6;
             return vec_to_tensor(md.export_rho(), {nk, ni});
           })
      .def("export_slowness",
           [](const Medium& md) {
             int ni = md.nx - 6, nk = md.nz - 6;
             return vec_to_tensor(md.export_slowness(), {nk, ni});
           })
      .def("export_lambda",
           [](const Medium& md) {
             int ni = md.nx - 6, nk = md.nz - 6;
             return vec_to_tensor(md.export_lambda(), {nk, ni});
           })
      .def("export_mu",
           [](const Medium& md) {
             int ni = md.nx - 6, nk = md.nz - 6;
             return vec_to_tensor(md.export_mu(), {nk, ni});
           })
      .def("prepare_for_time_stepping",
           &Medium::prepare_for_time_stepping)
      .def_readonly("kind", &Medium::kind)
      .def_readonly("visco_kind", &Medium::visco_kind)
      .def_readonly("nmaxwell", &Medium::nmaxwell)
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

  py::class_<Source>(m, "Source")
      .def_readonly("total_number", &Source::total_number)
      .def_readonly("it_begin", &Source::it_begin)
      .def_readonly("it_end", &Source::it_end)
      .def_readonly("si", &Source::si)
      .def_readonly("sk", &Source::sk)
      .def_readonly("sx_inc", &Source::sx_inc)
      .def_readonly("sz_inc", &Source::sz_inc)
      .def_readonly("skipped_source_indices", &Source::skipped_source_indices);

  m.def("build_source", &build_source_py, py::arg("grid"),
        py::arg("source_dict"), py::arg("t0"), py::arg("dt"),
        py::arg("rk_rhs_time") = std::array<float, 4>{0.0f, 0.5f, 0.5f, 1.0f});

  m.def("resolve_stations",
        [](const Grid& gd, const py::list& stations) {
          std::vector<StationInput> inputs =
              parse_station_inputs(stations);
          StationResolution res = resolve_stations(gd, inputs);
          py::dict out;
          py::list located;
          for (const auto& st : res.located) {
            py::dict d;
            d["name"] = st.name;
            d["x"] = st.x;
            d["z"] = st.z;
            d["di"] = st.di;
            d["dk"] = st.dk;
            d["i"] = st.i;
            d["k"] = st.k;
            located.append(d);
          }
          out["stations"] = located;
          out["skipped"] = res.skipped;
          return out;
        },
        py::arg("grid"), py::arg("stations"));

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
