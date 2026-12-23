"""Collision outlines of 3D objects (COLL). This is the only big-endian chunk."""
from dataclasses import dataclass

from .binary import FormatError, Reader

CELL_SIZE = 64

# CollisionBox.kind
MATERIAL_MASK = 0x1F  # picks the impact sound
FALLING_EDGE = 0x20  # the edge has a negative slope
SOLID_BELOW = 0x80  # edge: the side with lower y is outside
SOLID_ABOVE = 0x40  # edge: the side with higher y is outside
EDGE_MASK = 0xC0  # neither bit set: the whole box is solid


@dataclass
class CollisionBox:
    x0: int
    y0: int
    x1: int
    y1: int
    kind: int
    slope: int  # 256 * dy / dx, or 32767 for a vertical edge
    angle: int  # 4096 is a full turn


@dataclass
class CollisionMap:
    width: int  # in cells
    height: int
    centre: tuple
    scale: int
    cells: list  # rows of lists of CollisionBox

    @property
    def empty(self):
        return not any(cell for row in self.cells for cell in row)


def read_collision(data):
    reader = Reader(data, ">")
    width, height, centre_x, centre_y, scale = reader.unpack("2B3H")
    base = reader.offset
    offsets = reader.unpack(f"{width * height}H")
    cells = []
    for offset in offsets:
        if offset != reader.offset - base:
            raise FormatError(f"collision cell at {offset:#x}, expected {reader.offset - base:#x}")
        cells.append([CollisionBox(*reader.unpack("5B2h")) for _ in range(reader.u8())])
    if reader.remaining > 3:
        reader.expect_end("collision map")
    rows = [cells[y * width:(y + 1) * width] for y in range(height)]
    return CollisionMap(width, height, (centre_x, centre_y), scale, rows)
