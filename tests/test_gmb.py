"""Unit tests for Python GMB viscoelastic coefficient computation."""

from __future__ import annotations

import unittest

import torch

from cgfd2d.medium import build_medium as build_medium_py
from cgfd2d import fd as fd_mod
from cgfd2d import grid as grid_mod
from cgfd2d.gmb import compute_gmb_coefficients
from cgfd2d.solver.inputs import SolverInputs


class TestGMBCoefficients(unittest.TestCase):
    def test_gmb_coefficients_shapes_and_roundtrip(self):
        gd = grid_mod.generate_cartesian(13, 9, 10.0, 10.0, 0.0, -80.0)
        fd = fd_mod.build_fd_tables()
        grid_mod.calc_metric(gd, fd.fdc_coef, fd.fdc_indx)
        inputs = SolverInputs.from_grid_and_fd(gd, fd)
        params = {
            "kind": 5, "visco_kind": 2, "nmaxwell": 2,
            "Qs_freq": 1.0, "refer_freq": 5.0, "min_freq": 1.0,
            "max_freq": 15.0, "input": "code", "equivalent_method": "loc",
        }
        md = build_medium_py(inputs, params)
        coeffs = compute_gmb_coefficients(md, 5.0, 1.0, 15.0)
        nz, nx = md.raw_component("lambda").shape
        self.assertEqual(coeffs["lambda"].shape, (nz, nx))
        self.assertEqual(coeffs["mu"].shape, (nz, nx))
        self.assertEqual(coeffs["wl"].shape, (2,))
        self.assertEqual(len(coeffs["Ylam"]), 2)
        self.assertEqual(len(coeffs["Ymu"]), 2)
        for n in range(2):
            self.assertEqual(coeffs["Ylam"][n].shape, (nz, nx))
            self.assertEqual(coeffs["Ymu"][n].shape, (nz, nx))
        for tensor in [coeffs["lambda"], coeffs["mu"], coeffs["wl"]] + \
                coeffs["Ylam"] + coeffs["Ymu"]:
            self.assertEqual(tensor.dtype, torch.float32)
            self.assertTrue(bool(torch.isfinite(tensor).all()))
        md.set_gmb_coeffs(coeffs)
        self.assertTrue(torch.equal(
            md.raw_component("lambda"), coeffs["lambda"]
        ))
        self.assertTrue(torch.equal(
            md.raw_component("mu"), coeffs["mu"]
        ))
        for n in range(2):
            self.assertTrue(torch.equal(
                md.raw_component(f"Ylam{n + 1}"), coeffs["Ylam"][n]
            ))
            self.assertTrue(torch.equal(
                md.raw_component(f"Ymu{n + 1}"), coeffs["Ymu"][n]
            ))


if __name__ == "__main__":
    unittest.main()
