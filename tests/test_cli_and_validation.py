"""CLI, validation, convergence, and boundary-condition regression tests."""

from __future__ import annotations

import contextlib
import io
import os
import tempfile
import unittest
import warnings

import numpy as np

from cgfd2d import config, solver
from cgfd2d.__main__ import main as cli_main
from cgfd2d.solver.progress import log_detail, log_diagnostic, log_info
from cgfd2d.solver.outputs import (
    SNAPSHOT_MEMORY_WARNING_BYTES,
    estimate_snapshot_bytes,
)


def _write_source(path, event="evt_test", x=150.0, z=-100.0,
                  cmp_type=2, moment=(1e8, 1e8, 0.0), freq=10.0,
                  tlen=0.06):
    if cmp_type == 2:
        last = f"{moment[0]} {moment[1]} {moment[2]}"
    else:
        last = f"{moment[0]} {moment[1]}"
    content = f"""evt_test
1
0 0.12
{cmp_type} 0
1 0
{x} {z}
0.0 ricker {freq} {tlen} 0 0 0 0 0 0 0 0
{last}
"""
    content = content.replace("evt_test", event, 1)
    with open(path, "w", encoding="utf-8") as f:
        f.write(content)


def _write_station(path, x, z, depth=False):
    is_depth = 1 if depth else 0
    with open(path, "w", encoding="utf-8") as f:
        f.write(f"1\nrecv 1 {is_depth} {x} {z}\n")


def _base_raw(td, source_path, station_path, output_dir,
              ni=31, nk=21, steps=4, boundary=None):
    if boundary is None:
        pml = {"cfspml": {
            "number_of_layers": 4,
            "alpha_max": 3.14,
            "beta_max": 2.0,
            "ref_vel": 3000.0,
        }}
        boundary = {
            "boundary_x_left": pml,
            "boundary_x_right": pml,
            "boundary_z_bottom": pml,
            "boundary_z_top": {"free": "timg"},
        }
    return {
        "number_of_total_grid_points_x": ni,
        "number_of_total_grid_points_z": nk,
        "size_of_time_step": 0.001,
        "number_of_time_steps": steps,
        "check_stability": 0,
        **boundary,
        "grid_generation_method": {
            "cartesian": {"origin": [0.0, -200.0], "inteval": [10.0, 10.0]}
        },
        "is_export_grid": 0,
        "is_export_metric": 0,
        "is_export_media": 0,
        "metric_calculation_method": {"calculate": 1},
        "medium": {"type": "elastic_iso", "input_way": "code"},
        "in_source_file": source_path,
        "in_station_file": station_path,
        "output_dir": output_dir,
        "receiver_line": [],
        "snapshot": [],
    }


class TestConfigValidation(unittest.TestCase):
    def _valid_raw(self, td):
        source_path = os.path.join(td, "s.src")
        station_path = os.path.join(td, "s.list")
        _write_source(source_path)
        _write_station(station_path, 180.0, -50.0)
        return _base_raw(td, source_path, station_path,
                         os.path.join(td, "out"))

    def test_invalid_values(self):
        with tempfile.TemporaryDirectory() as td:
            raw = self._valid_raw(td)
            raw["number_of_total_grid_points_x"] = 0
            with self.assertRaises(ValueError):
                config.parse_config(raw)

            raw = self._valid_raw(td)
            raw["boundary_x_left"] = {
                "cfspml": {"number_of_layers": 0, "alpha_max": 3.14,
                           "beta_max": 2.0, "ref_vel": 3000.0}
            }
            with self.assertRaises(ValueError):
                config.parse_config(raw)

            raw = self._valid_raw(td)
            raw["snapshot"] = [{
                "name": "snap", "grid_index_start": [0, 0],
                "grid_index_count": [10, 10], "time_index_incre": 0,
                "save_velocity": 1,
            }]
            with self.assertRaises(ValueError):
                config.parse_config(raw)

            raw = self._valid_raw(td)
            raw["time_start"] = -1.0
            with self.assertRaises(ValueError):
                config.parse_config(raw)

    def test_missing_required_values(self):
        with tempfile.TemporaryDirectory() as td:
            raw = self._valid_raw(td)
            del raw["in_source_file"]
            with self.assertRaises(ValueError):
                config.parse_config(raw)

            raw = self._valid_raw(td)
            del raw["output_dir"]
            with self.assertRaises(ValueError):
                config.parse_config(raw)

            raw = self._valid_raw(td)
            raw["medium"] = {"type": "nope", "input_way": "code"}
            with self.assertRaises(ValueError):
                config.parse_config(raw)

    def test_unknown_key_warning_lists_valid_keys(self):
        with tempfile.TemporaryDirectory() as td:
            raw = self._valid_raw(td)
            raw["siz_of_timestep"] = 0.002
            raw["medium"]["imput_way"] = "code"
            with warnings.catch_warnings(record=True) as caught:
                warnings.simplefilter("always")
                cfg = config.parse_config(raw)
            messages = [str(item.message) for item in caught]
            self.assertTrue(any("siz_of_timestep" in m for m in messages))
            self.assertTrue(any("valid keys:" in m for m in messages))
            self.assertTrue(any("medium.imput_way" in m for m in messages))
            self.assertEqual(cfg.ni, raw["number_of_total_grid_points_x"])


class TestSnapshotMemoryEstimate(unittest.TestCase):
    def test_estimate_detects_large_snapshot(self):
        with tempfile.TemporaryDirectory() as td:
            source_path = os.path.join(td, "s.src")
            station_path = os.path.join(td, "s.list")
            _write_source(source_path)
            _write_station(station_path, 180.0, -50.0)
            raw = _base_raw(td, source_path, station_path,
                            os.path.join(td, "out"), ni=801, nk=401,
                            steps=1000)
            raw["snapshot"] = [{
                "name": "volume", "grid_index_start": [0, 0],
                "grid_index_count": [801, 401], "grid_index_incre": [1, 1],
                "time_index_start": 0, "time_index_incre": 1,
                "save_velocity": 1, "save_stress": 1, "save_strain": 0,
            }]
            cfg = config.parse_config(raw)
            estimate = estimate_snapshot_bytes(cfg, 1001)
            self.assertGreater(estimate, SNAPSHOT_MEMORY_WARNING_BYTES)


class TestProgressVerbosity(unittest.TestCase):
    def _capture(self, fn):
        buf = io.StringIO()
        with contextlib.redirect_stdout(buf):
            fn()
        return buf.getvalue()

    def test_numeric_thresholds(self):
        self.assertEqual(self._capture(lambda: log_info("info", 1)), "info\n")
        self.assertEqual(self._capture(lambda: log_info("info", 0)), "info\n")
        self.assertEqual(self._capture(lambda: log_detail("detail", 100)), "")
        self.assertEqual(
            self._capture(lambda: log_detail("detail", 101)), "detail\n"
        )
        self.assertEqual(
            self._capture(lambda: log_diagnostic("diag", 1000)), ""
        )
        self.assertEqual(
            self._capture(lambda: log_diagnostic("diag", 1001)), "diag\n"
        )


class TestCLI(unittest.TestCase):
    def _make_config(self, td):
        source_path = os.path.join(td, "s.src")
        station_path = os.path.join(td, "s.list")
        _write_source(source_path)
        _write_station(station_path, 180.0, -50.0)
        out_dir = os.path.join(td, "out")
        cfg_path = os.path.join(td, "config.json")
        import json
        with open(cfg_path, "w", encoding="utf-8") as f:
            json.dump(_base_raw(td, source_path, station_path, out_dir), f)
        return cfg_path, out_dir

    def test_error_returns_nonzero(self):
        err = io.StringIO()
        with contextlib.redirect_stderr(err):
            rc = cli_main(["missing.json"])
        self.assertNotEqual(rc, 0)
        text = err.getvalue()
        self.assertIn("error", text)
        self.assertIn("configuration file not found", text)
        self.assertIn("missing.json", text)

    def test_small_run(self):
        with tempfile.TemporaryDirectory() as td:
            cfg_path, out_dir = self._make_config(td)
            buf = io.StringIO()
            with contextlib.redirect_stdout(buf):
                rc = cli_main([cfg_path])
            self.assertEqual(rc, 0)
            self.assertIn("running:", buf.getvalue())
            self.assertTrue(os.path.exists(
                os.path.join(out_dir, "evt_test.recv.Vx.sac")
            ))


class TestConvergenceAndBoundaries(unittest.TestCase):
    @staticmethod
    def _run_sim(td, tag, raw, source_path, station_path):
        raw["in_source_file"] = source_path
        raw["in_station_file"] = station_path
        raw["output_dir"] = os.path.join(td, tag)
        cfg = config.parse_config(raw)
        return solver.run_simulation(cfg)

    def test_grid_and_time_refinement_convergence(self):
        src_text = """evt_conv
1
0 0.12
2 0
1 0
100 -70
0.0 ricker 8 0.04 0 0 0 0 0 0 0 0
1e+08 1e+08 0
"""
        sta_text = "1\nrecv 1 1 140.0 60.0\n"
        with tempfile.TemporaryDirectory() as td:
            src = os.path.join(td, "src.src")
            sta = os.path.join(td, "sta.list")
            with open(src, "w", encoding="utf-8") as f:
                f.write(src_text)
            with open(sta, "w", encoding="utf-8") as f:
                f.write(sta_text)
            pml = {"cfspml": {
                "number_of_layers": 4, "alpha_max": 3.14,
                "beta_max": 2.0, "ref_vel": 3000.0,
            }}
            cases = [
                ("coarse", 21, 16, 10.0, 10.0, 4, 0.002, 20),
                ("medium", 41, 31, 5.0, 5.0, 8, 0.001, 40),
                ("fine", 81, 61, 2.5, 2.5, 16, 0.0005, 80),
            ]
            traces = {}
            for tag, ni, nk, dx, dz, layers, dt, steps in cases:
                lpm = {"cfspml": {
                    "number_of_layers": layers, "alpha_max": 3.14,
                    "beta_max": 2.0, "ref_vel": 3000.0,
                }}
                raw = {
                    "number_of_total_grid_points_x": ni,
                    "number_of_total_grid_points_z": nk,
                    "size_of_time_step": dt,
                    "number_of_time_steps": steps,
                    "check_stability": 0,
                    "boundary_x_left": lpm,
                    "boundary_x_right": lpm,
                    "boundary_z_bottom": lpm,
                    "boundary_z_top": {"free": "timg"},
                    "grid_generation_method": {
                        "cartesian": {"origin": [0.0, -150.0],
                                      "inteval": [dx, dz]}
                    },
                    "is_export_grid": 0,
                    "is_export_metric": 0,
                    "is_export_media": 0,
                    "metric_calculation_method": {"calculate": 1},
                    "medium": {"type": "elastic_iso", "input_way": "code"},
                    "receiver_line": [],
                    "snapshot": [],
                }
                res = self._run_sim(td, tag, raw, src, sta)
                traces[tag] = np.asarray(
                    res["receivers"][0]["seismo"], dtype=np.float64
                )
            n = 20
            coarse = traces["coarse"][:, :n]
            medium = traces["medium"][:, 1:2 * n:2]
            fine = traces["fine"][:, 3:4 * n:4]
            ref_norm = np.linalg.norm(fine)
            err_coarse = np.linalg.norm(coarse - fine) / ref_norm
            err_medium = np.linalg.norm(medium - fine) / ref_norm
            self.assertGreater(err_coarse, 0.0)
            self.assertLess(err_medium, 0.75 * err_coarse)
            self.assertLess(err_medium, 0.2)

    def _elastic_trace(self, td, tag, ni, nk, origin, src_xy, recv_xy):
        src = os.path.join(td, f"{tag}.src")
        sta = os.path.join(td, f"{tag}.list")
        _write_source(src, event="evt_bc", x=src_xy[0], z=src_xy[1],
                      cmp_type=2, moment=(1e8, 1e8, 0.0), freq=10.0,
                      tlen=0.06)
        _write_station(sta, recv_xy[0], recv_xy[1])
        pml = {"cfspml": {
            "number_of_layers": 8, "alpha_max": 3.14,
            "beta_max": 2.0, "ref_vel": 3000.0,
        }}
        raw = {
            "number_of_total_grid_points_x": ni,
            "number_of_total_grid_points_z": nk,
            "size_of_time_step": 0.002,
            "number_of_time_steps": 150,
            "check_stability": 0,
            "boundary_x_left": pml,
            "boundary_x_right": pml,
            "boundary_z_bottom": pml,
            "boundary_z_top": pml,
            "grid_generation_method": {
                "cartesian": {"origin": list(origin), "inteval": [10.0, 10.0]}
            },
            "is_export_grid": 0,
            "is_export_metric": 0,
            "is_export_media": 0,
            "metric_calculation_method": {"calculate": 1},
            "medium": {"type": "elastic_iso", "input_way": "code"},
            "receiver_line": [],
            "snapshot": [],
        }
        res = self._run_sim(td, tag, raw, src, sta)
        return np.asarray(res["receivers"][0]["seismo"], dtype=np.float64)

    def test_pml_reflection_energy_below_threshold(self):
        with tempfile.TemporaryDirectory() as td:
            small = self._elastic_trace(
                td, "small", 81, 61, (0.0, -300.0),
                (400.0, -150.0), (440.0, -150.0),
            )
            large = self._elastic_trace(
                td, "large", 161, 121, (0.0, -600.0),
                (800.0, -300.0), (840.0, -300.0),
            )
            # Vx, Txx, Tzz are the non-negligible components for this setup.
            for idx in (0, 2, 3):
                rel = np.linalg.norm(small[idx] - large[idx]) / np.linalg.norm(
                    large[idx]
                )
                self.assertLess(rel, 1e-3)

    def test_free_surface_acoustic_pressure_zero(self):
        with tempfile.TemporaryDirectory() as td:
            src = os.path.join(td, "free.src")
            sta = os.path.join(td, "free.list")
            _write_source(src, event="evt_free", x=300.0, z=-100.0,
                          cmp_type=2, moment=(1e8, 0.0, 0.0),
                          freq=10.0, tlen=0.06)
            _write_station(sta, 300.0, -50.0)
            pml = {"cfspml": {
                "number_of_layers": 8, "alpha_max": 3.14,
                "beta_max": 2.0, "ref_vel": 3000.0,
            }}
            steps = 60
            raw = {
                "number_of_total_grid_points_x": 61,
                "number_of_total_grid_points_z": 41,
                "size_of_time_step": 0.002,
                "number_of_time_steps": steps,
                "check_stability": 0,
                "boundary_x_left": pml,
                "boundary_x_right": pml,
                "boundary_z_bottom": pml,
                "boundary_z_top": {"free": "timg"},
                "grid_generation_method": {
                    "cartesian": {"origin": [0.0, -400.0],
                                  "inteval": [10.0, 10.0]}
                },
                "is_export_grid": 0,
                "is_export_metric": 0,
                "is_export_media": 0,
                "metric_calculation_method": {"calculate": 1},
                "medium": {"type": "acoustic_iso", "input_way": "code"},
                "receiver_line": [],
                "snapshot": [{
                    "name": "snap_p",
                    "grid_index_start": [0, 0],
                    "grid_index_count": [61, 41],
                    "grid_index_incre": [1, 1],
                    "time_index_start": steps - 1,
                    "time_index_incre": steps,
                    "save_velocity": 0,
                    "save_stress": 1,
                    "save_strain": 0,
                }],
            }
            res = self._run_sim(td, "free", raw, src, sta)
            pressure = np.asarray(
                res["snapshots"][0]["Tii"], dtype=np.float64
            )[0]
            top_ratio = (
                np.max(np.abs(pressure[-1])) / np.max(np.abs(pressure))
            )
            self.assertLess(top_ratio, 1e-5)
            self.assertGreater(
                np.max(np.abs(res["receivers"][0]["seismo"])), 0.0
            )


if __name__ == "__main__":
    unittest.main()
