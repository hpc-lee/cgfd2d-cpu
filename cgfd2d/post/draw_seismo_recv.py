"""Plot station seismograms stored in SAC files."""

from __future__ import annotations

import os

import matplotlib.pyplot as plt
import numpy as np

from ..config import load_config
from ..io.sac import read_sac
from ..io.station import parse_station_file
from ._shared import event_name


def draw_seismo_recv(parfnm: str, output_dir: str, varnm: str = "Vx",
                     startid: int = 1, endid: int | None = None,
                     flag_print: int = 0, out_dir: str = ".",
                     include_t0: bool = False, show: bool = False):
    cfg = load_config(parfnm)
    if not cfg.station_file:
        raise ValueError("configuration does not define a station file")
    recvprefix = event_name(cfg.source_file)

    stations = parse_station_file(cfg.station_file)
    n_station = len(stations)
    if endid is None:
        endid = n_station
    if endid > n_station or startid < 1 or startid > endid:
        raise ValueError(
            f"station file has only {n_station} stations, need "
            f"range {startid}..{endid}"
        )

    # SAC traces start at step 1 (no t=0 sample); times come from the SAC header.
    seismodata_list = []
    seismot_list = []
    for irec in range(startid, endid + 1):
        recvnm = stations[irec - 1]["name"]
        sacnm = os.path.join(
            output_dir, f"{recvprefix}.{recvnm}.{varnm}.sac"
        )
        sac = read_sac(sacnm)
        y = sac.data.astype(float)
        t = sac.t
        if include_t0:
            # Prepend the unsaved t=0 zero sample.
            y = np.concatenate(([0.0], y))
            t = float(cfg.time.start) + np.arange(len(y)) * float(sac.delta)
        maxabs = np.max(np.abs(y))
        if maxabs > 0.0:
            y = y / maxabs
        seismodata_list.append(y)
        seismot_list.append(t)

    seismodata = np.column_stack(seismodata_list)
    seismot = np.column_stack(seismot_list)

    figs = []
    for iplot, irec in enumerate(range(startid, endid + 1)):
        fig = plt.figure(iplot + 1)
        fig.patch.set_facecolor("white")
        plt.plot(seismot[:, iplot], seismodata[:, iplot], "b", linewidth=1.0)
        plt.xlabel("Time (s)")
        plt.ylabel("Amplitude")
        plt.title(f"{varnm} recv No.{irec}")
        if flag_print:
            os.makedirs(out_dir, exist_ok=True)
            fig.set_size_inches(800 / 72, 400 / 72)
            fig.savefig(
                os.path.join(out_dir, f"{varnm}_rec_no{irec}.png"), dpi=100
            )
        figs.append(fig)

    if show:
        plt.show()
    return figs, seismodata, seismot
