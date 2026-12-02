"""Tests of tools/typecensus.py: the instruction classes and the differing-class report.

    python -m unittest discover -s tools/tests
"""

import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import typecensus  # noqa: E402


class Classes(unittest.TestCase):
    def test_jumps(self):
        self.assertEqual(typecensus.classes_of("jle", "0x401000"), ["jsign"])
        self.assertEqual(typecensus.classes_of("jae", "0x401000"), ["juns"])
        self.assertEqual(typecensus.classes_of("jmp", "0x401000"), [])

    def test_widths(self):
        self.assertIn("w16", typecensus.classes_of("mov", "dx, word ptr [esp + 0x10]"))
        self.assertNotIn("w16", typecensus.classes_of("mov", "eax, dword ptr [esp + 0x10]"))
        self.assertNotIn("w16", typecensus.classes_of("fld", "qword ptr [esp]"))
        self.assertIn("b8", typecensus.classes_of("mov", "byte ptr [eax], cl"))
        self.assertEqual(typecensus.classes_of("movzx", "eax, word ptr [ecx]"), ["movzx"])

    def test_compare_with_constant(self):
        self.assertIn("cmp-imm", typecensus.classes_of("cmp", "eax, 3"))
        self.assertNotIn("cmp-imm", typecensus.classes_of("cmp", "eax, ecx"))

    def test_differing(self):
        ours = typecensus.census([("cmp", "eax, 3"), ("jl", "0x10"), ("imul", "eax, ecx")])
        retail = typecensus.census([("dec", "dword ptr [esp]"), ("jne", "0x10"), ("jl", "0x10"),
                                    ("imul", "eax, ecx"), ("mov", "dx, word ptr [esp + 4]")])
        self.assertEqual(typecensus.differing(ours, retail), [("dec", 0, 1), ("w16", 0, 1), ("cmp-imm", 1, 0)])


if __name__ == "__main__":
    unittest.main()
