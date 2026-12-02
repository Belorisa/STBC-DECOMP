"""Tests of tools/branchload.py (a load on the other side of a branch).

    python -m unittest discover -s tools/tests
"""

import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import branchload as B  # noqa: E402


def ins(*rows):
    return [(0x1000 + 4 * i, m, o, 4) for i, (m, o) in enumerate(rows)]


class Crossing(unittest.TestCase):
    def test_retail_above(self):
        # TGUIObject::Move's shape: retail reads the parent before the visibility test
        retail = ins(("mov", "al, byte ptr [esi + 0x10]"), ("mov", "ecx, dword ptr [esi + 0x8]"),
                     ("test", "al, 8"), ("je", "0x1100"), ("push", "ecx"), ("ret", ""))
        ours = ins(("test", "byte ptr [esi + 0x10], 8"), ("je", "0x1100"),
                   ("mov", "edx, dword ptr [esi + 0x8]"), ("push", "edx"), ("ret", ""))
        r = B.crossing_loads(ours, retail)
        self.assertEqual(r["kind"], "crossing")
        self.assertEqual([(h["dir"], h["load"]) for h in r["hits"]],
                         [("retail-above", "int [R + 0x8]")])

    def test_ours_above(self):
        retail = ins(("test", "eax, eax"), ("je", "0x1100"), ("mov", "ecx, dword ptr [esi + 0x4c]"), ("ret", ""))
        ours = ins(("mov", "ecx, dword ptr [esi + 0x4c]"), ("test", "eax, eax"), ("je", "0x1100"), ("ret", ""))
        self.assertEqual([h["dir"] for h in B.crossing_loads(ours, retail)["hits"]], ["ours-above"])

    def test_same_block_reorder_is_not_crossing(self):
        retail = ins(("mov", "ecx, dword ptr [esi + 4]"), ("mov", "eax, dword ptr [esi + 8]"), ("je", "0x1100"),
                     ("ret", ""))
        ours = ins(("mov", "eax, dword ptr [esi + 8]"), ("mov", "ecx, dword ptr [esi + 4]"), ("je", "0x1100"),
                   ("ret", ""))
        self.assertEqual(B.crossing_loads(ours, retail)["kind"], "none")

    def test_flow_differs(self):
        retail = ins(("je", "0x1100"), ("ret", ""))
        ours = ins(("jne", "0x1100"), ("ret", ""))
        self.assertEqual(B.crossing_loads(ours, retail)["kind"], "flow")

    def test_paired_runs_when_flow_differs(self):
        # an extra block in ours before the crossing: the runs after it still pair
        retail = ins(("je", "0x1100"), ("mov", "ecx, dword ptr [esi + 4]"), ("jne", "0x1200"), ("push", "ecx"),
                     ("ret", ""))
        ours = ins(("je", "0x1100"), ("jmp", "0x1104"), ("jne", "0x1200"), ("mov", "ecx, dword ptr [esi + 4]"),
                   ("push", "ecx"), ("ret", ""))
        r = B.crossing_loads(ours, retail)
        self.assertEqual([h["dir"] for h in r["hits"]], ["retail-above"])

    def test_frame_reads_and_stores_are_not_loads(self):
        self.assertIsNone(B.load_key((0, "mov", "eax, dword ptr [esp + 0x10]", 4)))
        self.assertIsNone(B.load_key((0, "mov", "dword ptr [esi + 4], eax", 3)))
        self.assertEqual(B.load_key((0, "fld", "dword ptr [ecx + 0x20]", 3)), "fld [R + 0x20]")
        self.assertEqual(B.load_key((0, "push", "dword ptr [esi + 8]", 3)), "int [R + 8]")
        self.assertEqual(B.load_key((0, "cmp", "dword ptr [esi + 8], 0", 4)), "int [R + 8]")


if __name__ == "__main__":
    unittest.main()
