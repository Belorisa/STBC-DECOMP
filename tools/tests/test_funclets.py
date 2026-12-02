"""Tests of tools/funclets.py: funclet jumps against body calls, and the suspect rule.

    python -m unittest discover -s tools/tests
"""

import struct
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import funclets  # noqa: E402

VA = 0x401000


def rel(site, target):
    return struct.pack("<i", target - (site + 5))


class Scan(unittest.TestCase):
    def test_call_funclet_and_plain_jump(self):
        dtor, inner = 0x401100, 0x401200
        tb = bytearray(b"\x90" * 0x300)
        tb[0x00:0x05] = b"\xE8" + rel(VA + 0x00, inner)                       # body call
        tb[0x10:0x13] = b"\x8D\x4D\xF0"                                      # lea ecx, [ebp-0x10]
        tb[0x13:0x18] = b"\xE9" + rel(VA + 0x13, dtor)                        # funclet jump
        tb[0x20:0x26] = b"\x8D\x8D\x00\xFF\xFF\xFF"                          # lea ecx, [ebp-0x100]
        tb[0x26:0x2B] = b"\xE9" + rel(VA + 0x26, dtor)                        # funclet jump, disp32
        tb[0x40:0x45] = b"\xE9" + rel(VA + 0x40, inner)                       # tail jump
        refs = funclets.scan_refs(VA, bytes(tb), {dtor, inner})
        self.assertEqual(refs[dtor], {"call": [], "funclet": [VA + 0x13, VA + 0x26], "jmp": []})
        self.assertEqual(refs[inner], {"call": [VA], "funclet": [], "jmp": [VA + 0x40]})

    def test_suspects(self):
        refs = {1: {"call": [], "funclet": [9], "jmp": []},
                2: {"call": [7], "funclet": [], "jmp": []},
                3: {"call": [8], "funclet": [6], "jmp": []}}
        self.assertEqual(funclets.suspects([1, 2, 3], refs), [2])
        self.assertEqual(funclets.suspects([2, 3], refs), [])


if __name__ == "__main__":
    unittest.main()
