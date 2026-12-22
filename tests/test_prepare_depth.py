"""Tests for the standalone depth-to-absolute-z preparation script."""

from __future__ import annotations

import json
import os
import tempfile
import unittest

import torch

from cgfd2d import grid as grid_mod
from cgfd2d.prepare_depth import main


class TestPrepareDepth(unittest.TestCase):
    def _write_json(self, path, raw):
        with open(path, "w", encoding="utf-8") as f:
            json.dump(raw, f, indent=2)

    def _read_json(self, path):
        with open(path, encoding="utf-8") as f:
            return json.load(f)

    def test_converts_source_and_station_to_absolute_z(self):
        ni, nk = 801, 401
        dx = dz = 10.0
        x0, z0 = 0.0, -4000.0
        with tempfile.TemporaryDirectory() as td:
            grid_path = os.path.join(td, "grid.json")
            source_path = os.path.join(td, "source.json")
            station_path = os.path.join(td, "station.json")
            out_dir = os.path.join(td, "converted")
            self._write_json(grid_path, {
                "grid": {
                    "shape": [ni, nk],
                    "type": "cartesian",
                    "origin": [x0, z0],
                    "spacing": [dx, dz],
                }
            })
            source_raw = {
                "event": "evt_depth",
                "coordinate_type": "physical",
                "depth_from_surface": True,
                "mechanism": "moment",
                "stf": {"type": "analytic", "length": 1.2},
                "sources": [
                    {
                        "x": 4000.0, "z": 100.0, "tstart": 0.0,
                        "wavelet": {
                            "type": "ricker", "coefficients": [5.0, 0.3],
                        },
                        "moment": {"xx": 1e10, "zz": 1e10, "xz": 0.0},
                    },
                    {
                        "x": 5000.0, "z": 250.0, "tstart": 0.0,
                        "wavelet": {
                            "type": "ricker", "coefficients": [4.0, 0.2],
                        },
                        "moment": {"xx": 2e10, "zz": 2e10, "xz": 1.0},
                    },
                ],
            }
            station_raw = {
                "coordinate_type": "physical",
                "depth_from_surface": True,
                "stations": [
                    {"name": "s1", "x": 3000.0, "z": 10.0},
                    {"name": "s2", "x": 4500.0, "z": 20.0},
                ],
            }
            self._write_json(source_path, source_raw)
            self._write_json(station_path, station_raw)

            rc = main([
                "--grid", grid_path,
                "--source", source_path,
                "--station", station_path,
                "--output-dir", out_dir,
            ])
            self.assertEqual(rc, 0)
            out_source = self._read_json(os.path.join(out_dir, "source.json"))
            out_station = self._read_json(
                os.path.join(out_dir, "station.json")
            )

            gd = grid_mod.generate_cartesian(ni, nk, dx, dz, x0, z0)
            xs = gd.x[gd.nk2, gd.ni1:gd.ni2 + 1]
            zs = gd.z[gd.nk2, gd.ni1:gd.ni2 + 1]
            xmin, xmax = float(gd.xmin), float(gd.xmax)
            self.assertFalse(out_source["depth_from_surface"])
            self.assertFalse(out_station["depth_from_surface"])
            for i, rec in enumerate(source_raw["sources"]):
                expected = grid_mod.depth_to_axis_values(
                    xs, zs, xmin, xmax, rec["x"], rec["z"]
                )
                self.assertEqual(out_source["sources"][i]["z"], expected)
                self.assertEqual(
                    out_source["sources"][i]["wavelet"],
                    rec["wavelet"],
                )
                self.assertEqual(
                    out_source["sources"][i]["moment"], rec["moment"]
                )
            for i, rec in enumerate(station_raw["stations"]):
                expected = grid_mod.depth_to_axis_values(
                    xs, zs, xmin, xmax, rec["x"], rec["z"]
                )
                self.assertEqual(out_station["stations"][i]["z"], expected)
                self.assertEqual(out_station["stations"][i]["name"],
                                 rec["name"])
            # Inputs are not modified.
            self.assertEqual(self._read_json(source_path), source_raw)
            self.assertEqual(self._read_json(station_path), station_raw)

    def test_index_depth_is_rejected(self):
        with tempfile.TemporaryDirectory() as td:
            grid_path = os.path.join(td, "grid.json")
            source_path = os.path.join(td, "source.json")
            out_dir = os.path.join(td, "converted")
            self._write_json(grid_path, {
                "shape": [801, 401], "type": "cartesian",
                "origin": [0.0, -4000.0], "spacing": [10.0, 10.0],
            })
            self._write_json(source_path, {
                "event": "evt_index",
                "coordinate_type": "index",
                "depth_from_surface": True,
                "mechanism": "force",
                "stf": {"type": "analytic", "length": 1.0},
                "sources": [{
                    "x": 3, "z": 5,
                    "wavelet": {
                        "type": "ricker", "coefficients": [5.0, 0.1],
                    },
                    "force": {"x": 1.0, "z": 0.0},
                }],
            })
            self.assertEqual(
                main([
                    "--grid", grid_path,
                    "--source", source_path,
                    "--output-dir", out_dir,
                ]),
                1,
            )


if __name__ == "__main__":
    unittest.main()
