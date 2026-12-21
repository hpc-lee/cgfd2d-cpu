#include "converters.hpp"

namespace cgfd2d {
namespace bindings {

std::vector<float> array_to_vec(const py::handle& obj, const char* name) {
  return tensor_to_vec(obj, name);
}

void check_2d_array(const py::handle& arr, int rows, int cols,
                    const char* name) {
  TensorView view(arr, name);
  check_2d_tensor(view, rows, cols, name);
}

LayerModel parse_layer_model(const py::dict& d) {
  LayerModel lm;
  lm.media_type_code = d.contains("media_type_code")
                           ? d["media_type_code"].cast<int>()
                           : -1;
  lm.NI = d["NI"].cast<int>();
  py::list ifaces = d["interfaces"].cast<py::list>();
  lm.interfaces.resize(lm.NI);
  for (int i = 0; i < lm.NI; i++) {
    py::dict itf = ifaces[i].cast<py::dict>();
    LayerInterface& li = lm.interfaces[i];
    li.npoint = itf["npoint"].cast<int>();
    li.xloc = array_to_vec(itf["xloc"], "layer.xloc");
    li.elevation = array_to_vec(itf["elevation"], "layer.elevation");
    for (auto item : itf) {
      std::string key = py::str(item.first);
      if (key == "npoint" || key == "xloc" || key == "elevation") continue;
      if (is_tensor_like(item.second)) {
        li.fields[key] = array_to_vec(item.second, key.c_str());
      }
    }
  }
  return lm;
}

GridModel parse_grid_model(const py::dict& d) {
  GridModel gm;
  gm.media_type_code = d.contains("media_type_code")
                           ? d["media_type_code"].cast<int>()
                           : -1;
  gm.NL = d["NL"].cast<int>();
  gm.NGz = d["NGz"].cast<std::vector<int>>();
  gm.NI = d["NI"].cast<int>();
  gm.NX = d["NX"].cast<int>();
  gm.MINX = d["MINX"].cast<float>();
  gm.DX = d["DX"].cast<float>();
  for (auto item : d) {
    std::string key = py::str(item.first);
    if (key == "media_type_code" || key == "media_type" || key == "NL" ||
        key == "NGz" || key == "NI" || key == "NX" || key == "MINX" ||
        key == "DX") {
      continue;
    }
    if (is_tensor_like(item.second)) {
      gm.fields[key] = array_to_vec(item.second, key.c_str());
    }
  }
  return gm;
}

Medium build_medium_py(const Grid& gd, const py::dict& d) {
  const int kind = d["kind"].cast<int>();
  const int visco_kind = d["visco_kind"].cast<int>();
  const int nmaxwell = d["nmaxwell"].cast<int>();
  Medium md(gd, static_cast<MediumKind>(kind),
            static_cast<ViscoKind>(visco_kind), nmaxwell);
  if (kind == 5) {
    md.set_visco_Qs_freq(d["Qs_freq"].cast<float>());
  }
  const std::string input = d["input"].cast<std::string>();
  if (input == "code") {
    md.set_code();
  } else if (input == "import") {
    const py::dict comps = d["components"].cast<py::dict>();
    for (const std::string& name : md.component_names()) {
      if (!comps.contains(py::str(name))) {
        throw std::runtime_error("missing imported medium component: " +
                                 name);
      }
      TensorView view(comps[py::str(name)], name.c_str());
      if (view.ndim() != 2 || view.shape(0) != gd.nk ||
          view.shape(1) != gd.ni) {
        throw std::runtime_error(
            "imported medium component shape mismatch: " + name);
      }
      md.set_component_physical(gd, name, view.data());
    }
  } else if (input == "layer") {
    LayerModel lm = parse_layer_model(d["layer"].cast<py::dict>());
    md.set_layer(gd, lm, d["equivalent_method"].cast<std::string>());
  } else if (input == "grid") {
    GridModel gm = parse_grid_model(d["grid_model"].cast<py::dict>());
    md.set_grid(gd, gm, d["equivalent_method"].cast<std::string>());
  } else {
    throw std::runtime_error("Unsupported medium input: " + input);
  }
  if (kind == 5 && visco_kind == 2) {
    md.cal_gmb_coeffs(d["refer_freq"].cast<float>(),
                      d["min_freq"].cast<float>(),
                      d["max_freq"].cast<float>());
  }
  md.prepare_for_time_stepping();
  return md;
}

Source build_source_py(const py::dict& d) {
  Source s;
  s.total_number = d["total_number"].cast<int>();
  s.max_nt = d["max_nt"].cast<int>();
  s.max_stage = d["max_stage"].cast<int>();
  s.max_ext = d["max_ext"].cast<int>();
  s.force_actived = d["force_actived"].cast<int>();
  s.moment_actived = d["moment_actived"].cast<int>();
  IntTensorView it_begin(d[py::str("it_begin")], "source.it_begin");
  IntTensorView it_end(d[py::str("it_end")], "source.it_end");
  IntTensorView ext_num(d[py::str("ext_num")], "source.ext_num");
  IntTensorView ext_indx(d[py::str("ext_indx")], "source.ext_indx");
  TensorView ext_coef(d[py::str("ext_coef")], "source.ext_coef");
  TensorView Fx(d[py::str("Fx")], "source.Fx");
  TensorView Fz(d[py::str("Fz")], "source.Fz");
  TensorView Mxx(d[py::str("Mxx")], "source.Mxx");
  TensorView Mzz(d[py::str("Mzz")], "source.Mzz");
  TensorView Mxz(d[py::str("Mxz")], "source.Mxz");
  if (it_begin.size() != s.total_number || it_end.size() != s.total_number ||
      ext_num.size() != s.total_number) {
    throw std::runtime_error("source array length mismatch");
  }
  s.it_begin = it_begin.data();
  s.it_end = it_end.data();
  s.ext_num = ext_num.data();
  s.ext_indx = ext_indx.data();
  s.ext_coef = ext_coef.data();
  s.Fx = Fx.data();
  s.Fz = Fz.data();
  s.Mxx = Mxx.data();
  s.Mzz = Mzz.data();
  s.Mxz = Mxz.data();
  return s;
}

namespace {
void load_fd_ops(FdOp* ops, const IntTensorView& indx,
                 const TensorView& coef, const IntTensorView& len) {
  const int* ip = indx.data();
  const float* cp = coef.data();
  const int* lp = len.data();
  for (int i = 0; i < len.size(); i++) {
    ops[i].total_len = lp[i];
    if (lp[i] < 0 || lp[i] > kMaxStencil) {
      throw std::runtime_error("invalid finite-difference stencil length");
    }
    for (int k = 0; k < lp[i]; k++) {
      ops[i].indx[k] = ip[i * kMaxStencil + k];
      ops[i].coef[k] = cp[i * kMaxStencil + k];
    }
  }
}
} // namespace

FdScheme parse_fd_scheme(const py::handle& obj) {
  FdScheme fd;
  py::dict mapping;
  const bool is_dict = py::isinstance<py::dict>(obj);
  if (is_dict) mapping = obj.cast<py::dict>();
  auto get = [&](const char* name) -> py::object {
    if (is_dict) return mapping[py::str(name)];
    return py::getattr(obj, name);
  };
  auto get_int = [&](const char* name) -> int {
    if (is_dict) return mapping[py::str(name)].cast<int>();
    return py::getattr(obj, name).cast<int>();
  };
  TensorView rk_a(get("rk_a"), "fd.rk_a");
  TensorView rk_b(get("rk_b"), "fd.rk_b");
  TensorView rk_time(get("rk_rhs_time"), "fd.rk_rhs_time");
  if (rk_a.size() != 3 || rk_b.size() != 4 || rk_time.size() != 4) {
    throw std::runtime_error("fd RK coefficient size mismatch");
  }
  for (int i = 0; i < 3; i++) fd.rk_a[i] = rk_a.data()[i];
  for (int i = 0; i < 4; i++) fd.rk_b[i] = rk_b.data()[i];
  for (int i = 0; i < 4; i++) fd.rk_rhs_time[i] = rk_time.data()[i];
  fd.num_of_pairs = get_int("num_of_pairs");
  fd.num_rk_stages = get_int("num_rk_stages");
  fd.num_of_fdz_op = get_int("num_of_fdz_op");

  IntTensorView fdx_indx(get("pair_fdx_indx"), "fd.pair_fdx_indx");
  TensorView fdx_coef(get("pair_fdx_coef"), "fd.pair_fdx_coef");
  IntTensorView fdx_len(get("pair_fdx_len"), "fd.pair_fdx_len");
  IntTensorView fdz_indx(get("pair_fdz_indx"), "fd.pair_fdz_indx");
  TensorView fdz_coef(get("pair_fdz_coef"), "fd.pair_fdz_coef");
  IntTensorView fdz_len(get("pair_fdz_len"), "fd.pair_fdz_len");
  if (fdx_indx.size() != NUM_RK_PAIRS * NUM_RK_STAGES * kMaxStencil ||
      fdx_coef.size() != NUM_RK_PAIRS * NUM_RK_STAGES * kMaxStencil ||
      fdx_len.size() != NUM_RK_PAIRS * NUM_RK_STAGES ||
      fdz_indx.size() != NUM_RK_PAIRS * NUM_RK_STAGES * 4 * kMaxStencil ||
      fdz_coef.size() != NUM_RK_PAIRS * NUM_RK_STAGES * 4 * kMaxStencil ||
      fdz_len.size() != NUM_RK_PAIRS * NUM_RK_STAGES * 4) {
    throw std::runtime_error("fd table shape mismatch");
  }
  load_fd_ops(&fd.pair_fdx_op[0][0][0], fdx_indx, fdx_coef, fdx_len);
  load_fd_ops(&fd.pair_fdz_op[0][0][0], fdz_indx, fdz_coef, fdz_len);

  IntTensorView fdc_indx(get("fdc_indx"), "fd.fdc_indx");
  TensorView fdc_coef(get("fdc_coef"), "fd.fdc_coef");
  fd.fdc_len = get_int("fdc_len");
  if (fd.fdc_len != 7 || fdc_indx.size() != 7 || fdc_coef.size() != 7) {
    throw std::runtime_error("fd centered operator shape mismatch");
  }
  for (int i = 0; i < 7; i++) {
    fd.fdc_indx[i] = fdc_indx.data()[i];
    fd.fdc_coef[i] = fdc_coef.data()[i];
  }
  return fd;
}

SimulationParams parse_params(const py::dict& d) {
  SimulationParams p;
  p.dt = d["dt"].cast<float>();
  p.steps = d["steps"].cast<int>();
  p.t0 = d["t0"].cast<float>();
  p.chunk_steps =
      d.contains("chunk_steps") ? d["chunk_steps"].cast<int>() : 10;
  if (d.contains("fd")) {
    p.fd = parse_fd_scheme(d["fd"]);
  }

  py::dict bd = d["boundary"].cast<py::dict>();
  const char* side_names[4] = {"x_left", "x_right", "z_bottom", "z_top"};
  int side_idim[4] = {0, 0, 1, 1};
  int side_iside[4] = {0, 1, 0, 1};
  for (int s = 0; s < 4; s++) {
    py::dict sd = bd[side_names[s]].cast<py::dict>();
    SideBoundaryConfig& c = p.boundary.sides[side_idim[s]][side_iside[s]];
    c.pml = sd["pml"].cast<int>();
    c.ablexp = sd["ablexp"].cast<int>();
    c.free_surf = sd["free_surf"].cast<int>();
    c.num_layers = sd["num_layers"].cast<int>();
    c.alpha_max = sd["alpha_max"].cast<float>();
    c.beta_max = sd["beta_max"].cast<float>();
    c.ref_vel = sd["ref_vel"].cast<float>();
  }

  py::list stations = d["stations"].cast<py::list>();
  p.stations.resize(stations.size());
  for (size_t i = 0; i < stations.size(); i++) {
    py::dict sd = stations[i].cast<py::dict>();
    StationLocation& st = p.stations[i];
    st.name = sd["name"].cast<std::string>();
    st.x = sd["x"].cast<float>();
    st.z = sd["z"].cast<float>();
    st.di = sd["di"].cast<float>();
    st.dk = sd["dk"].cast<float>();
    st.i = sd["i"].cast<int>();
    st.k = sd["k"].cast<int>();
  }

  py::list lines = d["lines"].cast<py::list>();
  p.lines.resize(lines.size());
  for (size_t i = 0; i < lines.size(); i++) {
    py::dict ld = lines[i].cast<py::dict>();
    LineInput& li = p.lines[i];
    li.name = ld["name"].cast<std::string>();
    li.start_i = ld["start_i"].cast<int>();
    li.start_k = ld["start_k"].cast<int>();
    li.inc_i = ld["inc_i"].cast<int>();
    li.inc_k = ld["inc_k"].cast<int>();
    li.count = ld["count"].cast<int>();
  }

  py::list snaps = d["snapshots"].cast<py::list>();
  p.snapshots.resize(snaps.size());
  for (size_t i = 0; i < snaps.size(); i++) {
    py::dict sd = snaps[i].cast<py::dict>();
    SnapshotInput& sn = p.snapshots[i];
    sn.name = sd["name"].cast<std::string>();
    sn.start_i = sd["start_i"].cast<int>();
    sn.start_k = sd["start_k"].cast<int>();
    sn.count_i = sd["count_i"].cast<int>();
    sn.count_k = sd["count_k"].cast<int>();
    sn.inc_i = sd["inc_i"].cast<int>();
    sn.inc_k = sd["inc_k"].cast<int>();
    sn.time_start = sd["time_start"].cast<int>();
    sn.time_incre = sd["time_incre"].cast<int>();
    sn.save_velocity = sd["save_velocity"].cast<int>();
    sn.save_stress = sd["save_stress"].cast<int>();
    sn.save_strain = sd["save_strain"].cast<int>();
  }
  return p;
}

py::dict simulation_metadata_to_dict(const Simulation& sim) {
  py::dict out;
  out["steps"] = sim.steps();
  out["ncmp"] = sim.ncmp();
  out["medium_type"] = sim.medium_type();
  out["visco_type"] = sim.visco_type();
  out["is_acoustic"] = sim.is_acoustic();
  out["cmp_names"] = sim.cmp_names();

  py::list recv_list;
  for (const auto& r : sim.receivers()) {
    py::dict d;
    d["name"] = r.name;
    d["x"] = r.x;
    d["z"] = r.z;
    d["di"] = r.di;
    d["dk"] = r.dk;
    d["i"] = r.i;
    d["k"] = r.k;
    d["lam0"] = r.lam0;
    d["mu0"] = r.mu0;
    recv_list.append(d);
  }
  out["receivers"] = recv_list;

  py::list line_list;
  for (const auto& l : sim.lines()) {
    py::dict d;
    d["name"] = l.name;
    d["seq"] = l.seq;
    d["nr"] = l.nr;
    d["recv_seq"] = l.recv_seq;
    d["recv_x"] = l.recv_x;
    d["recv_z"] = l.recv_z;
    line_list.append(d);
  }
  out["lines"] = line_list;

  py::list snap_list;
  for (const auto& s : sim.snapshots()) {
    py::dict d;
    d["name"] = s.name;
    d["i1"] = s.i1;
    d["k1"] = s.k1;
    d["ni"] = s.ni;
    d["nk"] = s.nk;
    d["di"] = s.di;
    d["dk"] = s.dk;
    d["it1"] = s.it1;
    d["dit"] = s.dit;
    d["i1_to_glob"] = s.i1_to_glob;
    d["k1_to_glob"] = s.k1_to_glob;
    d["out_vel"] = s.out_vel;
    d["out_stress"] = s.out_stress;
    d["out_strain"] = s.out_strain;
    d["is_acoustic"] = s.is_acoustic;
    snap_list.append(d);
  }
  out["snapshots"] = snap_list;
  return out;
}

py::dict simulation_chunk_to_dict(const Simulation& sim,
                                  const SimulationChunk& chunk) {
  py::dict out;
  const py::ssize_t nsteps = static_cast<py::ssize_t>(chunk.nsteps);
  const py::ssize_t ncmp = static_cast<py::ssize_t>(sim.ncmp());
  out["start_step"] = chunk.start_step;
  out["nsteps"] = chunk.nsteps;
  out["times"] = vec_to_tensor(chunk.times, {nsteps});
  out["receivers"] = vec_to_tensor(
      chunk.receivers,
      {static_cast<py::ssize_t>(sim.receivers().size()), ncmp, nsteps});

  py::list line_list;
  for (size_t ln = 0; ln < chunk.lines.size(); ln++) {
    line_list.append(vec_to_tensor(
        chunk.lines[ln],
        {static_cast<py::ssize_t>(sim.lines()[ln].nr), ncmp, nsteps}));
  }
  out["lines"] = line_list;

  py::list snap_list;
  for (const auto& sc : chunk.snapshots) {
    const SnapshotInfo& info = sim.snapshots()[sc.index];
    py::dict d;
    d["index"] = sc.index;
    d["name"] = info.name;
    const py::ssize_t nframes =
        static_cast<py::ssize_t>(sc.times.size());
    d["times"] = vec_to_tensor(sc.times, {nframes});
    std::vector<py::ssize_t> shape = {
        nframes, static_cast<py::ssize_t>(info.nk),
        static_cast<py::ssize_t>(info.ni)};
    if (info.out_vel == 1) {
      d["Vx"] = vec_to_tensor(sc.Vx, shape);
      d["Vz"] = vec_to_tensor(sc.Vz, shape);
    }
    if (info.out_stress == 1) {
      if (info.is_acoustic) {
        d["Tii"] = vec_to_tensor(sc.Tii, shape);
      } else {
        d["Txx"] = vec_to_tensor(sc.Txx, shape);
        d["Tzz"] = vec_to_tensor(sc.Tzz, shape);
        d["Txz"] = vec_to_tensor(sc.Txz, shape);
      }
    }
    if (info.out_strain == 1 && !info.is_acoustic) {
      d["Exx"] = vec_to_tensor(sc.Exx, shape);
      d["Ezz"] = vec_to_tensor(sc.Ezz, shape);
      d["Exz"] = vec_to_tensor(sc.Exz, shape);
    }
    snap_list.append(d);
  }
  out["snapshots"] = snap_list;
  return out;
}

} // namespace bindings
} // namespace cgfd2d
