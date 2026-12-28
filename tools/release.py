#!/usr/bin/env python3
"""Build the Windows package: the launcher and the game, without any data of the original.

    release.py [--output FILE]      the default is build/miniature-racers.zip

The program that link.py makes still holds a little of the original: some tables and the icon. Here those places are blanked out. micro.fill lists them, with the place in
MICRO.ENG that each comes from, and the launcher fills them in from the player's own disc.

Needs what link.py needs, plus MinGW-w64 for 32-bit Windows and its zlib (on Debian and Ubuntu
g++-mingw-w64-i686 and libz-mingw-w64-dev).
"""

import argparse
import hashlib
import re
import shutil
import struct
import subprocess
import sys
import zipfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

import decomp
import link
from decomp import ROOT, Error, Object, plain_name

BUILD = ROOT / "build" / "release"
WINDOWS = ROOT / "windows"
COMPILER = "i686-w64-mingw32-g++"
FLAGS = ["-std=c++20", "-O2", "-Wall", "-Wextra", "-Wno-cast-function-type", "-static", "-s"]

FILL_MAGIC = b"MRFILL1\0"


class ProgramFile:
    """Where the parts of a Windows program are in its file."""

    def __init__(self, data):
        header, = struct.unpack_from("<I", data, 0x3C)
        count, = struct.unpack_from("<H", data, header + 6)
        optional = header + 24
        table = optional + struct.unpack_from("<H", data, header + 20)[0]
        base, = struct.unpack_from("<I", data, optional + 28)
        self.parts = []     # (address, bytes in the file, place in the file)
        for i in range(count):
            size, address, stored, place = struct.unpack_from("<4I", data, table + i * 40 + 8)
            self.parts.append((base + address, min(size, stored), place))

    def place(self, address, size):
        """Return the place in the file of a stretch of memory."""
        for start, stored, place in self.parts:
            if start <= address and address + size <= start + stored:
                return address - start + place
        raise Error(f"0x{address:08x} is not in the program's file")


def read_map(text):
    """Return {symbol: address} from the linker's map."""
    return {m[1]: int(m[2], 16)
            for m in re.finditer(r"^ [0-9a-f]{4}:[0-9a-f]{8} +(\S+) +([0-9a-f]{8}) ", text, re.M)}


def borrowed_parts(gap, addresses, original_address):
    """Return (address in the program, address in the original, size) for each part of gap.obj."""
    parts = []
    for number, (contents, _, flags) in gap.sections.items():
        if flags & 0x80:        # memory without initial contents
            continue
        start = next(s.name for s in gap.symbols.values() if s.section == number and s.value == 0)
        if start not in addresses:
            raise Error(f"{start} is not in the map")
        parts.append((addresses[start], original_address(start), len(contents)))
    return parts


def split(program, original, parts):
    """Blank out the borrowed parts. Return (the rest, the contents of the fill file).

    parts has (place in the program, place in the original, size). A borrowed part differs from the
    original only where it holds an address, because our program is laid out differently.
    """
    rest, filled = bytearray(program), bytearray(program)
    for place, source, size in parts:
        rest[place:place + size] = bytes(size)
        filled[place:place + size] = original[source:source + size]
    changes = {}
    for place, _, size in parts:
        for at in range(place, place + size):
            if filled[at] != program[at]:
                changes[at] = program[at]
    fill = bytearray(FILL_MAGIC + hashlib.sha1(program).digest())
    fill += struct.pack("<I", len(parts))
    for part in parts:
        fill += struct.pack("<3I", *part)
    fill += struct.pack("<I", len(changes))
    for at, value in sorted(changes.items()):
        fill += struct.pack("<IB", at, value)
    return bytes(rest), bytes(fill)


def make_program():
    """Link the game and write it to the build folder as micro.part and micro.fill."""
    if not link.command_build(argparse.Namespace(original=[], output=None)):
        raise Error("the program did not link")
    program = (link.BUILD / "micro.exe").read_bytes()
    original = (decomp.HOME / "MICRO.ENG").read_bytes()
    source, image = decomp.Source(), decomp.load_image()
    resources = next(s[1] for s in image.sections if s[0] == ".rsrc")

    def original_address(name):
        if name == "original_resources":
            return resources
        if name.startswith("original_"):
            return int(name[len("original_"):], 16)
        return source.address_of(plain_name(name))

    gap = Object((link.BUILD / "gap.obj").read_bytes())
    addresses = read_map((link.BUILD / "micro.map").read_text("latin1"))
    ours, theirs = ProgramFile(program), ProgramFile(original)
    parts = [(ours.place(address, size), theirs.place(at, size), size)
             for address, at, size in borrowed_parts(gap, addresses, original_address)]
    rest, fill = split(program, original, parts)
    (BUILD / "micro.part").write_bytes(rest)
    (BUILD / "micro.fill").write_bytes(fill)
    borrowed = sum(size for _, _, size in parts)
    print(f"{borrowed:,} of {len(program):,} bytes will come from the player's copy.")


def compile_windows(output, sources, *options):
    result = subprocess.run([COMPILER, *FLAGS, "-o", str(output), *map(str, sources), *options],
                            capture_output=True, text=True)
    print(result.stderr, end="")
    if result.returncode:
        raise Error(f"{output.name} does not compile")


def make_display():
    folder = WINDOWS / "display"
    compile_windows(BUILD / "ddraw.dll", [*sorted(folder.glob("*.cpp")), folder / "ddraw.def"], "-shared",
                    "-msse2", "-mfpmath=sse",   # half the time to light the 3D models
                    "-Wl,--enable-stdcall-fixup", "-lgdi32", "-ladvapi32", "-ldxguid", "-lwinmm", "-lole32")


def make_launcher():
    folder = WINDOWS / "launcher"
    resources = BUILD / "launcher.o"
    subprocess.run(["i686-w64-mingw32-windres", "-I", str(folder), "-I", str(ROOT / "importer"),
                    str(folder / "launcher.rc"), str(resources)], check=True)
    compile_windows(BUILD / "Miniature Racers.exe", [*sorted(folder.glob("*.cpp")), resources], "-mwindows",
                    "-municode", "-DUNICODE", "-D_UNICODE", "-lz", "-lcomctl32", "-lcomdlg32", "-lole32",
                    "-luuid", "-lshell32", "-ladvapi32")


def main():
    parser = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    parser.add_argument("--output", type=Path, default=ROOT / "build" / "miniature-racers.zip")
    args = parser.parse_args()
    if not shutil.which(COMPILER):
        print(f"error: {COMPILER} is not installed", file=sys.stderr)
        return 1
    BUILD.mkdir(parents=True, exist_ok=True)
    try:
        with ThreadPoolExecutor() as pool:
            for job in [pool.submit(f) for f in (make_program, make_display, make_launcher)]:
                job.result()
    except (Error, subprocess.CalledProcessError) as error:
        print(f"error: {error}", file=sys.stderr)
        return 1
    with zipfile.ZipFile(args.output, "w", zipfile.ZIP_DEFLATED) as package:
        folder = "Miniature Racers/"
        package.write(BUILD / "Miniature Racers.exe", folder + "Miniature Racers.exe")
        for name in ("micro.part", "micro.fill", "ddraw.dll"):
            package.write(BUILD / name, f"{folder}files/{name}")
        readme = (WINDOWS / "launcher" / "README.txt").read_text("utf-8").replace("\n", "\r\n")
        package.writestr(folder + "README.txt", readme)
    print(f"Wrote {args.output}, {args.output.stat().st_size:,} bytes.")
    return 0


if __name__ == "__main__":
    sys.exit(main())
