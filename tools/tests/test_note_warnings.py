"""Tests of what the build checks beside the bytes: an annotated ORIGINAL-ASM function is counted apart
(decomp.summarize), a note or a ledger row the build contradicts is warned about (decomp.note_warnings), regress names
a counted match that became MATCH-PENDING, and the merge lists the ledgers a lane changed (merge_lane.ledger_lines).

    python -m unittest discover -s tools/tests
"""

import contextlib
import io
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import decomp  # noqa: E402
import merge_lane  # noqa: E402


class Image:
    text = (None, 0x401000, 1000, 0, 1000)


def row(addr, status="MATCH", size=10, **more):
    r = {"addr": "0x%X" % addr, "name": "F%X" % addr, "unit": "game/Probe", "line": 1, "status": status,
         "score": 100.0 if status == "MATCH" else 90.0, "size": size, "src": "x"}
    r.update(more)
    return r


PENDING = [{"rule": "R17", "tier": "match", "text": "marked MATCH-PENDING: a carrier"}]
LEDGER = ("| address | function | rule | deviation | status |\n|---|---|---|---|---|\n"
          "| 0x402000 | `A` | R17 | a carrier | MATCH-PENDING |\n"
          "| 0x403000 | `B` | R18 | an __asm block; 10 bytes | ORIGINAL-ASM |\n"
          "| 0x404000 | `C` | R17 | once a carrier | MATCH-PENDING |\n")


class Summary(unittest.TestCase):
    def test_annotated_asm_is_counted_apart(self):
        rows = [row(0x401000), row(0x403000, size=30, asm=True), row(0x405000, "DIFF", asm=True, size=20)]
        s = decomp.summarize(rows, Image, ledger="")
        self.assertEqual(s["functions"], 1)
        self.assertEqual(s["matched_rules"], 1)
        self.assertEqual(s["source_bytes"], 10)
        self.assertEqual(s["diff"], 0)
        self.assertEqual((s["original_asm"], s["original_asm_bytes"]), (2, 50))
        self.assertEqual(s["original_asm_unmatched"], ["0x405000"])


    def test_ruled_match_is_a_number_inside_the_headline(self):
        ledger = "| 0x401000 | `A` | - | by name | RULED-MATCH |\n| 0x402000 | `B` | - | by name | RULED-MATCH |\n"
        rows = [row(0x401000), row(0x402000, rules=PENDING), row(0x403000)]
        s = decomp.summarize(rows, Image, ledger=ledger)
        self.assertEqual((s["matched_rules"], s["ruled_matched"]), (2, 1))


class RuledMatch(unittest.TestCase):
    ROW = "| 0x401000 | `A` | - | by name | RULED-MATCH |\n"

    def test_a_row_names_a_function_that_counts(self):
        self.assertEqual(decomp.note_warnings([row(0x401000)], self.ROW), [])
        for r in ([row(0x401000, "DIFF")], []):
            self.assertIn("RULED-MATCH", decomp.note_warnings(r, self.ROW)[0])

    def test_two_statuses_for_one_address(self):
        got = decomp.note_warnings([row(0x401000, rules=PENDING)], self.ROW + self.ROW.replace("RULED-MATCH", "MATCH-PENDING"))
        self.assertTrue(any("two statuses" in w for w in got))


class Notes(unittest.TestCase):
    def warnings(self, rows, ledger=LEDGER):
        return decomp.note_warnings(rows, ledger)

    def test_stale_parked_note(self):
        got = self.warnings([row(0x401000, parked="register wall")], "")
        self.assertEqual(len(got), 1)
        self.assertIn("exact under a // PARKED:", got[0])

    def test_shared_note_stands_while_one_instance_is_open(self):
        rows = [row(0x401000, draft="structure: the block test"),
                row(0x401100, "DIFF", draft="structure: the block test")]
        self.assertEqual(self.warnings(rows, ""), [])

    def test_open_function_keeps_its_note(self):
        self.assertEqual(self.warnings([row(0x401000, "DIFF", parked="register wall")], ""), [])

    def test_pending_without_a_row(self):
        got = self.warnings([row(0x402000, rules=PENDING), row(0x402100, rules=PENDING), row(0x404000, rules=PENDING)])
        self.assertEqual(len(got), 1)
        self.assertIn("0x402100", got[0])
        self.assertIn("without a row", got[0])

    def test_row_of_a_function_no_longer_pending(self):
        got = self.warnings([row(0x402000, rules=PENDING), row(0x404000)])
        self.assertEqual(len(got), 1)
        self.assertIn("lists 0x404000 as MATCH-PENDING", got[0])

    def test_asm_function_without_a_row(self):
        got = self.warnings([row(0x402000, rules=PENDING), row(0x404000, rules=PENDING),
                             row(0x403000, asm=True), row(0x403100, asm=True)])
        self.assertEqual(len(got), 1)
        self.assertIn("0x403100", got[0])


class Regress(unittest.TestCase):
    def test_a_counted_match_turned_pending_is_named(self):
        report = {"functions": [row(0x401000, rules=PENDING), row(0x401100)]}
        base = {"0x401000": {"name": "F401000", "status": "MATCH", "pending": False, "score": 100.0, "src": "x"},
                "0x401100": {"name": "F401100", "status": "MATCH", "pending": False, "score": 100.0, "src": "x"}}
        saved = decomp.load_report, decomp.load_json
        decomp.load_report = lambda: report
        decomp.load_json = lambda path: base
        out = io.StringIO()
        try:
            with contextlib.redirect_stdout(out):
                rc = decomp.cmd_regress(type("A", (), {"accept": None})())
        finally:
            decomp.load_report, decomp.load_json = saved
        self.assertEqual(rc, 0)
        lines = [l for l in out.getvalue().splitlines() if l.startswith("pending")]
        self.assertEqual(len(lines), 1)
        self.assertIn("0x401000", lines[0])
        self.assertIn("source unchanged", lines[0])


class Merge(unittest.TestCase):
    def test_ledger_changes_are_listed(self):
        got = merge_lane.ledger_lines("3\t1\tconfig/symbols.txt\n2\t0\tconfig/exceptions.md\n")
        self.assertEqual(len(got), 2)
        self.assertIn("config/symbols.txt: +3 -1", got[0])
        self.assertEqual(merge_lane.ledger_lines(""), [])

    def test_what_judges_a_lane(self):
        for path in ("tools", "config/project.json", "upstream", "config/declaration_sensitive.txt", ".claude",
                     "AGENTS.md", "docs/rulings.md"):
            self.assertIn(path, merge_lane.JUDGE_PATHS)

    def test_notes_listed_for_review(self):
        self.assertTrue(merge_lane.note_marked("// ORIGINAL-ASM: the original's __asm rol", "ORIGINAL-ASM"))
        self.assertTrue(merge_lane.note_marked("// PATCHED: retail nops the jne", "PATCHED:"))
        for kind in ("BUG:", "RULE-EXCEPTION:", "ORIGINAL-ASM", "PATCHED:", "volatile:"):
            self.assertIn(kind, merge_lane.NOTE_KINDS)


if __name__ == "__main__":
    unittest.main()
