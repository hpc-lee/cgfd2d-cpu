"""Elastic-isotropic station strain trace conversion."""

from __future__ import annotations

import torch


def compute_strain_traces(seismo: torch.Tensor, lam0: float, mu0: float):
    lam = torch.tensor(lam0, dtype=torch.float32)
    mu = torch.tensor(mu0, dtype=torch.float32)
    one = torch.tensor(1.0, dtype=torch.float32)
    two = torch.tensor(2.0, dtype=torch.float32)
    three = torch.tensor(3.0, dtype=torch.float32)
    lam_term = three * lam + two * mu
    E1 = (lam + mu) / (mu * lam_term)
    E2 = -lam / (two * mu * lam_term)
    E3 = one / mu

    seismo = torch.as_tensor(seismo, dtype=torch.float32)
    Txx = seismo[2]
    Tzz = seismo[3]
    Txz = seismo[4]

    E0 = E2 * (Txx + Tzz)
    diff = E2 - E1
    Exx = E0 - diff * Txx
    Ezz = E0 - diff * Tzz
    Exz = torch.tensor(0.5, dtype=torch.float32) * E3 * Txz
    return Exx, Ezz, Exz
