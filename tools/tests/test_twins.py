"""Tests of tools/twins.py: reference kinds, the suspect rules, the EH-table funclet parents and the alias scan.

    python -m unittest discover -s tools/tests
"""

import struct
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import twins  # noqa: E402

VA = 0x401000


def rel(site, target):
    return struct.pack("<i", target - (site + 5))


def refs_of(**kinds):
    r = {k: [] for k in twins.KINDS}
    r.update(kinds)
    return r


class Scan(unittest.TestCase):
    def test_kinds(self):
        dtor, inner = 0x401100, 0x401200
        tb = bytearray(b"\x90" * 0x300)
        tb[0x00:0x05] = b"\xE8" + rel(VA + 0x00, inner)                       # body call
        tb[0x10:0x13] = b"\x8D\x4D\xF0"                                      # lea ecx, [ebp-0x10]
        tb[0x13:0x18] = b"\xE9" + rel(VA + 0x13, dtor)                        # funclet jump
        tb[0x40:0x45] = b"\xE9" + rel(VA + 0x40, inner)                       # tail jump
        refs = twins.scan_refs(VA, bytes(tb), {dtor, inner}, [(0x500000, dtor, False), (VA + 0x60, inner, True)])
        self.assertEqual(refs[dtor], refs_of(funclet=[VA + 0x13], data=[0x500000]))
        self.assertEqual(refs[inner], refs_of(call=[VA], jmp=[VA + 0x40], code=[VA + 0x60]))


class Rules(unittest.TestCase):
    def test_split(self):
        refs = {1: refs_of(funclet=[9]), 2: refs_of(call=[7]), 3: refs_of(call=[8], funclet=[6])}
        self.assertEqual(twins.split_suspects([1, 2, 3], refs), [2])
        self.assertEqual(twins.split_suspects([2, 3], refs), [])

    def test_unit_conflicts(self):
        refs = {1: refs_of(call=[10]), 2: refs_of(funclet=[20], call=[30])}
        units = {10: "a", 20: "a", 30: "b"}
        self.assertEqual(twins.unit_conflicts([1, 2], refs, units.get), {"a": [1, 2]})

    def test_mixed(self):
        refs = {1: refs_of(funclet=[5]), 2: refs_of(call=[6]), 3: refs_of(call=[7])}
        group = [(1, "??1Derived@@UAE@XZ"), (2, "??1?$Base@H@@UAE@XZ"), (3, "?RemoveAll@?$Base@H@@QAEXXZ")]
        found = twins.mixed_suspects(group, refs)
        self.assertEqual([x for x, _, _ in found], [2])

    def test_swap_pairs(self):
        sigs = {0x10: ("a",), 0x20: ("a",), 0x30: ("b",)}
        note = "3 calls ours, 3 retail: only retail calls 0x10; only ours calls 0x20, 0x30"
        self.assertEqual(twins.swap_pairs(note, sigs.get), [(0x10, 0x20)])
        self.assertEqual(twins.swap_pairs("calls agree", sigs.get), [])

    def test_is_destructor(self):
        self.assertTrue(twins.is_destructor("??1NiNode@@UAE@XZ"))
        self.assertTrue(twins.is_destructor("~NiPointer"))
        self.assertFalse(twins.is_destructor("?RemoveAll@?$NiTList@H@@QAEXXZ"))


class EhTables(unittest.TestCase):
    def test_parents(self):
        mem = {}
        stub, info, umap, funclet = 0x880000, 0x890000, 0x890100, 0x870010
        tb = bytearray(b"\x90" * 0x40)
        tb[0x00:0x06] = b"\x64\xA1\x00\x00\x00\x00"                          # mov eax, fs:[0]
        tb[0x06:0x0D] = b"\x6A\xFF\x68" + struct.pack("<I", stub)            # push -1; push offset stub
        mem[stub] = b"\xB8" + struct.pack("<I", info) + b"\xE9\x00\x00\x00\x00"
        mem[info] = struct.pack("<III", twins.EH_MAGIC, 2, umap)
        mem[umap] = struct.pack("<iIiI", -1, funclet, 0, funclet + 8)

        def read(a, n):
            for base, data in mem.items():
                if base <= a and a + n <= base + len(data):
                    return data[a - base:a - base + n]
            return None

        parents = twins.funclet_parents(VA, bytes(tb), read)
        self.assertEqual(parents, {funclet: {VA + 6}, funclet + 8: {VA + 6}})
        starts = sorted(parents)
        self.assertEqual(twins.funclet_owner(funclet + 3, starts, parents), VA + 6)
        self.assertIsNone(twins.funclet_owner(funclet + 40, starts, parents))


class Aliases(unittest.TestCase):
    def test_function_name(self):
        self.assertTrue(twins.function_name("??1?$NiPointer@VNiNode@@@@QAE@XZ"))
        self.assertTrue(twins.function_name("_malloc"))
        self.assertFalse(twins.function_name("?processes@TimeSliceProcess@@1PAV?$NiTArray@PAVTimeSliceProcess@@@@A"
                                             .replace("@@1", "@@2")))
        self.assertFalse(twins.function_name("??_C@_05ABCD@hello?$AA@"))
        self.assertFalse(twins.function_name("__real@4@3ffa8080810000000000"))

    def test_alias_suspects(self):
        targets = {
            0x401000: {"??1A@@QAE@XZ": [("u", 1)], "??1B@@QAE@XZ": [("v", 2)]},
            0x402000: {"__close": [("crt", 3)], "_close": [("py", 4)]},           # an OLDNAMES alias
            0x403000: {"__stricmp": [("a", 5)], "__strcmpi": [("b", 6)]},          # listed together
            0x900000: {"_a": [("u", 7)], "_b": [("u", 8)]},                         # outside .text
            0x404000: {"??1C@@QAE@XZ": [("u", 9)]},
        }
        weak = [frozenset({"__stricmp", "__strcmpi"})]
        found = twins.alias_suspects(targets, weak, (0x400000, 0x800000))
        self.assertEqual([x for x, _ in found], [0x401000])


if __name__ == "__main__":
    unittest.main()
