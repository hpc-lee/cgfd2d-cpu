"""SAC writer reproducing the layout of src/lib/sacLib.c."""

from __future__ import annotations

import struct
from typing import Dict

import numpy as np

_SAC_HEADER_BYTES = 632
_FLOAT_COUNT = 70
_INT_COUNT = 40
_CHAR_COUNT = 192


def _init_header_bytes() -> bytearray:
    buf = bytearray(_SAC_HEADER_BYTES)
    # 70 floats initialized to -12345.0
    floats = np.full(_FLOAT_COUNT, -12345.0, dtype="<f4")
    buf[0:280] = floats.tobytes()
    # 40 ints initialized to -12345
    ints = np.full(_INT_COUNT, -12345, dtype="<i4")
    buf[280:440] = ints.tobytes()
    # 24 8-byte chunks initialized by strncpy from "-12345  ":
    # all 8-byte fields are "-12345  ", kevnm (16 bytes) is
    # "-12345  " + 8 NUL bytes.
    chunks = [b"-12345  "] * 24
    chunks[1] = b"-12345  "
    chunks[2] = b"\x00" * 8
    buf[440:632] = b"".join(chunks)
    # kstnm and kcmpnm are overwritten by strncpy(..., "-12345", 8)
    buf[440:448] = b"-12345\x00\x00"
    # kcmpnm is the 21st 8-byte chunk (offset 440 + 20*8 = 600)
    buf[600:608] = b"-12345\x00\x00"
    return buf


_BASE_HEADER = bytes(_init_header_bytes())


def write_sac(path: str, trace: np.ndarray, delta: float, stla: float,
              stel: float, npts: int | None = None) -> None:
    """Write a SAC file with the same header fields as sacExport1C1R.

    The C routine is always called with evt_x=evt_y=evt_z=evt_d=0,
    stlo=0, stdp=delta, cmpaz=cmpinc=0, nvhdr=6, iftype=1, leven=1.
    """
    data = np.asarray(trace, dtype="<f4")
    if npts is None:
        npts = int(data.size)
    else:
        data = data[:npts]

    delta32 = np.float32(delta)
    e32 = np.float32(delta32 * np.float32(npts - 1))

    header = bytearray(_BASE_HEADER)
    floats = np.frombuffer(header, dtype="<f4", count=_FLOAT_COUNT,
                           offset=0).copy()
    ints = np.frombuffer(header, dtype="<i4", count=_INT_COUNT,
                         offset=280).copy()

    floats[0] = delta32          # delta
    floats[5] = np.float32(0.0)  # b
    floats[6] = e32              # e
    floats[31] = np.float32(stla)  # stla
    floats[32] = np.float32(0.0)   # stlo
    floats[33] = np.float32(stel)  # stel
    floats[34] = delta32           # stdp (original passes dt here)
    floats[35] = np.float32(0.0)   # evla
    floats[36] = np.float32(0.0)   # evlo
    floats[37] = np.float32(0.0)   # evel
    floats[38] = np.float32(0.0)   # evdp
    floats[57] = np.float32(0.0)   # cmpaz
    floats[58] = np.float32(0.0)   # cmpinc

    ints[6] = 6    # nvhdr
    ints[9] = npts  # npts
    ints[15] = 1   # iftype = ITIME
    ints[35] = 1   # leven

    header[0:280] = floats.tobytes()
    header[280:440] = ints.tobytes()

    with open(path, "wb") as f:
        f.write(header)
        f.write(data.tobytes())
