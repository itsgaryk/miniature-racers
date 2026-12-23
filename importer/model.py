"""3D objects (OBJT) and their shadows (SHAD, PSHD)."""
from dataclasses import dataclass

from .binary import FormatError, Reader

HEADER_SIZE = 32
VERTEX_SIZE = 8


@dataclass
class Corner:
    vertex: int
    u: int  # 16.16 fixed-point texels
    v: int


@dataclass
class Primitive:
    texture: int  # see graphics.TEXTURED
    corners: list  # three or four


@dataclass
class Model:
    vertices: list  # of (x, y, z)
    primitives: list


def read_model(data):
    """Return the model, or None for an empty slot."""
    if not data:
        return None
    reader = Reader(data)
    vertex_count, primitive_count, _, _, vertex_offset, primitive_offset, _, _ = reader.unpack("8I")
    if (vertex_offset, primitive_offset) != (HEADER_SIZE, HEADER_SIZE + VERTEX_SIZE * vertex_count):
        raise FormatError("unexpected model header")
    vertices = [reader.unpack("3hH")[:3] for _ in range(vertex_count)]
    primitives = [_read_primitive(reader, vertex_count) for _ in range(primitive_count)]
    reader.expect_end("model")
    return Model(vertices, primitives)


def _read_primitive(reader, vertex_count):
    size, count = reader.unpack("2H")
    if count not in (3, 4) or size != 4 + 12 * (count + 1):
        raise FormatError(f"primitive with {count} corners in {size} bytes")
    corners = []
    texture = None
    for _ in range(count + 1):
        vertex, corner_texture, u, v = reader.unpack("2H2i")
        if vertex >= vertex_count:
            raise FormatError(f"vertex {vertex} of {vertex_count}")
        if texture is None:
            texture = corner_texture  # the other corners hold junk here
        corners.append(Corner(vertex, u, v))
    if corners.pop().vertex != corners[0].vertex:
        raise FormatError("primitive does not end on its first vertex")
    return Primitive(texture, corners)
