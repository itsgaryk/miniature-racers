"""Tests for the launcher's import code and for the package that release.py makes.

windows/launcher/import.cpp is compiled for this computer, so a C++ compiler and zlib are needed;
without them those tests are skipped. All data here is made up.
"""
import hashlib
import shutil
import struct
import subprocess
import sys
import tempfile
import unittest
import zipfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path[:0] = [str(ROOT), str(ROOT / "tools"), str(ROOT / "tests")]
import release
import test_install
from test_install import FILES, HELLO, raw_bytes

ORIGINAL = bytes(range(256)) * 8
CUE = 'FILE "game.img" BINARY\n  TRACK 01 MODE1/2352\n    INDEX 01 00:00:00\n'


def iso_bytes():
    """The disc of test_install.py, with its size filled in as on a real one."""
    data = bytearray(test_install.iso_bytes())
    struct.pack_into("<I", data, 16 * 2048 + 80, len(data) // 2048)
    return bytes(data)


class ReleaseTest(unittest.TestCase):
    def test_borrowed_parts_are_blank(self):
        program = b"ours" + ORIGINAL[100:200] + b"more"
        changed = bytearray(program)
        changed[50] ^= 0xFF
        rest, fill = release.split(bytes(changed), ORIGINAL, [(4, 100, 100)])
        self.assertEqual(rest, b"ours" + bytes(100) + b"more")
        self.assertEqual(fill, release.FILL_MAGIC + hashlib.sha1(changed).digest()
                         + struct.pack("<4I", 1, 4, 100, 100)
                         + struct.pack("<IIB", 1, 50, changed[50]))

    def test_map(self):
        text = (" Address         Publics by Value              Rva+Base   Lib:Object\n\n"
                " 0001:00000010       _WinMain@16                00401010 f winmain.obj\n")
        self.assertEqual(release.read_map(text), {"_WinMain@16": 0x401010})


class ImportTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        compiler = shutil.which("g++") or shutil.which("clang++")
        if not compiler:
            raise unittest.SkipTest("no C++ compiler")
        build = tempfile.TemporaryDirectory()
        cls.addClassCleanup(build.cleanup)
        cls.driver = Path(build.name) / "driver"

        def compile_with(options, text=None):
            return subprocess.run([compiler, "-std=c++20", *options], input=text, capture_output=True, text=True)

        zlib = compile_with(["-x", "c++", "-", "-o", str(cls.driver), "-lz"],
                            "#include <zlib.h>\nint main() { return !zlibVersion(); }")
        if zlib.returncode:
            raise unittest.SkipTest("no zlib to compile with")
        result = compile_with(["-Wall", "-Wextra", "-o", str(cls.driver), str(ROOT / "tests" / "import_driver.cpp"),
                               str(ROOT / "windows" / "launcher" / "import.cpp"), "-lz"])
        if result.returncode or result.stderr:
            raise AssertionError(result.stderr)

    def setUp(self):
        temporary = tempfile.TemporaryDirectory()
        self.addCleanup(temporary.cleanup)
        self.root = Path(temporary.name)
        self.game = self.root / "game"
        self.list = self.root / "files.csv"
        self.write_list(FILES)

    def write_list(self, files):
        self.list.write_text("source,target,size,sha1\n" + "".join(
            f"{f.source},{f.target},{f.size},{f.sha1}\n" for f in files))

    def run_driver(self, *arguments):
        result = subprocess.run([self.driver, arguments[0], self.list, *arguments[1:]],
                                capture_output=True, text=True, timeout=30)
        self.assertIn(result.returncode, (0, 1), result.stderr)
        return result.returncode, result.stdout

    def write(self, name, data):
        path = self.root / name
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_bytes(data)
        return path

    def check_import(self, source):
        self.assertEqual(self.run_driver("import", source, self.game), (0, ""))
        self.assertEqual((self.game / "a.txt").read_bytes(), HELLO)
        self.assertEqual((self.game / "new" / "b.txt").read_bytes(), b"bye")
        self.assertEqual(self.run_driver("check", self.game), (0, "good"))
        self.assertEqual(sorted(p.name for p in self.game.iterdir()), ["a.txt", "new"])

    def check_refused(self, source, text):
        code, message = self.run_driver("import", source, self.game)
        self.assertEqual(code, 1)
        self.assertIn(text, message)
        self.assertNotEqual(self.run_driver("check", self.game), (0, "good"))
        self.assertFalse((self.game / "import.tmp").exists())

    def test_images(self):
        for name, data in (("game.iso", iso_bytes()), ("one.bin", raw_bytes(iso_bytes(), 1)),
                           ("two.img", raw_bytes(iso_bytes(), 2))):
            with self.subTest(name):
                shutil.rmtree(self.game, ignore_errors=True)
                self.check_import(self.write(name, data))

    def test_cue(self):
        self.write("game.img", raw_bytes(iso_bytes(), 1))
        self.check_import(self.write("game.cue", CUE.encode()))

    def test_cue_without_its_image(self):
        self.check_refused(self.write("game.cue", CUE.encode()), "not beside it")

    def test_zip(self):
        for method in (zipfile.ZIP_STORED, zipfile.ZIP_DEFLATED):
            with self.subTest(method):
                shutil.rmtree(self.game, ignore_errors=True)
                path = self.root / "game.zip"
                with zipfile.ZipFile(path, "w", method) as package:
                    package.writestr("disc/game.cue", CUE)
                    package.writestr("disc/game.img", raw_bytes(iso_bytes(), 1))
                self.check_import(path)

    def test_folder_and_a_file_in_it(self):
        self.write("disc/A.TXT", HELLO)
        self.write("disc/SUB/B.TXT", b"bye")
        self.write("disc/LEVELS/ONE.LVL", b"")      # how a disc is recognised
        self.check_import(self.root / "disc")
        shutil.rmtree(self.game)
        self.check_import(self.root / "disc" / "SUB" / "B.TXT")

    def test_damaged_file(self):
        self.check_refused(self.write("game.iso", iso_bytes().replace(b"bye", b"bad")), "1 of 2")

    def test_file_that_is_no_disc(self):
        for name, data in (("a.iso", b"x" * 100_000), ("b.zip", b"PK\3\4" + b"x" * 1000), ("c.iso", b"")):
            with self.subTest(name):
                self.assertEqual(self.run_driver("import", self.write(name, data), self.game)[0], 1)

    def test_every_shortened_or_changed_zip_ends_cleanly(self):
        path = self.root / "game.zip"
        with zipfile.ZipFile(path, "w", zipfile.ZIP_DEFLATED) as package:
            package.writestr("game.iso", iso_bytes())
        data = path.read_bytes()
        for at in range(0, len(data), 7):
            changed = bytearray(data)
            changed[at] ^= 0xFF
            for damaged in (data[:at], bytes(changed)):
                self.run_driver("import", self.write("damaged.zip", damaged), self.game)

    def test_changed_file_is_noticed(self):
        self.check_import(self.write("game.iso", iso_bytes()))
        (self.game / "a.txt").write_bytes(HELLO[:-1] + b"!")
        self.assertEqual(self.run_driver("check", self.game), (0, "bad"))

    def test_copy_from_another_folder(self):
        self.check_import(self.write("game.iso", iso_bytes()))
        for name in ("micro.eng", "launcher.ini", "save.bin", "states/1", "mm3.log", "import.tmp"):
            self.write("game/" + name, name.encode())
        new = self.root / "new"
        self.assertEqual(self.run_driver("copy", self.game, new), (0, ""))
        self.assertEqual(self.run_driver("check", new), (0, "good"))
        for name in ("micro.eng", "launcher.ini", "save.bin", "states/1"):
            self.assertEqual((new / name).read_bytes(), name.encode())
            self.assertTrue((self.game / name).exists())
        self.assertFalse((new / "mm3.log").exists() or (new / "import.tmp").exists())

    def test_program(self):
        program = b"ours" + ORIGINAL[100:199] + b"?more"
        rest, fill = release.split(program, ORIGINAL, [(4, 100, 100)])
        self.write("files/micro.part", rest)
        self.write("files/ddraw.dll", b"display")
        self.write("files/micro.fill", fill)
        self.write("game/micro.eng", ORIGINAL)
        parts = self.root / "files"
        self.assertEqual(self.run_driver("complete", parts, self.game), (0, ""))
        self.assertEqual((self.game / "micro.exe").read_bytes(), program)
        self.assertEqual((self.game / "ddraw.dll").read_bytes(), b"display")
        self.assertFalse((self.game / "characters").exists())
        self.write("files/characters/spi.model", b"new")
        self.write("files/characters/notes.txt", b"")
        self.write("game/characters/spi.model", b"old")
        self.write("game/characters/bon.model", b"another")
        self.assertEqual(self.run_driver("complete", parts, self.game), (0, ""))
        self.assertEqual({file.name: file.read_bytes() for file in (self.game / "characters").iterdir()},
                         {"spi.model": b"new", "bon.model": b"another"})
        for damaged in (fill[:-1], fill[:40], b"", fill.replace(struct.pack("<3I", 4, 100, 100),
                                                                struct.pack("<3I", 4, 100, 1 << 30))):
            self.write("files/micro.fill", damaged)
            (self.game / "micro.exe").unlink(missing_ok=True)
            self.assertEqual(self.run_driver("complete", parts, self.game)[0], 1)
            self.assertFalse((self.game / "micro.exe").exists())


if __name__ == "__main__":
    unittest.main()
