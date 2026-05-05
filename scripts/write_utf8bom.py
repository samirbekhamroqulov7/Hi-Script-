#!/usr/bin/env python3
"""
Ensure every text file produced for the "Hi Script!" project is saved as
UTF-8 with BOM. Walks the project tree and rewrites files so they begin
with the byte sequence EF BB BF if they don't already.

Skip binary types (.ico, .png, .jpg, .wav, .mp3, .dll, .exe, .pdb, .obj).
"""
from __future__ import annotations
import os
import sys

BOM = b"\xEF\xBB\xBF"
SKIP_EXT = {
    ".ico", ".png", ".jpg", ".jpeg", ".gif", ".bmp",
    ".wav", ".mp3", ".ogg",
    ".dll", ".exe", ".pdb", ".obj", ".lib", ".pch",
    ".db", ".sqlite",
}
SKIP_DIRS = {".git", ".vs", "x64", "x86", "Debug", "Release", "bin", "obj"}


def needs_bom(path: str) -> bool:
    ext = os.path.splitext(path)[1].lower()
    return ext not in SKIP_EXT


def add_bom(path: str) -> bool:
    with open(path, "rb") as fh:
        data = fh.read()
    if data.startswith(BOM):
        return False
    with open(path, "wb") as fh:
        fh.write(BOM + data)
    return True


def main(roots: list[str]) -> int:
    changed = 0
    total = 0
    for root in roots:
        for dirpath, dirnames, filenames in os.walk(root):
            dirnames[:] = [d for d in dirnames if d not in SKIP_DIRS]
            for name in filenames:
                full = os.path.join(dirpath, name)
                if not needs_bom(full):
                    continue
                total += 1
                if add_bom(full):
                    changed += 1
    print(f"BOM applied to {changed}/{total} text files")
    return 0


if __name__ == "__main__":
    roots = sys.argv[1:] or ["."]
    sys.exit(main(roots))
