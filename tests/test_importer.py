"""Tests for the asset readers.

All data here is made up. Set MM3_DATA to the folder that holds LEVELS from your own copy of
the game to also read every original file.
"""
import io
import os
import struct
import sys
import tempfile
import unittest
import wave
import zlib
from contextlib import redirect_stderr, redirect_stdout
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent))
from importer import __main__ as command_line
from importer import export
from importer.binary import FormatError
from importer.collision import read_collision
from importer.container import read_cars, read_chunks
from importer.frontend import read_background_objects, read_map_points
from importer.graphics import (Sprite, read_animation, read_palette, read_palette_patch,
                               read_sprites)
from importer.model import read_model
from importer.sound import read_sample
from importer.track import read_track


def chunk(tag, data):
    return tag + struct.pack("<I", len(data)) + data


def model_bytes(texture=0x8001, last_vertex=0):
    vertices = [(0, 0, 0), (10, 0, 0), (0, 10, -5)]
    data = struct.pack("<8I", 3, 1, 0, 0, 32, 32 + 24, 0, 0)
    data += b"".join(struct.pack("<3hH", *vertex, 0) for vertex in vertices)
    data += struct.pack("<2H", 4 + 12 * 4, 3)
    for vertex, junk in ((0, texture), (1, 0x1234), (2, 0x1234), (last_vertex, 0x1234)):
        data += struct.pack("<2H2i", vertex, junk, vertex << 16, 128 << 16)
    return data


def sample_bytes(pcm=b"\x01\x00\x02\x00"):
    return struct.pack("<4I", 22050, 16, 2, 0) + pcm


def track_bytes(tail=b"\0" * 7):
    data = b"a.obj\0b.tim\0" + struct.pack("<2hBH", 5, 6, 1, 1)
    data += struct.pack("<H", 9) + b"table\0" + struct.pack("<8h", 1, 2, 3, 0, 4, 5, 6, 0)
    data += struct.pack("<4H", 2, 1, 256, 300)
    data += struct.pack("<HhHh", 7, -1, 8, -2)
    data += struct.pack("<4hBh", 1, 0, 1, 0, 2, -3)
    data += struct.pack("<H6B", 300, 1, 0, 2, 50, 4, 0x35) * 2
    data += struct.pack("<H", 1) + struct.pack("<8hH2Bh", 10, 20, 30, 0, 40, 50, 60, 0, 12, 1, 0, -8)
    data += struct.pack("<H", 1) + struct.pack("<2H4h", 3, 0, 70, 80, 90, 0)
    data += struct.pack("<H4B", 2, 0, 9, 10, 20)
    data += struct.pack("<H", 1) + bytes(range(64))
    data += struct.pack("<H3h", 1, 100, 200, 300)
    data += struct.pack("<H", 1) + b"\1" * 64
    return data + tail


class ContainerTest(unittest.TestCase):
    def test_chunks(self):
        data = chunk(b"PAGE", b"abc") + b"DUPL" + struct.pack("<I", 4) + chunk(b"SAMP", b"")
        self.assertEqual([(c.tag, c.data, c.offset) for c in read_chunks(data)],
                         [("PAGE", b"abc", 8), ("DUPL", struct.pack("<I", 4), 15),
                          ("SAMP", b"", 27)])

    def test_damaged_containers_are_rejected(self):
        for data in (b"PAGE\x05\0\0\0abc", b"PAGE\x05", b"\0\0\0\0\0\0\0\0"):
            with self.subTest(data=data), self.assertRaises(FormatError):
                read_chunks(data)

    def test_cars(self):
        car = chunk(b"SAMP", b"")
        table = b"".join(struct.pack("<2I", 264 + i * len(car), len(car)) for i in range(32))
        cars = read_cars(b"CARS" + struct.pack("<I", 256) + table + car * 32)
        self.assertEqual([c[0].tag for c in cars], ["SAMP"] * 32)
        with self.assertRaises(FormatError):
            read_cars(b"CARS" + struct.pack("<I", 256) + table + car * 31)


class GraphicsTest(unittest.TestCase):
    def test_palettes_drop_the_unused_byte(self):
        self.assertEqual(read_palette(b"\1\2\3\0" * 256), [(1, 2, 3)] * 256)
        self.assertEqual(read_palette_patch(b"\1\2\3\0" * 10), [(1, 2, 3)] * 10)
        with self.assertRaises(FormatError):
            read_palette(b"\0" * 768)

    def test_sprites(self):
        self.assertEqual(read_sprites(struct.pack("<2H4B", 0xC002, 0, 1, 2, 3, 4)),
                         [Sprite(0xC002, 1, 2, 3, 4)])

    def test_animation(self):
        frames = [struct.pack("<2I", 0, 4) + bytes([value] * 4) for value in (1, 2, 3)]
        data = struct.pack("<8H", 2, 5, 0, 0, 1, 6, 10, 20) + b"\xff" * 8 + struct.pack("<I", 9)
        # The low two bits of a frame offset are flags that the game ignores.
        data += struct.pack("<3I", 12, 24 | 1, 36) + b"".join(frames)
        animation = read_animation(data)
        self.assertEqual(animation.sprite, 9)
        first, second = animation.sequences
        self.assertEqual(first.frames, [b"\1" * 4, b"\2" * 4])
        self.assertEqual(second.frames, [b"\3" * 4])
        self.assertEqual((second.ticks_per_frame, second.random_wait_max), (6, 20))


class ModelTest(unittest.TestCase):
    def test_model(self):
        model = read_model(model_bytes())
        self.assertEqual(model.vertices[2], (0, 10, -5))
        primitive = model.primitives[0]
        self.assertEqual(primitive.texture, 0x8001)
        self.assertEqual([c.vertex for c in primitive.corners], [0, 1, 2])
        self.assertEqual(primitive.corners[1].u, 1 << 16)

    def test_empty_slot(self):
        self.assertIsNone(read_model(b""))

    def test_damaged_models_are_rejected(self):
        for data in (model_bytes(last_vertex=1), model_bytes(last_vertex=3), model_bytes()[:-1],
                     model_bytes() + b"\0"):
            with self.subTest(size=len(data)), self.assertRaises(FormatError):
                read_model(data)


class CollisionTest(unittest.TestCase):
    def test_cells_are_rows_of_boxes(self):
        box = struct.pack(">5B2h", 1, 2, 3, 4, 0x85, -256, 1024)
        data = struct.pack(">2B3H", 2, 1, 64, 32, 4096) + struct.pack(">2H", 4, 5)
        data += b"\0" + b"\1" + box + b"\0\0"
        collision = read_collision(data)
        self.assertEqual((collision.centre, collision.scale), ((64, 32), 4096))
        self.assertEqual(collision.cells[0][0], [])
        self.assertEqual(vars(collision.cells[0][1][0]),
                         dict(x0=1, y0=2, x1=3, y1=4, kind=0x85, slope=-256, angle=1024))
        self.assertFalse(collision.empty)

    def test_wrong_cell_offset_is_rejected(self):
        with self.assertRaises(FormatError):
            read_collision(struct.pack(">2B3HH", 1, 1, 0, 0, 0, 9) + b"\0")


class TrackTest(unittest.TestCase):
    def test_track(self):
        track = read_track(track_bytes())
        self.assertEqual((track.object_file, track.view), ("a.obj", (5, 6)))
        sheet = track.sheets[0]
        self.assertEqual((sheet.name, sheet.position, sheet.rotation, sheet.depth_bias),
                         ("table", (1, 2, 3), (4, 5, 6), -3))
        self.assertEqual([(t.sprite, t.height) for t in sheet.tiles], [(7, -1), (8, -2)])
        self.assertEqual(vars(sheet.road[1]), dict(
            direction_map=300, ground=1, unknown_7=0, rotation=2, progress=50, surface_map=4,
            respawn=(3, 5)))
        placed = sheet.objects[0]
        self.assertEqual((placed.rotation, placed.position, placed.model),
                         ((10, 20, 30), (40, 50, 60), 12))
        self.assertEqual((placed.casts_shadow, placed.collides, placed.depth_bias),
                         (True, False, -8))
        self.assertEqual(sheet.spawn_points[0].position, (70, 80, 90))
        self.assertEqual(track.checkpoints, [(0, 9), (10, 20)])
        self.assertEqual(track.direction_maps, [bytes(range(64))])
        self.assertEqual(track.camera_presets, [(100, 200, 300)])
        self.assertEqual(track.surface_maps, [b"\1" * 64])

    def test_unread_data_is_rejected(self):
        with self.assertRaises(FormatError):
            read_track(track_bytes(tail=b"\0\0\1"))


class FrontendTest(unittest.TestCase):
    def test_background_objects(self):
        data = struct.pack("<H2i2Hi", 1, -5, 6, 0x8007, 0, 8)
        self.assertEqual(vars(read_background_objects(data)[0]),
                         dict(x=-5, y=6, model=0x8007, unknown_a=0, height=8))

    def test_map_points(self):
        rows = read_map_points(struct.pack("<120i", *range(120)))
        self.assertEqual(len(rows), 2)
        self.assertEqual(rows[1][0], (60, 61))


class ExportTest(unittest.TestCase):
    def test_png_holds_the_pixels(self):
        png = export.encode_png(2, 2, b"\0\1\2\3", [(i, i, i) for i in range(256)], True)
        start = png.index(b"IDAT")
        size, = struct.unpack(">I", png[start - 4:start])
        self.assertEqual(zlib.decompress(png[start + 4:start + 4 + size]), b"\0\0\1\0\2\3")
        self.assertIn(b"tRNS\0", png)

    def test_wav(self):
        output = Path(self.enterContext(tempfile.TemporaryDirectory())) / "a.wav"
        export.write_wav(output, read_sample(sample_bytes()))
        with wave.open(str(output)) as wav:
            self.assertEqual((wav.getframerate(), wav.readframes(9)), (22050, b"\1\0\2\0"))

    def test_command_line(self):
        folder = Path(self.enterContext(tempfile.TemporaryDirectory()))
        source = folder / "TEST.BIN"
        source.write_bytes(
            chunk(b"PALE", b"\xff\0\0\0" * 256) + chunk(b"PAGE", bytes(65536)) * 2
            + chunk(b"OBJT", model_bytes()) + chunk(b"SHAD", b"") + chunk(b"SHET", track_bytes())
            + chunk(b"SAMP", sample_bytes()))
        with redirect_stdout(io.StringIO()) as printed:
            self.assertEqual(command_line.check([source]), 0)
        self.assertIn("7 chunks and 0 videos read, 0 errors", printed.getvalue())

        command_line.export_file(source, folder / "out", None)
        self.assertEqual({path.name for path in (folder / "out").iterdir()}, {
            "page_00.png", "page_00_cutout.png", "page_01.png", "page_01_cutout.png",
            "objt_00.obj", "materials.mtl", "shet_00.json", "samp_00.wav"})
        self.assertIn("map_Kd page_01.png", (folder / "out" / "materials.mtl").read_text())
        self.assertIn("f 1/1 2/2 3/3", (folder / "out" / "objt_00.obj").read_text())

    def test_check_reports_damage(self):
        source = Path(self.enterContext(tempfile.TemporaryDirectory())) / "TEST.BIN"
        source.write_bytes(chunk(b"PAGE", b"short"))
        with redirect_stdout(io.StringIO()), redirect_stderr(io.StringIO()) as errors:
            self.assertEqual(command_line.check([source]), 1)
        self.assertIn("PAGE at 0x8", errors.getvalue())


@unittest.skipUnless(os.environ.get("MM3_DATA"), "MM3_DATA is not set")
class OriginalFilesTest(unittest.TestCase):
    def test_every_chunk_reads(self):
        levels = Path(os.environ["MM3_DATA"]) / "LEVELS"
        files = [levels / "CARS.BIN", *sorted(levels.glob("*/*"))]
        self.assertGreater(len(files), 1)
        with redirect_stdout(io.StringIO()) as printed:
            self.assertEqual(command_line.check(files), 0)
        self.assertIn("0 errors", printed.getvalue())


if __name__ == "__main__":
    unittest.main()
