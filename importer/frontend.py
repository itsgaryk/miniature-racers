"""Chunks that only the menu files (FRONTEND.*) contain."""
from dataclasses import dataclass

from .binary import FormatError, Reader

MAP_COLUMNS = 30


@dataclass
class BackgroundObject:
    x: int
    y: int
    model: int
    unknown_a: int
    height: int


def read_background_objects(data):
    """BOBJ: objects placed on the menu map."""
    reader = Reader(data)
    objects = [BackgroundObject(*reader.unpack("2i2Hi")) for _ in range(reader.u16())]
    reader.expect_end("background objects")
    return objects


def read_map_points(data):
    """CAMP: rows of 30 (x, y) points across the menu map."""
    row_size = MAP_COLUMNS * 8
    if len(data) % row_size:
        raise FormatError(f"map points are {len(data)} bytes, not a multiple of {row_size}")
    reader = Reader(data)
    return [[reader.unpack("2i") for _ in range(MAP_COLUMNS)]
            for _ in range(len(data) // row_size)]


def read_credits(data):
    return data.decode("cp1252", "replace").splitlines()
