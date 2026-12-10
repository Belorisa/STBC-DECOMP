"""Tests of asmfind.py: the pattern's reading, and known shapes found in retail's matched code.

    python -m unittest discover -s tools/tests -p test_asmfind.py

The corpus tests need build/report.json and orig/stbc.exe (skipped without them); the listing test compiles one unit
into build/asmfind (cached by the unit's fingerprint).
"""

import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import asmfind as A  # noqa: E402
import decomp  # noqa: E402


def hit(pattern, mnem, ops):
    return A.find(A.parse(pattern), [(0, mnem, ops)]) == [0]


class Pattern(unittest.TestCase):
    def test_key_forms(self):
        self.assertEqual([e.mnemonic for e in A.parse("{asm: test; je; jmp top}")], ["test", "je", "jmp"])
        self.assertEqual([e.mnemonic for e in A.parse("test; je")], ["test", "je"])
        self.assertRaises(ValueError, A.parse, "{asm: }")

    def test_numbers_by_value(self):
        self.assertTrue(hit("cmp -1", "cmp", "eax, 0xffffffff"))
        self.assertTrue(hit("cmp -1", "cmp", "eax, -1"))
        self.assertFalse(hit("cmp 1", "cmp", "eax, -1"))
        self.assertTrue(hit("mov 0x01010101", "mov", "dword ptr [edi + 8], 0x1010101"))
        self.assertTrue(hit("mov [esp - 4]", "mov", "eax, dword ptr [esp - 4]"))

    def test_words_and_masks(self):
        self.assertTrue(hit("mov word", "mov", "word ptr [eax], cx"))
        self.assertFalse(hit("mov word", "mov", "dword ptr [eax], ecx"))
        self.assertTrue(hit("fld top", "fld", "dword ptr [eax]"))
        self.assertFalse(hit("fsub st", "fsub", "st(1)"))   # `st` is not `st(1)`, as the packet reads it

    def test_positional(self):
        self.assertTrue(hit("cmp top, ebx", "cmp", "eax, ebx"))
        self.assertFalse(hit("cmp top, ebx", "cmp", "ebx, eax"))
        self.assertTrue(hit("cmp ebx", "cmp", "ebx, eax"))              # no comma: any operand

    def test_class_words(self):
        self.assertTrue(hit("mov dword ptr [r32 + disp], imm", "mov", "dword ptr [edi + 8], 0x1010101"))
        self.assertFalse(hit("mov dword ptr [r32 + disp], imm", "mov", "dword ptr [edi], 0x1010101"))
        self.assertFalse(hit("mov mem, imm", "mov", "dword ptr [edi + 8], eax"))
        self.assertTrue(hit("mov r8, mem", "mov", "al, byte ptr [ecx]"))
        self.assertFalse(hit("mov r8, mem", "mov", "eax, dword ptr [ecx]"))

    def test_mnemonics(self):
        self.assertTrue(hit("jcc", "jne", "0x401000"))
        self.assertFalse(hit("jcc", "jmp", "0x401000"))
        self.assertTrue(hit("je|jne", "je", "0x401000"))
        self.assertTrue(hit("fst*", "fstp", "dword ptr [eax]"))
        self.assertTrue(hit("*", "nop", ""))

    def test_consecutive(self):
        ins = [(0, "fld", "dword ptr [eax]"), (3, "fstp", "dword ptr [esi]"), (5, "fld", "st(0)")]
        self.assertEqual(A.find(A.parse("fld; fstp"), ins), [0])
        self.assertEqual(A.find(A.parse("fstp; fld; fstp"), ins), [])


HAVE_CORPUS = (decomp.BUILD / "report.json").exists() and (decomp.ROOT / "orig" / "stbc.exe").exists()


@unittest.skipUnless(HAVE_CORPUS, "needs build/report.json and orig/stbc.exe")
class Corpus(unittest.TestCase):
    def names(self, pattern, **kw):
        hits, _ = A.search(A.parse(pattern), **kw)
        return {r["name"]: (r, ks) for r, ks in hits}

    def test_dword_fill(self):
        # flags 8-11 of the weapon properties' arc lines, stored as one dword: retail's only 0x01010101 stores
        found = self.names("mov dword ptr [r32 + disp], 0x01010101")
        self.assertEqual(set(found), {"PhaserProperty::CreateArcLines", "PulseWeaponProperty::CreateArcLines",
                                      "TractorBeamProperty::CreateArcLines"})
        self.assertTrue(all(A.status_label(r) == "MATCH" for r, _ in found.values()))

    def test_fld_fstp_copy(self):
        found = self.names("fld dword; fstp dword")
        self.assertIn("Episode::OnIdle", found)
        self.assertGreater(len(found), 100)

    def test_lever_key(self):
        # docs/levers/x87.md: `(float)atan( x )` gives `fld1; fpatan` (StarSphere::UpdateTextureScale)
        self.assertIn("StarSphere::UpdateTextureScale", self.names("{asm: fld1; fpatan}"))

    def test_line(self):
        found = self.names("mov dword ptr [r32 + disp], 0x01010101", unit="game/PulseWeaponProperty")
        r, ks = found["PulseWeaponProperty::CreateArcLines"]
        _, corpus = A.search(A.parse("mov 0x01010101"), unit="game/PulseWeaponProperty")
        out = []
        A.describe_hit(r, ks[0], 1, corpus[int(r["addr"], 16)], False, True, out)
        self.assertTrue(any("PulseWeaponProperty.cpp" in l and "flags[i] = true;" in l for l in out), out)


if __name__ == "__main__":
    unittest.main()
