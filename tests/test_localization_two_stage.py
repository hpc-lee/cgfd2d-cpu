"""Tests for the two-stage localization interface."""

from __future__ import annotations

import gc
import os
import tempfile
import unittest
import weakref

import torch

from cgfd2d import fd as fd_mod
from cgfd2d import grid as grid_mod
from cgfd2d import source as source_mod
from cgfd2d.config import parse_config
from cgfd2d.config.models import BoundaryConfig, BoundarySideConfig, GridConfig, SourceConfig
from cgfd2d.parallel import make_partition
from cgfd2d.solver.inputs import SolverInputs
from cgfd2d.io import netcdf as io_netcdf
from cgfd2d.localization import (
    GridIdentity,
    LocatedSource,
    LocalizationResult,
    build_full_grid,
    grid_identity_from_config,
    localize_mpi_stage1,
    localize_stage1,
)


def _source_config(**overrides):
    rec = {
        "x": 250.0, "z": -150.0, "tstart": 0.0,
        "wavelet_name": "ricker", "coefs": [10.0, 0.02] + [0.0] * 8,
        "fx": 0.0, "fz": 0.0, "mxx": 1e8, "mzz": 1e8, "mxz": 0.0,
        "f1": torch.zeros(0), "f3": torch.zeros(0),
        "m11": torch.zeros(0), "m33": torch.zeros(0),
        "m13": torch.zeros(0),
    }
    rec.update(overrides)
    return SourceConfig(
        evtnm="evt", in_num_source=1, stf_given=0, stf_length=0.08,
        stf_dt=0.0, stf_nt=1, cmp_type=2, is_coord=1, is_depth=0,
        sources=[rec],
    )


def _raw_config(td, grid=None, source_file="source.json", station_file="station.json"):
    cfg = {
        "grid": grid or {
            "shape": [51, 31], "type": "cartesian",
            "origin": [0.0, -300.0], "spacing": [10.0, 10.0],
        },
        "metric": {"type": "calculate"},
        "time": {"dt": 0.001, "steps": 1, "check_stability": False},
        "boundaries": {
            "x_left": {"type": "none"}, "x_right": {"type": "none"},
            "z_bottom": {"type": "none"}, "z_top": {"type": "none"},
        },
        "medium": {"type": "elastic_iso", "input": "code"},
        "source": {"file": source_file},
        "stations": {"file": station_file},
        "output": {
            "directory": td, "export_grid": False,
            "export_metric": False, "export_medium": False,
        },
    }
    return parse_config(cfg)


def _station_records():
    return [
        {"name": "s1", "is_coord": 1, "is_depth": 0, "x": 250.0, "z": -150.0},
    ]


class TestTwoStageLocalization(unittest.TestCase):
    def test_result_contains_indices_offsets_and_grid_identity(self):
        with tempfile.TemporaryDirectory() as td:
            cfg = _raw_config(td)
            src = _source_config()
            result = localize_stage1(cfg, _station_records(), src)
        self.assertIsInstance(result, LocalizationResult)
        self.assertIsInstance(result.grid, GridIdentity)
        self.assertEqual(result.grid.ni, 51)
        self.assertEqual(result.grid.nk, 31)
        self.assertEqual(result.grid.origin_x, 0.0)
        self.assertEqual(result.grid.origin_z, -300.0)
        self.assertEqual(result.grid.spacing_x, 10.0)
        self.assertEqual(result.grid.spacing_z, 10.0)
        self.assertEqual(len(result.stations), 1)
        st = result.stations[0]
        self.assertEqual((st.i, st.k), (28, 18))
        self.assertAlmostEqual(st.di, 0.0, places=6)
        self.assertAlmostEqual(st.dk, 0.0, places=6)
        self.assertEqual(len(result.sources), 1)
        self.assertIsInstance(result.sources[0], LocatedSource)
        self.assertEqual((result.sources[0].si, result.sources[0].sk),
                         (28, 18))
        self.assertAlmostEqual(result.sources[0].sx_inc, 0.0, places=6)
        self.assertAlmostEqual(result.sources[0].sz_inc, 0.0, places=6)

    def test_identity_mismatch_raises(self):
        with tempfile.TemporaryDirectory() as td:
            cfg = _raw_config(td)
            result = localize_stage1(cfg, _station_records(), _source_config())
            bad = GridIdentity(51, 31, "cartesian", 0.0, -300.0, 20.0, 10.0)
            with self.assertRaises(ValueError) as cm:
                result.validate(bad)
            self.assertIn("grid identity mismatch", str(cm.exception))

            raw = {
                "shape": [41, 31], "type": "cartesian",
                "origin": [0.0, -300.0], "spacing": [10.0, 10.0],
            }
            other = _raw_config(td, grid=raw)
            with self.assertRaises(ValueError):
                result.validate(grid_identity_from_config(other.grid))

    def test_imported_grid_identity_uses_coord_checksum(self):
        ni, nk = 11, 7
        x = torch.arange(ni, dtype=torch.float32).unsqueeze(0).repeat(nk, 1)
        z = torch.arange(nk, dtype=torch.float32).unsqueeze(1).repeat(1, ni)
        with tempfile.TemporaryDirectory() as td1, \
                tempfile.TemporaryDirectory() as td2:
            io_netcdf.write_coord_file(td1, x, z, ni, nk)
            io_netcdf.write_coord_file(td2, x, z, ni, nk)
            g1 = {"shape": [ni, nk], "type": "import", "directory": td1}
            g2 = {"shape": [ni, nk], "type": "import", "directory": td2}
            id1 = grid_identity_from_config(
                _raw_config(td1, grid=g1).grid
            )
            id2 = grid_identity_from_config(
                _raw_config(td2, grid=g2).grid
            )
            self.assertEqual(id1.grid_type, "import")
            self.assertEqual(len(id1.coord_checksum), 64)
            self.assertEqual(id1, id2)
            # Change coordinate values: checksum must change.
            x2 = x + 1.0
            io_netcdf.write_coord_file(td2, x2, z, ni, nk)
            id2b = grid_identity_from_config(
                _raw_config(td2, grid=g2).grid
            )
            self.assertNotEqual(id1, id2b)

    def test_index_input_does_not_build_full_grid(self):
        with tempfile.TemporaryDirectory() as td:
            cfg = _raw_config(td)
            stations = [
                {"name": "s1", "is_coord": 0, "is_depth": 0,
                 "x": 25, "z": 15},
            ]
            src = _source_config(
                x=25.0, z=15.0,
            )
            src.is_coord = 0
            src.is_depth = 0

            def fail_factory(_cfg):
                raise AssertionError("index localization built a full grid")

            result = localize_stage1(
                cfg, stations, src, full_grid_factory=fail_factory
            )
            self.assertEqual((result.stations[0].i,
                              result.stations[0].k), (28, 18))
            self.assertEqual((result.stations[0].x,
                              result.stations[0].z), (250.0, -150.0))
            self.assertEqual((result.sources[0].si,
                              result.sources[0].sk), (28, 18))

    def test_physical_stage1_releases_full_grid(self):
        refs = []

        def factory(cfg):
            gd = build_full_grid(cfg)
            refs.append(weakref.ref(gd.x))
            refs.append(weakref.ref(gd.z))
            return gd

        with tempfile.TemporaryDirectory() as td:
            cfg = _raw_config(td)
            result = localize_stage1(
                cfg, _station_records(), _source_config(),
                full_grid_factory=factory,
            )
            self.assertEqual(result.stations[0].name, "s1")
        gc.collect()
        self.assertTrue(refs)
        self.assertTrue(all(ref() is None for ref in refs))

    def test_mpi_stage1_broadcast_with_fake_context(self):
        class FakeComm:
            def bcast(self, obj, root=0):
                return obj

        class FakeParallel:
            rank = 0
            comm = FakeComm()

        with tempfile.TemporaryDirectory() as td:
            cfg = _raw_config(td)
            result = localize_mpi_stage1(
                cfg, _station_records(), _source_config(), FakeParallel()
            )
        self.assertEqual(result.stations[0].i, 28)

    def test_stage2_source_builder_ignores_source_coordinates(self):
        ni, nk = 51, 31
        gd = grid_mod.generate_cartesian(ni, nk, 10.0, 10.0, 0.0, -300.0)
        fd = fd_mod.build_fd_tables()
        src = _source_config()
        with tempfile.TemporaryDirectory() as td:
            cfg = _raw_config(td)
            result = localize_stage1(cfg, _station_records(), src)
        # After stage 1, changing/removing source coordinates must not affect
        # stage 2 because it only consumes the localized indices.
        rec = dict(src.sources[0])
        rec.pop("x")
        rec.pop("z")
        src2 = SourceConfig(
            evtnm=src.evtnm, in_num_source=1, stf_given=0,
            stf_length=src.stf_length, stf_dt=0.0, stf_nt=1,
            cmp_type=2, is_coord=0, is_depth=0, sources=[rec],
        )
        sd1 = source_mod.build_local_source_data(
            gd, (ni, nk), result.sources, src, 0.0, 0.001,
            fd.rk_rhs_time,
        )
        sd2 = source_mod.build_local_source_data(
            gd, (ni, nk), result.sources, src2, 0.0, 0.001,
            fd.rk_rhs_time,
        )
        for name in ("total_number", "it_begin", "it_end", "ext_num",
                     "ext_indx", "ext_coef", "Fx", "Fz", "Mxx", "Mzz",
                     "Mxz"):
            a = getattr(sd1, name)
            b = getattr(sd2, name)
            if isinstance(a, torch.Tensor):
                self.assertTrue(torch.equal(a, b), name)
            else:
                self.assertEqual(a, b, name)

    def test_time_loop_objects_hold_only_local_arrays(self):
        ni, nk = 51, 31
        pml = dict(type="cfspml", number_of_layers=5, alpha_max=3.14,
                   beta_max=2.0, ref_vel=3000.0)
        boundaries = BoundaryConfig(
            x_left=BoundarySideConfig(**pml),
            x_right=BoundarySideConfig(**pml),
            z_bottom=BoundarySideConfig(**pml),
            z_top=BoundarySideConfig(type="free"),
        )
        part = make_partition((ni, nk), 4, boundaries, process_grid=(2, 2))
        ix, iz = 0, 0
        gi0, gk0, lni, lnk = part.block(ix, iz)
        physical = (ix == 0, ix == part.npx - 1,
                    iz == 0, iz == part.npz - 1)
        grid_cfg = GridConfig(shape=(ni, nk), type="cartesian",
                              origin=(0.0, -300.0), spacing=(10.0, 10.0))
        lgd, _ = grid_mod.generate_local_grid(
            grid_cfg, gi0, lni, gk0, lnk, physical, (ni, nk)
        )
        tables = fd_mod.build_fd_tables()
        grid_mod.calc_metric_local(lgd, *grid_mod._local_padded_coords(
            grid_cfg, gi0, lni, gk0, lnk, physical, (ni, nk)
        ), tables.fdc_coef, tables.fdc_indx)
        inputs = SolverInputs.from_grid_and_fd(lgd, tables)
        with tempfile.TemporaryDirectory() as td:
            cfg = _raw_config(td)
            loc = localize_stage1(cfg, _station_records(), _source_config())
        src_data = source_mod.build_local_source_data(
            lgd, (ni, nk), loc.sources, _source_config(), 0.0, 0.001,
            tables.rk_rhs_time,
        )
        inputs.source = src_data.to_dict()
        local_sizes = {
            (lgd.nz, lgd.nx), (lgd.nk, lgd.ni),
        }
        global_sizes = {
            (nk + 6, ni + 6), (nk, ni),
        }
        seen = set()

        def walk(obj, depth=0):
            if depth > 8 or id(obj) in seen:
                return
            seen.add(id(obj))
            if isinstance(obj, torch.Tensor):
                shape = tuple(obj.shape)
                if obj.ndim == 2:
                    self.assertNotIn(shape, global_sizes - local_sizes)
                    self.assertLessEqual(shape[0], lgd.nz)
                    self.assertLessEqual(shape[1], lgd.nx)
                return
            if isinstance(obj, dict):
                for v in obj.values():
                    walk(v, depth + 1)
                return
            if isinstance(obj, (list, tuple)):
                for v in obj:
                    walk(v, depth + 1)
                return
            if hasattr(obj, "__dict__"):
                for k, v in vars(obj).items():
                    if k.startswith("_"):
                        continue
                    walk(v, depth + 1)

        walk(lgd.__dict__)
        walk(inputs)
        # Local grid and source arrays cover blocks, never the full grid.
        self.assertEqual(tuple(lgd.x.shape), (lnk + 6, lni + 6))
        self.assertNotEqual(tuple(lgd.x.shape), (nk + 6, ni + 6))
        self.assertGreater(len(seen), 5)


if __name__ == "__main__":
    unittest.main()
