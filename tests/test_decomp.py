import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent / "tools"))
import decomp

FUNCTIONS = """address,size,name,area,status,notes
0x00401000,16,sub_401000,a,todo,
0x00401010,16,sub_401010,a,todo,
0x00402000,16,sub_402000,b,todo,
0x00403000,16,_sprintf,c-runtime,library,
"""
UNITS = "start,unit,lane,flags\n0x00401000,one,A,\n0x00402000,two,B,\n"


class Tree(unittest.TestCase):
    def setUp(self):
        temp = tempfile.TemporaryDirectory()
        self.addCleanup(temp.cleanup)
        self.root = Path(temp.name)
        for folder in ("progress", "config", "include", "src"):
            (self.root / folder).mkdir()
        self.write("progress/functions.csv", FUNCTIONS)
        self.write("config/units.csv", UNITS)

    def write(self, name, text):
        (self.root / name).write_text(text, encoding="utf-8")

    def source(self):
        return decomp.Source(self.root)

    def rules(self, body, header=""):
        self.write("include/one.h", header)
        self.write("src/one.c", "// FUNCTION: 0x00401000\nvoid sub_401000(void)\n{\n" + body + "\n}\n")
        source = self.source()
        return [f.rule for f in decomp.check_rules(source, list(source.files))]


class NamesTest(Tree):
    def test_addresses_come_from_names_markers_headers_and_the_library(self):
        self.write("include/one.h", "extern int g_count;  // 0x00500000\n"
                                    "void Draw(int a,\n          int b);  // 0x00402000\n"
                                    "extern int (*g_handler)(int);  /* called later */ // 0x00500004\n"
                                    "extern struct car *g_cars[4];  // 0x00500008\n")
        self.write("src/one.c", "// FUNCTION: 0x00401000\nstatic int *Start(void)\n{\n    return 0;\n}\n")
        source = self.source()
        self.assertEqual(source.problems, [])
        for name, address in {"g_count": 0x500000, "Draw": 0x402000, "g_handler": 0x500004,
                              "g_cars": 0x500008, "Start": 0x401000, "g_50d2b4": 0x50D2B4,
                              "sprintf": 0x403000, "mystery": None}.items():
            self.assertEqual(source.address_of(name), address, name)

    def test_addresses_inside_struct_variables(self):
        self.write("include/one.h", "#define MAX_CARS 2\ntypedef struct\n{\n    int x;\n    int y;\n"
                                    "} car_t;  /* 0x8 */\n"
                                    "extern car_t g_cars[MAX_CARS];  // 0x00500000\n"
                                    "extern car_t g_500100;\n"
                                    "extern car_t *g_car;  // 0x00500200\n")
        source = self.source()
        self.assertEqual(source.name_at(0x500000), "g_cars")
        self.assertEqual(source.name_at(0x50000C), "g_cars+0xc")
        self.assertEqual(source.name_at(0x500104), "g_500100+0x4")
        self.assertIsNone(source.name_at(0x500010))
        self.assertIsNone(source.name_at(0x500204))
        self.assertIsNone(source.inside(0x500000))

    def test_conflicting_addresses_are_reported(self):
        self.write("include/one.h", "void Start(void);  // 0x00402000\nextern int g_500000;  // 0x00500004\n")
        self.write("src/one.c", "// FUNCTION: 0x00401000\nvoid Start(void)\n{\n}\n")
        self.assertEqual(len(self.source().problems), 2)

    def test_functions_must_be_listed_ordered_and_in_their_unit(self):
        self.write("src/one.c", "// FUNCTION: 0x00401010\nvoid b(void)\n{\n}\n"
                                "// FUNCTION: 0x00401000\nvoid a(void)\n{\n}\n"
                                "// FUNCTION: 0x00402000\nvoid c(void)\n{\n}\n"
                                "// FUNCTION: 0x00401008\nvoid d(void)\n{\n}\n")
        text = "\n".join(self.source().problems)
        self.assertIn("address order", text)
        self.assertIn("belongs to unit two", text)
        self.assertIn("no function starts at 0x00401008", text)

    def test_decorated_names(self):
        for decorated, plain in {"@sub_401000@8": "sub_401000", "_g_count": "g_count",
                                 "?Begin@@YIHXZ": "Begin", "?Lock@Surface@@QAEHXZ": "Surface::Lock",
                                 "__imp__BitBlt@36": "__imp_BitBlt"}.items():
            self.assertEqual(decomp.plain_name(decorated), plain)


class RulesTest(Tree):
    def test_clean_code_passes(self):
        self.assertEqual(self.rules("    while (*p++) ;\n    x = y * 10 + 0x20;\n    if (a) b = 1; /* volatile */"), [])

    def test_original_assembly_needs_a_note(self):
        self.assertEqual(self.rules("    __asm nop"), ["R18"])
        self.assertEqual(self.rules("    __asm nop   // asm: adc chain"), [])

    def test_tricks_are_found(self):
        for body, rule in {
                "    x = *(int *)((char *)car + 0x104);": "R4",
                "    volatile int x;": "R17",
                "    if (a) { }": "R17",
                "    x = x;": "R17",
                "    do { f(); } while (0);": "R17",
                "    __asm nop": "R18",
                "    extern int g_x;": "R2"}.items():
            self.assertEqual(self.rules(body), [rule], body)

    def test_a_type_or_global_declared_twice_is_found(self):
        self.write("include/two.h", "typedef struct { int a; } car_t;\nextern int g_x;\n")
        found = self.rules("", "typedef struct\n{\n    int b;\n} car_t;\nextern int g_x;\n")
        self.assertEqual(sorted(found), ["R1", "R2"])


if __name__ == "__main__":
    unittest.main()
