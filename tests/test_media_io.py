import os
import tempfile
import unittest

import numpy as np

from cgfd2d.io import media as media_io


class TestMediaIO(unittest.TestCase):
    def test_parse_grid_subrange(self):
        # file grid: NI=1, NX=5, MINX=-10, DX=10; domain Xmin=0, Xmax=20
        lines = ["elastic_isotropic", "1", "1", "5 -10 10"]
        for ix in range(5):
            lines.append("0 1500 3000 2000")
        content = "\n".join(lines) + "\n"
        with tempfile.TemporaryDirectory() as td:
            path = os.path.join(td, "m.md2grd")
            with open(path, "w") as f:
                f.write(content)
            gm = media_io.parse_grid_file(path, 0.0, 20.0)
        # ix0=(0-(-10))/10=1, ix1=ceil(20-(-10)/10)=3, nx=3
        self.assertEqual(gm["NX"], 3)
        self.assertEqual(gm["NI"], 1)
        self.assertAlmostEqual(gm["MINX"], 0.0, places=6)
        self.assertEqual(gm["elevation"].shape, (3,))
        # value at x=0 should come from source ix=1 (all uniform)
        self.assertEqual(float(gm["rho"][0]), 1500.0)

    def test_parse_grid_range_beyond_last_column_rejected(self):
        # NX=3 -> x columns 0, 10, 20; requesting up to 30 needs index 3.
        lines = ["elastic_isotropic", "1", "1", "3 0 10"]
        for _ in range(3):
            lines.append("0 1500 3000 2000")
        content = "\n".join(lines) + "\n"
        with tempfile.TemporaryDirectory() as td:
            path = os.path.join(td, "m.md2grd")
            with open(path, "w") as f:
                f.write(content)
            with self.assertRaises(ValueError):
                media_io.parse_grid_file(path, 0.0, 30.0)

    def test_parse_grid_multiple_rows_order(self):
        # NI=2, NX=3; rows top-to-bottom and columns left-to-right.
        lines = ["acoustic_isotropic", "1", "2", "3 0 10"]
        for ni in range(2):
            for ix in range(3):
                lines.append(f"{100 - ni * 100} {1500 + ix} {3000 + 10 * ix}")
        content = "\n".join(lines) + "\n"
        with tempfile.TemporaryDirectory() as td:
            path = os.path.join(td, "m.md2grd")
            with open(path, "w") as f:
                f.write(content)
            gm = media_io.parse_grid_file(path, 0.0, 20.0)
        self.assertEqual(gm["NI"], 2)
        self.assertEqual(gm["NX"], 3)
        np.testing.assert_array_equal(
            gm["elevation"].reshape(2, 3),
            np.array([[100.0, 100.0, 100.0], [0.0, 0.0, 0.0]],
                     dtype=np.float32),
        )
        np.testing.assert_array_equal(
            gm["vp"].reshape(2, 3),
            np.array([[3000.0, 3010.0, 3020.0],
                      [3000.0, 3010.0, 3020.0]], dtype=np.float32),
        )

    def test_parse_grid_boundary_elevation_mismatch(self):
        lines = ["elastic_isotropic", "2", "1 1", "2 0 10"]
        for row in range(2):
            for _ in range(2):
                lines.append(f"{100 - row * 100} 1500 3000 2000")
        content = "\n".join(lines) + "\n"
        with tempfile.TemporaryDirectory() as td:
            path = os.path.join(td, "bad.md2grd")
            with open(path, "w") as f:
                f.write(content)
            with self.assertRaises(ValueError):
                media_io.parse_grid_file(path, 0.0, 10.0)

    def test_unknown_media_type(self):
        content = "bogus_type\n1\n1\n2 0 10\n0 1 1\n0 1 1\n"
        with tempfile.TemporaryDirectory() as td:
            path = os.path.join(td, "m.md2grd")
            with open(path, "w") as f:
                f.write(content)
            with self.assertRaises(ValueError):
                media_io.parse_grid_file(path, 0.0, 10.0)

    def test_parse_aniso_cij_grid(self):
        lines = ["elastic_aniso_cij", "1", "1", "5 -10 10"]
        for ix in range(5):
            lines.append(
                "0 1500 20e9 6e9 1e9 15e9 0.5e9 4.5e9"
            )
        content = "\n".join(lines) + "\n"
        with tempfile.TemporaryDirectory() as td:
            path = os.path.join(td, "a.md2grd")
            with open(path, "w") as f:
                f.write(content)
            gm = media_io.parse_grid_file(path, 0.0, 20.0)
        self.assertEqual(gm["media_type_code"], 27)
        self.assertEqual(float(gm["c15"][0]), 1.0e9)


if __name__ == "__main__":
    unittest.main()
