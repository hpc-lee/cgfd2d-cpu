import json
import os
import shutil
import tempfile
import unittest

os.environ.setdefault("MPLBACKEND", "Agg")
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
import numpy as np

from cgfd2d import config, solver
from cgfd2d.solver.strain import compute_strain_traces
from cgfd2d.io import sac
from cgfd2d.post import (
    draw_grid_coord,
    draw_media,
    draw_metric,
    draw_snap,
    draw_seismo_line,
    draw_seismo_recv,
    gather_coord,
    gather_media,
    gather_metric,
    gather_snap,
)


def _make_post_case(td):
    source_path = os.path.join(td, "source.json")
    source = {
        "event": "evt_post",
        "coordinate_type": "physical",
        "depth_positive_down": False,
        "mechanism": "moment",
        "stf": {"type": "analytic", "length": 0.04},
        "sources": [{
            "x": 250.0,
            "z": -150.0,
            "tstart": 0.0,
            "wavelet": {
                "type": "ricker_deriv",
                "coefficients": [20.0, 0.01],
            },
            "moment": {"xx": 1e8, "zz": 1e8, "xz": 0.0},
        }],
    }
    with open(source_path, "w", encoding="utf-8") as f:
        json.dump(source, f)
    station_path = os.path.join(td, "station.list")
    with open(station_path, "w") as f:
        f.write(
            "2\n"
            "sta1 1 1 250.000 10.000\n"
            "sta2 1 1 150.000 20.000\n"
        )
    raw = {
        "grid": {
            "shape": [51, 31],
            "type": "cartesian",
            "origin": [0.0, -300.0],
            "spacing": [10.0, 10.0],
        },
        "metric": {"type": "calculate"},
        "time": {"dt": 0.001, "steps": 21, "check_stability": True},
        "boundaries": {
            "x_left": {"type": "cfspml", "number_of_layers": 5,
                       "alpha_max": 3.14, "beta_max": 2.0, "ref_vel": 3000.0},
            "x_right": {"type": "cfspml", "number_of_layers": 5,
                        "alpha_max": 3.14, "beta_max": 2.0, "ref_vel": 3000.0},
            "z_bottom": {"type": "cfspml", "number_of_layers": 5,
                         "alpha_max": 3.14, "beta_max": 2.0, "ref_vel": 3000.0},
            "z_top": {"type": "free"},
        },
        "medium": {"type": "elastic_iso", "input": "code"},
        "source": {"file": source_path},
        "stations": {"file": station_path},
        "receiver_lines": [
            {"name": "line_x", "start": [5, 15],
             "increment": [10, 0], "count": 4}
        ],
        "snapshots": [
            {"name": "snap_vel", "start": [0, 0], "count": [51, 31],
             "increment": [1, 1], "time_start": 0, "time_increment": 10,
             "save_velocity": True, "save_stress": False,
             "save_strain": False}
        ],
        "output": {
            "directory": td,
            "grid_directory": td,
            "medium_directory": td,
            "export_grid": True,
            "export_metric": True,
            "export_medium": True,
        },
    }
    cfg_path = os.path.join(td, "config.json")
    with open(cfg_path, "w") as f:
        json.dump(raw, f)
    solver.run_simulation_from_file(cfg_path)
    return cfg_path


class TestPostProcessing(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.td = tempfile.mkdtemp(prefix="cgfd2d_post_test_")
        cls.cfg_path = _make_post_case(cls.td)

    @classmethod
    def tearDownClass(cls):
        shutil.rmtree(cls.td, ignore_errors=True)
        plt.close("all")

    def test_gather_netcdf(self):
        subs, subc, subt = (1, 1), (-1, -1), (1, 1)
        x, z = gather_coord(self.td, subs, subc, subt)
        self.assertEqual(x.shape, (31, 51))
        self.assertEqual(z.shape, (31, 51))
        self.assertAlmostEqual(float(x[0, 0]), 0.0, places=4)
        self.assertAlmostEqual(float(z[0, 0]), -300.0, places=4)
        self.assertAlmostEqual(float(z[-1, 0]), 0.0, places=4)
        rho = gather_media(self.td, "rho", subs, subc, subt)
        self.assertTrue(np.all(rho == np.float32(1500.0)))
        jac = gather_metric(self.td, "jac", subs, subc, subt)
        self.assertGreater(float(jac[0, 0]), 0.0)
        v, t = gather_snap(
            self.cfg_path, self.td, 2, "Vx", subs, subc, subt, snap_id=1
        )
        self.assertEqual(v.shape, (31, 51))
        self.assertTrue(np.all(np.isfinite(v)))
        self.assertAlmostEqual(t, 0.011, places=5)

    def test_strain_conversion_is_float32(self):
        data = np.arange(15, dtype=np.float32).reshape(5, 3)
        Exx, Ezz, Exz = compute_strain_traces(data, 1.5e9, 6.0e9)
        for arr in (Exx, Ezz, Exz):
            self.assertEqual(arr.dtype, np.float32)

    def test_sac_reader(self):
        fn = os.path.join(self.td, "evt_post.sta1.Vx.sac")
        tr = sac.read_sac(fn)
        self.assertEqual(tr.data.shape, (21,))
        self.assertAlmostEqual(tr.delta, 0.001, places=7)
        self.assertAlmostEqual(tr.get("STLA"), 250.0, places=4)
        self.assertAlmostEqual(tr.get("STEL"), -10.0, places=4)
        self.assertEqual(int(tr.get("NPTS")), 21)
        self.assertEqual(tr.t.shape, (21,))
        self.assertAlmostEqual(float(tr.t[-1]), 0.02, places=6)

    def test_draw_grid_media_metric(self):
        fig, ax = draw_grid_coord(
            self.td, flag_print=1,
            output_path=os.path.join(self.td, "grid.png"),
        )
        self.assertTrue(os.path.getsize(os.path.join(self.td, "grid.png")) > 0)
        plt.close(fig)

        for var in ("Vp", "Vs", "rho", "mu"):
            fig, ax = draw_media(
                self.td, varnm=var, flag_print=1,
                output_path=os.path.join(self.td, f"media_{var}.png"),
            )
            self.assertTrue(os.path.getsize(
                os.path.join(self.td, f"media_{var}.png")) > 0)
            plt.close(fig)

        for var in ("jac", "xi_x", "zeta_z"):
            fig, ax = draw_metric(
                self.td, varnm=var, flag_print=1,
                output_path=os.path.join(self.td, f"metric_{var}.png"),
            )
            self.assertTrue(os.path.getsize(
                os.path.join(self.td, f"metric_{var}.png")) > 0)
            plt.close(fig)

    def test_draw_snap(self):
        fig, ax, frames = draw_snap(
            self.cfg_path, self.td, id=1, varnm="Vx", ns=1, ne=3, nt=1,
            subs=(1, 1), subc=(-1, -1), subt=(1, 1), flag_km=0,
            flag_print=1, savegif=1, save_dir=self.td,
        )
        self.assertEqual(len(frames), 3)
        self.assertTrue(
            os.path.getsize(os.path.join(self.td, "Vx.gif")) > 0
        )
        self.assertTrue(
            os.path.exists(os.path.join(self.td, "Vx_ndim_00001.png"))
        )
        plt.close(fig)

    def test_draw_seismo_recv_and_line(self):
        figs, data, t = draw_seismo_recv(
            self.cfg_path, self.td, varnm="Vx", startid=1, endid=2,
            flag_print=1, out_dir=self.td,
        )
        self.assertEqual(len(figs), 2)
        self.assertEqual(data.shape[1], 2)
        self.assertEqual(t.shape[1], 2)
        self.assertTrue(os.path.exists(
            os.path.join(self.td, "Vx_rec_no1.png")))
        self.assertTrue(os.path.exists(
            os.path.join(self.td, "seismodata1.mat")))
        self.assertTrue(os.path.exists(
            os.path.join(self.td, "seismot1.mat")))
        for fig in figs:
            plt.close(fig)

        fig, ax, ldata, lt = draw_seismo_line(
            self.cfg_path, self.td, lineid=1, recid=1, varnm="Vx",
            flag_print=1, out_dir=self.td,
        )
        self.assertEqual(ldata.shape[0], 4)
        self.assertEqual(lt.shape[0], 4)
        self.assertTrue(os.path.exists(
            os.path.join(self.td, "Vx_line_no1.png")))
        plt.close(fig)


if __name__ == "__main__":
    unittest.main()
