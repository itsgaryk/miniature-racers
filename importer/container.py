"""The tagged-chunk container used by every level, front-end and sound file, and CARS.BIN."""
from dataclasses import dataclass

from .binary import FormatError, Reader

# These chunks have a payload of this size and no length field.
UNSIZED_CHUNKS = {"DUPL": 4}

CAR_COUNT = 32


@dataclass
class Chunk:
    tag: str
    data: bytes
    offset: int  # of the payload, within the data that was read


def read_chunks(data):
    reader = Reader(data)
    chunks = []
    while reader.remaining:
        raw_tag = reader.bytes(4)
        if not (raw_tag.isalnum() and raw_tag.isupper()):
            raise FormatError(f"no chunk tag at offset {reader.offset - 4:#x}")
        tag = raw_tag.decode("ascii")
        size = UNSIZED_CHUNKS[tag] if tag in UNSIZED_CHUNKS else reader.u32()
        offset = reader.offset
        chunks.append(Chunk(tag, reader.bytes(size), offset))
    return chunks


def is_car_file(data):
    return data[:4] == b"CARS"


def read_cars(data):
    """Return the chunk list of each car in CARS.BIN."""
    reader = Reader(data)
    if reader.bytes(4) != b"CARS":
        raise FormatError("not a car file")
    table_size = reader.u32()
    if table_size != CAR_COUNT * 8:
        raise FormatError(f"car table is {table_size} bytes, expected {CAR_COUNT * 8}")
    cars = []
    for _ in range(CAR_COUNT):
        offset, size = reader.unpack("2I")
        if offset + size > len(data):
            raise FormatError(f"car at {offset:#x} runs past the end of the file")
        cars.append(read_chunks(data[offset:offset + size]))
    return cars
