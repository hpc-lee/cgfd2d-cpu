"""Elastic-isotropic station strain trace conversion."""

from __future__ import annotations

import numpy as np


def compute_strain_traces(seismo: np.ndarray, lam0: float, mu0: float):
    lam = np.float32(lam0)
    mu = np.float32(mu0)
    one = np.float32(1.0)
    two = np.float32(2.0)
    three = np.float32(3.0)
    lam_term = three * lam + two * mu
    E1 = np.float32((lam + mu) / (mu * lam_term))
    E2 = np.float32(-lam / (two * mu * lam_term))
    E3 = np.float32(one / mu)

    Txx = np.asarray(seismo[2], dtype=np.float32)
    Tzz = np.asarray(seismo[3], dtype=np.float32)
    Txz = np.asarray(seismo[4], dtype=np.float32)

    E0 = np.asarray(E2 * (Txx + Tzz), dtype=np.float32)
    diff = np.float32(E2 - E1)
    Exx = np.asarray(E0 - diff * Txx, dtype=np.float32)
    Ezz = np.asarray(E0 - diff * Tzz, dtype=np.float32)
    Exz = np.asarray(np.float32(0.5) * E3 * Txz, dtype=np.float32)
    return Exx, Ezz, Exz
