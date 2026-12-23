#!/usr/bin/env python3
"""Build the source with Visual C++ 4.1 and compare it with the original executable.

    decomp.py match [unit ...]     compile units (default: all) and compare every function
    decomp.py diff <function>      original and compiled code side by side
    decomp.py disasm <function>    the original code of a function, with known names
    decomp.py xref <name|address>  where the original refers to a function or variable
    decomp.py rules [unit ...]     check the source rules (needs no compiler or game files)
    decomp.py gate                 match and rules together; the check to pass before a merge
    decomp.py progress             run the gate, then update progress/ and the README

Run tools/setup.sh once first. AGENTS.md describes the markers this tool reads.
"""

import argparse
import bisect
import csv
import datetime
import hashlib
import os
import re
import struct
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
HOME = Path(os.environ.get("MM3_HOME", Path.home() / ".mm3"))
SHA1 = "b39761fbc5233431f106de219f843233657dbe82"
FLAGS = ["/nologo", "/c", "/W3", "/O2", "/G5", "/Gr"]

REL_DIR32, REL_REL32 = 6, 20
PADDING = b"\x90\xcc"

ADDRESS_IN_NAME = re.compile(r"_([0-9a-f]{6})$")
MARKER = re.compile(r"^// (FUNCTION|STUB|GLOBAL): 0x([0-9a-f]{8})\s*$")
TRAILING = re.compile(r"//.*?\b0x([0-9a-f]{8})\b")


# Imports that the original takes by ordinal, with the names the source uses.
ORDINAL_NAMES = {f"smackw32.dll#{ordinal}": name for ordinal, name in (
    (14, "SmackOpen"), (18, "SmackClose"), (19, "SmackDoFrame"), (21, "SmackNextFrame"),
    (23, "SmackToBuffer"), (27, "SmackGoto"), (31, "SmackSoundCheck"), (32, "SmackWait"),
    (38, "SmackSoundUseDirectSound"))}


class Error(Exception):
    pass


# ---------------------------------------------------------------------------------------------
# The original executable
# ---------------------------------------------------------------------------------------------

class Image:
    """MICRO.ENG as it is laid out in memory."""

    def __init__(self, data):
        header = struct.unpack_from("<I", data, 0x3C)[0]
        count, = struct.unpack_from("<H", data, header + 6)
        optional = header + 24
        table = optional + struct.unpack_from("<H", data, header + 20)[0]
        self.base, = struct.unpack_from("<I", data, optional + 28)
        self.memory = bytearray(struct.unpack_from("<I", data, optional + 56)[0])
        self.sections = []      # (name, address, size, bytes stored in the file)
        for i in range(count):
            name, size, address, raw_size, raw = struct.unpack_from("<8sIIII", data, table + i * 40)
            self.sections.append((name.rstrip(b"\0").decode(), self.base + address, size, raw_size))
            raw_size = min(raw_size, size)
            self.memory[address:address + raw_size] = data[raw:raw + raw_size]
            if i == 0:
                self.code_end = self.base + address + size
        self.imports = self._imports(struct.unpack_from("<I", data, optional + 104)[0])
        self.relocations = self._relocations(*struct.unpack_from("<II", data, optional + 136))

    def _string(self, offset):
        return self.memory[offset:self.memory.index(0, offset)].decode("latin1")

    def _imports(self, entry):
        """Return {address of the import table slot: imported name}."""
        slots = {}
        while True:
            names, _, _, dll, table = struct.unpack_from("<5I", self.memory, entry)
            if not dll:
                return slots
            for i in range(1 << 16):
                value, = struct.unpack_from("<I", self.memory, (names or table) + i * 4)
                if not value:
                    break
                name = f"{self._string(dll)}#{value & 0xFFFF}" if value >> 31 else self._string(value + 2)
                name = ORDINAL_NAMES.get(name.lower(), name)
                slots[self.base + table + i * 4] = name
            entry += 20

    def _relocations(self, start, size):
        """Return the sorted addresses of every absolute address in the image."""
        found, at = [], start
        while at < start + size:
            page, length = struct.unpack_from("<II", self.memory, at)
            if not length:
                break
            for (item,) in struct.iter_unpack("<H", self.memory[at + 8:at + length]):
                if item >> 12 == 3:
                    found.append(self.base + page + (item & 0xFFF))
            at += length
        return sorted(found)

    def read(self, address, size):
        return bytes(self.memory[address - self.base:address - self.base + size])

    def u32(self, address):
        return struct.unpack("<I", self.read(address, 4))[0]


def load_image():
    path = HOME / "MICRO.ENG"
    if not path.exists():
        raise Error(f"{path} not found. Run tools/setup.sh first.")
    data = path.read_bytes()
    if hashlib.sha1(data).hexdigest() != SHA1:
        raise Error(f"{path} is not the reference executable")
    return Image(data)


# ---------------------------------------------------------------------------------------------
# Object files
# ---------------------------------------------------------------------------------------------

class Symbol:
    def __init__(self, name, value, section, kind, storage):
        self.name, self.value, self.section = name, value, section
        self.kind, self.storage = kind, storage


class Object:
    """The parts of a COFF object that the comparison needs."""

    def __init__(self, data):
        count, = struct.unpack_from("<H", data, 2)
        table, symbols = struct.unpack_from("<II", data, 8)
        strings = table + symbols * 18
        self.symbols, i = {}, 0
        while i < symbols:
            raw, value, section, kind, storage, extra = struct.unpack_from("<8sIhHBB", data, table + i * 18)
            if raw[:4] == b"\0\0\0\0":
                start = strings + struct.unpack("<I", raw[4:])[0]
                raw = data[start:data.index(b"\0", start)]
            name = raw.rstrip(b"\0").decode("latin1")
            self.symbols[i] = Symbol(name, value, section, kind, storage)
            i += 1 + extra
        self.sections = {}
        for i in range(count):
            header = 20 + i * 40
            size, start, relocations, _, n, _, flags = struct.unpack_from("<IIIIHHI", data, header + 16)
            body = bytearray(data[start:start + size] if start else size)
            found = [struct.unpack_from("<IIH", data, relocations + k * 10) for k in range(n)]
            self.sections[i + 1] = (body, found, flags)

    def extent(self, symbol):
        """Return the offset just past a symbol: the next symbol's start, or the section end."""
        later = [s.value for s in self.symbols.values()
                 if s.section == symbol.section and s.value > symbol.value and s.storage in (2, 3)]
        return min(later, default=len(self.sections[symbol.section][0]))

    def variable_size(self, symbol, original):
        """Return the size of an initialised variable that starts the bytes `original`.

        Its extent may end in up to 7 zeros that align the next variable. They are not part of it,
        which shows where the original has something else there.
        """
        body, relocations, _ = self.sections[symbol.section]
        end = self.extent(symbol)
        used = max((o + 4 for o, _, _ in relocations if symbol.value <= o < end), default=symbol.value + 1)
        size = least = end - symbol.value
        if end % 8 == 0:
            least = max(used - symbol.value, size - 7)
        ours = body[symbol.value:end]
        while size > least and ours[size - 1] == 0 and ours[least:size] != original[least:size]:
            size -= 1
        return size


def plain_name(symbol):
    """Undo the compiler's name decoration, as far as this project needs."""
    if symbol.startswith("__imp_"):
        return "__imp_" + re.sub(r"@\d+$", "", symbol[6:].lstrip("_@"))
    if symbol.startswith("??"):
        return symbol
    if symbol.startswith("?"):
        name, *scope = symbol[1:].split("@@")[0].split("@")
        return "::".join([*reversed(scope), name])
    return re.sub(r"@\d+$", "", symbol[1:]) if symbol[:1] in "_@" else symbol


# ---------------------------------------------------------------------------------------------
# The source tree
# ---------------------------------------------------------------------------------------------

class Marked:
    """A definition in src/ that carries an address marker."""

    def __init__(self, kind, address, name, path, line):
        self.kind, self.address, self.name, self.path, self.line = kind, address, name, path, line


def strip_code(text):
    """Blank out comments and strings, keeping line numbers."""
    pattern = r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\''
    return re.sub(pattern, lambda m: re.sub(r"[^\n]", " ", m[0]), text, flags=re.DOTALL)


def declared_name(statement, function):
    """Return the name a declaration or definition declares, or None."""
    statement = re.sub(r"\s+", " ", statement).strip()
    if function:
        match = re.search(r"([\w:~]+) ?\(", re.sub(r"__declspec ?\(\w+\)", "", statement))
        return match and match[1]
    pointer = re.search(r"\( ?(?:__\w+ )?\* ?(\w+)", statement)
    if pointer:
        return pointer[1]
    match = re.search(r"(\w+) ?(?:\[[^\]]*\] ?)*(?:=|;|$)", statement)
    return match and match[1]


class Source:
    """Units, markers and the name-to-address table read from config/, include/ and src/."""

    def __init__(self, root=ROOT):
        self.root = root
        self.problems = []
        self.addresses = {}
        self.objects = []
        self.marked = []
        with (root / "progress" / "functions.csv").open(encoding="utf-8", newline="") as handle:
            self.functions = {int(r["address"], 16): r for r in csv.DictReader(handle)}
        for address, row in self.functions.items():
            if row["status"] == "library" and not row["name"].startswith("FUN_"):
                self.addresses[re.sub("^_", "", row["name"])] = address
        with (root / "config" / "units.csv").open(encoding="utf-8", newline="") as handle:
            self.units = list(csv.DictReader(handle))
        starts = [int(u["start"], 16) for u in self.units]
        if starts != sorted(starts):
            self.problems.append("config/units.csv: units must be in address order")
        self.starts = starts
        self.headers = sorted((root / "include").rglob("*.h"))
        for path in self.headers:
            self._read_declarations(path)
        self._read_struct_variables()
        self.files = {}
        for unit in self.units:
            for suffix in (".c", ".cpp"):
                path = root / "src" / (unit["unit"] + suffix)
                if path.exists():
                    self.files[unit["unit"]] = path
                    self._read_unit(unit["unit"], path)
        known = set(self.files.values())
        for path in sorted((root / "src").rglob("*.c*")):
            if path not in known:
                self.problems.append(f"{self.rel(path)}: not listed in config/units.csv")

    def rel(self, path):
        return path.relative_to(self.root).as_posix()

    def unit_at(self, address):
        i = bisect.bisect_right(self.starts, address) - 1
        return self.units[i]["unit"] if i >= 0 else None

    def _add(self, name, address, where):
        if ADDRESS_IN_NAME.search(name) and int(ADDRESS_IN_NAME.search(name)[1], 16) != address:
            self.problems.append(f"{where}: {name} is marked 0x{address:08x}")
        if self.addresses.setdefault(name, address) != address:
            self.problems.append(
                f"{where}: {name} is 0x{address:08x} here but 0x{self.addresses[name]:08x} elsewhere")

    def _read_declarations(self, path):
        text = path.read_text(encoding="utf-8")
        code = strip_code(text).split("\n")
        statement = ""
        for number, (raw, line) in enumerate(zip(text.split("\n"), code), start=1):
            if line.lstrip().startswith("#"):
                statement = ""
                continue
            statement += " " + line
            if ";" not in line and "{" not in line and "}" not in line:
                continue
            address = TRAILING.search(raw)
            if address and line.rstrip().endswith(";"):
                is_function = "(" in statement and not re.search(r"\(\s*(?:__\w+\s*)?\*", statement)
                name = declared_name(statement, is_function)
                if name:
                    self._add(name, int(address[1], 16), f"{self.rel(path)}:{number}")
            statement = ""

    def _read_struct_variables(self):
        """Note the extent of each variable whose type ends with its size: `} race_t;  /* 0x9b4 */`."""
        text = "\n".join(path.read_text(encoding="utf-8") for path in self.headers)
        sizes = {name: int(size, 16) for name, size in
                 re.findall(r"^\} *(\w+); */\* *(0x[0-9a-f]+)\b", text, re.MULTILINE)}
        limits = {name: int(value, 0) for name, value in
                  re.findall(r"^#define +(\w+) +(0x[0-9a-fA-F]+|[0-9]+)\b", text, re.MULTILINE)}
        for kind, name, count in re.findall(
                r"^extern +(\w+) +(\w+)(?: *\[ *(\w+) *\])? *;", text, re.MULTILINE):
            if count:
                count = int(count, 0) if count[0].isdigit() else limits.get(count)
            else:
                count = 1
            address = self.address_of(name)
            overlay = re.fullmatch(r"g_[a-z]\w*_[0-9a-f]{6}", name)     # one screen's use of shared memory
            if kind in sizes and count and address is not None and not overlay:
                self.objects.append((address, address + sizes[kind] * count, name))

    def inside(self, address):
        """Return (variable, offset) if the address is past the start of a struct variable."""
        for start, end, name in self.objects:
            if start < address < end:
                return name, address - start
        return None

    def _read_unit(self, unit, path):
        lines = path.read_text(encoding="utf-8").split("\n")
        previous = 0
        for number, line in enumerate(lines, start=1):
            marker = MARKER.match(line)
            where = f"{self.rel(path)}:{number}"
            if not marker:
                if re.match(r"\s*//\s*(FUNCTION|STUB|GLOBAL)\b", line):
                    self.problems.append(f"{where}: malformed marker")
                continue
            kind, address = marker[1], int(marker[2], 16)
            following = strip_code("\n".join(lines[number:number + 12]))
            stop = re.search(r"[{;=]", following)
            name = declared_name(following[:stop.start() if stop else None], kind != "GLOBAL")
            if not name:
                self.problems.append(f"{where}: no definition after the marker")
                continue
            if kind != "GLOBAL":
                if address not in self.functions:
                    self.problems.append(f"{where}: no function starts at 0x{address:08x} in functions.csv")
                    continue
                if self.unit_at(address) != unit:
                    self.problems.append(f"{where}: 0x{address:08x} belongs to unit {self.unit_at(address)}")
                if address <= previous:
                    self.problems.append(f"{where}: functions must be unique and in address order")
                previous = address
            self._add(name, address, where)
            self.marked.append(Marked(kind, address, name, path, number))

    def address_of(self, name):
        if name in self.addresses:
            return self.addresses[name]
        match = ADDRESS_IN_NAME.search(name)
        return int(match[1], 16) if match else None

    def name_at(self, address):
        if not hasattr(self, "_names"):
            self._names = {a: n for n, a in self.addresses.items()}
        if address in self._names:
            return self._names[address]
        row = self.functions.get(address)
        if row:
            return row["name"]
        inside = self.inside(address)
        return f"{inside[0]}+0x{inside[1]:x}" if inside else None


# ---------------------------------------------------------------------------------------------
# Compiling
# ---------------------------------------------------------------------------------------------

# Visual C++ 4.1 lets the number of symbols declared above a function decide how it orders
# operands and picks registers. The original's headers are unknown, so the tool compiles each
# unit with 0, 1, 2... unused declarations in front, and a function is exact if one of these
# contexts reproduces it. Operand order was measured to repeat about every 17 declarations and
# register choice about every 32.
CONTEXTS = 40
MORE_CONTEXTS = 192      # tried only when a finished function still differs in all other contexts
# The distance between a global and a function's locals matters too, which declarations in front of
# everything leave unchanged. So a finished function that is still inexact is also compiled with
# 1, 2, 3... declarations between the last #include and the code. Context 1005 has 5 there and none in
# front, 2005 has 5 there and 1 in front, and so on. The effect of late ones repeats about every 17.
LATE = 1000
LATE_CONTEXTS = 144
MIXED_FRONT = 16         # last resort: 1 to 16 in front, each with 1 to 17 late
MIXED_LATE = 17


def tool_environment():
    """Return the environment for the Visual C++ programs."""
    tools = HOME / "msvc-4.10-6038"
    sdk = HOME / "dxsdk-6.0" / "include"
    # Wine 9 crashes when the environment is large, so pass only what is needed.
    return {
        "HOME": str(Path.home()),
        "PATH": "/usr/local/bin:/usr/bin:/bin",
        "WINEPREFIX": os.environ.get("WINEPREFIX", str(HOME / "wine")),
        "WINEDEBUG": "-all",
        "WINEDLLOVERRIDES": "mscoree,mshtml=",
        "WINEPATH": f"Z:{tools}/BIN",
        "INCLUDE": f"Z:{sdk};Z:{tools}/INCLUDE",
        "LIB": f"Z:{tools}/LIB",
    }


def compile_unit(source, unit, contexts):
    """Compile a unit in several contexts. Return ({context: Object}, compiler messages)."""
    path = source.files[unit]
    tools = HOME / "msvc-4.10-6038"
    if not (tools / "BIN").exists():
        raise Error(f"{tools} not found. Run tools/setup.sh first.")
    build = source.root / "build" / unit
    build.mkdir(parents=True, exist_ok=True)
    wrappers = {}
    for n in contexts:
        wrappers[n] = f"c{n}{path.suffix}"
        (build / f"c{n}.obj").unlink(missing_ok=True)
        front, late = (n // LATE - 1, n % LATE) if n >= LATE else (n, 0)
        declarations = "".join(f"extern int context_{i};\n" for i in range(front))
        if n < LATE:
            text = f'{declarations}#include "../../{source.rel(path)}"\n'
        else:
            code = path.read_text(encoding="utf-8")
            split = max((m.end() for m in re.finditer(r"^#include[^\n]*\n", code, re.M)), default=0)
            line = code.count("\n", 0, split) + 1
            after = "".join(f"extern int late_{i};\n" for i in range(late))
            text = f'{declarations}{code[:split]}{after}#line {line} "../../{source.rel(path)}"\n{code[split:]}'
        (build / wrappers[n]).write_text(text, encoding="utf-8")
    extra = next(u["flags"] for u in source.units if u["unit"] == unit).split()
    command = ["wine", str(tools / "BIN" / "cl.exe"), *FLAGS, *extra, "/I..\\..\\include",
               *wrappers.values()]
    result = subprocess.run(command, cwd=build, env=tool_environment(), capture_output=True, timeout=600)
    messages = []
    for line in result.stdout.decode("latin1").replace("\r", "").splitlines():
        # Every context gives the same messages, so show them once.
        if line.strip() not in ("", "Generating Code...", *wrappers.values()) and line not in messages:
            messages.append(line)
    objects = {n: Object((build / f"c{n}.obj").read_bytes())
               for n in contexts if (build / f"c{n}.obj").exists()}
    if not objects and not messages:
        messages = [result.stderr.decode("latin1") or "the compiler failed without a message"]
    return objects, "\n".join(messages)


# ---------------------------------------------------------------------------------------------
# Comparing
# ---------------------------------------------------------------------------------------------

class Result:
    """The comparison of one marked definition."""

    def __init__(self, marked, context):
        self.marked, self.context = marked, context
        self.code = b""        # compiled bytes with every address filled in
        self.original = b""
        self.problems = []

    @property
    def exact(self):
        return not self.problems and self.code == self.original

    @property
    def differing(self):
        shared = sum(a != b for a, b in zip(self.code, self.original))
        return shared + abs(len(self.code) - len(self.original))


class Linker:
    """Places compiled bytes at their original addresses, checking everything they refer to."""

    def __init__(self, image, source, obj):
        self.image, self.source, self.obj = image, source, obj
        self.busy = set()

    def place(self, section, start, end, address, problems):
        """Return section[start:end] as it would look at `address`."""
        body, relocations, _ = self.obj.sections[section]
        data = bytearray(body[start:end])
        for offset, index, kind in relocations:
            if not start <= offset < end:
                continue
            at = offset - start
            symbol = self.obj.symbols[index]
            addend, = struct.unpack_from("<i", data, at)
            place = address + at
            if kind == REL_REL32:
                actual = (self.image.u32(place) + place + 4) & 0xFFFFFFFF
            elif kind == REL_DIR32:
                actual = self.image.u32(place)
            else:
                problems.append(f"+0x{at:x}: relocation type {kind} is not supported")
                continue
            if symbol.section == section and start <= symbol.value < end and symbol.storage != 2:
                target = address + symbol.value - start      # a label, such as a jump table
            elif symbol.section > 0 and self.anonymous(symbol):
                target = (actual - addend) & 0xFFFFFFFF
                self.check_data(symbol, target, f"+0x{at:x}", problems)
            else:
                target = self.resolve(symbol, actual - addend, f"+0x{at:x}", problems)
            value = target + addend - (place + 4 if kind == REL_REL32 else 0)
            struct.pack_into("<I", data, at, value & 0xFFFFFFFF)
        return bytes(data)

    def anonymous(self, symbol):
        """Strings, floating-point constants and the like have no address of their own."""
        return self.source.address_of(plain_name(symbol.name)) is None

    def resolve(self, symbol, actual, where, problems):
        name = plain_name(symbol.name)
        if name.startswith("__imp_"):
            slots = [a for a, n in self.image.imports.items() if n == name[6:]]
            address = slots[0] if slots else None
        else:
            address = self.source.address_of(name)
        if address is None:
            known = self.image.imports.get(actual) or self.source.name_at(actual)
            hint = f" ({known})" if known else ""
            problems.append(f"{where}: {name} has no address; the original uses 0x{actual:08x}{hint} here")
            return 0
        inside = self.source.inside(address)
        if inside and not name.startswith("__imp_"):
            problems.append(f"{where}: {name} is not a variable of its own but part of {inside[0]}, "
                            f"at offset 0x{inside[1]:x}; use that member")
        if address != actual:
            known = self.source.name_at(actual) or "unnamed"
            problems.append(f"{where}: refers to {name} (0x{address:08x}), "
                            f"the original to 0x{actual:08x} ({known})")
        return address

    def check_data(self, symbol, address, where, problems):
        """Check that the original has the same constant data at `address`."""
        key = (symbol.section, symbol.value, address)
        if key in self.busy:
            return
        self.busy.add(key)
        end = self.obj.extent(symbol)
        found = []
        if not self.image.base <= address < self.image.base + len(self.image.memory):
            problems.append(f"{where}: the original has no {symbol.name} here")
            return
        ours = self.place(symbol.section, symbol.value, end, address, found)
        theirs = self.image.read(address, len(ours))
        text = "??_C@" in symbol.name or symbol.name.startswith("$SG")
        if text and b"\0" in ours:
            # Compare strings up to their terminator, not the alignment after it.
            length = ours.index(b"\0") + 1
            ours, theirs = ours[:length], theirs[:length]
        if ours != theirs:
            problems.append(f"{where}: constant {symbol.name} differs: {ours[:40]!r}, "
                            f"original at 0x{address:08x} {theirs[:40]!r}")
        problems += [f"{where} -> {problem}" for problem in found]


def compare_object(image, source, unit, context, obj):
    """Return a Result for every marked definition in one compiled object."""
    linker = Linker(image, source, obj)
    symbols = {}
    for symbol in obj.symbols.values():
        if symbol.section > 0 and symbol.storage in (2, 3) and symbol.name[:1] not in ".$":
            symbols.setdefault(plain_name(symbol.name), symbol)
    results = []
    for marked in source.marked:
        if marked.path != source.files[unit]:
            continue
        result = Result(marked, context)
        results.append(result)
        symbol = symbols.get(marked.name)
        if symbol is None:
            if marked.kind != "GLOBAL":
                result.problems.append("not in the compiled object")
            continue        # an uninitialised global has nothing to compare
        end = obj.extent(symbol)
        data = linker.place(symbol.section, symbol.value, end, marked.address, result.problems)
        if marked.kind == "GLOBAL":
            size = obj.variable_size(symbol, image.read(marked.address, len(data)))
            result.code, result.original = data[:size], image.read(marked.address, size)
            continue
        size = int(source.functions[marked.address]["size"])
        result.original = image.read(marked.address, size)
        if len(data) > size and not data[size:].strip(PADDING):
            data = data[:size]
        result.code = data
    named = {m.name for m in source.marked}
    for name, symbol in symbols.items():
        if symbol.kind == 0x20 and name not in named and not name.startswith("??"):
            problem = f"{source.rel(source.files[unit])}: {name} has no FUNCTION marker"
            if problem not in source.problems:
                source.problems.append(problem)
    return results


def compare_unit(image, source, unit):
    """Compile a unit and return (the best Result for every marked definition, messages).

    The results are None if the unit does not compile.
    """
    best = {}

    def consider(objects):
        for context, obj in objects.items():
            for result in compare_object(image, source, unit, context, obj):
                old = best.get(result.marked)
                if old is None or (result.exact, -result.differing) > (old.exact, -old.differing):
                    best[result.marked] = result

    def attempt(contexts):
        objects, messages = compile_unit(source, unit, contexts)
        consider(objects)
        return messages

    messages = attempt([0])
    if not best and messages and not (source.root / "build" / unit / "c0.obj").exists():
        return None, messages
    remembered = source.root / "build" / unit / "contexts.txt"     # what worked last time
    if remembered.exists() and not all(result.exact for result in best.values()):
        attempt([int(n) for n in remembered.read_text().split()])
    if not all(result.exact for result in best.values()):
        attempt(range(1, CONTEXTS))
    step = LATE_CONTEXTS // 4
    chunks = [range(start, start + step) for start in range(LATE + 1, LATE + LATE_CONTEXTS, step)]
    chunks.append(range(CONTEXTS, MORE_CONTEXTS))
    chunks += [range(LATE * (front + 1) + 1, LATE * (front + 1) + MIXED_LATE + 1) for front in range(1, MIXED_FRONT + 1)]
    for contexts in chunks:
        if not any(marked.kind == "FUNCTION" and not result.exact for marked, result in best.items()):
            break
        # The compiler is single-threaded, so share these contexts between processes.
        workers = os.cpu_count() or 1
        with ThreadPoolExecutor(workers) as pool:
            compiled = list(pool.map(lambda n: compile_unit(source, unit, contexts[n::workers]), range(workers)))
        for objects, _ in compiled:
            consider(objects)
    worked = {result.context for result in best.values() if result.exact and result.context}
    remembered.write_text(" ".join(map(str, sorted(worked))))
    return list(best.values()), messages


# ---------------------------------------------------------------------------------------------
# Rules
# ---------------------------------------------------------------------------------------------

BYTE = r"(?:const\s+)?(?:unsigned\s+|signed\s+)?(?:char|u8|s8|BYTE|UCHAR)"
# A balanced pair of parentheses, up to three levels deep
PARENS = r"\((?:[^()]|\((?:[^()]|\([^()]*\))*\))*\)"

RULES = [
    ("R4", "offset cast; use a typed member", re.compile(
        r"\*\s*\(\s*[\w\s]+\*+\s*\)\s*\(\s*\(\s*" + BYTE + r"\s*\*\s*\)[^;]*?\+")),
    ("R4", "offset cast; use a typed member", re.compile(
        r"\(\s*\(\s*" + BYTE + r"\s*\*\s*\)\s*\w+\s*\)\s*\[")),
    ("R4", "offset arithmetic on this", re.compile(r"\)\s*this\s*\+")),
    ("R17", "volatile without a '// volatile: <evidence>' note", re.compile(r"\bvolatile\b")),
    ("R17", "do { } while ( 0 ) outside a macro", re.compile(r"\bwhile\s*\(\s*0\s*\)")),
    ("R17", "empty block", re.compile(r"\b(?:if\s*" + PARENS + r"|else)\s*(?:\{\s*\}|;)")),
    ("R17", "constant condition", re.compile(r"\bif\s*\(\s*[01]\s*\)")),
    ("R17", "empty statement", re.compile(r"(?<!for \()[;{]\s*;")),
    ("R17", "self-assignment", re.compile(r"(?<![\w.>\]])(\w+)\s*=\s*\1\s*;")),
    ("R17", "+ 0 or * 1", re.compile(r"\+\s*0\b(?![.x])|\*\s*1\b(?![.x])")),
    ("R18", "assembly without an '// asm: <evidence>' note", re.compile(r"\b_?_asm\b|\b_?_emit\b")),
]
PAD_MEMBER = re.compile(r"\b_?pad\d*\s*(?:\[[^\]]*\]\s*)?;")
TYPE = re.compile(r"\btypedef\s+(?:struct|union|enum)\b[^{;]*\{|\b(?:struct|union|enum|class)\s+(\w+)[^;{()]*\{")
EXTERN = re.compile(r'^\s*extern\b(?!\s*"C")', re.MULTILINE)


class Finding:
    def __init__(self, path, line, rule, text, marked=None):
        self.path, self.line, self.rule, self.text, self.marked = path, line, rule, text, marked


def without_macros(code):
    """Blank out preprocessor lines, with their continuations."""
    return re.sub(r"^[ \t]*#(?:[^\n]*\\\n)*[^\n]*", lambda m: re.sub(r"[^\n]", " ", m[0]), code, flags=re.M)


def check_rules(source, units):
    """Return the findings that stop a byte-identical function from counting as matched."""
    findings = []
    types = {}

    def owner(path, line):
        candidates = [m for m in source.marked if m.path == path and m.line <= line]
        return max(candidates, key=lambda m: m.line, default=None)

    for path in [*source.headers, *(source.files[u] for u in units)]:
        text = path.read_text(encoding="utf-8")
        raw = text.split("\n")
        code = strip_code(text)
        body = without_macros(code)

        def add(rule, message, position):
            line = body.count("\n", 0, position) + 1
            findings.append(Finding(path, line, rule, message, owner(path, line)))

        for rule, message, pattern in RULES:
            for match in pattern.finditer(body):
                line = body.count("\n", 0, match.start()) + 1
                if "volatile" in message and "volatile:" in raw[line - 1]:
                    continue
                if rule == "R18" and "asm:" in raw[line - 1]:
                    continue
                add(rule, message, match.start())
        for match in PAD_MEMBER.finditer(body):
            line = body.count("\n", 0, match.start()) + 1
            if "pad:" not in raw[line - 1]:
                add("R17", "padding member; name it unk_<offset>, or note '// pad: <evidence>'", match.start())
        if path.suffix != ".h":
            for match in EXTERN.finditer(body):
                add("R2", "extern outside a header", match.start())
        for match in TYPE.finditer(body):
            name = match[1]
            if name is None:
                depth, at = 0, match.end() - 1
                while at < len(body):
                    depth += {"{": 1, "}": -1}.get(body[at], 0)
                    at += 1
                    if depth == 0:
                        break
                tail = re.match(r"\s*(\w+)", body[at:])
                name = tail and tail[1]
            if name and types.setdefault(name, (path, match.start())) != (path, match.start()):
                add("R1", f"{name} is also defined in {source.rel(types[name][0])}", match.start())
    declared = {}
    for path in source.headers:
        body = without_macros(strip_code(path.read_text(encoding="utf-8")))
        for match in re.finditer(r"^\s*extern\b(?!\s+\")([^;]*);", body, re.M):
            name = declared_name(match[1] + ";", "(" in match[1] and "*" not in match[1])
            line = body.count("\n", 0, match.start(1)) + 1
            if name in declared:
                findings.append(Finding(path, line, "R2", f"{name} is also declared in {declared[name]}"))
            declared.setdefault(name, source.rel(path))
    return findings


# ---------------------------------------------------------------------------------------------
# Commands
# ---------------------------------------------------------------------------------------------

def chosen_units(source, names):
    units = [Path(n).stem for n in names] or list(source.files)
    for unit in units:
        if unit not in source.files:
            raise Error(f"no source file for unit '{unit}'")
    return units


def run_match(image, source, units, verbose=True):
    results, broken = [], False
    with ThreadPoolExecutor(os.cpu_count()) as pool:
        for unit, (found, messages) in zip(units, pool.map(lambda u: compare_unit(image, source, u), units)):
            if messages:
                print(messages)
            if found is None:
                print(f"{unit}: does not compile")
                broken = True
            results += found or []
    for result in results:
        marked = result.marked
        if result.exact:
            if verbose:
                context = f"  (context {result.context})" if result.context else ""
                print(f"  ok    0x{marked.address:08x} {marked.name}{context}")
            continue
        size = len(result.original)
        print(f"  DIFF  0x{marked.address:08x} {marked.name}: {result.differing} of {size} bytes differ"
              + (f", compiled size {len(result.code)}" if len(result.code) != size else "")
              + (" (stub)" if marked.kind == "STUB" else ""))
        for problem in result.problems[:8]:
            print(f"        {problem}")
    return results, broken


def run_rules(source, units):
    findings = check_rules(source, units)
    for f in findings:
        print(f"{source.rel(f.path)}:{f.line}: {f.rule} {f.text}")
    return findings


def summarise(source, results, broken, findings):
    """Print the verdict. Return (addresses that count as matched, whether the gate is green)."""
    for problem in source.problems:
        print(f"error: {problem}")
    flagged = {id(f.marked) for f in findings if f.marked}
    shared = any(f.marked is None for f in findings)
    code = [r for r in results if r.marked.kind != "GLOBAL"]
    exact = [r for r in code if r.exact and r.marked.kind == "FUNCTION"]
    matched = [r for r in exact if id(r.marked) not in flagged and not shared]
    failed = [r for r in results if not r.exact and r.marked.kind != "STUB"]
    promote = [r.marked.name for r in code if r.exact and r.marked.kind == "STUB"]
    if promote:
        print("Byte-identical, so mark them FUNCTION: " + ", ".join(promote))
    print(f"{len(matched)} matched, {len(exact) - len(matched)} byte-identical but breaking a rule, "
          f"{sum(r.marked.kind == 'STUB' for r in code)} stubs, {len(failed)} failed")
    green = not (broken or failed or findings or source.problems)
    return matched, green


def command_match(args):
    source = Source()
    results, broken = run_match(load_image(), source, chosen_units(source, args.units))
    for problem in source.problems:
        print(f"error: {problem}")
    return not broken and not source.problems and all(r.exact for r in results if r.marked.kind != "STUB")


def gate():
    source = Source()
    units = list(source.files)
    results, broken = run_match(load_image(), source, units, verbose=False)
    matched, green = summarise(source, results, broken, run_rules(source, units))
    print("GATE: green" if green else "GATE: RED")
    return source, results, matched, green


def command_gate(_):
    return gate()[3]


def command_rules(args):
    source = Source()
    findings = run_rules(source, chosen_units(source, args.units))
    for problem in source.problems:
        print(f"error: {problem}")
    if not findings and not source.problems:
        print("rules: clean")
    return not findings and not source.problems


def command_progress(_):
    source, results, matched, green = gate()
    if not green:
        print("progress not updated")
        return False
    done = {r.marked.address for r in matched}
    active = {r.marked.address: r.marked for r in results if r.marked.kind != "GLOBAL"}
    for address, row in source.functions.items():
        if row["status"] in ("library", "excluded"):
            continue
        row["status"] = "done" if address in done else "in-progress" if address in active else "todo"
        if address in active:
            row["name"] = active[address].name
    with (ROOT / "progress" / "functions.csv").open("w", encoding="utf-8", newline="") as handle:
        writer = csv.DictWriter(handle, ["address", "size", "name", "area", "status", "notes"],
                                lineterminator="\n")
        writer.writeheader()
        writer.writerows(source.functions.values())
    import progress
    progress.update(ROOT, datetime.date.today())
    print(f"{len(done)} functions done")
    return True


def find(source, text):
    """Accept a name, or an address with or without 0x."""
    address = source.address_of(text)
    if address is None:
        for row_address, row in source.functions.items():
            if row["name"] == text:
                return row_address
        try:
            address = int(text, 16)
        except ValueError:
            raise Error(f"unknown name '{text}'") from None
    return address


def listing(image, source, code, address):
    """Disassemble to (address, text) pairs, with names in place of known addresses."""
    try:
        import capstone
    except ImportError:
        raise Error("Capstone is not installed. Run tools/setup.sh first.") from None

    def label(match):
        value = int(match[0], 16)
        if value < image.base:
            return match[0]
        name = image.imports.get(value) or source.name_at(value)
        return f"{name}" if name else match[0]

    engine = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    engine.skipdata = True
    lines = []
    for i in engine.disasm(code, address):
        operands = i.op_str
        if i.mnemonic[0] == "j" or not address <= i.address:
            operands = re.sub(r"0x[0-9a-f]+", lambda m: f"+0x{int(m[0], 16) - address:x}"
                              if address <= int(m[0], 16) < address + len(code) else label(m), operands)
        else:
            operands = re.sub(r"0x[0-9a-f]{6,8}", label, operands)
        lines.append((i.address, f"{i.mnemonic} {operands}".strip()))
    return lines


def command_disasm(args):
    image, source = load_image(), Source()
    address = find(source, args.function)
    if address not in source.functions:
        raise Error(f"no function starts at 0x{address:08x}")
    size = int(source.functions[address]["size"])
    print(f"{source.name_at(address)}  0x{address:08x}  {size} bytes  unit {source.unit_at(address)}")
    for at, text in listing(image, source, image.read(address, size), address):
        print(f"  +{at - address:03x}  {text}")
    return True


def command_diff(args):
    import difflib
    image, source = load_image(), Source()
    address = find(source, args.function)
    marked = next((m for m in source.marked if m.address == address and m.kind != "GLOBAL"), None)
    if marked is None:
        raise Error(f"no source for 0x{address:08x} yet")
    unit = source.unit_at(address)
    results, messages = compare_unit(image, source, unit)
    if messages:
        print(messages)
    if results is None:
        return False
    result = next(r for r in results if r.marked is marked)
    left = listing(image, source, result.original, address)
    right = listing(image, source, result.code, address)
    a, b = [t for _, t in left], [t for _, t in right]
    print(f"{'':7}{'original':48}  compiled")
    for tag, i1, i2, j1, j2 in difflib.SequenceMatcher(None, a, b, autojunk=False).get_opcodes():
        for k in range(max(i2 - i1, j2 - j1)):
            old = a[i1 + k] if i1 + k < i2 else ""
            new = b[j1 + k] if j1 + k < j2 else ""
            at = f"+{left[i1 + k][0] - address:03x}" if i1 + k < i2 else ""
            print(f"{at:6} {old:48}{' ' if tag == 'equal' else '|'} {new}")
    for problem in result.problems:
        print(problem)
    print("exact" if result.exact else f"{result.differing} of {len(result.original)} bytes differ")
    return result.exact


def command_xref(args):
    image, source = load_image(), Source()
    target = find(source, args.target)
    starts = sorted(source.functions)

    def owner(address):
        start = starts[bisect.bisect_right(starts, address) - 1]
        return f"{source.name_at(start)}+0x{address - start:x}  (unit {source.unit_at(start)})"

    for at in image.relocations:
        if image.u32(at) == target:
            print(f"0x{at:08x}  address in {owner(at)}" if at < image.code_end else f"0x{at:08x}  in data")
    code = image.read(starts[0], image.code_end - starts[0])
    for match in re.finditer(rb"[\xe8\xe9]", code):
        at = starts[0] + match.start()
        if at + 5 <= image.code_end and (at + 5 + struct.unpack("<i", image.read(at + 1, 4))[0]) == target:
            print(f"0x{at:08x}  call in {owner(at)}")
    return True


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    commands = parser.add_subparsers(dest="command", required=True)
    for name, function, argument, count in (
            ("match", command_match, "units", "*"), ("diff", command_diff, "function", None),
            ("disasm", command_disasm, "function", None), ("xref", command_xref, "target", None),
            ("rules", command_rules, "units", "*"), ("gate", command_gate, None, None),
            ("progress", command_progress, None, None)):
        sub = commands.add_parser(name)
        sub.set_defaults(run=function)
        if argument:
            sub.add_argument(argument, **({"nargs": count} if count else {}))
    args = parser.parse_args()
    try:
        return 0 if args.run(args) else 1
    except Error as error:
        print(f"error: {error}", file=sys.stderr)
        return 2


if __name__ == "__main__":
    sys.exit(main())
