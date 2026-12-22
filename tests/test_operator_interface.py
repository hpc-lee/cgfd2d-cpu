"""Unit tests for the low-level time-stepping operators."""

from __future__ import annotations

import unittest

import torch

from cgfd2d import _core
from cgfd2d import fd as fd_mod
from cgfd2d import grid as grid_mod
from cgfd2d import source as source_mod
from cgfd2d.numeric import f32
from cgfd2d.config.models import (
    BoundaryConfig,
    BoundarySideConfig,
    SourceConfig,
)
from cgfd2d.solver.inputs import SolverInputs
from cgfd2d.boundary import prepare_boundary


def _make_simulation(steps=2, chunk_steps=2, outputs=False,
                     pml=True):
    gd = grid_mod.generate_cartesian(21, 16, 10.0, 10.0, 0.0, -150.0)
    fd = fd_mod.build_fd_tables()
    grid_mod.calc_metric(gd, fd.fdc_coef, fd.fdc_indx)
    inputs = SolverInputs.from_grid_and_fd(gd, fd)
    md = _core.build_medium(inputs, {
        "kind": 2, "visco_kind": 0, "nmaxwell": 0,
        "Qs_freq": 0.0, "refer_freq": 0.0, "min_freq": 0.0,
        "max_freq": 0.0, "input": "code", "equivalent_method": "loc",
    })
    rec = {
        "x": 100.0, "z": -75.0, "tstart": 0.0,
        "wavelet_name": "ricker", "coefs": [10.0, 0.02] + [0.0] * 8,
        "fx": 0.0, "fz": 0.0, "mxx": 1e8, "mzz": 1e8, "mxz": 0.0,
        "f1": torch.zeros(0), "f3": torch.zeros(0),
        "m11": torch.zeros(0), "m33": torch.zeros(0),
        "m13": torch.zeros(0),
    }
    src_cfg = SourceConfig(
        evtnm="evt", in_num_source=1, stf_given=0, stf_length=0.08,
        stf_dt=0.0, stf_nt=1, cmp_type=2, is_coord=1, is_depth=0,
        sources=[rec],
    )
    inputs.source = source_mod.build_source_data(
        gd, src_cfg, 0.0, 0.001, fd.rk_rhs_time
    ).to_dict()
    none = BoundarySideConfig(type="none")
    if pml:
        layer = BoundarySideConfig(
            type="cfspml", number_of_layers=3, alpha_max=3.14,
            beta_max=2.0, ref_vel=3000.0,
        )
        boundaries = BoundaryConfig(
            x_left=layer, x_right=layer, z_bottom=layer, z_top=none
        )
    else:
        boundaries = BoundaryConfig(
            x_left=none, x_right=none, z_bottom=none, z_top=none
        )
    stations = []
    lines = []
    snapshots = []
    if outputs:
        stations = grid_mod.resolve_stations(gd, [{
            "name": "s1", "is_coord": 1, "is_depth": 0,
            "x": 110.0, "z": -70.0,
        }])["stations"]
        lines = [{
            "name": "line1", "start_i": 5, "start_k": 8,
            "inc_i": 2, "inc_k": 0, "count": 4,
        }]
        snapshots = [{
            "name": "snap1", "start_i": 2, "start_k": 2,
            "count_i": 10, "count_k": 8, "inc_i": 1, "inc_k": 1,
            "time_start": 1, "time_incre": 2,
            "save_velocity": 1, "save_stress": 1, "save_strain": 1,
        }]
    boundary_params = boundaries.to_dict()
    boundary_data = prepare_boundary(
        boundary_params, inputs, md, 0.001, parallel=None
    )
    params = {
        "dt": 0.001, "steps": steps, "t0": 0.0,
        "boundary": boundary_params,
        "boundary_data": boundary_data,
        "stations": stations, "lines": lines, "snapshots": snapshots,
        "chunk_steps": chunk_steps,
    }
    return _core.Simulation(inputs, md, params), fd, gd


class TestOperatorInterface(unittest.TestCase):
    def test_onestage_and_rk_combine_three_stage_kinds(self):
        sim, fd, _ = _make_simulation()
        dt = 0.001
        for istage in range(fd.num_rk_stages):
            sim.onestage(0, istage)
            rhs = sim._debug_wavefield(2)
            pre = sim._debug_wavefield(0)
            tmp_before = sim._debug_wavefield(1)
            end_before = sim._debug_wavefield(3)
            self.assertGreater(float(rhs.abs().max()), 0.0)
            if istage == 0:
                coef_a = f32(float(fd.rk_a[istage]) * dt)
                coef_b = f32(float(fd.rk_b[istage]) * dt)
                sim.rk_combine(coef_a, coef_b, 0)
                tmp = sim._debug_wavefield(1)
                end = sim._debug_wavefield(3)
                self.assertTrue(torch.equal(tmp, pre + coef_a * rhs))
                self.assertTrue(torch.equal(end, pre + coef_b * rhs))
            elif istage < fd.num_rk_stages - 1:
                coef_a = f32(float(fd.rk_a[istage]) * dt)
                coef_b = f32(float(fd.rk_b[istage]) * dt)
                sim.rk_combine(coef_a, coef_b, 1)
                tmp = sim._debug_wavefield(1)
                end = sim._debug_wavefield(3)
                self.assertTrue(torch.equal(tmp, pre + coef_a * rhs))
                self.assertTrue(torch.equal(end, end_before + coef_b * rhs))
            else:
                coef_b = f32(float(fd.rk_b[istage]) * dt)
                sim.rk_combine(0.0, coef_b, 2)
                tmp = sim._debug_wavefield(1)
                end = sim._debug_wavefield(3)
                self.assertTrue(torch.equal(tmp, tmp_before))
                self.assertTrue(torch.equal(end, end_before + coef_b * rhs))

    def test_python_stepped_matches_batch_and_rotate_levels(self):
        steps, chunk_steps = 7, 3
        sim_batch, fd, _ = _make_simulation(
            steps=steps, chunk_steps=chunk_steps, outputs=True
        )
        sim_step, _, _ = _make_simulation(
            steps=steps, chunk_steps=chunk_steps, outputs=True
        )
        dt = f32(0.001)
        nstages = fd.num_rk_stages

        def compare(a, b, path="root"):
            if isinstance(a, torch.Tensor):
                self.assertTrue(
                    torch.equal(a, b), f"tensor mismatch at {path}"
                )
            elif isinstance(a, dict):
                self.assertEqual(set(a), set(b), path)
                for key in a:
                    compare(a[key], b[key], f"{path}.{key}")
            elif isinstance(a, (list, tuple)):
                self.assertEqual(len(a), len(b), path)
                for i, (x, y) in enumerate(zip(a, b)):
                    compare(x, y, f"{path}[{i}]")
            else:
                self.assertEqual(a, b, path)

        start = 0
        while start < steps:
            n = min(chunk_steps, steps - start)
            # Batch path
            batch_chunk = sim_batch.run_chunk(n)
            # Python orchestration path
            for it in range(start, start + n):
                for istage in range(nstages):
                    sim_step.exchange_halo_begin()
                    sim_step.onestage(it, istage)
                    kind = 0 if istage == 0 else (
                        2 if istage == nstages - 1 else 1
                    )
                    coef_b = f32(float(fd.rk_b[istage]) * dt)
                    if kind == 0:
                        coef_a = f32(float(fd.rk_a[istage]) * dt)
                        sim_step.rk_combine(coef_a, coef_b, 0)
                    elif kind == 1:
                        coef_a = f32(float(fd.rk_a[istage]) * dt)
                        sim_step.rk_combine(coef_a, coef_b, 1)
                    else:
                        sim_step.rk_combine(0.0, coef_b, 2)
                        sim_step.apply_ablexp()
                    sim_step.exchange_halo_send(kind)
                    sim_step.exchange_halo_finish(kind)
                sim_step.sample_step(it)
                sim_step.zero_edge()
                sim_step.rotate_levels()
            step_chunk = sim_step.finish_chunk()
            compare(batch_chunk, step_chunk)
            start += n

    def test_rotate_levels_swaps_pre_and_end(self):
        sim, fd, _ = _make_simulation()
        sim.onestage(0, 0)
        sim.rk_combine(0.5 * 0.001, 1.0 * 0.001, 0)
        pre = sim._debug_wavefield(0)
        end = sim._debug_wavefield(3)
        self.assertFalse(torch.equal(pre, end))
        sim.rotate_levels()
        self.assertTrue(torch.equal(sim._debug_wavefield(0), end))
        self.assertTrue(torch.equal(sim._debug_wavefield(3), pre))

    def test_operator_index_validation(self):
        sim, _, _ = _make_simulation()
        with self.assertRaises(RuntimeError):
            sim.onestage(2, 0)
        with self.assertRaises(RuntimeError):
            sim.onestage(0, 4)
        with self.assertRaises(RuntimeError):
            sim.rk_combine(0.0, 0.0, 3)


if __name__ == "__main__":
    unittest.main()
