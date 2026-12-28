"""Tests for windows/display/synth.cpp, which plays the game's MIDI tunes.

It is compiled for this computer, so a C++ compiler is needed; without one the tests are skipped.
The instrument (a sine wave) and the tunes are made up here.
"""
import array
import math
import shutil
import struct
import subprocess
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
RATE = 44100


def chunk(name, data):
    return name + struct.pack("<I", len(data)) + data + b"\0" * (len(data) % 2)


def chunk_list(name, *parts):
    return chunk(b"LIST", name + b"".join(parts))


def instruments():
    """One melodic instrument and one drum kit, both a looped 441 Hz sine recorded at key 69."""
    sine = struct.pack("<100h", *(int(16000 * math.sin(2 * math.pi * i / 50)) for i in range(100)))
    settings = struct.pack("<IHhiII4I", 20, 69, 0, 0, 0, 1, 16, 0, 0, 100)
    release = struct.pack("<II4Hi", 8, 1, 0, 0, 0x209, 0, int(1200 * math.log2(0.5) * 65536))
    region = chunk_list(b"rgn ", chunk(b"rgnh", struct.pack("<6H", 0, 127, 0, 127, 0, 0)),
                        chunk(b"wsmp", settings), chunk(b"wlnk", struct.pack("<HHII", 0, 0, 1, 0)),
                        chunk_list(b"lart", chunk(b"art1", release)))
    both = [chunk_list(b"ins ", chunk(b"insh", struct.pack("<3I", 1, bank, 0)), chunk_list(b"lrgn", region))
            for bank in (0, 1 << 31)]
    wave = chunk_list(b"wave", chunk(b"fmt ", struct.pack("<HHIIHH", 1, 1, 22050, 44100, 2, 16)),
                      chunk(b"data", sine))
    return chunk(b"RIFF", b"DLS " + chunk(b"colh", struct.pack("<I", 2)) + chunk_list(b"lins", *both)
                 + chunk(b"ptbl", struct.pack("<3I", 8, 1, 0)) + chunk_list(b"wvpl", wave))


def tune(*tracks, division=100):
    """At 500,000 microseconds a beat, one of the 100 ticks of a beat lasts 5 ms."""
    return (b"MThd" + struct.pack(">IHHH", 6, 1, len(tracks), division)
            + b"".join(b"MTrk" + struct.pack(">I", len(t)) + t for t in tracks))


END = b"\x00\xff\x2f\x00"


class SynthTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        compiler = shutil.which("g++") or shutil.which("clang++")
        if not compiler:
            raise unittest.SkipTest("no C++ compiler")
        folder = tempfile.TemporaryDirectory()
        cls.addClassCleanup(folder.cleanup)
        cls.folder = Path(folder.name)
        subprocess.run([compiler, "-std=c++20", "-O1", "-Wall", "-Wextra", "-o", cls.folder / "driver",
                        ROOT / "tests/synth_driver.cpp", ROOT / "windows/display/synth.cpp"], check=True)

    def play(self, notes, bank=None):
        (self.folder / "bank").write_bytes(instruments() if bank is None else bank)
        (self.folder / "tune").write_bytes(notes)
        result = subprocess.run([self.folder / "driver", "bank", "tune", "out"], cwd=self.folder,
                                capture_output=True, text=True)
        if result.returncode:
            return result.stdout.strip()
        return array.array("h", (self.folder / "out").read_bytes())[::2]

    def loudness(self, sound, start, end):
        part = sound[int(start * RATE):int(end * RATE)]
        return math.sqrt(sum(s * s for s in part) / len(part)) if part else 0

    def pitch(self, sound, start, end):
        part = sound[int(start * RATE):int(end * RATE)]
        return sum(a < 0 <= b for a, b in zip(part, part[1:])) / (end - start)

    def test_note(self):
        """Sounds at once, holds, dies away, and then the tune is over."""
        sound = self.play(tune(b"\x00\x90\x45\x64" b"\x81\x48\x80\x45\x00" + END))      # 200 ticks: 1 s
        self.assertGreater(self.loudness(sound, 0, 0.02), 500)
        self.assertAlmostEqual(self.pitch(sound, 0.1, 0.9), 441, delta=3)
        self.assertAlmostEqual(self.loudness(sound, 0.1, 0.2) / self.loudness(sound, 0.8, 0.9), 1, delta=0.05)
        self.assertLess(self.loudness(sound, 1.3, 1.5), self.loudness(sound, 0.8, 0.9) / 20)
        self.assertTrue(1.4 < len(sound) / RATE < 1.7)

    def test_pitch_and_running_status(self):
        """An octave up, with a note-on of strength 0 as the end; then the pitch wheel, 2 semitones."""
        sound = self.play(tune(b"\x00\x90\x51\x64" b"\x64\x51\x00" b"\x64\xe0\x7f\x7f"
                               b"\x00\x90\x45\x64" b"\x64\x45\x00" + END))
        self.assertAlmostEqual(self.pitch(sound, 0.1, 0.4), 882, delta=6)
        self.assertAlmostEqual(self.pitch(sound, 1.1, 1.4), 441 * 2 ** (2 / 12), delta=6)

    def test_tempo_in_another_track(self):
        """The first track doubles the speed, so the second note comes after 0.25 s and not 0.5 s."""
        sound = self.play(tune(b"\x00\xff\x51\x03" + (250000).to_bytes(3, "big") + END,
                               b"\x64\x90\x45\x64" b"\x64\x80\x45\x00" + END))
        self.assertEqual(self.loudness(sound, 0, 0.24), 0)
        self.assertGreater(self.loudness(sound, 0.26, 0.3), 500)

    def test_damaged_files(self):
        notes = tune(b"\x00\x90\x45\x64" + END)
        self.assertEqual(self.play(notes, b"RIFF"), "bad instruments")
        self.assertEqual(self.play(b"MThd"), "bad tune")
        whole = instruments()
        for size in range(0, len(whole), 37):
            self.play(notes, whole[:size])      # may or may not play, but must not crash


if __name__ == "__main__":
    unittest.main()
