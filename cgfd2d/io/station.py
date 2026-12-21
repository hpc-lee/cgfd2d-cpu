"""Parser for station-list files."""

from __future__ import annotations

from typing import Any, Dict, List

from ..numeric import f32
from .text import LineReader


def parse_station_file(path: str) -> List[Dict[str, Any]]:
    stations: List[Dict[str, Any]] = []
    reader = LineReader(path, return_empty_on_eof=True)
    try:
        line = reader.next_line()
        if line == "":
            raise ValueError(f"Cannot read station file {path}")
        nr = int(line.split()[0])
        for ir in range(nr):
            line = reader.next_line()
            parts = line.split()
            if len(parts) < 5:
                raise ValueError(
                    f"Invalid station line {ir} in {path}: '{line}'"
                )
            stations.append(
                {
                    "name": parts[0],
                    "is_coord": int(parts[1]),
                    "is_depth": int(parts[2]),
                    "x": float(f32(parts[3])),
                    "z": float(f32(parts[4])),
                }
            )
    finally:
        reader.close()
    return stations
