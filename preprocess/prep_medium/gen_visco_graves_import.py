"""Generate a Graves viscoelastic imported-medium directory (``media_px0_pz0.nc``).

The CPU solver supports Graves attenuation through ``medium.type =
"viscoelastic_iso"``, ``viscoelastic.type = "graves"``, and ``input =
"import"``.  The generated two-layer model matches the 801 x 601 example grid;
edit the constants below for a different grid or layer model.
"""

from __future__ import annotations

import sys
from pathlib import Path

import torch

_ROOT = Path(__file__).resolve().parents[2]
if str(_ROOT) not in sys.path:
    sys.path.insert(0, str(_ROOT))

from cgfd2d.io.netcdf import write_media_file

F32 = torch.float32

NX = 801
NZ = 601
X0 = 0.0
Z0 = -6000.0
DX = 10.0
DZ = 10.0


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
    qs = torch.full((NZ, NX), 20.0, dtype=F32)
    return rho.contiguous(), lam.contiguous(), mu.contiguous(), \
        qs.contiguous()


def main() -> None:
    rho, lam, mu, qs = build_model()
    out_dir = Path(__file__).resolve().parent / "visco_graves_import"
    write_media_file(
        str(out_dir),
        {"rho": rho, "lambda": lam, "mu": mu, "Qs": qs},
        NX, NZ,
    )
    print(f"wrote {out_dir / 'media_px0_pz0.nc'}")


if __name__ == "__main__":
    main()
