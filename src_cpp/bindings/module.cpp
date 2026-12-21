#include <pybind11/numpy.h>
#include <pybind11/pybind11.h>
#include <pybind11/stl.h>

#include "converters.hpp"
#include "../solver/media_policy.hpp"

using namespace cgfd2d;
using namespace cgfd2d::bindings;

PYBIND11_MODULE(_core, m) {
  m.doc() = "C++ kernels for the cgfd2d curvilinear-grid elastic wave solver";

  py::class_<Grid>(m, "Grid")
      .def(py::init<int, int>(), py::arg("ni"), py::arg("nk"))
      .def("generate_cartesian", &Grid::generate_cartesian, py::arg("dx"),
           py::arg("dz"), py::arg("x0"), py::arg("z0"))
      .def("import_coords",
           [](Grid& g, py::array_t<float, py::array::c_style |
                                                  py::array::forcecast>
                          x,
              py::array_t<float, py::array::c_style | py::array::forcecast>
                  z) {
             check_2d_array(x, g.nk, g.ni, "x");
             check_2d_array(z, g.nk, g.ni, "z");
             g.import_coords(x.data(), z.data());
           })
      .def("set_minmax", &Grid::set_minmax)
      .def("calc_metric", [](Grid& g) {
        FdScheme fd;
        g.calc_metric(fd);
      })
      .def("import_metric",
           [](Grid& g,
              py::array_t<float, py::array::c_style | py::array::forcecast>
                  jac,
              py::array_t<float, py::array::c_style | py::array::forcecast>
                  xix,
              py::array_t<float, py::array::c_style | py::array::forcecast>
                  xiz,
              py::array_t<float, py::array::c_style | py::array::forcecast>
                  ztx,
              py::array_t<float, py::array::c_style | py::array::forcecast>
                  ztz) {
             check_2d_array(jac, g.nk, g.ni, "jac");
             check_2d_array(xix, g.nk, g.ni, "xi_x");
             check_2d_array(xiz, g.nk, g.ni, "xi_z");
             check_2d_array(ztx, g.nk, g.ni, "zeta_x");
             check_2d_array(ztz, g.nk, g.ni, "zeta_z");
             g.import_metric(jac.data(), xix.data(), xiz.data(),
                             ztx.data(), ztz.data());
           })
      .def("export_coord_x",
           [](const Grid& g) {
             return vec_to_array<float>(g.export_coord_x(),
                                        {g.nk, g.ni});
           })
      .def("export_coord_z",
           [](const Grid& g) {
             return vec_to_array<float>(g.export_coord_z(),
                                        {g.nk, g.ni});
           })
      .def("export_metric_jac",
           [](const Grid& g) {
             return vec_to_array<float>(g.export_metric_jac(),
                                        {g.nk, g.ni});
           })
      .def("export_metric_xi_x",
           [](const Grid& g) {
             return vec_to_array<float>(g.export_metric_xi_x(),
                                        {g.nk, g.ni});
           })
      .def("export_metric_xi_z",
           [](const Grid& g) {
             return vec_to_array<float>(g.export_metric_xi_z(),
                                        {g.nk, g.ni});
           })
      .def("export_metric_zeta_x",
           [](const Grid& g) {
             return vec_to_array<float>(g.export_metric_zeta_x(),
                                        {g.nk, g.ni});
           })
      .def("export_metric_zeta_z",
           [](const Grid& g) {
             return vec_to_array<float>(g.export_metric_zeta_z(),
                                        {g.nk, g.ni});
           })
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
             return vec_to_array<float>(md.export_component(name), {nk, ni});
           })
      .def("set_component_physical",
           [](Medium& md, const Grid& g, const std::string& name,
              py::array_t<float, py::array::c_style | py::array::forcecast>
                  arr) {
             check_2d_array(arr, g.nk, g.ni, name.c_str());
             md.set_component_physical(g, name, arr.data());
           })
      .def("import_el_iso",
           [](Medium& md, const Grid& g,
              py::array_t<float, py::array::c_style | py::array::forcecast>
                  rho,
              py::array_t<float, py::array::c_style | py::array::forcecast>
                  lam,
              py::array_t<float, py::array::c_style | py::array::forcecast>
                  mu) {
             check_2d_array(rho, g.nk, g.ni, "rho");
             check_2d_array(lam, g.nk, g.ni, "lambda");
             check_2d_array(mu, g.nk, g.ni, "mu");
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
             return vec_to_array<float>(md.export_rho(), {nk, ni});
           })
      .def("export_slowness",
           [](const Medium& md) {
             int ni = md.nx - 6, nk = md.nz - 6;
             return vec_to_array<float>(md.export_slowness(), {nk, ni});
           })
      .def("export_lambda",
           [](const Medium& md) {
             int ni = md.nx - 6, nk = md.nz - 6;
             return vec_to_array<float>(md.export_lambda(), {nk, ni});
           })
      .def("export_mu",
           [](const Medium& md) {
             int ni = md.nx - 6, nk = md.nz - 6;
             return vec_to_array<float>(md.export_mu(), {nk, ni});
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
           py::array_t<float, py::array::c_style | py::array::forcecast>
               packed) {
          auto arr = py::array_t<float, py::array::c_style |
                                         py::array::forcecast>::ensure(packed);
          if (!arr || arr.ndim() != 2 || arr.shape(1) != 16) {
            throw std::runtime_error(
                "_policy_interior_rates expects a (n, 16) float array");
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
          out["hVx"] = cgfd2d::bindings::vec_to_array<float>(hVx, {n});
          out["hVz"] = cgfd2d::bindings::vec_to_array<float>(hVz, {n});
          out["hTxx"] = cgfd2d::bindings::vec_to_array<float>(hTxx, {n});
          out["hTzz"] = cgfd2d::bindings::vec_to_array<float>(hTzz, {n});
          out["hTxz"] = cgfd2d::bindings::vec_to_array<float>(hTxz, {n});
          out["hP"] = cgfd2d::bindings::vec_to_array<float>(hP, {n});
          return out;
        })
      .def("_policy_directional_rates",
           [](int medium_kind, const py::dict& coeffs,
              py::array_t<float, py::array::c_style | py::array::forcecast>
                  packed) {
             auto arr =
                 py::array_t<float, py::array::c_style |
                                       py::array::forcecast>::ensure(packed);
             if (!arr || arr.ndim() != 2 || arr.shape(1) != 8) {
               throw std::runtime_error(
                   "_policy_directional_rates expects a (n, 8) float array");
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
             out["hVx"] = cgfd2d::bindings::vec_to_array<float>(hVx, {n});
             out["hVz"] = cgfd2d::bindings::vec_to_array<float>(hVz, {n});
             out["hTxx"] = cgfd2d::bindings::vec_to_array<float>(hTxx, {n});
             out["hTzz"] = cgfd2d::bindings::vec_to_array<float>(hTzz, {n});
             out["hTxz"] = cgfd2d::bindings::vec_to_array<float>(hTxz, {n});
             out["hP"] = cgfd2d::bindings::vec_to_array<float>(hP, {n});
             return out;
           });

}
