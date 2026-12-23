"""Headers of the Smacker videos (.SMK). The game plays them through smackw32.dll."""
from dataclasses import dataclass

from .binary import FormatError, Reader

AUDIO_PRESENT = 0x40
AUDIO_16_BIT = 0x20
AUDIO_STEREO = 0x10
RING_FRAME = 1  # an extra frame at the end that leads back to the first


@dataclass
class AudioTrack:
    rate: int
    bits: int
    channels: int


@dataclass
class Video:
    width: int
    height: int
    frame_count: int
    frame_ms: float
    audio: list


def read_video(data):
    """Read the header and check that the frames fill the rest of the file."""
    reader = Reader(data)
    if reader.bytes(4) != b"SMK2":
        raise FormatError("not a Smacker 2 video")
    width, height, frame_count, rate, flags = reader.unpack("3IiI")
    reader.bytes(28)  # largest audio block of each track
    tree_size, *_ = reader.unpack("5I")
    audio = []
    for value in reader.unpack("7I"):
        kind = value >> 24
        if kind & AUDIO_PRESENT:
            audio.append(AudioTrack(value & 0xFFFFFF, 16 if kind & AUDIO_16_BIT else 8,
                                    2 if kind & AUDIO_STEREO else 1))
    reader.bytes(4)
    stored = frame_count + (flags & RING_FRAME)
    sizes = reader.unpack(f"{stored}I")
    reader.bytes(stored + tree_size)  # frame types, then the Huffman trees
    for size in sizes:
        reader.bytes(size & ~3)  # the low bits are flags
    reader.expect_end("video")
    # A positive rate is in milliseconds, a negative one in hundredths of a millisecond.
    return Video(width, height, frame_count, rate if rate > 0 else -rate / 100, audio)
