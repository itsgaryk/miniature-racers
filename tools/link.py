#!/usr/bin/env python3
"""Link the source into a Windows program, filling the gaps from your own copy of the game.

    link.py build [--output FILE] [--original NAME ...]
    link.py missing

The program is linked by Visual C++ 4.1's own linker from four parts:

  1. the functions and variables in src/
  2. gap.obj, which this tool makes from ~/.mm3/MICRO.ENG: the variables that src/ does not
     define, and the icon
  3. platform/, which is new code and not part of the original: it replaces what today's Windows
     no longer has, and adds what the original never had. A function of the game that it defines
     too is taken from there, not from src/. A file in platform/inside/ is compiled as the end of
     the unit of the same name, for what only that unit can reach
  4. the libraries: the C runtime, DirectX, Smacker and Windows

Part 2 holds data of the original game, so neither gap.obj nor the program may be committed or
shared. Both stay in build/, which Git ignores.

Every function comes from the source, also one marked STUB: it is not byte-identical, but it has to
behave the same. To find the function that causes a fault, take some from the original instead:

  --original NAME   a function, a unit (all its stubs), or "stubs" (all of them)

`missing` prints what gap.obj has to supply.

Run tools/setup.sh once first.
"""

import argparse
import bisect
import collections
import re
import shutil
import struct
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

import decomp
from decomp import HOME, ROOT, Error, Object, REL_DIR32, REL_REL32, plain_name

BUILD = ROOT / "build" / "link"
PLATFORM = ROOT / "platform"
TOOLS = HOME / "msvc-4.10-6038"
SDK = HOME / "dxsdk-6.0"

SYSTEM_LIBRARIES = ["libc.lib", "kernel32.lib", "user32.lib", "gdi32.lib", "advapi32.lib",
                    "ole32.lib", "winmm.lib"]
SDK_LIBRARIES = ["ddraw.lib", "dsound.lib", "dinput.lib", "dxguid.lib"]

REL_DIR32NB = 7
EXTERNAL, STATIC, FUNCTION_TYPE = 2, 3, 0x20
COMDAT = 0x1000

# Section flags: contents, access and alignment
CODE = 0x60500020           # code, execute and read, 16-byte alignment
CONSTANTS = 0x40500040      # initialised data, read
DATA = 0xC0500040           # initialised data, read and write
MEMORY = 0xC0500080         # uninitialised data, read and write

# Functions that can't come from the original: its code holds the distance from g_race to
# g_menuState as a plain number, which is wrong in a program linked anew.
FIXED_DISTANCE = ["sub_414cc0", "sub_414de0"]

# A saved state (platform/state.c) holds the game's variables and what it allocates. So all units
# allocate from memory that the state knows, and their variables lie together, except for these
# units, whose variables belong to Windows: the window, DirectX and the music player.
ALLOCATION = ["/Dmalloc=StateAlloc", "/Dfree=StateFree"]
NOT_IN_STATE = ["winmain", "directx", "music"]
# Of the new code in platform/, only this belongs to the race: the pause screen has icons in it.
PLATFORM_IN_STATE = ["platform_pause"]
STATE_SECTIONS = {".data": ".data$g", ".bss": ".bss$g"}


def run_tool(name, *arguments):
    """Run one of the Visual C++ programs in the build folder. Return its messages."""
    result = subprocess.run(["wine", str(TOOLS / "BIN" / name), *arguments], cwd=BUILD,
                            env=decomp.tool_environment(), capture_output=True, timeout=600)
    return result.returncode, result.stdout.decode("latin1").replace("\r", "")


# ---------------------------------------------------------------------------------------------
# Libraries
# ---------------------------------------------------------------------------------------------

def library_symbols(path):
    """Return the names in a library's symbol index."""
    data = path.read_bytes()
    if data[:8] != b"!<arch>\n":
        raise Error(f"{path} is not a library")
    count, = struct.unpack_from(">I", data, 68)
    size = int(data[56:66])
    names = data[72 + count * 4:68 + size].split(b"\0")
    return [name.decode("latin1") for name in names[:count]]


def make_smacker_library(symbols):
    """Make an import library for smackw32.dll, which the game imports by ordinal."""
    ordinals = {name: key.split("#")[1] for key, name in decomp.ORDINAL_NAMES.items()}
    exports = []
    for symbol in sorted(symbols):
        name = plain_name(symbol)
        if name.startswith("__imp_") and name[6:] in ordinals:
            exports.append(f"    {symbol[7:]} @{ordinals[name[6:]]} NONAME")
    (BUILD / "smackw32.def").write_text("LIBRARY SMACKW32\nEXPORTS\n" + "\n".join(exports) + "\n")
    code, output = run_tool("lib.exe", "/nologo", "/machine:ix86", "/def:smackw32.def", "/out:smackw32.lib")
    if code:
        raise Error(output)


# ---------------------------------------------------------------------------------------------
# Object files
# ---------------------------------------------------------------------------------------------

class ObjectWriter:
    """Builds a COFF object."""

    def __init__(self):
        self.sections = []      # (name, contents or size, relocations, flags)
        self.symbols = {}       # name: (value, section number, type)
        self.order = {}

    def section(self, name, contents, flags):
        """Add a section and return (its number, its list of relocations)."""
        relocations = []
        self.sections.append((name, contents, relocations, flags))
        return len(self.sections), relocations

    def define(self, name, value, section, kind=0):
        self.symbols[name] = (value, section, kind)

    def index(self, name):
        """Return the index of a symbol. One that is never defined becomes an external reference."""
        return self.order.setdefault(name, len(self.order))

    def bytes(self):
        for name in self.symbols:
            self.index(name)
        strings = bytearray(4)

        def short(name):
            raw = name.encode("latin1")
            if len(raw) <= 8:
                return raw.ljust(8, b"\0")
            strings.extend(raw + b"\0")
            return struct.pack("<II", 0, len(strings) - len(raw) - 1)

        headers, body = bytearray(), bytearray()
        start = 20 + 40 * len(self.sections)
        for name, contents, relocations, flags in self.sections:
            uninitialised = isinstance(contents, int)
            size = contents if uninitialised else len(contents)
            data_at = 0 if uninitialised else start + len(body)
            if not uninitialised:
                body += contents
            if len(relocations) > 0xFFFF:
                raise Error(f"section {name} has too many relocations")
            relocations_at = start + len(body) if relocations else 0
            for offset, symbol, kind in relocations:
                body += struct.pack("<IIH", offset, self.index(symbol), kind)
            headers += struct.pack("<8sIIIIIIHHI", name.encode(), 0, 0, size, data_at, relocations_at,
                                   0, len(relocations), 0, flags)
        table = bytearray()
        for name in self.order:
            value, section, kind = self.symbols.get(name, (0, 0, 0))
            table += struct.pack("<8sIhHBB", short(name), value, section, kind, EXTERNAL, 0)
        struct.pack_into("<I", strings, 0, len(strings))
        header = struct.pack("<HHIIIHH", 0x14C, len(self.sections), 0, start + len(body),
                             len(self.order), 0, 0)
        return bytes(header + headers + body + table + strings)


def drop_functions(data, names):
    """Return an object with these functions' definitions turned into external references."""
    data = bytearray(data)
    table, count = struct.unpack_from("<II", data, 8)
    obj, sections = Object(bytes(data)), set()
    for index, symbol in obj.symbols.items():
        if symbol.section > 0 and symbol.storage == EXTERNAL and plain_name(symbol.name) in names:
            sections.add(symbol.section)
            struct.pack_into("<Ih", data, table + index * 18 + 8, 0, 0)
    for section in sections:        # without its symbol the section can no longer be a COMDAT
        at = 20 + (section - 1) * 40 + 36
        flags, = struct.unpack_from("<I", data, at)
        struct.pack_into("<I", data, at, flags & ~COMDAT)
    return bytes(data)


# ---------------------------------------------------------------------------------------------
# The source
# ---------------------------------------------------------------------------------------------

def compile_source(source):
    """Compile every unit. Return {unit: object file contents}."""
    BUILD.mkdir(parents=True, exist_ok=True)

    def compile_one(unit):
        path = source.files[unit]
        text = f'#include "../../{source.rel(path)}"\n'
        if path.suffix == ".cpp":
            # The headers do not say extern "C" yet, and most units that call these are C.
            text = f'extern "C" {{\n{text}}}\n'
        inside = PLATFORM / "inside" / path.name
        if inside.exists():
            text += f'#include "../../platform/inside/{path.name}"\n'
        wrapper = f"{unit}{path.suffix}"
        (BUILD / wrapper).write_text(text)
        (BUILD / f"{unit}.obj").unlink(missing_ok=True)
        extra = next(u["flags"] for u in source.units if u["unit"] == unit).split()
        _, output = run_tool("cl.exe", *decomp.FLAGS, *extra, *ALLOCATION, "/I..\\..\\include", wrapper)
        if not (BUILD / f"{unit}.obj").exists():
            raise Error(f"{unit} does not compile\n{output}")
        return (BUILD / f"{unit}.obj").read_bytes()

    with ThreadPoolExecutor() as pool:
        return dict(zip(source.files, pool.map(compile_one, source.files)))


def compile_platform():
    """Compile the files of platform/. Return the names of the objects."""
    objects = []
    for path in sorted(PLATFORM.glob("*.c")):
        name = f"platform_{path.stem}.obj"
        (BUILD / name).unlink(missing_ok=True)
        _, output = run_tool("cl.exe", *decomp.FLAGS, "/I..\\..\\include", f"/Fo{name}",
                             f"..\\..\\platform\\{path.name}")
        if not (BUILD / name).exists():
            raise Error(f"{path.name} does not compile\n{output}")
        objects.append(name)
    return objects


def drop_replaced(units, replacements):
    """Take the functions that platform/ defines anew out of the units' objects."""
    names = set()
    for name in replacements:
        obj = Object((BUILD / name).read_bytes())
        names |= {plain_name(s.name) for s in obj.symbols.values() if s.section > 0 and s.storage == EXTERNAL}
    for unit in units:
        path = BUILD / f"{unit}.obj"
        path.write_bytes(drop_functions(path.read_bytes(), names))


def set_apart(data):
    """Move an object's variables to the sections of a saved state.

    Return (the object, {name: size} of the variables for which the linker reserves memory).
    """
    data = bytearray(data)
    table, = struct.unpack_from("<I", data, 8)
    obj, reserved = Object(bytes(data)), {}
    for number in obj.sections:
        at = 20 + (number - 1) * 40
        name = data[at:at + 8].rstrip(b"\0").decode("latin1")
        if name in STATE_SECTIONS:
            data[at:at + 8] = STATE_SECTIONS[name].encode().ljust(8, b"\0")
    for index, symbol in obj.symbols.items():
        if symbol.section == 0 and symbol.storage == EXTERNAL and symbol.value:
            reserved[symbol.name] = symbol.value
            struct.pack_into("<I", data, table + index * 18 + 8, 0)
    return bytes(data), reserved


def memory_object(sizes, address_of):
    """Make the object with the variables that set_apart left out, and marks around the state."""
    writer = ObjectWriter()
    for section, flags, names in ((".data", DATA, "Data"), (".bss", MEMORY, "Memory")):
        for part, name in (("$f", "First"), ("$h", "Last")):
            contents = 16 if flags == MEMORY else bytes(16)
            number, _ = writer.section(section + part, contents, flags)
            writer.define(f"_g_state{names}{name}", 0, number)
    size, places = 0, {}
    for name in sorted(sizes, key=lambda n: (address_of(plain_name(n)) or 0, n)):
        size = (size + 15) & ~15
        places[name] = size
        size += sizes[name]
    number, _ = writer.section(STATE_SECTIONS[".bss"], size, MEMORY)
    for name, place in places.items():
        writer.define(name, place, number)
    return writer.bytes()


def gather_state(units, address_of):
    """Put the variables that a saved state holds next to each other. Write state.obj."""
    sizes, defined = {}, set()
    for unit in [*units, *PLATFORM_IN_STATE]:
        path = BUILD / f"{unit}.obj"
        if unit not in NOT_IN_STATE:
            data, reserved = set_apart(path.read_bytes())
            path.write_bytes(data)
            for name, size in reserved.items():
                sizes[name] = max(size, sizes.get(name, 0))
        defined |= {s.name for s in Object(path.read_bytes()).symbols.values()
                    if s.section > 0 and s.storage == EXTERNAL}
    sizes = {name: size for name, size in sizes.items() if name not in defined}
    (BUILD / "state.obj").write_bytes(memory_object(sizes, address_of))


class Program:
    """Everything the objects define and need, by address in the original."""

    def __init__(self, image, source, objects):
        self.image, self.source = image, source
        self.starts = sorted(source.functions)
        self.defined = {}       # address: (symbol, size)
        self.needed = collections.defaultdict(set)      # address: symbols
        self.unknown = collections.defaultdict(set)     # symbol without an address: units
        self.private = {}       # address: unit, for variables that a unit keeps to itself
        self.problems = []
        needed_by = collections.defaultdict(set)
        names = set()
        for unit, data in objects.items():
            obj = Object(data)
            for symbol in obj.symbols.values():
                if symbol.name[:1] in ".$" or symbol.name.startswith("??"):
                    continue
                address = source.address_of(plain_name(symbol.name))
                if symbol.section > 0 and symbol.storage == EXTERNAL:
                    names.add(symbol.name)
                    if address is not None:
                        size = obj.extent(symbol) - symbol.value
                        if address >= image.code_end:
                            size = obj.variable_size(symbol, image.read(address, size))
                        self.defined[address] = (symbol.name, size)
                elif symbol.section > 0 and symbol.storage == STATIC and address is not None:
                    self.private[address] = (unit, plain_name(symbol.name))
                elif symbol.section == 0 and symbol.storage == EXTERNAL and symbol.value:
                    names.add(symbol.name)      # uninitialised: the linker reserves `value` bytes
                    if address is not None:
                        self.defined[address] = (symbol.name, symbol.value)
                elif symbol.section == 0 and symbol.storage == EXTERNAL:
                    needed_by[symbol.name].add(unit)
        for name, units in sorted(needed_by.items()):
            if name in names:
                continue
            address = source.address_of(plain_name(name))
            if address is None or name.startswith("__imp_"):
                self.unknown[name] |= units
            else:
                self.needed[address].add(name)
                if address in self.defined:
                    self.problems.append(f"{', '.join(sorted(units))}: calls {name}, but it is "
                                         f"defined as {self.defined[address][0]}")
        for address, (unit, name) in sorted(self.private.items()):
            if address in self.needed:
                self.problems.append(f"{unit}: {name} is static, but other units use it")
        self.gap = [a for a in self.starts if a not in self.defined and a not in self.private
                    and source.functions[a]["status"] not in ("library", "excluded")]

    def is_library(self, address):
        return self.source.functions[address]["status"] in ("library", "excluded")


# ---------------------------------------------------------------------------------------------
# The gap object
# ---------------------------------------------------------------------------------------------

class GapObject:
    """Takes from the original executable what the source does not define."""

    def __init__(self, program, libraries):
        import capstone
        self.engine = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
        self.program, self.image = program, program.image
        self.relocated = set(self.image.relocations)
        self.libraries = libraries      # {plain name: symbol}
        self.writer = ObjectWriter()
        self.problems = []
        self.blocks = []                # (start, end, name of the symbol at the start)
        self.entries = self._entries()
        self._memory()
        for address in program.gap:
            self._function(address)
        self._resources()

    def _entries(self):
        """Return {function: places inside it that are called from outside}.

        Such a place is a function of its own that functions.csv does not list yet.
        """
        program, image = self.program, self.image
        gap, entries = set(program.gap), collections.defaultdict(set)
        sizes = {a: int(program.source.functions[a]["size"]) for a in program.gap}

        def note(at, value):
            start = program.starts[max(bisect.bisect_right(program.starts, value) - 1, 0)]
            if start not in gap or value in (start, *entries[start]) or value >= start + sizes[start]:
                return False
            if start <= at < start + sizes[start]:
                return False
            entries[start].add(value)
            return True

        for at in image.relocations:
            note(at, image.u32(at))
        waiting = list(program.gap)
        while waiting:
            address = waiting.pop()
            for at, value in self.calls(address, sizes[address], entries[address]):
                if note(at, value):
                    waiting.append(program.starts[bisect.bisect_right(program.starts, value) - 1])
        for address, places in sorted(entries.items()):
            for place in sorted(places):
                self.problems.append(f"0x{place:08x} is a function of its own inside 0x{address:08x}; "
                                     "add it to functions.csv")
        return entries

    # -- addresses to symbols

    def refer(self, address, where):
        """Return (symbol, offset) for an address in the original."""
        program, image = self.program, self.image
        if address in image.imports:
            return self._library("__imp_" + image.imports[address], where)
        if address < image.code_end:
            return self._code(address, where)
        starts = sorted(program.defined)
        i = bisect.bisect_right(starts, address) - 1
        if i >= 0 and address < starts[i] + program.defined[starts[i]][1]:
            return program.defined[starts[i]][0], address - starts[i]
        for start, end, name in self.blocks:
            if start <= address < end:
                return name, address - start
        self.problems.append(f"{where}: nothing is known about 0x{address:08x}")
        return None

    def _code(self, address, where):
        program = self.program
        if address in program.defined:
            return program.defined[address][0], 0
        if address in program.private:
            unit, name = program.private[address]
            self.problems.append(f"{where}: needs {name}, which is static in {unit}")
            return None
        start = program.starts[max(bisect.bisect_right(program.starts, address) - 1, 0)]
        row = program.source.functions[start]
        if program.is_library(start):
            if start == address:
                return self._library(re.sub("^_", "", row["name"]), where)
            self.problems.append(f"{where}: refers to the inside of {row['name']}")
            return None
        if start in program.defined:
            self.problems.append(f"{where}: refers to the inside of {program.defined[start][0]}")
            return None
        return self.name(start), address - start

    def _library(self, name, where):
        symbol = self.libraries.get(name)
        if symbol is None:
            self.problems.append(f"{where}: no library has {name}")
            return None
        return symbol, 0

    def name(self, address):
        """Return the symbol for a function that comes from the original."""
        return min(self.program.needed.get(address, ()), default=f"original_{address:06x}")

    def _put(self, contents, relocations, offset, kind, target):
        """Write a reference into a section."""
        if target is None:
            struct.pack_into("<I", contents, offset, 0)
            return
        symbol, addend = target
        struct.pack_into("<I", contents, offset, addend & 0xFFFFFFFF)
        relocations.append((offset, symbol, kind))

    # -- variables

    def _memory(self):
        """Copy the variables that src/ does not define.

        Code of the original may reach any of them from a neighbour. When there is some, lay all of
        them out as the original does, in three blocks.
        """
        image, program = self.image, self.program
        self.variables = sorted(a for a in program.defined if a >= image.code_end)
        sections = [s for s in image.sections if s[0] in (".rdata", ".data")]
        spans = []
        for name, start, size, stored in sections:
            stored = min(size, stored)
            flags = CONSTANTS if name == ".rdata" else DATA
            spans.append((name, start, start + stored, flags))
            if size > stored:
                spans.append((".bss", start + stored, start + size, MEMORY))
        if not program.gap:
            spans = self._borrowed(spans)
        self.blocks = [(start, end, f"original_{start:06x}") for _, start, end, _ in spans]
        found = []
        for (name, start, end, flags), (_, _, label) in zip(spans, self.blocks):
            stored = flags != MEMORY
            contents = bytearray(image.read(start, end - start)) if stored else end - start
            if stored:
                self._leave_out(start, end, contents)
            number, relocations = self.writer.section(name, contents, flags)
            self.writer.define(label, 0, number)
            found.append((start, end, number, contents, relocations))
        for address, names in program.needed.items():
            for start, end, number, _, _ in found:
                if start <= address < end and address not in program.defined:
                    for name in names:
                        self.writer.define(name, address - start, number)
        for start, end, _, contents, relocations in found:
            if isinstance(contents, int):
                continue
            for at in self.image.relocations:
                if start <= at < end and not self._is_defined(at):
                    self._variable(at, at - start, contents, relocations)

    def _borrowed(self, spans):
        """Return only the parts of the spans that src/ uses, or that such a part points to."""
        image, program = self.image, self.program
        ends = sorted({*self.variables, *program.needed, *(end for _, _, end, _ in spans)})
        waiting = [a for a in program.needed if a >= image.code_end and a not in program.defined]
        parts = {}
        while waiting:
            address = waiting.pop()
            span = next((s for s in spans if s[1] <= address < s[2]), None)
            if span is None or address in parts or self._is_defined(address):
                continue
            end = ends[bisect.bisect_right(ends, address)]
            parts[address] = (span[0], address, end, span[3])
            waiting += [image.u32(at) for at in image.relocations if address <= at < end]
        return [parts[address] for address in sorted(parts)]

    def _is_defined(self, address):
        """Return whether a variable that src/ defines holds this address."""
        i = bisect.bisect_right(self.variables, address) - 1
        return i >= 0 and address < self.variables[i] + self.program.defined[self.variables[i]][1]

    def _leave_out(self, start, end, contents):
        """Clear the values of the variables that src/ defines, since nothing uses this copy."""
        for address in self.variables:
            if start <= address < end:
                size = min(self.program.defined[address][1], end - address)
                contents[address - start:address - start + size] = bytes(size)

    def _variable(self, at, offset, contents, relocations):
        """Fill in a variable that holds an address."""
        value, program = self.image.u32(at), self.program
        if value < self.image.code_end:
            start = program.starts[max(bisect.bisect_right(program.starts, value) - 1, 0)]
            if program.is_library(start):
                struct.pack_into("<I", contents, offset, 0)     # the C runtime's own variables
                return
        self._put(contents, relocations, offset, REL_DIR32, self.refer(value, f"variable 0x{at:08x}"))

    # -- functions

    def _function(self, address):
        size = int(self.program.source.functions[address]["size"])
        contents = bytearray(self.image.read(address, size))
        number, relocations = self.writer.section(".text", contents, CODE)
        for name in self.program.needed.get(address, ()) or [self.name(address)]:
            self.writer.define(name, 0, number, FUNCTION_TYPE)
        own = self.name(address)
        where = f"original 0x{address:08x}"
        first = bisect.bisect_left(self.image.relocations, address)
        for at in self.image.relocations[first:]:
            if at >= address + size:
                break
            value = self.image.u32(at)
            inside = address <= value < address + size
            target = (own, value - address) if inside else self.refer(value, f"{where}+0x{at - address:x}")
            self._put(contents, relocations, at - address, REL_DIR32, target)
        for at, value in self.calls(address, size, self.entries[address]):
            target = self.refer(value, f"{where}+0x{at - address:x}")
            self._put(contents, relocations, at - address, REL_REL32, target)

    def calls(self, address, size, entries):
        """Return (place, target) for every relative call or jump that leaves the function.

        Follows the code from its entry points, because the tables behind it do not disassemble.
        """
        end = address + size
        found, seen, waiting = {}, set(), [address, *entries]
        while waiting:
            at = waiting.pop()
            while address <= at < end and at not in seen:
                seen.add(at)
                step = next(self.engine.disasm(self.image.read(at, 16), at, 1), None)
                if step is None:
                    self.problems.append(f"original 0x{address:08x}+0x{at - address:x}: cannot read the code")
                    break
                jump = step.mnemonic.startswith("j") or step.mnemonic.startswith("loop")
                if (jump or step.mnemonic == "call") and re.fullmatch(r"0x[0-9a-f]+", step.op_str):
                    target = int(step.op_str, 16)
                    if address <= target < end:
                        waiting.append(target)
                    else:
                        found[at + step.size - 4] = target
                table = re.search(r"\*4 \+ (0x[0-9a-f]+)\]", step.op_str)
                if step.mnemonic == "jmp" and table:
                    entry = int(table[1], 16)
                    while entry in self.relocated and address <= self.image.u32(entry) < end:
                        waiting.append(self.image.u32(entry))
                        entry += 4
                if step.mnemonic in ("ret", "jmp", "int3"):
                    break
                at += step.size
        return sorted(found.items())

    # -- resources

    def _resources(self):
        """Copy the icon and the other resources, whose directory holds addresses in the program."""
        section = next((s for s in self.image.sections if s[0] == ".rsrc"), None)
        if section is None:
            return
        _, start, size, _ = section
        contents = bytearray(self.image.read(start, size))
        # Without the $01 the linker fails with "Internal error during ZeroPad".
        number, relocations = self.writer.section(".rsrc$01", contents, CONSTANTS)
        self.writer.define("original_resources", 0, number)
        waiting = [0]
        while waiting:
            at = waiting.pop()
            named, numbered = struct.unpack_from("<HH", contents, at + 12)
            for i in range(named + numbered):
                child, = struct.unpack_from("<I", contents, at + 16 + i * 8 + 4)
                if child >> 31:
                    waiting.append(child & 0x7FFFFFFF)
                    continue
                offset = struct.unpack_from("<I", contents, child)[0] + self.image.base - start
                self._put(contents, relocations, child, REL_DIR32NB, ("original_resources", offset))


# ---------------------------------------------------------------------------------------------
# Commands
# ---------------------------------------------------------------------------------------------

def named_functions(source, names):
    """Return the names of the functions that NAME arguments stand for."""
    marked = {m.name for m in source.marked if m.kind != "GLOBAL"}
    chosen = set()
    for name in names:
        if name == "stubs" or name in source.files:
            chosen |= {m.name for m in source.marked if m.kind == "STUB"
                       and (name == "stubs" or m.path == source.files[name])}
        elif name in marked:
            chosen.add(name)
        else:
            raise Error(f"no source for {name}")
    return chosen


def prepare(original):
    """Compile the source and make gap.obj. Return (the program, the gap object, the units)."""
    image, source = decomp.load_image(), decomp.Source()
    if source.problems:
        raise Error("\n".join(source.problems))
    fixed = [name for name in FIXED_DISTANCE if name in original]
    if fixed:
        raise Error(f"{fixed[0]} can't come from the original, see FIXED_DISTANCE")
    original = named_functions(source, original) - set(FIXED_DISTANCE)
    objects = compile_source(source)
    if original:
        objects = {unit: drop_functions(data, original) for unit, data in objects.items()}
        for unit, data in objects.items():
            (BUILD / f"{unit}.obj").write_bytes(data)
    program = Program(image, source, objects)
    make_smacker_library(program.unknown)
    libraries = {}
    for path in [*(TOOLS / "LIB" / n for n in SYSTEM_LIBRARIES),
                 *(SDK / "lib" / n for n in SDK_LIBRARIES), BUILD / "smackw32.lib"]:
        for symbol in library_symbols(path):
            libraries.setdefault(plain_name(symbol), symbol)
    return program, GapObject(program, libraries), list(objects)


def command_build(args):
    program, gap, units = prepare(args.original)
    for problem in program.problems + gap.problems:
        print(f"problem: {problem}")
    (BUILD / "gap.obj").write_bytes(gap.writer.bytes())
    (BUILD / "micro.exe").unlink(missing_ok=True)
    replacements = compile_platform()
    drop_replaced(units, replacements)
    gather_state(units, program.source.address_of)
    libraries = [f"Z:{SDK}/lib/{n}".replace("/", "\\") for n in SDK_LIBRARIES]
    (BUILD / "link.rsp").write_text("\n".join([
        "/nologo", "/machine:ix86", "/subsystem:windows,4.0", "/map:micro.map", "/out:micro.exe",
        "/nodefaultlib", *(f"{unit}.obj" for unit in units), "gap.obj", "state.obj", *replacements,
        *libraries, "smackw32.lib", *SYSTEM_LIBRARIES]) + "\n")
    code, messages = run_tool("link.exe", "@link.rsp")
    print(messages, end="")
    if code or not (BUILD / "micro.exe").exists():
        print("The program did not link.")
        return False
    if args.output:
        shutil.copyfile(BUILD / "micro.exe", args.output)
        shutil.copyfile(BUILD / "micro.map", Path(args.output).with_suffix(".map"))
    print(f"Linked {args.output or BUILD / 'micro.exe'}: {len(program.gap)} functions "
          "from the original, the rest from source.")
    return True


def command_missing(_):
    program, gap, _ = prepare([])
    source = program.source
    for address in program.gap:
        row = source.functions[address]
        print(f"0x{address:08x}  {row['size']:>5} bytes  {source.unit_at(address)}")
    size = sum(int(source.functions[a]["size"]) for a in program.gap)
    print(f"{len(program.gap)} functions without source, {size} bytes")
    for start, end, _ in gap.blocks:
        names = sorted(map(plain_name, program.needed.get(start, ())))
        print(f"0x{start:08x}  {end - start:>5} bytes  {', '.join(names) or 'pointed to by another'}")
    print(f"{len(gap.blocks)} variables that src/ uses and does not define")
    for problem in program.problems + gap.problems:
        print(f"problem: {problem}")
    return True


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    commands = parser.add_subparsers(dest="command", required=True)
    build = commands.add_parser("build")
    build.add_argument("--output")
    build.add_argument("--original", nargs="+", default=[], metavar="NAME")
    build.set_defaults(run=command_build)
    commands.add_parser("missing").set_defaults(run=command_missing)
    args = parser.parse_args()
    try:
        return 0 if args.run(args) else 1
    except Error as error:
        print(f"error: {error}", file=sys.stderr)
        return 2


if __name__ == "__main__":
    sys.exit(main())
