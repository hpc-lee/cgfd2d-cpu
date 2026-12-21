#include "converters.hpp"

namespace cgfd2d {
namespace bindings {

std::vector<float> array_to_vec(const py::handle& obj, const char* name) {
  py::array_t<float, py::array::c_style | py::array::forcecast> arr =
      py::array_t<float, py::array::c_style | py::array::forcecast>::ensure(
          obj);
  if (!arr) {
    throw std::runtime_error(std::string("Failed to convert array: ") + name);
  }
  const float* ptr = arr.data();
  size_t n = static_cast<size_t>(arr.size());
  return std::vector<float>(ptr, ptr + n);
}

void check_2d_array(const py::array_t<float, py::array::c_style |
                                           py::array::forcecast>& arr,
                    int rows, int cols, const char* name) {
  if (arr.ndim() != 2 || arr.shape(0) != rows || arr.shape(1) != cols) {
    throw std::runtime_error(std::string("Expected array ") + name +
                             " with shape (" + std::to_string(rows) + ", " +
                             std::to_string(cols) + ")");
  }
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
      if (py::isinstance<py::array>(item.second)) {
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
    if (py::isinstance<py::array>(item.second)) {
      gm.fields[key] = array_to_vec(item.second, key.c_str());
    }
  }
  return gm;
}

ParsedSource parse_source(const py::dict& d) {
  ParsedSource ps;
  ps.in_num_source = d["in_num_source"].cast<int>();
  ps.stf_given = d["stf_given"].cast<int>();
  ps.stf_length = d["stf_length"].cast<float>();
  ps.stf_dt = d["stf_dt"].cast<float>();
  ps.stf_nt = d["stf_nt"].cast<int>();
  ps.cmp_type = d["cmp_type"].cast<int>();
  ps.is_coord = d["is_coord"].cast<int>();
  ps.is_depth = d["is_depth"].cast<int>();

  py::list src_list = d["sources"].cast<py::list>();
  ps.sources.resize(ps.in_num_source);
  for (int i = 0; i < ps.in_num_source; i++) {
    py::dict sd = src_list[i].cast<py::dict>();
    SourceRecord& rec = ps.sources[i];
    rec.x = sd["x"].cast<float>();
    rec.z = sd["z"].cast<float>();
    rec.tstart = sd["tstart"].cast<float>();
    if (ps.stf_given == 0) {
      rec.wavelet_name = sd["wavelet_name"].cast<std::string>();
      py::list coefs = sd["coefs"].cast<py::list>();
      for (int j = 0; j < 10 && j < static_cast<int>(coefs.size()); j++) {
        rec.coefs[j] = coefs[j].cast<float>();
      }
      rec.fx = sd["fx"].cast<float>();
      rec.fz = sd["fz"].cast<float>();
      rec.mxx = sd["mxx"].cast<float>();
      rec.mzz = sd["mzz"].cast<float>();
      rec.mxz = sd["mxz"].cast<float>();
    } else {
      rec.f1 = array_to_vec(sd["f1"], "src.f1");
      rec.f3 = array_to_vec(sd["f3"], "src.f3");
      rec.m11 = array_to_vec(sd["m11"], "src.m11");
      rec.m33 = array_to_vec(sd["m33"], "src.m33");
      rec.m13 = array_to_vec(sd["m13"], "src.m13");
    }
  }
  return ps;
}

Source build_source_py(Grid& gd, const py::dict& source_dict, float t0,
                       float dt, const std::array<float, 4>& rk_rhs_time) {
  ParsedSource ps = parse_source(source_dict);
  return build_source(gd, ps, t0, dt, rk_rhs_time, 3);
}

std::vector<StationInput> parse_station_inputs(const py::list& stations) {
  std::vector<StationInput> inputs;
  inputs.reserve(stations.size());
  for (size_t i = 0; i < stations.size(); i++) {
    py::dict sd = stations[i].cast<py::dict>();
    StationInput st;
    st.name = sd["name"].cast<std::string>();
    st.is_coord = sd["is_coord"].cast<int>();
    st.is_depth = sd["is_depth"].cast<int>();
    st.x = sd["x"].cast<float>();
    st.z = sd["z"].cast<float>();
    inputs.push_back(std::move(st));
  }
  return inputs;
}

SimulationParams parse_params(const py::dict& d) {
  SimulationParams p;
  p.dt = d["dt"].cast<float>();
  p.steps = d["steps"].cast<int>();
  p.t0 = d["t0"].cast<float>();
  p.chunk_steps =
      d.contains("chunk_steps") ? d["chunk_steps"].cast<int>() : 10;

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
  out["times"] = vec_to_array<float>(chunk.times, {nsteps});
  out["receivers"] = vec_to_array<float>(
      chunk.receivers,
      {static_cast<py::ssize_t>(sim.receivers().size()), ncmp, nsteps});

  py::list line_list;
  for (size_t ln = 0; ln < chunk.lines.size(); ln++) {
    line_list.append(vec_to_array<float>(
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
    d["times"] = vec_to_array<float>(sc.times, {nframes});
    std::vector<py::ssize_t> shape = {
        nframes, static_cast<py::ssize_t>(info.nk),
        static_cast<py::ssize_t>(info.ni)};
    if (info.out_vel == 1) {
      d["Vx"] = vec_to_array<float>(sc.Vx, shape);
      d["Vz"] = vec_to_array<float>(sc.Vz, shape);
    }
    if (info.out_stress == 1) {
      if (info.is_acoustic) {
        d["Tii"] = vec_to_array<float>(sc.Tii, shape);
      } else {
        d["Txx"] = vec_to_array<float>(sc.Txx, shape);
        d["Tzz"] = vec_to_array<float>(sc.Tzz, shape);
        d["Txz"] = vec_to_array<float>(sc.Txz, shape);
      }
    }
    if (info.out_strain == 1 && !info.is_acoustic) {
      d["Exx"] = vec_to_array<float>(sc.Exx, shape);
      d["Ezz"] = vec_to_array<float>(sc.Ezz, shape);
      d["Exz"] = vec_to_array<float>(sc.Exz, shape);
    }
    snap_list.append(d);
  }
  out["snapshots"] = snap_list;
  return out;
}

} // namespace bindings
} // namespace cgfd2d
