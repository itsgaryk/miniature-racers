"""A bounds-checked cursor over bytes."""
import struct


class FormatError(ValueError):
    """The data does not follow the expected format."""


class Reader:
    def __init__(self, data, order="<"):
        self.data = data
        self.offset = 0
        self.order = order

    @property
    def remaining(self):
        return len(self.data) - self.offset

    def bytes(self, count):
        if count > self.remaining:
            raise FormatError(
                f"needed {count} bytes at offset {self.offset:#x}, only {self.remaining} left")
        start = self.offset
        self.offset += count
        return self.data[start:self.offset]

    def unpack(self, layout):
        """Read a struct layout, given without its byte order, as a tuple."""
        layout = struct.Struct(self.order + layout)
        return layout.unpack(self.bytes(layout.size))

    def u8(self):
        return self.unpack("B")[0]

    def u16(self):
        return self.unpack("H")[0]

    def s16(self):
        return self.unpack("h")[0]

    def u32(self):
        return self.unpack("I")[0]

    def cstring(self):
        end = self.data.find(b"\0", self.offset)
        if end < 0:
            raise FormatError(f"unterminated string at offset {self.offset:#x}")
        text = self.bytes(end - self.offset).decode("cp1252", "replace")
        self.offset += 1
        return text

    def expect_end(self, what):
        if self.remaining:
            raise FormatError(f"{what}: {self.remaining} bytes left over")
