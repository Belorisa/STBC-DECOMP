"""Tests of tools/rename_resolve.py: a rename-only side merged with the other side's changes.

    python -m unittest discover -s tools/tests
"""

import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import rename_resolve as rr  # noqa: E402

BASE = """int Ship::Unknown5B6170( int a ) {
	int unknown1C = a;
	return unknown1C + this->unknown20;
}

void Hull::Reset() {
	unknown20 = 0;
}
"""


class RenameOf(unittest.TestCase):
    def lines(self, text):
        return text.splitlines(keepends=True)

    def test_a_pure_rename_is_recognised(self):
        other = BASE.replace("Unknown5B6170", "GetChecksum").replace("unknown1C", "checksum")
        pairs, sure, mixed = rr.rename_of(self.lines(BASE), self.lines(other))
        self.assertEqual(sure, {"Unknown5B6170": "GetChecksum", "unknown1C": "checksum"})
        self.assertFalse(mixed)

    def test_a_code_change_is_not_a_rename(self):
        self.assertIsNone(rr.rename_of(self.lines(BASE), self.lines(BASE.replace("= 0;", "= 1;"))))
        self.assertIsNone(rr.rename_of(self.lines(BASE), self.lines(BASE + "int x;\n")))
        self.assertIsNone(rr.rename_of(self.lines(BASE), self.lines(BASE)))   # no rename at all

    def test_a_scoped_rename_is_mixed(self):
        other = BASE.replace("this->unknown20", "this->shieldLevel")   # Ship's member only, not Hull's
        _, sure, mixed = rr.rename_of(self.lines(BASE), self.lines(other))
        self.assertEqual(mixed, {"unknown20"})
        self.assertNotIn("unknown20", sure)


class Resolve(unittest.TestCase):
    def test_the_other_sides_change_takes_the_new_names(self):
        renamed = BASE.replace("unknown1C", "checksum")
        changed = BASE.replace("return unknown1C + this->unknown20;", "return unknown1C ^ this->unknown20;")
        text, doubts, which = rr.resolve_text(BASE, changed, renamed)
        self.assertEqual(which, "theirs")
        self.assertIn("int checksum = a;", text)
        self.assertIn("return checksum ^ this->unknown20;", text)
        self.assertEqual(doubts, [])

    def test_either_side_may_be_the_rename(self):
        renamed = BASE.replace("unknown1C", "checksum")
        changed = BASE.replace("= 0;", "= 1;")
        a = rr.resolve_text(BASE, renamed, changed)
        b = rr.resolve_text(BASE, changed, renamed)
        self.assertEqual(a[0], b[0])
        self.assertEqual((a[2], b[2]), ("ours", "theirs"))
        self.assertIn("unknown20 = 1;", a[0])
        self.assertIn("int checksum = a;", a[0])

    def test_added_and_deleted_lines_follow_the_changed_side(self):
        renamed = BASE.replace("unknown1C", "checksum")
        changed = BASE.replace("	int unknown1C = a;\n", "	int unknown1C = a;\n	unknown1C *= 2;\n").replace(
            "void Hull::Reset() {\n	unknown20 = 0;\n}\n", "")
        text, doubts, _ = rr.resolve_text(BASE, changed, renamed)
        self.assertIn("	checksum *= 2;\n", text)
        self.assertNotIn("Hull::Reset", text)
        self.assertEqual(doubts, [])

    def test_a_scoped_name_on_a_changed_line_is_kept_and_listed(self):
        renamed = BASE.replace("this->unknown20", "this->shieldLevel")
        changed = BASE.replace("	unknown20 = 0;", "	unknown20 = 7;")
        text, doubts, _ = rr.resolve_text(BASE, changed, renamed)
        self.assertIn("this->shieldLevel", text)
        self.assertIn("	unknown20 = 7;", text)          # not renamed: the rename left Hull's member alone
        self.assertEqual([names for _, names in doubts], [["unknown20"]])

    def test_two_real_changes_are_left_alone(self):
        self.assertIsNone(rr.resolve_text(BASE, BASE.replace("= 0;", "= 1;"), BASE.replace("= a;", "= -a;")))


if __name__ == "__main__":
    unittest.main()
