"""MPI regression test for station interpolation in a process corner cell."""

from __future__ import annotations

import glob
import json
import os
import shutil
import subprocess
import sys
import tempfile
import unittest

import numpy as np
from netCDF4 import Dataset

from cgfd2d.parallel import make_partition


REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
MPIRUN = shutil.which("mpirun")
try:
    import mpi4py  # noqa: F401
    HAVE_MPI4PY = True
except ImportError:
    HAVE_MPI4PY = False


@unittest.skipUnless(
    MPIRUN and HAVE_MPI4PY, "mpirun and mpi4py are required"
)
class TestMPICornerStation(unittest.TestCase):
    def test_station_in_process_corner_cell_matches_serial(self):
        # For 2x3 process grid, process (0,1) has both a right and a top
        # neighbor; its top-right cell needs the diagonal neighbor's corner.
        ni, nk = 21, 61
        part = make_partition((ni, nk), 6, boundaries=None)
        self.assertEqual((part.npx, part.npz), (2, 3))
        gi0, gk0, lni, lnk = part.block(0, 1)
        ci, ck = gi0 + lni - 1, gk0 + lnk - 1
        self.assertEqual((ci, ck), (10, 40))

        dx = dz = 10.0
        with tempfile.TemporaryDirectory() as td:
            source_path = os.path.join(td, "source.json")
            station_path = os.path.join(td, "station.json")
            with open(source_path, "w", encoding="utf-8") as f:
                json.dump({
                    "event": "evt_corner",
                    "coordinate_type": "physical",
                    "depth_from_surface": False,
                    "mechanism": "moment",
                    "stf": {"type": "analytic", "length": 0.12},
                    "sources": [{
                        "x": 8.5 * dx, "z": 38.5 * dz, "tstart": 0.0,
                        "wavelet": {
                            "type": "ricker", "coefficients": [20.0, 0.01],
                        },
                        "moment": {"xx": 1e8, "zz": 1e8, "xz": 0.0},
                    }],
                }, f)
            with open(station_path, "w", encoding="utf-8") as f:
                json.dump({
                    "coordinate_type": "physical",
                    "depth_from_surface": False,
                    "stations": [{
                        "name": "corner",
                        "x": (ci + 0.9) * dx,
                        "z": (ck + 0.9) * dz,
                    }],
                }, f)
            base = {
                "grid": {
                    "shape": [ni, nk], "type": "cartesian",
                    "origin": [0.0, 0.0], "spacing": [dx, dz],
                },
                "metric": {"type": "calculate"},
                "time": {
                    "dt": 0.001, "steps": 40, "start": 0.0,
                    "check_stability": False,
                },
                "boundaries": {
                    side: {"type": "none"} for side in (
                        "x_left", "x_right", "z_bottom", "z_top"
                    )
                },
                "medium": {"type": "elastic_iso", "input": "code"},
                "source": {"file": source_path},
                "stations": {"file": station_path},
                "receiver_lines": [],
                "snapshots": [],
                "output": {
                    "export_grid": False, "export_metric": False,
                    "export_medium": False,
                },
            }
            cfg_dirs = {}
            for tag in ("serial", "mpi"):
                out_dir = os.path.join(td, tag)
                cfg_dirs[tag] = out_dir
                cfg = json.loads(json.dumps(base))
                cfg["output"]["directory"] = out_dir
                cfg_path = os.path.join(td, f"{tag}.json")
                with open(cfg_path, "w", encoding="utf-8") as f:
                    json.dump(cfg, f)
                cmd = [sys.executable, "-m", "cgfd2d", cfg_path]
                if tag == "mpi":
                    cmd = [MPIRUN, "-np", "6"] + cmd
                proc = subprocess.run(
                    cmd, cwd=REPO, capture_output=True, text=True,
                    timeout=120,
                )
                self.assertEqual(
                    proc.returncode, 0,
                    f"{tag} failed:\n{proc.stdout}\n{proc.stderr}",
                )
            serial_files = glob.glob(
                os.path.join(cfg_dirs["serial"], "*.stations.nc")
            )
            mpi_files = glob.glob(
                os.path.join(cfg_dirs["mpi"], "*.stations.nc")
            )
            self.assertEqual(len(serial_files), 1)
            self.assertEqual(len(mpi_files), 1)
            with Dataset(serial_files[0]) as ds_serial, Dataset(
                mpi_files[0]
            ) as ds_mpi:
                for name in (
                    "time", "Vx", "Vz", "Txx", "Tzz", "Txz",
                ):
                    s = np.asarray(ds_serial.variables[name][:])
                    p = np.asarray(ds_mpi.variables[name][:])
                    self.assertTrue(
                        np.array_equal(s, p),
                        f"station variable {name} differs: "
                        f"max diff {float(np.max(np.abs(s - p)))}",
                    )
                txx = np.asarray(ds_mpi.variables["Txx"][:])
                self.assertGreater(float(np.max(np.abs(txx))), 0.0)


if __name__ == "__main__":
    unittest.main()
