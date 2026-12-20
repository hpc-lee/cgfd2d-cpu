import os
import tempfile
import unittest

import numpy as np

import cgfd2d_cpu as cpu
from cgfd2d import media_io


class TestGridMedium(unittest.TestCase):
    def test_cartesian_grid_and_metric(self):
        gd = cpu.Grid(11, 7)
        gd.generate_cartesian(10.0, 10.0, 0.0, -60.0)
        gd.set_minmax()
        self.assertAlmostEqual(float(gd.xmin), -30.0, places=5)
        self.assertAlmostEqual(float(gd.xmax), 130.0, places=5)
        self.assertAlmostEqual(float(gd.zmin), -90.0, places=5)
        self.assertAlmostEqual(float(gd.zmax), 30.0, places=5)
        gd.calc_metric()
        x = gd.export_coord_x()
        z = gd.export_coord_z()
        np.testing.assert_array_equal(
            x[0], np.arange(11, dtype=np.float32) * np.float32(10.0)
        )
        np.testing.assert_array_equal(
            z[:, 0],
            np.float32(-60.0) + np.arange(7, dtype=np.float32) * 10.0,
        )
        jac = gd.export_metric_jac()
        xix = gd.export_metric_xi_x()
        xiz = gd.export_metric_xi_z()
        ztx = gd.export_metric_zeta_x()
        ztz = gd.export_metric_zeta_z()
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
        gd = cpu.Grid(ni, nk)
        gd.import_coords(x, z)
        gd.set_minmax()
        np.testing.assert_array_equal(gd.export_coord_x(), x)
        np.testing.assert_array_equal(gd.export_coord_z(), z)
        self.assertAlmostEqual(float(gd.xmin), -30.0, places=5)
        self.assertAlmostEqual(float(gd.xmax), 70.0, places=5)

    def test_code_medium_and_dtmax(self):
        gd = cpu.Grid(51, 31)
        gd.generate_cartesian(10.0, 10.0, 0.0, -300.0)
        gd.set_minmax()
        gd.calc_metric()
        md = cpu.Medium(gd)
        md.set_code_el_iso()
        rho = md.export_rho()
        lam = md.export_lambda()
        mu = md.export_mu()
        np.testing.assert_array_equal(rho, np.full_like(rho, 1500.0))
        np.testing.assert_array_equal(mu, np.full_like(mu, 6.0e9))
        np.testing.assert_allclose(lam, 1.5e9, rtol=1e-6)
        est = md.estimate_dtmax(gd, float(np.float32(1.3)))
        self.assertAlmostEqual(float(est["dtmax"]), 0.003064, places=6)
        self.assertEqual(int(est["i"]), 3)
        self.assertEqual(int(est["k"]), 3)

    def test_layer_medium_uniform_matches_code(self):
        content = """elastic_isotropic
1
2
-100 0 1500 0 1 3000 0 1 2000 0 1
 500 0 1500 0 1 3000 0 1 2000 0 1
"""
        gd = cpu.Grid(21, 11)
        gd.generate_cartesian(10.0, 10.0, 0.0, -100.0)
        gd.set_minmax()
        with tempfile.TemporaryDirectory() as td:
            path = os.path.join(td, "m.md2lay")
            with open(path, "w") as f:
                f.write(content)
            lm = media_io.parse_layer_file(path)
            md = cpu.Medium(gd)
            md.set_layer_el_iso(gd, lm)
        md_code = cpu.Medium(gd)
        md_code.set_code_el_iso()
        np.testing.assert_array_equal(md.export_rho(), md_code.export_rho())
        np.testing.assert_array_equal(md.export_lambda(),
                                      md_code.export_lambda())
        np.testing.assert_array_equal(md.export_mu(), md_code.export_mu())

    def test_grid_medium_uniform_matches_code(self):
        lines = ["elastic_isotropic", "1", "1", "101 -30 10"]
        for _ in range(101):
            lines.append("0 1500 3000 2000")
        content = "\n".join(lines) + "\n"
        gd = cpu.Grid(21, 11)
        gd.generate_cartesian(10.0, 10.0, 0.0, -100.0)
        gd.set_minmax()
        with tempfile.TemporaryDirectory() as td:
            path = os.path.join(td, "m.md2grd")
            with open(path, "w") as f:
                f.write(content)
            gm = media_io.parse_grid_file(path, float(gd.xmin),
                                          float(gd.xmax))
            md = cpu.Medium(gd)
            md.set_grid_el_iso(gd, gm)
        md_code = cpu.Medium(gd)
        md_code.set_code_el_iso()
        np.testing.assert_array_equal(md.export_rho(), md_code.export_rho())
        np.testing.assert_array_equal(md.export_lambda(),
                                      md_code.export_lambda())
        np.testing.assert_array_equal(md.export_mu(), md_code.export_mu())

    def test_imported_medium(self):
        gd = cpu.Grid(11, 7)
        gd.generate_cartesian(10.0, 10.0, 0.0, -60.0)
        gd.set_minmax()
        rho = np.full((7, 11), 1800.0, dtype=np.float32)
        lam = np.full((7, 11), 2.0e9, dtype=np.float32)
        mu = np.full((7, 11), 7.0e9, dtype=np.float32)
        md = cpu.Medium(gd)
        md.import_el_iso(gd, rho, lam, mu)
        np.testing.assert_array_equal(md.export_rho(), rho)
        np.testing.assert_array_equal(md.export_lambda(), lam)
        np.testing.assert_array_equal(md.export_mu(), mu)


if __name__ == "__main__":
    unittest.main()
