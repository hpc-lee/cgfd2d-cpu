"""Shared text-reading helpers used by the input parsers."""

from __future__ import annotations

from typing import Iterator


class LineReader:
    """Read non-comment lines while preserving the original end-of-file behavior."""

    def __init__(self, path: str,
                 eof_message: str = "ERROR: unexpected end of source file",
                 return_empty_on_eof: bool = False):
        self._f = open(path, "r", encoding="utf-8")
        self._closed = False
        self._eof_message = eof_message
        self._return_empty_on_eof = return_empty_on_eof

    def next_line(self) -> str:
        while True:
            line = self._f.readline()
            if line == "":
                if self._return_empty_on_eof:
                    return ""
                raise ValueError(self._eof_message)
            if line[0] == "#" or line[0] == "\n":
                continue
            if line.endswith("\n"):
                line = line[:-1]
            return line

    def close(self) -> None:
        if not self._closed:
            self._f.close()
            self._closed = True


def first_non_comment_line(fname: str) -> str:
    """Return the first non-blank, non-comment stripped line of a text file."""
    with open(fname, "r", encoding="utf-8") as f:
        for line in f:
            s = line.rstrip("\r\n")
            if not s.strip() or s.startswith("#"):
                continue
            return s
    raise ValueError(f"no event name found in {fname}")


def iter_media_tokens(path: str) -> Iterator[str]:
    """Yield whitespace tokens, skipping comment/empty media-file lines."""
    with open(path, "r", encoding="utf-8") as f:
        for line in f:
            if line.startswith("#") or line.startswith("\n"):
                continue
            for tok in line.split():
                yield tok
