#include <pybind11/numpy.h>
#include <pybind11/pybind11.h>
#include <pybind11/stl.h>

#include "converters.hpp"

using namespace cgfd2d;
using namespace cgfd2d::bindings;

PYBIND11_MODULE(cgfd2d_cpu, m) {
  m.doc() = "CPU kernels for cgfd2d curvilinear-grid elastic wave solver";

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
      .def("locate_coord",
           [](const Grid& g, float sx, float sz, int is_depth) {
             if (is_depth == 1) g.depth_to_axis(sx, sz);
             int si = 0, sk = 0;
             float sxi = 0.0f, szk = 0.0f;
             int is_here = g.coord_to_local_indx(sx, sz, si, sk, sxi, szk);
             return py::make_tuple(is_here, si, sk, sxi, szk);
           },
           py::arg("sx"), py::arg("sz"), py::arg("is_depth") = 0)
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
      .def("set_code_ac_iso", &Medium::set_code_ac_iso)
      .def("set_code_el_iso", &Medium::set_code_el_iso)
      .def("set_code_el_vti", &Medium::set_code_el_vti)
      .def("set_code_el_aniso", &Medium::set_code_el_aniso)
      .def("set_code_vis_iso", &Medium::set_code_vis_iso,
           py::arg("visco_Qs_freq") = 0.0f, py::arg("fr") = 0.0f,
           py::arg("fmin") = 0.0f, py::arg("fmax") = 0.0f)
      .def("set_visco_Qs_freq", &Medium::set_visco_Qs_freq)
      .def("cal_gmb_coeffs",
           [](Medium& md, float fr, float fmin, float fmax) {
             md.cal_gmb_coeffs(fr, fmin, fmax);
           })
      .def("component_names", &Medium::component_names)
      .def("has_component", &Medium::has_component)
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
      .def("rho_to_slow", &Medium::rho_to_slow)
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
      .def_readonly("max_nt", &Source::max_nt)
      .def_readonly("force_actived", &Source::force_actived)
      .def_readonly("moment_actived", &Source::moment_actived)
      .def_readonly("evtnm", &Source::evtnm)
      .def_readonly("it_begin", &Source::it_begin)
      .def_readonly("it_end", &Source::it_end)
      .def_readonly("si", &Source::si)
      .def_readonly("sk", &Source::sk)
      .def_readonly("ext_num", &Source::ext_num);

  m.def("build_source", &build_source_py, py::arg("grid"),
        py::arg("source_dict"), py::arg("t0"), py::arg("dt"),
        py::arg("rk_rhs_time") = std::array<float, 4>{0.0f, 0.5f, 0.5f, 1.0f});

  m.def("run_simulation",
        [](Grid& g, Medium& m_, Source& s, const py::dict& params) {
          SimulationParams p = parse_params(params);
          FdScheme fd;
          SimResult res = run_simulation(g, m_, s, p, fd);
          return result_to_dict(res);
        },
        py::arg("grid"), py::arg("medium"), py::arg("source"),
        py::arg("params"));
}
