import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent / "tools"))
import link
from decomp import Object


class SavedState(unittest.TestCase):
    """The variables that a saved state of the debug menu holds lie next to each other."""

    def object(self):
        writer = link.ObjectWriter()
        data, _ = writer.section(".data", b"\1\2\3\4", link.DATA)
        memory, _ = writer.section(".bss", 8, link.MEMORY)
        writer.define("_g_value", 0, data)
        writer.define("_g_table", 0, memory)
        return writer.bytes()

    def section_names(self, data):
        count = int.from_bytes(data[2:4], "little")
        return [data[20 + 40 * i:28 + 40 * i].rstrip(b"\0") for i in range(count)]

    def test_variables_move_to_the_state(self):
        moved, reserved = link.set_apart(self.object())
        self.assertEqual(self.section_names(moved),
                         [link.STATE_SECTIONS[".data"].encode(), link.STATE_SECTIONS[".bss"].encode()])
        self.assertEqual(reserved, {})

    def test_reserved_variables_keep_the_order_of_the_original(self):
        places = {"g_late": 0x500010, "g_early": 0x500000}
        obj = Object(link.memory_object({"_g_late": 4, "_g_early": 6}, places.get))
        at = {s.name: s.value for s in obj.symbols.values()}
        self.assertEqual((at["_g_early"], at["_g_late"]), (0, 16))
        self.assertIn("_g_stateMemoryLast", at)


if __name__ == "__main__":
    unittest.main()
