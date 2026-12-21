"""Elastic-isotropic station strain trace conversion."""

from __future__ import annotations

import numpy as np


def compute_strain_traces(seismo: np.ndarray, lam0: float, mu0: float):
    lam = np.float32(lam0)
    mu = np.float32(mu0)
    num = np.float32(lam + mu)
    den = float(mu) * (3.0 * float(lam) + 2.0 * float(mu))
    E1 = np.float32(float(num) / den)
    E2 = np.float32(
        -float(lam) / (2.0 * float(mu) * (3.0 * float(lam) + 2.0 * float(mu)))
    )
    E3 = np.float32(1.0 / float(mu))

    Txx = np.asarray(seismo[2], dtype=np.float32)
    Tzz = np.asarray(seismo[3], dtype=np.float32)
    Txz = np.asarray(seismo[4], dtype=np.float32)

    E0 = np.asarray(E2 * np.asarray(Txx + Tzz, dtype=np.float32),
                    dtype=np.float32)
    diff = np.float32(E2 - E1)
    Exx = np.asarray(E0 - np.asarray(diff * Txx, dtype=np.float32),
                     dtype=np.float32)
    Ezz = np.asarray(E0 - np.asarray(diff * Tzz, dtype=np.float32),
                     dtype=np.float32)
    Exz = np.asarray(0.5 * float(E3) * Txz.astype(np.float64),
                     dtype=np.float32)
    return Exx, Ezz, Exz
