"""Plot receiver-line seismograms stored in SAC files."""

from __future__ import annotations

import os

import matplotlib.pyplot as plt
import numpy as np

from ..io.sac import read_sac
from ._shared import event_name
from ..config import load_config


def draw_seismo_line(parfnm: str, output_dir: str, lineid: int = 1,
                     varnm: str = "Vx", flag_print: int = 0,
                     out_dir: str = ".", include_t0: bool = False,
                     show: bool = False):
    cfg = load_config(parfnm)
    if lineid < 1 or lineid > len(cfg.receiver_lines):
        raise ValueError(
            f"lineid {lineid} out of range "
            f"1..{len(cfg.receiver_lines)}"
        )
    lineprefix = event_name(cfg.source_file)

    line = cfg.receiver_lines[lineid - 1]
    linenm = line.name
    ni, nk = cfg.grid.shape
    valid_seq = [
        ipt for ipt in range(int(line.count))
        if 0 <= line.start[0] + ipt * line.increment[0] < ni
        and 0 <= line.start[1] + ipt * line.increment[1] < nk
    ]
    if not valid_seq:
        raise ValueError(
            f"receiver line {linenm!r} has no points inside the grid"
        )

    # SAC traces start at step 1 (no t=0 sample); times come from the SAC header.
    seismodata = None
    seismot = None
    for row, seq in enumerate(valid_seq):
        sacnm = os.path.join(
            output_dir, f"{lineprefix}.{linenm}.no{seq}.{varnm}.sac"
        )
        sac = read_sac(sacnm)
        y = sac.data.astype(float)
        t = sac.t
        if include_t0:
            # Prepend the unsaved t=0 zero sample.
            y = np.concatenate(([0.0], y))
            t = float(cfg.time.start) + np.arange(len(y)) * float(sac.delta)
        ymax = np.max(y)
        if ymax != 0.0:
            data_row = y / ymax
        else:
            data_row = y
        if seismodata is None:
            seismodata = np.zeros((len(valid_seq), len(t)), dtype=float)
            seismot = np.zeros((len(valid_seq), len(t)), dtype=float)
        seismodata[row, :] = data_row
        seismot[row, :] = t

    nrec = len(valid_seq)
    scl = np.max(np.abs(seismodata))
    ytickincre = 10
    fig, ax = plt.subplots()
    fig.patch.set_facecolor("white")
    for irec in range(nrec):
        ax.plot(seismot[irec, :], seismodata[irec, :] + irec * (2 * scl), "b")
    ax.set_xlabel("Time (s)")
    ax.set_ylabel("Receiver ID")
    ax.set_title(f"{varnm} at No.{lineid} Receiver Line ({linenm})")
    tick_idx = np.arange(0, nrec, ytickincre)
    ax.set_yticks(tick_idx * (2 * scl))
    ax.set_yticklabels([str(valid_seq[i] + 1) for i in tick_idx])
    ax.set_ylim(-2 * (2 * scl), (nrec + 1) * (2 * scl))

    if flag_print:
        os.makedirs(out_dir, exist_ok=True)
        fig.set_size_inches(400 / 72, 1200 / 72)
        fig.savefig(
            os.path.join(out_dir, f"{varnm}_line_no{lineid}.png"), dpi=100
        )

    if show:
        plt.show()
    return fig, ax, seismodata, seismot
