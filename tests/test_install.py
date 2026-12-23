"""Tests for taking the game's files from a disc image, zip or folder.

All data here is made up. With MM3_DATA set (see test_importer.py) the real files are checked too.
"""
import hashlib
import io
import os
import struct
import sys
import tempfile
import unittest
import wave
import zipfile
from contextlib import redirect_stderr, redirect_stdout
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent))
from importer import __main__ as command_line
from importer.binary import FormatError
from importer.disc import SYNC, SourceError, open_source
from importer.install import GameFile, install, read_file_list, registry_text
from importer.video import read_video

HELLO = b"hello" * 1000  # more than one sector
MUSIC = bytes(range(256)) * 147  # 16 sectors


def record(name, sector, size, folder=False):
    length = 33 + len(name) + (len(name) + 1) % 2
    data = struct.pack("<BBI4xI4x7xB6xB", length, 0, sector, size, 2 if folder else 0, len(name))
    return (data + name).ljust(length, b"\0")


def iso_bytes():
    """A disc with A.TXT and SUB/B.TXT, in 2,048-byte sectors."""
    dots = record(b"\0", 18, 2048, True) + record(b"\1", 18, 2048, True)
    root = dots + record(b"A.TXT;1", 20, len(HELLO)) + record(b"SUB", 19, 2048, True)
    sub = dots + record(b"B.TXT;1", 23, 3)
    descriptor = (b"\x01CD001\x01".ljust(156, b"\0") + record(b"\0", 18, 2048, True))
    sectors = [b""] * 16 + [descriptor, b"", root, sub, HELLO.ljust(3 * 2048, b"\0"), b"bye"]
    return b"".join(sector.ljust(-(-len(sector) // 2048) * 2048 or 2048, b"\0")
                    for sector in sectors)


def raw_bytes(iso, mode):
    header = SYNC + b"\0\0\0" + bytes([mode]) + (b"" if mode == 1 else b"\0" * 8)
    return b"".join((header + iso[i:i + 2048]).ljust(2352, b"\0")
                    for i in range(0, len(iso), 2048))


def game_file(source, target, data):
    return GameFile(source, target, len(data), hashlib.sha1(data).hexdigest())


FILES = [game_file("A.TXT", "a.txt", HELLO), game_file("SUB/B.TXT", "new/b.txt", b"bye")]


def video_bytes(frame=b"\0" * 8):
    header = b"SMK2" + struct.pack("<3IiI", 96, 128, 1, -6666, 1) + b"\0" * 28
    header += struct.pack("<5I", 4, 0, 0, 0, 0) + struct.pack("<8I", 0xE0005622, *[0] * 7)
    return header + struct.pack("<2I", 4 | 1, 4) + b"\0\0" + b"TREE" + frame


class InstallTest(unittest.TestCase):
    def setUp(self):
        self.folder = Path(self.enterContext(tempfile.TemporaryDirectory()))

    def write_image_with_music(self):
        data = raw_bytes(iso_bytes(), 2)
        start = len(data) // 2352
        (self.folder / "disc.img").write_bytes(data + b"\0" * 2352 * 2 + MUSIC)
        cue = self.folder / "disc.cue"
        cue.write_text('FILE "disc.img" BINARY\n  TRACK 1 MODE2/2352\n  INDEX 1 00:00:00\n'
                       f"  TRACK 2 AUDIO\n  INDEX 0 00:00:{start}\n  INDEX 1 00:00:{start + 2}\n")
        return cue

    def check_install(self, path, music=0):
        output = self.folder / "out"
        with open_source(path) as source:
            report = install(source, output, FILES)
        self.assertEqual((report.written, report.missing, report.different, report.music),
                         (2, [], [], music))
        self.assertEqual((output / "a.txt").read_bytes(), HELLO)
        self.assertEqual((output / "new" / "b.txt").read_bytes(), b"bye")
        return output

    def test_sector_layouts(self):
        iso = iso_bytes()
        for name, data in (("a.iso", iso), ("b.bin", raw_bytes(iso, 1)),
                           ("c.img", raw_bytes(iso, 2))):
            with self.subTest(name=name):
                (self.folder / name).write_bytes(data)
                self.check_install(self.folder / name)

    def test_cue_sheet_gives_music(self):
        output = self.check_install(self.write_image_with_music(), music=1)
        with wave.open(str(output / "music" / "track02.wav")) as wav:
            self.assertEqual((wav.getnchannels(), wav.getframerate()), (2, 44100))
            self.assertEqual(wav.readframes(wav.getnframes()), MUSIC)

    def test_image_uses_the_cue_sheet_next_to_it(self):
        self.write_image_with_music()
        self.check_install(self.folder / "disc.img", music=1)

    def test_one_image_for_each_track(self):
        (self.folder / "1.bin").write_bytes(raw_bytes(iso_bytes(), 1))
        (self.folder / "2.bin").write_bytes(b"\0" * 2352 + MUSIC)
        cue = self.folder / "disc.cue"
        cue.write_text('FILE "1.bin" BINARY\nTRACK 01 MODE1/2352\nINDEX 01 00:00:00\n'
                       'FILE "2.bin" BINARY\nTRACK 02 AUDIO\nINDEX 00 00:00:00\n'
                       'INDEX 01 00:00:01\n')
        output = self.check_install(cue, music=1)
        with wave.open(str(output / "music" / "track02.wav")) as wav:
            self.assertEqual(wav.readframes(wav.getnframes()), MUSIC)

    def test_zip(self):
        cue = self.write_image_with_music()
        archive = self.folder / "disc.zip"
        with zipfile.ZipFile(archive, "w") as contents:
            for path in (cue, cue.with_suffix(".img")):
                contents.write(path, f"../folder/{path.name}")
        self.check_install(archive, music=1)

    def test_folder_ignores_case(self):
        for name, data in (("levels/x", b""), ("a.txt", HELLO), ("Sub/B.txt", b"bye")):
            path = self.folder / "game" / name
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_bytes(data)
        self.check_install(self.folder / "game")

    def test_wrong_files_are_reported_and_left_out(self):
        (self.folder / "a.iso").write_bytes(iso_bytes())
        files = [game_file("A.TXT", "a.txt", b"other"), game_file("C.TXT", "c.txt", b"")]
        with open_source(self.folder / "a.iso") as source:
            report = install(source, self.folder / "out", files)
        self.assertEqual((report.written, report.missing, report.different),
                         (0, ["C.TXT"], ["A.TXT"]))
        self.assertFalse((self.folder / "out").exists())

    def test_bad_sources_are_rejected(self):
        (self.folder / "short.iso").write_bytes(iso_bytes()[:20 * 2048])
        (self.folder / "other.iso").write_bytes(b"\1" * 2048 * 20)
        (self.folder / "lost.cue").write_text('FILE "gone.bin" BINARY\n')
        (self.folder / "empty").mkdir()
        with open_source(self.folder / "short.iso") as source, self.assertRaises(FormatError):
            source.read("A.TXT")
        for name, error in (("other.iso", FormatError), ("lost.cue", SourceError),
                            ("empty", SourceError), ("nothing", SourceError)):
            with self.subTest(name=name), self.assertRaises(error):
                with open_source(self.folder / name):
                    pass

    def test_registry_paths_end_in_a_backslash(self):
        for folder in ("C:\\MM3", "C:\\MM3\\"):
            self.assertEqual(registry_text(folder).count('="C:\\\\MM3\\\\"\r\n'), 4)

    def test_command_line_fails_when_files_are_missing(self):
        (self.folder / "a.iso").write_bytes(iso_bytes())
        with redirect_stdout(io.StringIO()) as printed, redirect_stderr(io.StringIO()):
            self.assertEqual(command_line.install_game(
                self.folder / "a.iso", self.folder / "out", True, None), 1)
        self.assertIn("0 of 172 game files", printed.getvalue())


class FileListTest(unittest.TestCase):
    def test_list_is_well_formed(self):
        files = read_file_list()
        self.assertEqual(len({file.target for file in files}), len(files))
        for file in files:
            self.assertRegex(file.sha1, r"^[0-9a-f]{40}$")
            self.assertRegex(file.target, r"^[a-z0-9_]+([/.][a-z0-9_]+)+$")


class VideoTest(unittest.TestCase):
    def test_header(self):
        video = read_video(video_bytes())
        self.assertEqual((video.width, video.height, video.frame_count, video.frame_ms),
                         (96, 128, 1, 66.66))
        self.assertEqual([vars(track) for track in video.audio],
                         [dict(rate=22050, bits=16, channels=1)])

    def test_wrong_size_is_rejected(self):
        for frame in (b"\0" * 7, b"\0" * 9):
            with self.subTest(size=len(frame)), self.assertRaises(FormatError):
                read_video(video_bytes(frame))


@unittest.skipUnless(os.environ.get("MM3_DATA"), "MM3_DATA is not set")
class OriginalFilesTest(unittest.TestCase):
    def test_every_file_is_the_known_version(self):
        folder = Path(self.enterContext(tempfile.TemporaryDirectory()))
        files = read_file_list()
        with open_source(Path(os.environ["MM3_DATA"])) as source:
            report = install(source, folder, files)
        self.assertEqual((report.written, report.missing, report.different), (len(files), [], []))

    def test_every_video_reads(self):
        videos = list((Path(os.environ["MM3_DATA"]) / "STREAMS").rglob("*.SMK"))
        self.assertTrue(videos)
        for path in videos:
            with self.subTest(path=path.name):
                read_video(path.read_bytes())


if __name__ == "__main__":
    unittest.main()
