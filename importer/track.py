"""Track layouts (SHET): sheets of tiles, road data, placed objects and lap checkpoints."""
from dataclasses import dataclass

from .binary import FormatError, Reader

MAP_SIZE = 8  # direction and surface maps split a tile into 8 by 8 squares


@dataclass
class Tile:
    sprite: int
    height: int  # of the corner with the lowest x and y; used when Sheet.uneven is set


@dataclass
class RoadTile:
    direction_map: int
    ground: int
    unknown_7: int
    rotation: int
    progress: int  # how far round the lap
    surface_map: int
    respawn: tuple  # (x, y) of the square to put a car back on


@dataclass
class PlacedObject:
    rotation: tuple
    position: tuple
    model: int
    casts_shadow: bool
    collides: bool
    depth_bias: int


@dataclass
class SpawnPoint:
    kind: int
    unknown_2: int
    position: tuple


@dataclass
class Sheet:
    id: int
    name: str
    position: tuple
    rotation: tuple
    columns: int
    rows: int
    tile_width: int
    tile_height: int
    tiles: list  # column by column: tiles[x * rows + y]
    has_corner_heights: int
    uneven: int
    unknown_ac: int
    unknown_c0: int
    depth_bias: int
    road: list  # RoadTiles in the same order as the tiles, or None
    objects: list
    spawn_points: list


@dataclass
class Track:
    object_file: str  # names of two development files, not on the disc
    texture_file: str
    view: tuple
    flag: int
    sheets: list
    checkpoints: list  # of (first, last) progress values
    direction_maps: list  # 64 bytes each, column by column
    camera_presets: list
    surface_maps: list


def read_track(data):
    reader = Reader(data)
    object_file = reader.cstring()
    texture_file = reader.cstring()
    view = reader.unpack("2h")
    flag = reader.u8()
    sheets = [_read_sheet(reader) for _ in range(reader.u16())]
    checkpoints = [reader.unpack("2B") for _ in range(reader.u16())]
    direction_maps = _read_maps(reader)
    camera_presets = [reader.unpack("3h") for _ in range(reader.u16())]
    surface_maps = _read_maps(reader)
    if any(reader.bytes(reader.remaining)):
        raise FormatError("track layout: unread data after the surface maps")
    return Track(object_file, texture_file, view, flag, sheets, checkpoints, direction_maps,
                 camera_presets, surface_maps)


def _read_maps(reader):
    return [reader.bytes(MAP_SIZE * MAP_SIZE) for _ in range(reader.u16())]


def _read_sheet(reader):
    sheet_id = reader.u16()
    name = reader.cstring()
    position = reader.unpack("4h")[:3]
    rotation = reader.unpack("4h")[:3]
    columns, rows, tile_width, tile_height = reader.unpack("4H")
    tiles = [Tile(*reader.unpack("Hh")) for _ in range(columns * rows)]
    has_road, has_corner_heights, uneven, unknown_ac, unknown_c0, depth_bias = \
        reader.unpack("4hBh")
    road = [_read_road_tile(reader) for _ in range(columns * rows)] if has_road == 1 else None
    objects = [_read_object(reader) for _ in range(reader.u16())]
    spawn_points = [_read_spawn_point(reader) for _ in range(reader.u16())]
    return Sheet(sheet_id, name, position, rotation, columns, rows, tile_width, tile_height, tiles,
                 has_corner_heights, uneven, unknown_ac, unknown_c0, depth_bias, road, objects,
                 spawn_points)


def _read_road_tile(reader):
    *fields, respawn = reader.unpack("H6B")
    return RoadTile(*fields, (respawn >> 4, respawn & 15))


def _read_object(reader):
    values = reader.unpack("8hH2Bh")
    model, casts_shadow, collides, depth_bias = values[8:]
    return PlacedObject(values[0:3], values[4:7], model, bool(casts_shadow), bool(collides),
                        depth_bias)


def _read_spawn_point(reader):
    kind, unknown, x, y, z, _ = reader.unpack("2H4h")
    return SpawnPoint(kind, unknown, (x, y, z))
