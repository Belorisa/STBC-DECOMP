"""Tests of merge_lane.py's listing of added lines marked invented, beside the BUG and RULE-EXCEPTION notes.

    python -m unittest discover -s tools/tests
"""

import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import merge_lane  # noqa: E402


class InventedMarked(unittest.TestCase):
    def test_forms(self):
        for line in ("\tinline int Count() { return n; }   // (invented) the inline the loop shows",
                     "// FUNCTION: STBC 0x401000",
                     "/* the name is invented: no string names it */",
                     " * Invented helper, nothing in retail names it",
                     "class StaticsUnit4B3510;   // an invented, marked name"):
            self.assertEqual(merge_lane.invented_marked(line), "invented" in line.lower(), line)

    def test_code_is_not_a_comment(self):
        self.assertFalse(merge_lane.invented_marked("\tint invented = 0;"))
        self.assertFalse(merge_lane.invented_marked('\tTrace("invented");'))


class NotesLines(unittest.TestCase):
    def test_grouped_and_capped(self):
        notes = [("src/game/A.cpp", 10, "BUG", "x = x;   // BUG: redundant: repeats the store above")]
        notes += [("src/game/B.cpp", 20 + k, "invented", "// (invented) helper %d" % k) for k in range(3)]
        notes += [("src/game/C.cpp", 5, "invented", "// (invented) text")]
        out = merge_lane.notes_lines(notes, shown=2)
        self.assertIn("BUG / RULE-EXCEPTION notes added, MATCH-PENDING notes removed: 1", out[0])
        self.assertEqual(out[2], "  #include lines added: none")
        self.assertIn("invented helpers, names and text added: 4 in 2 files", out[3])
        self.assertEqual(out[4:], ["    src/game/B.cpp (3)", "      :20  // (invented) helper 0",
                                   "      :21  // (invented) helper 1", "      ... and 1 more",
                                   "    src/game/C.cpp (1)", "      ... and 1 more"])

    def test_none(self):
        self.assertEqual(merge_lane.notes_lines([]),
                         ["  BUG / RULE-EXCEPTION notes added, MATCH-PENDING notes removed: none",
                          "  #include lines added: none",
                          "  invented helpers, names and text added: none"])

    def test_added_includes_are_listed(self):
        """A declaration-count function may be restored by a real include only, each listed at merge."""
        notes = [("src/game/DamageableObject.h", 12, "include", '#include "LODModel.h"')]
        out = merge_lane.notes_lines(notes)
        self.assertIn("#include lines added: 1", out[1])
        self.assertEqual(out[2], '    src/game/DamageableObject.h:12  #include "LODModel.h"')
        self.assertEqual(out[0], "  BUG / RULE-EXCEPTION notes added, MATCH-PENDING notes removed: none")


class MergeRecord(unittest.TestCase):
    def test_the_body_holds_what_the_merge_listed(self):
        body = merge_lane.merge_body(
            ["abc1234 names: TGString's placeholders"], ["accepted 0x401000 X::Y lost MATCH (DIFF, 98.0)"],
            [("0x554040", "GraphicsMenu::ChangeDisplayMode", "DIFF", 97.3, "frame/register")],
            merge_lane.notes_lines([("src/game/A.cpp", 10, "invented", "// (name invented)")]),
            ["  config/symbols.txt: +2 -1 lines (review: each claim's evidence, each row's status)"])
        for text in ("lane commits: 1", "abc1234 names:", "accepted 0x401000", "flips accepted: 1",
                     "0x554040 GraphicsMenu::ChangeDisplayMode", "invented helpers, names and text added: 1",
                     "config/symbols.txt: +2 -1"):
            self.assertIn(text, body)

    def test_an_empty_lane_still_has_a_record(self):
        body = merge_lane.merge_body([], [], [], merge_lane.notes_lines([]), [])
        self.assertIn("lane commits: 0", body)
        self.assertIn("nothing accepted, pending or dipped", body)


class Subjects(unittest.TestCase):
    def test_prefixes(self):
        for ok in ("match: x", "names: TGString", "cards: x", "tools: x", "rules: x", "docs: x", "baseline: x",
                   "merge: lane/x (y)"):
            self.assertTrue(ok.startswith(merge_lane.COMMIT_PREFIXES), ok)
        for bad in ("fix stuff", "WIP", "Match: x", "name: x"):
            self.assertFalse(bad.startswith(merge_lane.COMMIT_PREFIXES), bad)


if __name__ == "__main__":
    unittest.main()
