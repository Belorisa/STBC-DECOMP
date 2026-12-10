"""Tests of tools/c2temps.py's pure parts: the pick models, the stack depth that tells frame slots apart, the line-up
of picks by position, the kinds of a structure difference and the lag check.

    python -m unittest discover -s tools/tests -p test_c2temps.py
"""

import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import c2temps as T  # noqa: E402

TABLE = [1, 2, 3, 7, 8, 4, 6]     # eax ecx edx esi edi ebx ebp


def pick(n, cursor, reg, path="rotation", busy=(), conf=()):
    return {"n": n, "cursor": cursor, "reg": reg, "path": path, "pref": 0, "busy": {r: 1 for r in busy},
            "conf": {r: True for r in conf}}


class Models(unittest.TestCase):
    def test_rotation_moves_the_cursor(self):
        st = {"pref": 0, "busy": {}, "conf": {}, "table": TABLE, "cursor": 1, "rotate": True}
        self.assertEqual(T.predict(st), ("rotation", 2, 2))
        st["cursor"] = 2
        self.assertEqual(T.predict(st), ("rotation", 3, 0))

    def test_preference_leaves_the_cursor(self):
        st = {"pref": 7, "busy": {}, "conf": {}, "table": TABLE, "cursor": 1, "rotate": True}
        self.assertEqual(T.predict(st), ("pref", 7, 1))


class Depth(unittest.TestCase):
    def test_pushes_and_callee_pops(self):
        ins = [(0, "push", "esi"), (1, "mov", "esi, ecx"), (2, "push", "eax"), (3, "mov", "eax, [esp + 8]"),
               (4, "call", "0x10"), (5, "mov", "eax, [esp + 4]"), (6, "push", "1"), (7, "call", "0x20"),
               (8, "add", "esp, 4"), (9, "pop", "esi"), (10, "ret", "")]
        d = T.stack_depths(ins)
        # the save of esi is not an argument; the callee pops the pushed eax; a cdecl call's add takes its push
        self.assertEqual(d, [0, 4, 4, 8, 8, 4, 4, 8, 8, 4, 0])

    def test_same_slot_at_two_depths(self):
        ins = [(0, "push", "ecx"), (1, "mov", "eax, [esp]"), (2, "push", "eax"), (3, "mov", "ecx, [esp + 4]"),
               (4, "call", "0x10"), (5, "pop", "ecx"), (6, "ret", "")]
        keys = T.asm_keys(ins)
        self.assertEqual(keys[1][1], keys[3][1])     # [esp] at depth 4 and [esp + 4] at depth 8: one slot

    def test_depth_after_a_jump(self):
        ins = [(0, "push", "esi"), (1, "push", "1"), (2, "je", "0x5"), (3, "pop", "ecx"), (4, "jmp", "0x6"),
               (5, "pop", "ecx"), (6, "pop", "esi"), (7, "ret", "")]
        d = T.stack_depths(ins)
        self.assertEqual(d[5], 8)                    # the branch's depth, not the fall-through's after the jmp


class LineUp(unittest.TestCase):
    def test_same_key_goes_by_position(self):
        # two picks with the key (mov, ecx, stack) and two instructions: each pick takes the instruction in its order
        p = {"picks": [dict(pick(1, 0, 2), temp=5, after="mov ecx <- [start]", text="", tuple=1, index=1),
                       dict(pick(2, 1, 2), temp=6, after="mov ecx <- [target]", text="", tuple=2, index=5)],
             "split": []}
        ins = [(0, "push", "ecx"), (1, "mov", "ecx, [esp + 4]"), (2, "push", "ecx"), (3, "call", "0x10"),
               (4, "mov", "ecx, [esp]"), (5, "pop", "ecx"), (6, "ret", "")]
        got = T.assign_picks(p, ins)
        self.assertEqual({j: pk["n"] for j, (_, pk) in got.items()}, {1: 1, 4: 2})


class Kinds(unittest.TestCase):
    def test_kinds(self):
        self.assertEqual(T.classify_block("insert", [], [("mov", "ecx, esi")]), "an instruction more in retail")
        self.assertTrue(T.classify_block("replace", [("fld", "[eax]"), ("fstp", "[esp]")],
                                         [("mov", "ecx, [eax]"), ("mov", "[esp], ecx")]).startswith("float copy"))
        self.assertTrue(T.classify_block("replace", [("mov", "eax, 1"), ("push", "ecx")],
                                         [("push", "edx"), ("mov", "ecx, 1")]).startswith("order"))
        self.assertTrue(T.classify_block("replace", [("fld", "[a]"), ("fmul", "[b]")],
                                         [("fld", "[b]"), ("fmul", "[a]")])
                        .startswith("operand order"))

    def test_branch_target(self):
        a = [("je", "0x3"), ("mov", "eax, 1"), ("ret", ""), ("xor", "eax, eax")]
        b = [("je", "0x2"), ("mov", "eax, 1"), ("ret", ""), ("xor", "eax, eax")]
        _, _, early, regs = T.compare(a, b, [0, 1, 2, 3], [0, 1, 2, 3])
        self.assertTrue(early["kind"].startswith("branch target"))
        self.assertEqual(regs, [])

    def test_register_is_earliest(self):
        a = [("mov", "ecx, [esi + 0x24]"), ("fld", "[ecx + 0x34]")]
        b = [("mov", "eax, [esi + 0x24]"), ("fld", "[eax + 0x34]")]
        _, _, early, regs = T.compare(a, b, [0, 1], [0, 1])
        self.assertEqual((early["kind"], early["i"]), ("register", 0))
        self.assertEqual(regs, [(0, 0), (1, 1)])


class Lag(unittest.TestCase):
    def test_every_later_pick_lags(self):
        # ours: #1 ecx (cursor ecx), #2 edx, #3 eax; retail: #1 eax without rotating, #2 ecx, #3 edx
        picks = [pick(1, 1, 2, conf=(7,)), pick(2, 2, 3), pick(3, 0, 1)]
        lag, fits = T.lag_check(picks, {1: "eax", 2: "ecx", 3: "edx"}, TABLE, picks[0])
        self.assertEqual(lag["lag"], [2, 3])
        self.assertTrue(any(f.startswith("without rotating") for f in fits))
        self.assertIn("all 2 later rotation picks lag", T.lag_verdict(lag, fits))

    def test_lead(self):
        picks = [pick(1, 1, 2), pick(2, 2, 3)]
        lag, fits = T.lag_check(picks, {1: "edx", 2: "eax"}, TABLE, picks[0])
        self.assertEqual(lag["lead"], [2])


if __name__ == "__main__":
    unittest.main()
