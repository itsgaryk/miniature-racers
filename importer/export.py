"""Write what the readers return as common file types: PNG, OBJ, WAV and JSON."""
import dataclasses
import json
import struct
import wave
import zlib

from .graphics import PAGE_SIZE, TEXTURED, TRANSPARENT


def _png_chunk(tag, data):
    return (struct.pack(">I", len(data)) + tag + data
            + struct.pack(">I", zlib.crc32(tag + data)))


def encode_png(width, height, pixels, palette, transparent=False):
    """Encode palette indices as a PNG. If transparent, index 0 is see-through."""
    rows = b"".join(b"\0" + pixels[y * width:(y + 1) * width] for y in range(height))
    return b"".join([
        b"\x89PNG\r\n\x1a\n",
        _png_chunk(b"IHDR", struct.pack(">2I5B", width, height, 8, 3, 0, 0, 0)),
        _png_chunk(b"PLTE", bytes(value for colour in palette for value in colour)),
        _png_chunk(b"tRNS", b"\0") if transparent else b"",
        _png_chunk(b"IDAT", zlib.compress(rows)),
        _png_chunk(b"IEND", b""),
    ])


def page_name(page, transparent):
    return f"page_{page:02d}{'_cutout' if transparent else ''}.png"


def _material(texture):
    kind = "cutout" if texture & TRANSPARENT else "page"
    return f"{kind if texture & TEXTURED else 'colour'}_{texture & 0xFF}"


def material_library(models, palette):
    """Return MTL text for every material that the models use."""
    textures = {_material(p.texture): p.texture for m in models for p in m.primitives}
    lines = []
    for name, texture in sorted(textures.items()):
        lines.append(f"newmtl {name}")
        if texture & TEXTURED:
            lines += ["Kd 1 1 1",
                      f"map_Kd {page_name(texture & 0xFF, bool(texture & TRANSPARENT))}"]
        else:
            lines.append("Kd " + " ".join(f"{v / 255:.4f}" for v in palette[texture & 0xFF]))
    return "\n".join(lines) + "\n"


def model_to_obj(model, library):
    """Return OBJ text in the game's own axes and units."""
    lines = [f"mtllib {library}"]
    lines += [f"v {x} {y} {z}" for x, y, z in model.vertices]
    corner_number = 0
    for primitive in model.primitives:
        lines.append(f"usemtl {_material(primitive.texture)}")
        face = []
        for corner in primitive.corners:
            corner_number += 1
            scale = 65536 * PAGE_SIZE
            lines.append(f"vt {corner.u / scale:.6f} {1 - corner.v / scale:.6f}")
            face.append(f"{corner.vertex + 1}/{corner_number}")
        lines.append("f " + " ".join(face))
    return "\n".join(lines) + "\n"


def write_wav(path, sample):
    with wave.open(str(path), "wb") as wav:
        wav.setnchannels(sample.channels)
        wav.setsampwidth(sample.bits // 8)
        wav.setframerate(sample.rate)
        wav.writeframes(sample.pcm)


def to_json(value):
    def convert(item):
        if dataclasses.is_dataclass(item):
            # Not asdict(), which copies every nested value first.
            return {f.name: getattr(item, f.name) for f in dataclasses.fields(item)}
        if isinstance(item, bytes):
            return list(item)
        raise TypeError(type(item))
    return json.dumps(value, default=convert, separators=(",", ":"))
