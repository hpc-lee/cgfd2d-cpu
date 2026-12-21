"""Consistency tests for compile-time media policies and boundary handling.

These tests are self-contained: they use small synthetic grids and temporary
input files, and do not depend on any benchmark directory.
"""

from __future__ import annotations

import glob
import json
import os
import tempfile
import unittest

import numpy as np
from netCDF4 import Dataset

from cgfd2d import _core
from cgfd2d import config, solver


MEDIUM_KINDS = {
    "acoustic_iso": 1,
    "elastic_iso": 2,
    "elastic_vti": 3,
    "elastic_aniso": 4,
}


def _write_source(path: str, kind: str) -> None:
    if kind == "force":
        source = {
            "event": "evt_force",
            "coordinate_type": "physical",
            "depth_from_surface": False,
            "mechanism": "force",
            "stf": {"type": "analytic", "length": 0.2},
            "sources": [{
                "x": 140.0,
                "z": -110.0,
                "tstart": 0.0,
                "wavelet": {"type": "ricker", "coefficients": [5.0, 0.06]},
                "force": {"x": 1e8, "z": 0.5e8},
            }],
        }
    elif kind == "discrete":
        values = []
        for it in range(31):
            t = it * 0.002
            u = (t - 0.03) * 2.0 * np.pi * 8.0
            values.append(
                float(1e8 * (1.0 - 0.5 * u * u) * np.exp(-0.25 * u * u))
            )
        source = {
            "event": "evt_discrete",
            "coordinate_type": "physical",
            "depth_from_surface": False,
            "mechanism": "moment",
            "stf": {"type": "discrete", "dt": 0.002, "nt": 31},
            "sources": [{
                "x": 140.0,
                "z": -110.0,
                "tstart": 0.0,
                "samples": {
                    "moment_xx": values,
                    "moment_zz": values,
                    "moment_xz": [0.0] * 31,
                },
            }],
        }
    else:
        source = {
            "event": "evt_analytic",
            "coordinate_type": "physical",
            "depth_from_surface": False,
            "mechanism": "moment",
            "stf": {"type": "analytic", "length": 0.2},
            "sources": [{
                "x": 140.0,
                "z": -110.0,
                "tstart": 0.0,
                "wavelet": {"type": "ricker", "coefficients": [5.0, 0.06]},
                "moment": {"xx": 1e8, "zz": 1e8, "xz": 0.0},
            }],
        }
    with open(path, "w", encoding="utf-8") as f:
        json.dump(source, f)


def _write_station(path: str) -> None:
    data = {
        "coordinate_type": "physical",
        "depth_from_surface": False,
        "stations": [{"name": "sta1", "x": 160.0, "z": -110.0}],
    }
    with open(path, "w", encoding="utf-8") as f:
        json.dump(data, f)


def _write_media_nc(directory: str, components: dict, ni: int, nk: int) -> None:
    os.makedirs(directory, exist_ok=True)
    path = os.path.join(directory, "media_px0_pz0.nc")
    with Dataset(path, "w", format="NETCDF3_CLASSIC") as ds:
        ds.createDimension("i", ni)
        ds.createDimension("k", nk)
        for name, value in components.items():
            var = ds.createVariable(name, "f4", ("k", "i"))
            var[:] = np.asarray(value, dtype=np.float32).reshape(nk, ni)
        ds.setncattr("count_of_physical_points",
                     np.array([ni, nk], dtype=np.int32))


def _boundary_blocks(mode: str):
    if mode == "interior":
        return {
            "x_left": {"type": "none"},
            "x_right": {"type": "none"},
            "z_bottom": {"type": "none"},
            "z_top": {"type": "none"},
        }
    if mode == "free":
        return {
            "x_left": {"type": "none"},
            "x_right": {"type": "none"},
            "z_bottom": {"type": "none"},
            "z_top": {"type": "free"},
        }
    if mode == "pml":
        cf = {
            "type": "cfspml",
            "number_of_layers": 5,
            "alpha_max": 3.14,
            "beta_max": 2.0,
            "ref_vel": 3000.0,
        }
        return {
            "x_left": cf,
            "x_right": cf,
            "z_bottom": cf,
            "z_top": {"type": "free"},
        }
    raise ValueError(mode)


def _base_raw(td: str, medium_type: str, boundary_mode: str,
              source_kind: str, input_method: str = "code",
              import_dir: str = None):
    ni, nk = 31, 23
    src = os.path.join(td, "source.json")
    sta = os.path.join(td, "station.json")
    if not os.path.exists(src):
        _write_source(src, source_kind)
    if not os.path.exists(sta):
        _write_station(sta)
    input_map = {
        "code": "code", "import": "import",
        "infile_layer": "layer", "infile_grid": "grid",
    }
    input_name = input_map.get(input_method, input_method)
    medium = {"type": medium_type, "input": input_name}
    if input_name == "import":
        medium["directory"] = import_dir
    if medium_type.startswith("visco"):
        medium["type"] = "viscoelastic_iso"
        medium["viscoelastic"] = {
            "type": "gmb",
            "Qs_freq": 1.0,
            "number_of_maxwell": 1,
            "reference_frequency": 5.0,
            "min_frequency": 1.0,
            "max_frequency": 15.0,
        }
    raw = {
        "grid": {
            "shape": [ni, nk],
            "type": "cartesian",
            "origin": [0.0, -220.0],
            "spacing": [10.0, 10.0],
        },
        "metric": {"type": "calculate"},
        "time": {
            "dt": 0.002,
            "steps": 3,
            "check_stability": False,
        },
        "boundaries": _boundary_blocks(boundary_mode),
        "medium": medium,
        "source": {"file": src},
        "stations": {"file": sta},
        "receiver_lines": [],
        "snapshots": [],
        "output": {
            "directory": td,
            "export_grid": False,
            "export_metric": False,
            "export_medium": False,
        },
    }
    return raw


def _run_raw(raw: dict):
    cfg = config.parse_config(raw)
    return solver.run_simulation(cfg)


def _read_station_seismo(td, cmp_names):
    path = glob.glob(os.path.join(td, "*.stations.nc"))[0]
    with Dataset(path, "r") as ds:
        return np.asarray(
            [ds[name][:, 0] for name in cmp_names], dtype=np.float64
        )


class TestPolicyConstitutiveRelations(unittest.TestCase):
    """Pointwise comparison against independent direct formulas."""

    def setUp(self):
        rng = np.random.default_rng(12345)
        self.n = 12
        shape = (self.n,)
        self.xix, self.xiz, self.ztx, self.ztz = (
            rng.uniform(0.5, 1.5, shape).astype(np.float32) for _ in range(4)
        )
        self.DxVx, self.DzVx, self.DxVz, self.DzVz = (
            rng.normal(size=shape).astype(np.float32) for _ in range(4)
        )
        self.DxTxx, self.DzTxx, self.DxTzz, self.DzTzz, self.DxTxz, self.DzTxz = (
            rng.normal(size=shape).astype(np.float32) for _ in range(6)
        )
        self.DxP, self.DzP = (
            rng.normal(size=shape).astype(np.float32) for _ in range(2)
        )
        self.packed = np.stack([
            self.xix, self.xiz, self.ztx, self.ztz,
            self.DxVx, self.DzVx, self.DxVz, self.DzVz,
            self.DxTxx, self.DzTxx, self.DxTzz, self.DzTzz,
            self.DxTxz, self.DzTxz, self.DxP, self.DzP,
        ], axis=1).astype(np.float32)
        self.m1, self.m2 = (
            rng.uniform(0.5, 1.5, shape).astype(np.float32) for _ in range(2)
        )
        self.D1Vx, self.D1Vz = (
            rng.normal(size=shape).astype(np.float32) for _ in range(2)
        )
        self.D1Txx, self.D1Tzz, self.D1Txz = (
            rng.normal(size=shape).astype(np.float32) for _ in range(3)
        )
        self.D1P = rng.normal(size=shape).astype(np.float32)
        self.dir_packed = np.stack([
            self.m1, self.m2, self.D1Vx, self.D1Vz,
            self.D1Txx, self.D1Tzz, self.D1Txz, self.D1P,
        ], axis=1).astype(np.float32)

    def test_elastic_iso_formulas(self):
        lam = np.full(self.n, 9.0e9, dtype=np.float32)
        mu = np.full(self.n, 5.0e9, dtype=np.float32)
        slw = np.full(self.n, 1.0 / 2200.0, dtype=np.float32)
        coeffs = {"lam": lam, "mu": mu, "slw": slw}
        out = _core._policy_interior_rates(MEDIUM_KINDS["elastic_iso"], coeffs, self.packed)
        lam2mu = lam.astype(np.float64) + 2.0 * mu.astype(np.float64)
        xix, xiz, ztx, ztz = map(lambda a: a.astype(np.float64),
                                 (self.xix, self.xiz, self.ztx, self.ztz))
        DxVx, DzVx, DxVz, DzVz = map(lambda a: a.astype(np.float64),
                                     (self.DxVx, self.DzVx, self.DxVz, self.DzVz))
        DxTxx, DzTxx, DxTzz, DzTzz, DxTxz, DzTxz = map(
            lambda a: a.astype(np.float64),
            (self.DxTxx, self.DzTxx, self.DxTzz, self.DzTzz, self.DxTxz, self.DzTxz))
        hVx_ref = slw.astype(np.float64) * (xix * DxTxx + xiz * DxTxz +
                                            ztx * DzTxx + ztz * DzTxz)
        hVz_ref = slw.astype(np.float64) * (xix * DxTxz + xiz * DxTzz +
                                            ztx * DzTxz + ztz * DzTzz)
        hTxx_ref = lam2mu * (xix * DxVx + ztx * DzVx) + \
            lam.astype(np.float64) * (xiz * DxVz + ztz * DzVz)
        hTzz_ref = lam2mu * (xiz * DxVz + ztz * DzVz) + \
            lam.astype(np.float64) * (xix * DxVx + ztx * DzVx)
        hTxz_ref = mu.astype(np.float64) * (xiz * DxVx + xix * DxVz +
                                            ztz * DzVx + ztx * DzVz)
        np.testing.assert_allclose(out["hVx"], hVx_ref, rtol=2e-6, atol=1e-8)
        np.testing.assert_allclose(out["hVz"], hVz_ref, rtol=2e-6, atol=1e-8)
        np.testing.assert_allclose(out["hTxx"], hTxx_ref, rtol=2e-6, atol=1e-5)
        np.testing.assert_allclose(out["hTzz"], hTzz_ref, rtol=2e-6, atol=1e-5)
        np.testing.assert_allclose(out["hTxz"], hTxz_ref, rtol=2e-6, atol=1e-5)

        dout = _core._policy_directional_rates(
            MEDIUM_KINDS["elastic_iso"], coeffs, self.dir_packed)
        m1 = self.m1.astype(np.float64)
        m2 = self.m2.astype(np.float64)
        D1Vx = self.D1Vx.astype(np.float64)
        D1Vz = self.D1Vz.astype(np.float64)
        D1Txx = self.D1Txx.astype(np.float64)
        D1Tzz = self.D1Tzz.astype(np.float64)
        D1Txz = self.D1Txz.astype(np.float64)
        np.testing.assert_allclose(
            dout["hVx"], slw * (m1 * D1Txx + m2 * D1Txz), rtol=2e-6, atol=1e-8)
        np.testing.assert_allclose(
            dout["hVz"], slw * (m1 * D1Txz + m2 * D1Tzz), rtol=2e-6, atol=1e-8)
        np.testing.assert_allclose(
            dout["hTxx"], lam2mu * m1 * D1Vx + lam * m2 * D1Vz,
            rtol=2e-6, atol=1e-5)
        np.testing.assert_allclose(
            dout["hTzz"], lam * m1 * D1Vx + lam2mu * m2 * D1Vz,
            rtol=2e-6, atol=1e-5)
        np.testing.assert_allclose(
            dout["hTxz"], mu * (m2 * D1Vx + m1 * D1Vz),
            rtol=2e-6, atol=1e-5)

    def test_elastic_vti_and_aniso_formulas(self):
        c11 = np.full(self.n, 2.5e10, dtype=np.float32)
        c13 = np.full(self.n, 9.0e9, dtype=np.float32)
        c33 = np.full(self.n, 2.0e10, dtype=np.float32)
        c55 = np.full(self.n, 7.0e9, dtype=np.float32)
        slw = np.full(self.n, 1.0 / 2200.0, dtype=np.float32)
        coeffs = {"c11": c11, "c13": c13, "c33": c33, "c55": c55, "slw": slw}
        out = _core._policy_interior_rates(MEDIUM_KINDS["elastic_vti"], coeffs, self.packed)
        xix, xiz, ztx, ztz = map(lambda a: a.astype(np.float64),
                                 (self.xix, self.xiz, self.ztx, self.ztz))
        DxVx, DzVx, DxVz, DzVz = map(lambda a: a.astype(np.float64),
                                     (self.DxVx, self.DzVx, self.DxVz, self.DzVz))
        hTxx_ref = c11 * xix * DxVx + c13 * xiz * DxVz + c11 * ztx * DzVx + c13 * ztz * DzVz
        hTzz_ref = c13 * xix * DxVx + c33 * xiz * DxVz + c13 * ztx * DzVx + c33 * ztz * DzVz
        hTxz_ref = c55 * xiz * DxVx + c55 * xix * DxVz + c55 * ztz * DzVx + c55 * ztx * DzVz
        np.testing.assert_allclose(out["hTxx"], hTxx_ref, rtol=2e-6, atol=1e-5)
        np.testing.assert_allclose(out["hTzz"], hTzz_ref, rtol=2e-6, atol=1e-5)
        np.testing.assert_allclose(out["hTxz"], hTxz_ref, rtol=2e-6, atol=1e-5)

        c15 = np.full(self.n, 1.2e9, dtype=np.float32)
        c35 = np.full(self.n, 0.8e9, dtype=np.float32)
        acoeffs = dict(coeffs, c15=c15, c35=c35)
        aout = _core._policy_interior_rates(
            MEDIUM_KINDS["elastic_aniso"], acoeffs, self.packed)
        aTxx = (c11 * xix + c15 * xiz) * DxVx + \
               (c15 * xix + c13 * xiz) * DxVz + \
               (c11 * ztx + c15 * ztz) * DzVx + \
               (c15 * ztx + c13 * ztz) * DzVz
        aTzz = (c13 * xix + c35 * xiz) * DxVx + \
               (c35 * xix + c33 * xiz) * DxVz + \
               (c13 * ztx + c35 * ztz) * DzVx + \
               (c35 * ztx + c33 * ztz) * DzVz
        aTxz = (c15 * xix + c55 * xiz) * DxVx + \
               (c55 * xix + c35 * xiz) * DxVz + \
               (c15 * ztx + c55 * ztz) * DzVx + \
               (c55 * ztx + c35 * ztz) * DzVz
        np.testing.assert_allclose(aout["hTxx"], aTxx, rtol=2e-6, atol=1e-5)
        np.testing.assert_allclose(aout["hTzz"], aTzz, rtol=2e-6, atol=1e-5)
        np.testing.assert_allclose(aout["hTxz"], aTxz, rtol=2e-6, atol=1e-5)

    def test_acoustic_scalar_plane_wave_derivatives(self):
        rho = 2000.0
        kappa_v = 4.5e9
        slw = np.full(self.n, 1.0 / rho, dtype=np.float32)
        kappa = np.full(self.n, kappa_v, dtype=np.float32)
        coeffs = {"slw": slw, "kappa": kappa}
        out = _core._policy_interior_rates(
            MEDIUM_KINDS["acoustic_iso"], coeffs, self.packed)
        xix, xiz, ztx, ztz = map(lambda a: a.astype(np.float64),
                                 (self.xix, self.xiz, self.ztx, self.ztz))
        DxVx, DzVx, DxVz, DzVz = map(lambda a: a.astype(np.float64),
                                     (self.DxVx, self.DzVx, self.DxVz, self.DzVz))
        DxP, DzP = map(lambda a: a.astype(np.float64), (self.DxP, self.DzP))
        np.testing.assert_allclose(
            out["hVx"], -(1.0 / rho) * (xix * DxP + ztx * DzP),
            rtol=2e-6, atol=1e-9)
        np.testing.assert_allclose(
            out["hVz"], -(1.0 / rho) * (xiz * DxP + ztz * DzP),
            rtol=2e-6, atol=1e-9)
        np.testing.assert_allclose(
            out["hP"], -kappa_v * (xix * DxVx + ztx * DzVx + xiz * DxVz +
                                   ztz * DzVz),
            rtol=2e-6, atol=1e-5)
        # Analytic plane-wave derivatives with identity metric.
        kx, kz = 0.02, -0.015
        theta = np.linspace(0.0, 1.0, self.n)
        p0, v0 = 1.0e3, 2.0e-1
        DxP_a = -p0 * kx * np.sin(theta)
        DzP_a = -p0 * kz * np.sin(theta)
        DxVx_a = v0 * kx * np.cos(theta)
        DzVz_a = v0 * kz * np.cos(theta)
        packed = np.zeros((self.n, 16), dtype=np.float32)
        packed[:, 0] = 1.0
        packed[:, 3] = 1.0
        packed[:, 4] = DxVx_a
        packed[:, 7] = DzVz_a
        packed[:, 14] = DxP_a
        packed[:, 15] = DzP_a
        aout = _core._policy_interior_rates(
            MEDIUM_KINDS["acoustic_iso"], coeffs, packed)
        np.testing.assert_allclose(
            aout["hVx"], -(1.0 / rho) * DxP_a, rtol=2e-5, atol=1e-9)
        np.testing.assert_allclose(
            aout["hVz"], -(1.0 / rho) * DzP_a, rtol=2e-5, atol=1e-9)
        np.testing.assert_allclose(
            aout["hP"], -kappa_v * (DxVx_a + DzVz_a), rtol=2e-5, atol=1e-5)


class TestMediaBoundarySourceMatrix(unittest.TestCase):
    """Parameterized matrix: medium x boundary x source."""

    def test_medium_boundary_source_matrix(self):
        media = ["elastic_iso", "elastic_vti", "elastic_aniso", "acoustic_iso"]
        boundaries = ["interior", "free", "pml"]
        sources = ["analytic", "discrete", "force"]
        for medium_type in media:
            for boundary in boundaries:
                for source_kind in sources:
                    with self.subTest(medium=medium_type, boundary=boundary,
                                      source=source_kind):
                        with tempfile.TemporaryDirectory() as td:
                            raw = _base_raw(td, medium_type, boundary,
                                            source_kind)
                            res = _run_raw(raw)
                            self.assertTrue(res["receivers"])
                            seismo = _read_station_seismo(
                                td, res["cmp_names"])
                            self.assertTrue(np.all(np.isfinite(seismo)))
                            self.assertGreater(float(np.max(np.abs(seismo))),
                                               0.0)


class TestDegenerateMediaEquivalence(unittest.TestCase):
    """Degenerate media must agree under all boundary modes."""

    def _run_import(self, td, medium_type, boundary, components):
        media_dir = os.path.join(td, medium_type + "_media")
        _write_media_nc(media_dir, components, 31, 23)
        raw = _base_raw(td, medium_type, boundary, "analytic",
                        input_method="import", import_dir=media_dir)
        return _run_raw(raw)

    def test_vti_isotropic_degenerate_matches_iso(self):
        kappa = 4.5e9
        mu = 2.0e10
        lam = kappa - 2.0 * mu / 3.0
        rho = 2200.0
        vp2 = (lam + 2.0 * mu) / rho
        vs2 = mu / rho
        iso = {
            "rho": np.full((23, 31), rho, dtype=np.float32),
            "lambda": np.full((23, 31), lam, dtype=np.float32),
            "mu": np.full((23, 31), mu, dtype=np.float32),
        }
        vti = {
            "rho": iso["rho"],
            "c11": np.full((23, 31), rho * vp2, dtype=np.float32),
            "c13": np.full((23, 31), lam, dtype=np.float32),
            "c33": np.full((23, 31), rho * vp2, dtype=np.float32),
            "c55": np.full((23, 31), rho * vs2, dtype=np.float32),
        }
        for boundary in ("interior", "free", "pml"):
            with self.subTest(boundary=boundary):
                with tempfile.TemporaryDirectory() as td1, \
                        tempfile.TemporaryDirectory() as td2:
                    r_iso = self._run_import(td1, "elastic_iso", boundary, iso)
                    r_vti = self._run_import(td2, "elastic_vti", boundary, vti)
                    a = _read_station_seismo(td1, r_iso["cmp_names"])
                    b = _read_station_seismo(td2, r_vti["cmp_names"])
                    scale = max(float(np.max(np.abs(a))), 1e-30)
                    self.assertLessEqual(float(np.max(np.abs(a - b))) / scale,
                                         2e-5)

    def test_aniso_vti_degenerate_matches_vti(self):
        rho = 2200.0
        c11 = 3.2e10
        c33 = 2.8e10
        c13 = 1.0e10
        c55 = 7.5e9
        vti = {
            "rho": np.full((23, 31), rho, dtype=np.float32),
            "c11": np.full((23, 31), c11, dtype=np.float32),
            "c13": np.full((23, 31), c13, dtype=np.float32),
            "c33": np.full((23, 31), c33, dtype=np.float32),
            "c55": np.full((23, 31), c55, dtype=np.float32),
        }
        aniso = dict(vti)
        aniso["c15"] = np.zeros((23, 31), dtype=np.float32)
        aniso["c35"] = np.zeros((23, 31), dtype=np.float32)
        for boundary in ("interior", "free", "pml"):
            with self.subTest(boundary=boundary):
                with tempfile.TemporaryDirectory() as td1, \
                        tempfile.TemporaryDirectory() as td2:
                    r_vti = self._run_import(td1, "elastic_vti", boundary, vti)
                    r_an = self._run_import(td2, "elastic_aniso", boundary,
                                            aniso)
                    a = _read_station_seismo(td1, r_vti["cmp_names"])
                    b = _read_station_seismo(td2, r_an["cmp_names"])
                    scale = max(float(np.max(np.abs(a))), 1e-30)
                    self.assertLessEqual(float(np.max(np.abs(a - b))) / scale,
                                         2e-5)


if __name__ == "__main__":
    unittest.main()
