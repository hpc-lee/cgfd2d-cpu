"""Domain decomposition and MPI process-grid helpers for 2D runs.

The decomposition follows the reference 3D implementation: PML layers are
added to the interior point count before the average is taken, the remainder
is assigned to lower-numbered processes, and boundary processes subtract the
PML layers on their physical sides.  Each process owns a contiguous block in
x and z; solver arrays add ``nghosts`` (3) layers on every side.
"""

from __future__ import annotations

from dataclasses import dataclass
from typing import Dict, Iterable, Optional, Tuple


NGHOSTS = 3


@dataclass(frozen=True)
class AxisPartition:
    total: int
    pml_low: int
    pml_high: int
    nprocs: int
    ngosts: int
    starts: Tuple[int, ...]
    sizes: Tuple[int, ...]

    def local(self, coord: int) -> Tuple[int, int]:
        """Return ``(global_start, size)`` for process coordinate ``coord``."""
        return self.starts[coord], self.sizes[coord]

    def owner(self, global_index: int) -> int:
        if not (0 <= global_index < self.total):
            raise ValueError(
                f"global index {global_index} outside axis [0,{self.total})"
            )
        for coord, (s, n) in enumerate(zip(self.starts, self.sizes)):
            if s <= global_index < s + n:
                return coord
        raise AssertionError("partition does not cover global index")


def _axis_partition(total: int, pml_low: int, pml_high: int,
                    nprocs: int, nghosts: int = NGHOSTS) -> AxisPartition:
    if total <= 0:
        raise ValueError(f"grid size must be > 0, got {total}")
    if nprocs <= 0:
        raise ValueError(f"process count must be > 0, got {nprocs}")
    if pml_low < 0 or pml_high < 0:
        raise ValueError("PML layer counts must be >= 0")
    effective = total + pml_low + pml_high
    avg, rem = divmod(effective, nprocs)
    min_points = 2 * nghosts
    if avg < min_points:
        raise ValueError(
            f"cannot split axis of {total} points over {nprocs} processes: "
            f"average {avg} < {min_points} (2*nghosts)"
        )
    if avg < pml_low or avg < pml_high:
        raise ValueError(
            f"cannot split axis of {total} points over {nprocs} processes: "
            f"average {avg} < PML layers ({pml_low},{pml_high})"
        )
    sizes = []
    for coord in range(nprocs):
        n = avg
        if coord == 0:
            n -= pml_low
        if coord == nprocs - 1:
            n -= pml_high
        if coord < rem:
            n += 1
        if n < min_points:
            raise ValueError(
                f"process {coord} on axis of {total} points gets {n} "
                f"points (< {min_points})"
            )
        if coord == 0 and n < pml_low:
            raise ValueError(
                f"process 0 on axis of {total} points gets {n} points "
                f"(< PML layers {pml_low})"
            )
        if coord == nprocs - 1 and n < pml_high:
            raise ValueError(
                f"last process on axis of {total} points gets {n} points "
                f"(< PML layers {pml_high})"
            )
        sizes.append(n)
    starts = []
    cursor = 0
    for n in sizes:
        starts.append(cursor)
        cursor += n
    if cursor != total:
        raise AssertionError(
            f"partition sizes [{sizes}] sum to {cursor}, expected {total}"
        )
    return AxisPartition(
        total=total,
        pml_low=pml_low,
        pml_high=pml_high,
        nprocs=nprocs,
        ngosts=nghosts,
        starts=tuple(starts),
        sizes=tuple(sizes),
    )


@dataclass(frozen=True)
class Partition:
    global_ni: int
    global_nk: int
    npx: int
    npz: int
    x: AxisPartition
    z: AxisPartition

    @property
    def nprocs(self) -> int:
        return self.npx * self.npz

    def rank(self, ix: int, iz: int) -> int:
        return ix + self.npx * iz

    def coords(self, rank: int) -> Tuple[int, int]:
        if not 0 <= rank < self.nprocs:
            raise ValueError(f"rank {rank} outside [0,{self.nprocs})")
        return rank % self.npx, rank // self.npx

    def block(self, ix: int, iz: int) -> Tuple[int, int, int, int]:
        xi0, xni = self.x.local(ix)
        zk0, znk = self.z.local(iz)
        return xi0, zk0, xni, znk

    def neighbors(self, ix: int, iz: int) -> Dict[str, Optional[int]]:
        def at(cx: int, cz: int) -> Optional[int]:
            if cx < 0 or cx >= self.npx or cz < 0 or cz >= self.npz:
                return None
            return self.rank(cx, cz)

        return {
            "x_low": at(ix - 1, iz),
            "x_high": at(ix + 1, iz),
            "z_low": at(ix, iz - 1),
            "z_high": at(ix, iz + 1),
        }

    def owner(self, gi: int, gk: int) -> int:
        ix = self.x.owner(gi)
        iz = self.z.owner(gk)
        return self.rank(ix, iz)


def pml_layers_from_boundaries(boundaries) -> Tuple[Tuple[int, int], Tuple[int, int]]:
    """Extract ``((x_low, x_high), (z_low, z_high))`` CFSPML layer counts."""
    def layers(side) -> int:
        if getattr(side, "type", "none") == "cfspml":
            return int(side.number_of_layers)
        return 0

    return (
        (layers(boundaries.x_left), layers(boundaries.x_right)),
        (layers(boundaries.z_bottom), layers(boundaries.z_top)),
    )


def make_partition(shape: Tuple[int, int], nprocs: int,
                   boundaries=None, process_grid: Optional[Tuple[int, int]] = None,
                   nghosts: int = NGHOSTS) -> Partition:
    """Build a Cartesian x/z decomposition for ``shape=(ni, nk)``."""
    ni, nk = int(shape[0]), int(shape[1])
    if shape[0] <= 0 or shape[1] <= 0:
        raise ValueError(f"grid shape must be positive, got {shape}")
    if nprocs <= 0:
        raise ValueError(f"process count must be > 0, got {nprocs}")
    if boundaries is None:
        pml_x = (0, 0)
        pml_z = (0, 0)
    else:
        pml_x, pml_z = pml_layers_from_boundaries(boundaries)
    if process_grid is None:
        npx, npz = select_process_grid(ni, nk, nprocs, pml_x, pml_z,
                                       nghosts=nghosts)
    else:
        npx, npz = int(process_grid[0]), int(process_grid[1])
        if npx <= 0 or npz <= 0 or npx * npz != nprocs:
            raise ValueError(
                f"process grid {process_grid} must be positive and multiply "
                f"to {nprocs}"
            )
    xpart = _axis_partition(ni, pml_x[0], pml_x[1], npx, nghosts=nghosts)
    zpart = _axis_partition(nk, pml_z[0], pml_z[1], npz, nghosts=nghosts)
    return Partition(
        global_ni=ni,
        global_nk=nk,
        npx=npx,
        npz=npz,
        x=xpart,
        z=zpart,
    )


def select_process_grid(ni: int, nk: int, nprocs: int,
                        pml_x: Tuple[int, int] = (0, 0),
                        pml_z: Tuple[int, int] = (0, 0),
                        nghosts: int = NGHOSTS) -> Tuple[int, int]:
    """Choose the valid factorization with the smallest halo seam length.

    Among valid ``npx * npz = nprocs`` choices, the one minimizing
    ``(npx-1)*nk + (npz-1)*ni`` is selected; ties prefer a more square
    process grid and then the larger x factor.  A factorization is valid only
    if the axis partition constraints hold for both axes.
    """
    best = None
    for npx in range(1, nprocs + 1):
        if nprocs % npx != 0:
            continue
        npz = nprocs // npx
        try:
            _axis_partition(ni, pml_x[0], pml_x[1], npx, nghosts=nghosts)
            _axis_partition(nk, pml_z[0], pml_z[1], npz, nghosts=nghosts)
        except ValueError:
            continue
        seams = (npx - 1) * nk + (npz - 1) * ni
        score = (seams, abs(npx - npz), -npx)
        if best is None or score < best[0]:
            best = (score, (npx, npz))
    if best is None:
        raise ValueError(
            f"cannot decompose grid ({ni},{nk}) over {nprocs} processes "
            f"with PML layers x={pml_x}, z={pml_z}"
        )
    return best[1]
