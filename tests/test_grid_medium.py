import json
import os
import tempfile
import unittest
import warnings

import numpy as np
import torch

from cgfd2d import _core
from cgfd2d import config, solver
from cgfd2d import fd as fd_mod
from cgfd2d import grid as grid_mod
from cgfd2d.solver.inputs import SolverInputs
from cgfd2d.io import media as media_io
from cgfd2d import prepare_medium as prepare_mod
from cgfd2d.config.schema import MEDIUM_KINDS, VISCO_KINDS
from cgfd2d.solver.setup import medium_component_names


def make_inputs(gd):
    if not gd.has_metric():
        grid_mod.calc_metric(gd)
    return SolverInputs.from_grid_and_fd(gd, fd_mod.build_fd_tables())


def build_medium(gd, **overrides):
    params = {
        "kind": 2,
        "visco_kind": 0,
        "nmaxwell": 0,
        "Qs_freq": 0.0,
        "refer_freq": 0.0,
        "min_freq": 0.0,
        "max_freq": 0.0,
        "input": "code",
        "equivalent_method": "loc",
    }
    params.update(overrides)
    return _core.build_medium(make_inputs(gd), params)


class TestGridMedium(unittest.TestCase):
    def test_cartesian_grid_and_metric(self):
        gd = grid_mod.generate_cartesian(11, 7, 10.0, 10.0, 0.0, -60.0)
        self.assertAlmostEqual(float(gd.xmin), -30.0, places=5)
        self.assertAlmostEqual(float(gd.xmax), 130.0, places=5)
        self.assertAlmostEqual(float(gd.zmin), -90.0, places=5)
        self.assertAlmostEqual(float(gd.zmax), 30.0, places=5)
        grid_mod.calc_metric(gd)
        x = grid_mod.export_coord_x(gd)
        z = grid_mod.export_coord_z(gd)
        np.testing.assert_array_equal(
            x[0], np.arange(11, dtype=np.float32) * np.float32(10.0)
        )
        np.testing.assert_array_equal(
            z[:, 0],
            np.float32(-60.0) + np.arange(7, dtype=np.float32) * 10.0,
        )
        metric = grid_mod.export_metric(gd)
        jac = metric["jac"]
        xix = metric["xi_x"]
        xiz = metric["xi_z"]
        ztx = metric["zeta_x"]
        ztz = metric["zeta_z"]
        # DRP centered stencil derivative of a linear function is ~1.00004
        np.testing.assert_allclose(jac, 100.008, rtol=1e-4)
        np.testing.assert_allclose(xix, 0.100004, rtol=1e-4)
        np.testing.assert_allclose(xiz, 0.0, atol=1e-7)
        np.testing.assert_allclose(ztx, 0.0, atol=1e-7)
        np.testing.assert_allclose(ztz, 0.100004, rtol=1e-4)

    def test_import_coords_symmetry(self):
        ni, nk = 5, 4
        x = np.tile(
            (np.arange(ni, dtype=np.float32) * np.float32(10.0)), (nk, 1)
        )
        z = np.tile(
            (-100.0 + np.arange(nk, dtype=np.float32) * 10.0)[:, None],
            (1, ni),
        )
        gd = grid_mod.import_coords(ni, nk, x, z)
        np.testing.assert_array_equal(grid_mod.export_coord_x(gd), x)
        np.testing.assert_array_equal(grid_mod.export_coord_z(gd), z)
        self.assertAlmostEqual(float(gd.xmin), -30.0, places=5)
        self.assertAlmostEqual(float(gd.xmax), 70.0, places=5)

    def test_code_medium_and_dtmax(self):
        gd = grid_mod.generate_cartesian(51, 31, 10.0, 10.0, 0.0, -300.0)
        grid_mod.calc_metric(gd)
        md = build_medium(gd)
        exported = md.export()
        rho = exported["rho"]
        lam = exported["lambda"]
        mu = exported["mu"]
        np.testing.assert_array_equal(rho, np.full_like(rho, 1500.0))
        np.testing.assert_array_equal(mu, np.full_like(mu, 6.0e9))
        np.testing.assert_allclose(lam, 1.5e9, rtol=1e-6)
        est = md.estimate_dtmax(make_inputs(gd), float(np.float32(1.3)))
        self.assertAlmostEqual(float(est["dtmax"]), 0.003064, places=6)
        self.assertEqual(int(est["i"]), 3)
        self.assertEqual(int(est["k"]), 3)

    def test_converted_layer_medium_uniform_matches_code(self):
        content = """elastic_isotropic
1
2
-100 0 1500 0 1 3000 0 1 2000 0 1
 500 0 1500 0 1 3000 0 1 2000 0 1
"""
        gd = grid_mod.generate_cartesian(21, 11, 10.0, 10.0, 0.0, -100.0)
        with tempfile.TemporaryDirectory() as td:
            layer_path = os.path.join(td, "m.md2lay")
            grid_path = os.path.join(td, "m.md2grd")
            with open(layer_path, "w") as f:
                f.write(content)
            prepare_mod.convert_layer_file(layer_path, grid_path)
            gm = media_io.parse_grid_file(grid_path, float(gd.xmin),
                                          float(gd.xmax))
            md = build_medium(gd, input="grid", grid_model=gm)
        md_code = build_medium(gd)
        e1, e2 = md.export(), md_code.export()
        for name in ("rho", "lambda", "mu"):
            np.testing.assert_array_equal(e1[name], e2[name])

    def test_grid_medium_uniform_matches_code(self):
        lines = ["elastic_isotropic", "1", "1", "101 -30 10"]
        for _ in range(101):
            lines.append("0 1500 3000 2000")
        content = "\n".join(lines) + "\n"
        gd = grid_mod.generate_cartesian(21, 11, 10.0, 10.0, 0.0, -100.0)
        with tempfile.TemporaryDirectory() as td:
            path = os.path.join(td, "m.md2grd")
            with open(path, "w") as f:
                f.write(content)
            gm = media_io.parse_grid_file(path, float(gd.xmin),
                                          float(gd.xmax))
            md = build_medium(gd, input="grid", grid_model=gm)
        md_code = build_medium(gd)
        e1, e2 = md.export(), md_code.export()
        for name in ("rho", "lambda", "mu"):
            np.testing.assert_array_equal(e1[name], e2[name])

    def test_imported_medium(self):
        gd = grid_mod.generate_cartesian(11, 7, 10.0, 10.0, 0.0, -60.0)
        rho = np.full((7, 11), 1800.0, dtype=np.float32)
        lam = np.full((7, 11), 2.0e9, dtype=np.float32)
        mu = np.full((7, 11), 7.0e9, dtype=np.float32)
        md = build_medium(
            gd, input="import",
            components={"rho": rho, "lambda": lam, "mu": mu},
        )
        exported = md.export()
        np.testing.assert_array_equal(exported["rho"], rho)
        np.testing.assert_array_equal(exported["lambda"], lam)
        np.testing.assert_array_equal(exported["mu"], mu)

    def test_medium_component_names_match_cpp_export_table(self):
        gd = grid_mod.generate_cartesian(11, 7, 10.0, 10.0, 0.0, -60.0)
        cases = [
            ("acoustic_iso", 0, 0),
            ("elastic_iso", 0, 0),
            ("elastic_vti", 0, 0),
            ("elastic_aniso", 0, 0),
            ("viscoelastic_iso", VISCO_KINDS["graves"], 0),
            ("viscoelastic_iso", VISCO_KINDS["gmb"], 1),
            ("viscoelastic_iso", VISCO_KINDS["gmb"], 2),
            ("viscoelastic_iso", VISCO_KINDS["gmb"], 4),
        ]
        for type_name, visco_kind, nmaxwell in cases:
            with self.subTest(type=type_name, visco_kind=visco_kind,
                              nmaxwell=nmaxwell):
                kind = MEDIUM_KINDS[type_name]
                expected = medium_component_names(
                    kind, visco_kind, nmaxwell
                )
                overrides = {"kind": kind, "visco_kind": visco_kind,
                             "nmaxwell": nmaxwell}
                if type_name == "viscoelastic_iso":
                    overrides["Qs_freq"] = 1.0
                    if visco_kind == VISCO_KINDS["gmb"]:
                        overrides.update(
                            refer_freq=5.0, min_freq=1.0, max_freq=15.0
                        )
                md = build_medium(gd, **overrides)
                self.assertEqual(list(md.export().keys()), expected)

    def _write_two_layer_acoustic_grid(self, path):
        lines = ["acoustic_isotropic", "2", "2 2", "17 -30 10"]
        rows = [
            (50.0, 1500.0, 3000.0),
            (-5.0, 1500.0, 3000.0),
            (-5.0, 2000.0, 3500.0),
            (-100.0, 2000.0, 3500.0),
        ]
        for elev, rho, vp in rows:
            for _ in range(17):
                lines.append(f"{elev} {rho} {vp}")
        with open(path, "w") as f:
            f.write("\n".join(lines) + "\n")

    def test_har_ari_acoustic_equivalent_media(self):
        gd = grid_mod.generate_cartesian(11, 7, 10.0, 10.0, 0.0, -30.0)
        with tempfile.TemporaryDirectory() as td:
            path = os.path.join(td, "m.md2grd")
            self._write_two_layer_acoustic_grid(path)
            gm = media_io.parse_grid_file(path, float(gd.xmin),
                                          float(gd.xmax))
            loc = build_medium(
                gd, kind=1, input="grid", grid_model=gm,
                equivalent_method="loc",
            ).export()
            har = build_medium(
                gd, kind=1, input="grid", grid_model=gm,
                equivalent_method="har",
            ).export()
            ari = build_medium(
                gd, kind=1, input="grid", grid_model=gm,
                equivalent_method="ari",
            ).export()
        torch.testing.assert_close(har["rho"], ari["rho"])
        self.assertTrue(bool((har["kappa"] <= ari["kappa"]).all()))
        self.assertTrue(bool((har["kappa"] < ari["kappa"]).any()))
        self.assertTrue(bool((ari["kappa"] != loc["kappa"]).any()))

    def test_har_warns_for_single_layer_grid(self):
        with tempfile.TemporaryDirectory() as td:
            grid_path = os.path.join(td, "single.md2grd")
            lines = ["acoustic_isotropic", "1", "1", "17 -30 10"]
            for _ in range(17):
                lines.append("0 1500 3000")
            with open(grid_path, "w") as f:
                f.write("\n".join(lines) + "\n")
            src_path = os.path.join(td, "source.json")
            with open(src_path, "w") as f:
                json.dump({
                    "event": "evt_har",
                    "coordinate_type": "physical",
                    "depth_from_surface": False,
                    "mechanism": "moment",
                    "stf": {"type": "analytic", "length": 0.1},
                    "sources": [{
                        "x": 50.0, "z": -10.0, "tstart": 0.0,
                        "wavelet": {
                            "type": "ricker", "coefficients": [5.0, 0.08]
                        },
                        "moment": {"xx": 1e8, "zz": 1e8, "xz": 0.0},
                    }],
                }, f)
            out_dir = os.path.join(td, "out")
            raw = {
                "grid": {"shape": [11, 7], "type": "cartesian",
                         "origin": [0.0, -30.0], "spacing": [10.0, 10.0]},
                "metric": {"type": "calculate"},
                "time": {"dt": 0.002, "steps": 1, "check_stability": False},
                "boundaries": {s: {"type": "none"} for s in
                               ("x_left", "x_right", "z_bottom", "z_top")},
                "medium": {"type": "acoustic_iso", "input": "grid",
                           "grid_file": grid_path,
                           "equivalent_method": "har"},
                "source": {"file": src_path},
                "snapshots": [],
                "receiver_lines": [],
                "output": {"directory": out_dir, "export_grid": False,
                           "export_metric": False, "export_medium": False},
            }
            cfg = config.parse_config(raw)
            with warnings.catch_warnings(record=True) as caught:
                warnings.simplefilter("always")
                solver.run_simulation(cfg)
        messages = [str(w.message) for w in caught]
        self.assertTrue(any("no averaging" in m for m in messages))

    def test_medium_kind_components(self):
        gd = grid_mod.generate_cartesian(11, 7, 10.0, 10.0, 0.0, -60.0)
        # kind: 1 acoustic, 2 elastic iso, 3 vti, 4 aniso, 5 visco
        md_ac = build_medium(gd, kind=1)
        ac = md_ac.export()
        self.assertEqual(list(ac.keys()), ["rho", "kappa"])
        self.assertEqual(ac["kappa"].shape, (7, 11))
        md_vti = build_medium(gd, kind=3)
        vti = md_vti.export()
        for name in ("rho", "c11", "c13", "c33", "c55"):
            self.assertIn(name, vti)
        md_ani = build_medium(gd, kind=4)
        ani = md_ani.export()
        self.assertTrue(bool((ani["c15"] == 0.0).all()))
        md_gmb = build_medium(
            gd, kind=5, visco_kind=2, nmaxwell=2,
            refer_freq=5.0, min_freq=1.0, max_freq=15.0,
        )
        gmb = md_gmb.export()
        for name in ("rho", "lambda", "mu", "Qp", "Qs",
                     "Ylam1", "Ymu1", "Ylam2", "Ymu2"):
            self.assertIn(name, gmb)
        ylam1 = gmb["Ylam1"]
        self.assertEqual(ylam1.shape, (7, 11))
        self.assertTrue(bool(torch.isfinite(ylam1).all()))


if __name__ == "__main__":
    unittest.main()
