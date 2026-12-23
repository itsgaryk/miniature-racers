"""Palettes, texture pages, sprite rectangles and portrait animations."""
from dataclasses import dataclass

from .binary import FormatError, Reader

PAGE_SIZE = 256  # pixels, both ways

# Texture word, used by sprites (IPOS) and by the first corner of a primitive (OBJT).
# The low byte is a page index when TEXTURED is set and a palette index when it is not.
TEXTURED = 0x8000
TRANSPARENT = 0x4000  # palette index 0 is not drawn


def read_palette(data):
    """PALE and EPAL: 256 (red, green, blue) colours."""
    if len(data) != 1024:
        raise FormatError(f"palette is {len(data)} bytes, expected 1024")
    return [tuple(data[i:i + 3]) for i in range(0, 1024, 4)]


def read_palette_patch(data):
    """BPAL: ten colours for palette entries 245 to 254. The game halves each value."""
    if len(data) != 40:
        raise FormatError(f"palette patch is {len(data)} bytes, expected 40")
    return [tuple(data[i:i + 3]) for i in range(0, 40, 4)]


def read_page(data):
    """PAGE: 256 by 256 palette indices, top row first."""
    if len(data) != PAGE_SIZE * PAGE_SIZE:
        raise FormatError(f"page is {len(data)} bytes, expected {PAGE_SIZE * PAGE_SIZE}")
    return data


@dataclass
class Sprite:
    texture: int
    x: int
    y: int
    width: int
    height: int


def read_sprites(data):
    """IPOS: the sprite and track tile table."""
    if len(data) % 8:
        raise FormatError(f"sprite table is {len(data)} bytes, not a multiple of 8")
    reader = Reader(data)
    sprites = []
    while reader.remaining:
        texture, _, x, y, width, height = reader.unpack("2H4B")
        sprites.append(Sprite(texture, x, y, width, height))
    return sprites


def read_sprite_ids(data):
    """MARK and FMAK: sprite table indices that the game looks up by position."""
    if len(data) % 4:
        raise FormatError(f"sprite id list is {len(data)} bytes, not a multiple of 4")
    return list(Reader(data).unpack(f"{len(data) // 4}i"))


@dataclass
class AnimationSequence:
    ticks_per_frame: int
    random_wait_min: int
    random_wait_max: int
    frames: list  # of bytes: palette indices, width * height, then up to 3 padding bytes


@dataclass
class Animation:
    sprite: int  # index of the sprite rectangle that the frames are copied over
    sequences: list


def read_animation(data):
    """ANIM: two frame sequences that are copied over one sprite of a page."""
    reader = Reader(data)
    settings = [reader.unpack("4H") for _ in range(2)]
    reader.bytes(8)  # left over from the PlayStation version; the game overwrites it
    sprite = reader.u32()
    base = reader.offset
    sequences = []
    offsets = iter(reader.unpack(f"{settings[0][0] + settings[1][0]}I"))
    for count, ticks, wait_min, wait_max in settings:
        frames = []
        for _ in range(count):
            reader.offset = base + (next(offsets) & ~3)
            _, size = reader.unpack("2I")
            frames.append(reader.bytes(size))
        sequences.append(AnimationSequence(ticks, wait_min, wait_max, frames))
    return Animation(sprite, sequences)
