"""Sound samples (SAMP), found in the .TBS banks and in CARS.BIN."""
from dataclasses import dataclass

from .binary import FormatError, Reader


@dataclass
class Sample:
    rate: int
    bits: int
    channels: int
    pcm: bytes


def read_sample(data):
    """Return the sample, or None for an empty slot."""
    if not data:
        return None
    reader = Reader(data)
    rate, bits, block_size, stereo = reader.unpack("4I")
    channels = 2 if stereo else 1
    if bits not in (8, 16) or block_size != channels * bits // 8:
        raise FormatError(f"unexpected sample format: {bits} bits, {block_size} byte blocks")
    return Sample(rate, bits, channels, reader.bytes(reader.remaining))


def read_duplicates(data):
    """DUPL: how many copies of each following sample can play at once."""
    return Reader(data).u32()
