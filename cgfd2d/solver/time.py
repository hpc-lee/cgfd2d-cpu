"""Time-step resolution and related logging helpers."""

from __future__ import annotations

import numpy as np

import cgfd2d_cpu as cpu

from ..config.models import SimulationConfig
from .progress import log_detail, log_diagnostic, log_info

CFL_ESTIMATE = 1.3


def _keep_three_digits(dt: float) -> np.float32:
    """Keep three significant digits using C %4.3e and str[4]='0'."""
    s = f"{float(np.float32(dt)):.3e}"
    if len(s) > 4:
        s = s[:4] + "0" + s[5:]
    return np.float32(float(s))


def resolve_time(cfg: SimulationConfig, gd: cpu.Grid, md: cpu.Medium,
                 verbose: int = 1):
    dt = np.float32(cfg.size_of_time_step)
    twl = np.float32(cfg.time_window_length)
    t0 = np.float32(cfg.time_start)
    nt_total = int(cfg.number_of_time_steps) + 1

    if int(cfg.check_stability) == 1:
        log_info("   estimate time step ...", verbose)
        est = md.estimate_dtmax(gd, float(np.float32(CFL_ESTIMATE)))
        dtmax = np.float32(est["dtmax"])
        log_info(
            "-> dtmax=%f, Vp=%f, L=%f, i=%d, k=%d"
            % (
                float(dtmax),
                float(np.float32(est["Vp"])),
                float(np.float32(est["L"])),
                int(est["i"]),
                int(est["k"]),
            ),
            verbose,
        )
        if dtmax <= 0.0:
            raise RuntimeError("ERROR: maximum dt <= 0, stop running")
        if dt < 0.0:
            dt = _keep_three_digits(float(dtmax))
            q = np.float32(twl / dt)
            nt_total = int(float(q) + 0.5)
            log_info(
                "-> Set dt       = %f according to maximum allowed value"
                % float(dt),
                verbose,
            )
            log_info("-> Set nt_total = %d" % nt_total, verbose)
        if dtmax < dt:
            raise RuntimeError(
                "Serious Error: dt=%f > dtmax=%f, stop!"
                % (float(dt), float(dtmax))
            )
    else:
        if dt < 0.0:
            raise RuntimeError(
                "size_of_time_step < 0 requires check_stability == 1"
            )
    log_detail(
        f"time settings: dt={float(dt):g}, t0={float(t0):g}, "
        f"nt_total={nt_total}, time_window_length={float(twl):g}",
        verbose,
    )
    log_diagnostic(
        f"stability settings: check_stability={cfg.check_stability}, "
        f"CFL={CFL_ESTIMATE}",
        verbose,
    )
    return dt, t0, nt_total
