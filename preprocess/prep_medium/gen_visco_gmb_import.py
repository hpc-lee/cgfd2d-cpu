"""Generate a GMB viscoelastic imported-medium directory (``media_px0_pz0.nc``).

The CPU solver supports GMB viscoelasticity through ``medium.type =
"viscoelastic_iso"`` with ``input = "import"``.  The generated two-layer
model matches the 801 x 601 example grid.  Edit the grid and layer parameters
below to match a different calculation grid, then point ``medium.directory``
at the written directory.  Relaxation coefficients (``Ylam``/``Ymu``) are
computed in Python by the same routine used by the solver.
"""

from __future__ import annotations

import sys
from pathlib import Path

import torch

_ROOT = Path(__file__).resolve().parents[2]
if str(_ROOT) not in sys.path:
    sys.path.insert(0, str(_ROOT))

from cgfd2d.gmb import compute_gmb_coefficients
from cgfd2d.io.netcdf import write_media_file
from cgfd2d.medium import Medium

F32 = torch.float32

NX = 801
NZ = 601
X0 = 0.0
Z0 = -6000.0
DX = 10.0
DZ = 10.0
Q_FREQ = 1.0
NMAXWELL = 2
REF_FREQ = 5.0
MIN_FREQ = 1.0
MAX_FREQ = 15.0


def build_model():
    x = X0 + torch.arange(NX, dtype=F32) * DX
    z = Z0 + torch.arange(NZ, dtype=F32) * DZ
    xx, zz = torch.meshgrid(x, z, indexing="xy")
    upper = zz > -200.0
    vp = torch.where(upper, torch.tensor(2400.0, dtype=F32),
                     torch.tensor(3000.0, dtype=F32))
    vs = torch.where(upper, torch.tensor(1300.0, dtype=F32),
                     torch.tensor(1700.0, dtype=F32))
    rho = torch.where(upper, torch.tensor(1900.0, dtype=F32),
                      torch.tensor(2300.0, dtype=F32))
    mu = vs * vs * rho
    lam = vp * vp * rho - 2.0 * mu
    qp = torch.full((NZ, NX), 80.0, dtype=F32)
    qs = torch.full((NZ, NX), 40.0, dtype=F32)
    return rho.contiguous(), lam.contiguous(), mu.contiguous(), \
        qp.contiguous(), qs.contiguous()


def main() -> None:
    rho, lam, mu, qp, qs = build_model()
    base = Medium(
        5, NX, NZ, NX, NZ,
        {"rho": rho, "lambda": lam, "mu": mu, "Qp": qp, "Qs": qs},
        visco_kind=2, nmaxwell=NMAXWELL, visco_Qs_freq=Q_FREQ,
    )
    coeffs = compute_gmb_coefficients(base, REF_FREQ, MIN_FREQ, MAX_FREQ)
    components = {
        "rho": rho,
        "lambda": lam,
        "mu": mu,
        "Qp": qp,
        "Qs": qs,
    }
    for idx in range(NMAXWELL):
        components[f"Ylam{idx + 1}"] = coeffs["Ylam"][idx]
        components[f"Ymu{idx + 1}"] = coeffs["Ymu"][idx]
    out_dir = Path(__file__).resolve().parent / "visco_gmb_import"
    write_media_file(str(out_dir), components, NX, NZ)
    print(f"wrote {out_dir / 'media_px0_pz0.nc'}")


if __name__ == "__main__":
    main()
