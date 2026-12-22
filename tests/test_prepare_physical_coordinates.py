"""Tests for the standalone physical-coordinate preparation script."""

from __future__ import annotations

import io
import json
import os
import tempfile
import unittest
from unittest import mock

from cgfd2d import grid as grid_mod
from cgfd2d.numeric import f32
from cgfd2d.prepare_physical_coordinates import main


class TestPreparePhysicalCoordinates(unittest.TestCase):
    def _write_json(self, path, raw):
        with open(path, "w", encoding="utf-8") as f:
            json.dump(raw, f, indent=2)

    def _grid_path(self, td):
        grid_path = os.path.join(td, "grid.json")
        self._write_json(grid_path, {
            "grid": {
                "shape": [801, 401],
                "type": "cartesian",
                "origin": [0.0, -4000.0],
                "spacing": [10.0, 10.0],
            }
        })
        return grid_path

    def _expected_z(self, points):
        ni, nk = 801, 401
        dx = dz = 10.0
        x0, z0 = 0.0, -4000.0
        gd = grid_mod.generate_cartesian(ni, nk, dx, dz, x0, z0)
        xs = gd.x[gd.nk2, gd.ni1:gd.ni2 + 1]
        zs = gd.z[gd.nk2, gd.ni1:gd.ni2 + 1]
        xmin, xmax = float(gd.xmin), float(gd.xmax)
        return [
            grid_mod.depth_to_axis_values(xs, zs, xmin, xmax, x, depth)
            for x, depth in points
        ]

    def test_converts_one_points_file_with_depth_flag(self):
        with tempfile.TemporaryDirectory() as td:
            grid_path = self._grid_path(td)
            points_path = os.path.join(td, "points.txt")
            points = [(3000.0, 10.0), (4500.0, 20.0)]
            with open(points_path, "w", encoding="utf-8") as f:
                f.write("# x depth\n")
                f.write(f"{points[0][0]} {points[0][1]}\n")
                f.write(f"{points[1][0]}, {points[1][1]}\n")
            out = io.StringIO()
            with mock.patch("sys.stdout", out):
                rc = main([
                    "--grid", grid_path,
                    "--z-type", "depth", points_path,
                ])
            self.assertEqual(rc, 0)
            lines = [line.split() for line in out.getvalue().splitlines()
                     if line.strip()]
            self.assertEqual(len(lines), 2)
            expected = self._expected_z(points)
            for (x_tok, z_tok), (x_in, _), z_expected in zip(
                lines, points, expected
            ):
                self.assertEqual(f32(float(x_tok)), f32(x_in))
                self.assertEqual(f32(float(z_tok)), f32(z_expected))

    def test_checks_already_physical_points(self):
        with tempfile.TemporaryDirectory() as td:
            grid_path = self._grid_path(td)
            out = io.StringIO()
            with mock.patch("sys.stdin", io.StringIO("4000 -100\n")), \
                    mock.patch("sys.stdout", out):
                rc = main(["--grid", grid_path, "--z-type", "physical"])
            self.assertEqual(rc, 0)
            x_tok, z_tok = out.getvalue().split()
            self.assertEqual(f32(float(x_tok)), 4000.0)
            self.assertEqual(f32(float(z_tok)), -100.0)

    def test_reads_stdin_and_writes_stdout(self):
        with tempfile.TemporaryDirectory() as td:
            grid_path = self._grid_path(td)
            out = io.StringIO()
            with mock.patch("sys.stdin", io.StringIO("4000 100\n")), \
                    mock.patch("sys.stdout", out):
                rc = main([
                    "--grid", grid_path, "--z-type", "depth",
                ])
            self.assertEqual(rc, 0)
            self.assertEqual(len(out.getvalue().strip().splitlines()), 1)
            x_tok, z_tok = out.getvalue().split()
            self.assertEqual(f32(float(x_tok)), 4000.0)
            self.assertEqual(
                f32(float(z_tok)),
                f32(self._expected_z([(4000.0, 100.0)])[0]),
            )

    def test_point_outside_grid_is_rejected(self):
        with tempfile.TemporaryDirectory() as td:
            grid_path = self._grid_path(td)
            with mock.patch("sys.stdin", io.StringIO("4000 5000\n")):
                self.assertEqual(
                    main([
                        "--grid", grid_path, "--z-type", "depth",
                    ]),
                    1,
                )

    def test_invalid_point_line_is_rejected(self):
        with tempfile.TemporaryDirectory() as td:
            grid_path = self._grid_path(td)
            with mock.patch("sys.stdin", io.StringIO("3000\n")):
                self.assertEqual(
                    main([
                        "--grid", grid_path, "--z-type", "depth",
                    ]),
                    1,
                )


if __name__ == "__main__":
    unittest.main()
