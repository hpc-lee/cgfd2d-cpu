#!/usr/bin/env python3
"""Generate the source and station input files for this example."""
from pathlib import Path

HERE = Path(__file__).resolve().parent
INPUTS = HERE / "inputs"


def main() -> None:
    INPUTS.mkdir(parents=True, exist_ok=True)
    (INPUTS / "source.src").write_text(
        "event_example\n"
        "1\n"
        "0 1.2\n"
        "2 0\n"
        "1 0\n"
        "300 -100\n"
        "0.0 ricker 5 0.08 0 0 0 0 0 0 0 0\n"
        "1e10 1e10 0\n"
    )
    (INPUTS / "station.list").write_text(
        "5\n"
        "recv01 1 1 340.000 100.000\n"
        "recv02 1 1 370.000 100.000\n"
        "recv03 1 1 400.000 100.000\n"
        "recv04 1 1 430.000 100.000\n"
        "recv05 1 1 460.000 100.000\n"
    )
    print(f"wrote inputs under {INPUTS}")


if __name__ == "__main__":
    main()
