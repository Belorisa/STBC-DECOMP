"""Tests of tools/ehcompare.py: retail's handler and FuncInfo, piece comparison with relocations, state diffs.

    python -m unittest discover -s tools/tests
"""

import struct
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import ehcompare  # noqa: E402

REL32, DIR32 = ehcompare.REL32, ehcompare.DIR32


def rel(site, target):
    return struct.pack("<i", target - (site + 5))


class Memory:
    """A sparse image: read(address, n) over placed byte strings."""

    def __init__(self):
        self.blocks = {}

    def put(self, address, data):
        self.blocks[address] = bytes(data)

    def read(self, address, n):
        for a, b in self.blocks.items():
            if a <= address < a + len(b):
                return b[address - a:address - a + n]
        return None


FUNC, HANDLER, INFO, UMAP, DTOR = 0x401000, 0x870000, 0x8A0000, 0x8A0040, 0x402000


def retail_image(dtor=DTOR, to_state=-1):
    m = Memory()
    # mov eax, fs:[0]; push -1; push offset handler; ...
    m.put(FUNC, b"\x64\xA1\x00\x00\x00\x00\x6A\xFF\x68" + struct.pack("<I", HANDLER) + b"\x90" * 16)
    # funclet: lea ecx, [ebp-0x10]; jmp dtor, then the handler stub at +8
    funclet = b"\x8D\x4D\xF0\xE9" + rel(HANDLER - 8 + 3, dtor)
    stub = b"\xB8" + struct.pack("<I", INFO) + b"\xE9" + rel(HANDLER + 5, 0x859109)
    m.put(HANDLER - 8, funclet + stub)
    m.put(INFO, struct.pack("<IIIIIII", ehcompare.EH_MAGIC, 1, UMAP, 0, 0, 0, 0))
    m.put(UMAP, struct.pack("<iI", to_state, HANDLER - 8))
    return m


class Retail(unittest.TestCase):
    def test_handler_and_funcinfo(self):
        m = retail_image()
        site, h, fi = ehcompare.retail_handler(m.read, FUNC)
        self.assertEqual((site, h, fi), (FUNC + 9, HANDLER, INFO))
        info = ehcompare.retail_funcinfo(m.read, fi)
        self.assertEqual(info["max"], 1)
        self.assertEqual(info["unwind"], [(-1, HANDLER - 8)])
        self.assertEqual(info["try"], [])

    def test_eh_prolog_form(self):
        m = retail_image()
        # mov eax, offset handler; call __EH_prolog; push ecx
        m.put(FUNC, b"\xB8" + struct.pack("<I", HANDLER) + b"\xE8\x00\x00\x00\x00\x51")
        self.assertEqual(ehcompare.retail_handler(m.read, FUNC), (FUNC + 1, HANDLER, INFO))

    def test_no_handler_within_scan(self):
        m = retail_image()
        self.assertIsNone(ehcompare.retail_handler(m.read, FUNC, scan=6))


class Pieces(unittest.TestCase):
    def ours(self):
        data = b"\x8D\x4D\xF0\xE9\x00\x00\x00\x00" + b"\xB8\x00\x00\x00\x00\xE9\x00\x00\x00\x00"
        relocs = {4: ("??1Foo@@QAE@XZ", REL32, None, 0), 9: ("$T100", DIR32, None, 0),
                  14: ("___CxxFrameHandler", REL32, None, 0)}
        return data, relocs

    def resolver(self, table):
        return lambda name: table.get(name, set())

    def test_exact(self):
        data, relocs = self.ours()
        m = retail_image()
        pieces = ehcompare.compare_section(data, relocs, [0, 8], HANDLER - 8, m.read,
                                           self.resolver({"??1Foo@@QAE@XZ": {DTOR}, "___CxxFrameHandler": {0x859109}}))
        self.assertEqual([p["status"] for p in pieces], ["ok", "ok"])
        self.assertEqual(pieces[0]["refs"], [("??1Foo@@QAE@XZ", DTOR, {DTOR})])

    def test_wrong_destructor(self):
        data, relocs = self.ours()
        m = retail_image(dtor=0x403000)
        pieces = ehcompare.compare_section(data, relocs, [0, 8], HANDLER - 8, m.read,
                                           self.resolver({"??1Foo@@QAE@XZ": {DTOR}, "___CxxFrameHandler": {0x859109}}))
        self.assertEqual(pieces[0]["status"], "diff")
        self.assertTrue(pieces[0]["bytes_ok"])
        self.assertIn("retail 0x403000", pieces[0]["notes"][0])

    def test_unresolved_name_is_referent(self):
        data, relocs = self.ours()
        m = retail_image()
        pieces = ehcompare.compare_section(data, relocs, [0, 8], HANDLER - 8, m.read,
                                           self.resolver({"___CxxFrameHandler": {0x859109}}))
        self.assertEqual(pieces[0]["status"], "referent")

    def test_frame_offset_differs(self):
        data, relocs = self.ours()
        data = b"\x8D\x4D\xEC" + data[3:]            # lea ecx, [ebp-0x14]
        m = retail_image()
        pieces = ehcompare.compare_section(data, relocs, [0, 8], HANDLER - 8, m.read,
                                           self.resolver({"??1Foo@@QAE@XZ": {DTOR}, "___CxxFrameHandler": {0x859109}}))
        self.assertEqual(pieces[0]["status"], "diff")
        self.assertFalse(pieces[0]["bytes_ok"])


class States(unittest.TestCase):
    def place(self, t):
        sec, off = t
        return {1: 0x870000, 2: 0x401000}[sec] + off

    def test_same(self):
        ours = {"max": 2, "unwind": [(-1, (1, 0)), (0, (1, 8))], "try": []}
        retail = {"max": 2, "unwind": [(-1, 0x870000), (0, 0x870008)], "try": []}
        self.assertEqual(ehcompare.state_diffs(ours, retail, self.place), [])

    def test_swapped_order(self):
        ours = {"max": 2, "unwind": [(-1, (1, 8)), (0, (1, 0))], "try": []}
        retail = {"max": 2, "unwind": [(-1, 0x870000), (0, 0x870008)], "try": []}
        out = ehcompare.state_diffs(ours, retail, self.place)
        self.assertEqual(len(out), 2)
        self.assertTrue(out[0].startswith("state 0"))

    def test_count_and_empty_action(self):
        ours = {"max": 1, "unwind": [(-1, None)], "try": []}
        retail = {"max": 2, "unwind": [(-1, 0), (0, 0x870008)], "try": []}
        out = ehcompare.state_diffs(ours, retail, self.place)
        self.assertEqual(out[0], "states: ours 1, retail 2")
        self.assertEqual(len(out), 2)            # state 0 agrees (no action on either side)

    def test_catch_in_function_section(self):
        ours = {"max": 1, "unwind": [(-1, None)], "try": [(0, 0, 1, [(2, 0x40)])]}
        retail = {"max": 1, "unwind": [(-1, 0)], "try": [(0, 0, 1, [0x401040])]}
        self.assertEqual(ehcompare.state_diffs(ours, retail, self.place), [])


class Summary(unittest.TestCase):
    def test_comdat_counted_once(self):
        r = {"addr": 1, "status": "MATCH", "base": 0x870000, "size": 18, "matched": 18, "referent": 0, "states": []}
        s = ehcompare.summarize([r, dict(r, addr=2)])
        self.assertEqual((s["compared"], s["bytes"], s["matched"], s["exact"]), (1, 18, 18, 1))


if __name__ == "__main__":
    unittest.main()
