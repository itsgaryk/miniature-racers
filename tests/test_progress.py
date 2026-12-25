import csv
import datetime
import re
import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent / "tools"))
import progress

STATUS = '{"summary": "S", "approach": "A", "milestones": [{"name": "M1", "goal": "G", "status": "done"}]}'
HEADER = "address,size,name,area,status,notes\n"
DAY_1 = datetime.date(2026, 1, 1)
DAY_2 = datetime.date(2026, 1, 2)


class ProgressTest(unittest.TestCase):
    def setUp(self):
        temp = tempfile.TemporaryDirectory()
        self.addCleanup(temp.cleanup)
        self.root = Path(temp.name)
        (self.root / "progress").mkdir()
        (self.root / "progress" / "status.json").write_text(STATUS, encoding="utf-8")
        (self.root / "README.md").write_text(
            f"top\n{progress.BEGIN}\n{progress.END}\nbottom\n", encoding="utf-8")

    def functions(self, rows):
        (self.root / "progress" / "functions.csv").write_text(HEADER + rows, encoding="utf-8")

    def readme(self):
        return (self.root / "README.md").read_text(encoding="utf-8")

    def test_no_function_list_shows_no_figures(self):
        progress.update(self.root, DAY_1)
        self.assertIn("no figures yet", self.readme())
        self.assertNotIn("%", self.readme())
        self.assertTrue(self.readme().startswith("top\n"))
        self.assertTrue(self.readme().endswith("\nbottom\n"))

    def test_library_and_excluded_do_not_count_as_progress(self):
        self.functions("0x10,100,a,Audio,done,\n0x20,300,b,Audio,in-progress,\n"
                       "0x30,50,c,CRT,library,\n0x40,50,d,,excluded,unused\n0x50,100,e,,todo,\n")
        progress.update(self.root, DAY_1)
        self.assertIn("1 of 3 (33.3%), or 20.0% of the code by size", self.readme())
        self.assertIn("| Audio | 1 | 1 | 2 | 50.0% | 25.0% |", self.readme())
        self.assertIn("| Not assigned yet | 0 | 0 | 1 | 0.0% | 0.0% |", self.readme())
        self.assertIn("1 from libraries and 1 left out", self.readme())

    def test_percent_never_rounds_up_to_finished(self):
        self.assertEqual(progress.percent(9999, 10000), "99.9%")
        self.assertEqual(progress.percent(10, 10), "100.0%")

    def test_date_changes_only_with_the_data(self):
        progress.update(self.root, DAY_1)
        self.assertTrue(progress.update(self.root, DAY_2))
        self.assertIn("1 January 2026", self.readme())
        self.functions("0x10,100,a,Audio,todo,\n")
        self.assertFalse(progress.update(self.root, DAY_2, check=True))
        self.assertIn("1 January 2026", self.readme())
        progress.update(self.root, DAY_2)
        self.assertIn("2 January 2026", self.readme())

    def test_bad_rows_are_rejected(self):
        for rows in ("", "0x10,1,a,,nope,\n", "0x10,1,a,,excluded,\n", "0x10,x,a,,todo,\n",
                     "0x10,0,a,,todo,\n", "0x10,1,a,,todo\n",
                     "0x20,1,a,,todo,\n0x10,1,b,,todo,\n", "0x10,1,a,,todo,\n0x10,1,b,,todo,\n"):
            with self.subTest(rows=rows):
                self.functions(rows)
                with self.assertRaises(progress.DataError):
                    progress.update(self.root, DAY_1)


class WhatsLeftTest(unittest.TestCase):
    def test_lists_the_unfinished_functions(self):
        root = Path(__file__).resolve().parent.parent
        with open(root / "progress" / "functions.csv", encoding="utf-8", newline="") as file:
            unfinished = [row["address"] for row in csv.DictReader(file)
                          if row["status"] in ("todo", "in-progress")]
        text = (root / "docs" / "WHATS_LEFT.md").read_text(encoding="utf-8")
        listed = re.findall(r"^\| `(0x[0-9a-f]{8})` \|", text, re.MULTILINE)
        self.assertEqual(sorted(listed), unfinished)


if __name__ == "__main__":
    unittest.main()
