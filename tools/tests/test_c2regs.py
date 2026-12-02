"""Tests of c2regs.py's readers on fake memory (a register candidate's source name and C2's bit sets) and of the
pure parts of register forcing (option parsing, refusals, framemap pairs to forces, the verdict).

    python -m unittest discover -s tools/tests
"""

import struct
import sys
import unittest
from collections import Counter
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import c2dbg  # noqa: E402
import c2regs  # noqa: E402


def dwords(*values):
    return struct.pack("<%dI" % len(values), *values)


class SourceNames(unittest.TestCase):
    def mem(self, name):
        # operand at 0x1000 (+0: the symbol record), record at 0x2000 (+0x18: its name), name at 0x3000
        return c2dbg.FakeMemory({0x1000: dwords(0x2000, 0x20804, 0x1000),
                                 0x2000: dwords(0, 1, 0x1000, 0xFFFFFFB8, 4, 0x900, 0x3000),
                                 0x3000: name + b"\0"})

    def test_named_local(self):
        self.assertEqual(c2regs.source_name(self.mem(b"_total"), 0x1000), "total")
        self.assertEqual(c2regs.source_name(self.mem(b"_total"), 0x1000, raw=True), "_total")
        self.assertEqual(c2regs.source_name(self.mem(b"_"), 0x1000), "_")

    def test_back_end_temporary(self):
        m = c2dbg.FakeMemory({0x1000: dwords(0, 0x2000003, 0x1000)})
        self.assertIsNone(c2regs.source_name(m, 0x1000))

    def test_unreadable(self):
        m = c2dbg.FakeMemory({0x1000: dwords(0x9000)})
        self.assertIsNone(c2regs.source_name(m, 0x1000))


class Sets(unittest.TestCase):
    def test_set_members(self):
        # set header at 0x100 -> chunk 0x200 {base 0, next 0x300, bits 0b10010} -> chunk 0x300 {base 32, next 0, bit 0}
        m = c2dbg.FakeMemory({0x100: dwords(0x200), 0x200: dwords(0, 0x300, 0b10010), 0x300: dwords(32, 0, 1)})
        self.assertEqual(c2regs.set_members(m, 0x100), [1, 4, 32])
        self.assertEqual(c2regs.set_members(m, 0), [])


    def test_narrow(self):
        # set header 0x100 -> chunk 0x200 {base 0, bits ebx|esi|edi} -> chunk 0x300 {base 32}
        m = c2dbg.FakeMemory({0x100: dwords(0x200), 0x200: dwords(0, 0x300, 0b110010000), 0x300: dwords(32, 0, 1)})
        self.assertEqual(c2regs.narrow(m, 0x100, 7), [(0x208, dwords(1 << 7)), (0x308, dwords(0))])


class ForceOptions(unittest.TestCase):
    def test_parse(self):
        self.assertEqual(c2regs.parse_force("count#2=esi"), c2regs.Force("count", 2, "esi"))
        self.assertEqual(c2regs.parse_force("this=edi"), c2regs.Force("this", None, "edi"))
        self.assertEqual(c2regs.parse_force(" const#1=ebx "), c2regs.Force("const", 1, "ebx"))
        self.assertEqual(c2regs.parse_force("count#2=esi").spec(), "count#2=esi")

    def test_parse_refuses(self):
        for bad in ("count=esp", "count#2=ax", "count#0=esi", "count", "=esi", "count#x=esi"):
            with self.assertRaises(ValueError, msg=bad):
                c2regs.parse_force(bad)

    def test_matches(self):
        f = c2regs.Force("light", None, "edi")
        self.assertTrue(f.matches("light", 1) and f.matches("light", 2))
        self.assertFalse(f.matches("glow", 1))
        self.assertFalse(c2regs.Force("light", 2, "edi").matches("light", 1))

    def test_key(self):
        self.assertEqual(c2regs.candidate_key("count", 3), "count")
        self.assertEqual(c2regs.candidate_key(None, 0xD), "const")
        self.assertEqual(c2regs.candidate_key(None, 4), "temp")


class Refusals(unittest.TestCase):
    def test_allowed(self):
        self.assertIsNone(c2regs.refusal("esi", ["ebx", "esi", "edi"], ["ebx", "esi", "edi"], 5))

    def test_not_in_original_set(self):
        why = c2regs.refusal("eax", ["ebx", "ebp", "esi", "edi"], ["ebx", "ebp", "esi", "edi"], 5)
        self.assertIn("not in its allowed set", why)

    def test_taken_by_a_neighbour(self):
        why = c2regs.refusal("esi", ["ebx", "esi", "edi"], ["ebx", "edi"], 5, ["this#1"])
        self.assertIn("taken by an interfering candidate", why)
        self.assertIn("this#1", why)

    def test_rebuilt_set(self):
        why = c2regs.refusal("esi", ["ebx"], ["ebp", "edi"], 5, rebuilt=True)
        self.assertIn("rebuilt", why)
        self.assertIsNone(c2regs.refusal("esi", ["ebx"], ["ebp", "esi"], 5, rebuilt=True))

    def test_memory(self):
        self.assertIn("memory", c2regs.refusal("esi", ["esi"], ["esi"], 0))


class RetailPairs(unittest.TestCase):
    CANDS = [{"key": "this", "rank": 1, "reg": "esi"}, {"key": "light", "rank": 1, "reg": "edi"},
             {"key": "light", "rank": 2, "reg": "edi"}, {"key": "const", "rank": 1, "reg": "ebx"},
             {"key": "const", "rank": 2, "reg": "memory"}, {"key": "count", "rank": 1, "reg": "eax"}]

    def test_framemap_pairs(self):
        regs = {("esi", "this"): {"retail": Counter({"edi": 5, "esi": 1})},
                ("edi", "`x = f()`"): {"retail": Counter({"edi": 2})}, ("ebx", "count"): {"retail": Counter()},
                ("ebp", "game"): {"retail": Counter({"esp": 9})}}
        self.assertEqual(sorted(c2regs.framemap_pairs(regs)), [("edi", "`x = f()`", "edi"), ("esi", "this", "edi")])

    def test_forces(self):
        pairs = [("esi", "this", "edi"), ("edi", "light", "esi"), ("ebx", "constant 0", "ebp"),
                 ("edi", "`GetGlow()->Set( 1 )`", "esi"), ("ebx", "count", "esi")]
        forces, notes = c2regs.forces_from_pairs(pairs, self.CANDS)
        self.assertEqual([f.spec() for f in forces], ["this#1=edi", "light#1=esi", "light#2=esi", "const#1=ebp"])
        self.assertEqual(len(notes), 2)
        self.assertIn("unnamed value", notes[0])
        self.assertIn("no candidate count holds ebx", notes[1])

    def test_forces_once_per_candidate(self):
        forces, _ = c2regs.forces_from_pairs([("esi", "this", "edi"), ("esi", "this", "ebx")], self.CANDS)
        self.assertEqual([f.spec() for f in forces], ["this#1=edi"])


class Verdicts(unittest.TestCase):
    def run_(self, base, forced, refused=()):
        return c2regs.verdict({"score": base[0], "exact": False, "bytes": base[1]},
                              {"score": forced[0], "exact": forced[0] == 100.0, "bytes": forced[1]}, list(refused))

    def test_readings(self):
        self.assertEqual(self.run_((99.0, b"a"), (100.0, b"b")), "exact")
        self.assertEqual(self.run_((99.0, b"a"), (100.0, b"b"), ["x"]), "exact")
        self.assertEqual(self.run_((99.0, b"a"), (99.5, b"b"), ["x"]), "force-refused")
        self.assertEqual(self.run_((99.0, b"a"), (99.0, b"a")), "unchanged")
        self.assertEqual(self.run_((99.0, b"a"), (99.5, b"b")), "better")
        self.assertEqual(self.run_((99.0, b"a"), (98.0, b"b")), "worse")
        self.assertEqual(self.run_((99.0, b"a"), (99.0, b"b")), "same score")

    def test_same_object(self):
        a = b"\x4c\x01\x05\x00" + b"\x01\x02\x03\x04" + b"rest"
        self.assertTrue(c2regs.same_object(a, a[:4] + b"\x09\x09\x09\x09" + a[8:]))
        self.assertFalse(c2regs.same_object(a, a[:-1] + b"x"))
        self.assertFalse(c2regs.same_object(a, a + b"x"))


class Residues(unittest.TestCase):
    def test_kinds(self):
        r = c2regs.residue
        self.assertEqual(r(["mov eax, 1"], ["mov eax, 1"]), ("none", []))
        self.assertEqual(r(["mov dword ptr [eax + ecx + 4], edx"], ["mov dword ptr [ecx + eax + 4], edx"]),
                         ("address order", []))
        self.assertEqual(r(["mov esi, ecx", "push si"], ["mov edi, ecx", "push di"]),
                         ("registers only", [("esi", "edi")]))
        self.assertEqual(r(["push ecx", "fld dword ptr [ecx]"], ["fld dword ptr [ecx]", "push ecx"]),
                         ("order only", []))
        self.assertEqual(r(["push ecx", "fld dword ptr [ecx]"], ["fld dword ptr [eax]", "push eax"]),
                         ("order and registers", []))
        self.assertEqual(r(["push ecx"], ["push 0"]), ("instructions", []))


def cand(key, rank, prio, lastdef, reg, original=("ebx", "ebp", "esi", "edi"), costs=None, cid=None, ps=0):
    return {"key": key, "rank": rank, "prio": prio, "lastdef": lastdef, "reg": reg, "original": list(original),
            "costs": costs or {}, "id": cid if cid is not None else rank, "pass": ps}


class WhyRetail(unittest.TestCase):
    """The pure parts of --why-retail / --prio: SetFloatVarEvent::SetName's numbers (this 22, name_ 21)."""

    def test_parse_prio(self):
        self.assertEqual(c2regs.parse_prio("name_#1=+2"), ("name_#1", 2))
        self.assertEqual(c2regs.parse_prio("this#2=-3"), ("this#2", -3))
        for bad in ("name_=+2", "name_#1=2", "#1=+2"):
            with self.assertRaises(ValueError):
                c2regs.parse_prio(bad)

    def test_beats_and_gap(self):
        this, name = cand("this", 1, 22, 6, "esi"), cand("name_", 1, 21, 3, "ebx")
        self.assertTrue(c2regs.beats(this, name))
        self.assertEqual(c2regs.gap(name, this), 2)          # a tie goes to this (last write 6 > 3)
        self.assertEqual(c2regs.gap(dict(name, lastdef=9), this), 1)   # a tie is enough
        self.assertEqual(c2regs.gap(this, name), 0)

    def test_required_orders(self):
        this, name = cand("this", 1, 22, 6, "esi"), cand("name_", 1, 21, 3, "ebx")
        orders = c2regs.required_orders([this, name], {"this#1": "ebx", "name_#1": "esi"})
        self.assertEqual([(c2regs.name_of(x), c2regs.name_of(y)) for x, y in orders], [("name_#1", "this#1")])
        # the same register unforced: no interference, no order
        self.assertEqual(c2regs.required_orders([this, dict(name, reg="esi")], {"name_#1": "edi"}), [])
        # y's chooser costs keep it off x's register anyway
        costly = dict(this, costs={"esi": 1})
        self.assertEqual(c2regs.required_orders([costly, name], {"this#1": "ebx", "name_#1": "esi"}), [])
        # an earlier candidate holds x's register in retail too
        event = cand("event", 1, 50, 70, "esi", cid=9)
        self.assertEqual(c2regs.required_orders([event, dict(this, reg="edi"), name],
                                                {"this#1": "ebx", "name_#1": "esi"}), [])
        # ... unless it shared y's register unforced (no interference: y could have had it)
        self.assertEqual(len(c2regs.required_orders([event, this, name], {"this#1": "ebx", "name_#1": "esi"})), 1)
        # a register outside the other's allowed set
        narrow = dict(this, original=["ebx"])
        self.assertEqual(c2regs.required_orders([narrow, name], {"this#1": "ebx", "name_#1": "esi"}), [])

    def test_required_orders_per_pass(self):
        y, x = cand("player", 1, 19, 4, "edi"), cand("target", 1, 7, 17, "ebx", ps=1)
        orders = c2regs.required_orders([y, x], {"player#1": "ebx", "target#1": "edi"},
                                        lambda c, p: 18 if c["key"] == "target" and p == 0 else c["prio"])
        self.assertEqual(orders[0][0]["prio"], 18)
        self.assertEqual(c2regs.gap(*orders[0]), 1)

    def test_plan_shifts(self):
        a, b, c = cand("a", 1, 10, 1, "esi"), cand("b", 1, 12, 5, "edi"), cand("c", 1, 15, 9, "ebx")
        self.assertEqual(c2regs.plan_shifts([(a, b)]), {"a#1": 3})
        self.assertEqual(c2regs.plan_shifts([(a, b), (a, c)]), {"a#1": 6})
        self.assertEqual(c2regs.plan_shifts([]), {})

    def test_unnamed_targets(self):
        cands = [cand("this", 1, 22, 6, "esi"), cand("name_", 1, 21, 3, "ebx")]
        pairs = [("ebx", "reload of name_", "esi"), ("esi", "this", "ebx"), ("esi", "`strcpy( name, name_ );`", "esi")]
        self.assertEqual(c2regs.unnamed_targets(pairs, cands, {"this#1": "ebx"}), {"name_#1": "esi"})
        # a name that matches a key but not the candidate in that register counts as unnamed
        cands2 = [cand("var", 1, 105, 11, "edi"), cand("row", 1, 44, 75, "eax")]
        pairs2 = [("edi", "surfaceSpans", "esi"), ("edi", "row", "esi")]
        self.assertEqual(c2regs.unnamed_targets(pairs2, cands2, {}), {"var#1": "esi"})
        # pairs of one register that disagree name nothing
        self.assertEqual(c2regs.unnamed_targets([("edi", "a b", "esi"), ("edi", "c d", "ebx")], cands2, {}), {})

    def test_moves(self):
        blocks = {1: {"w": 1, "K": 3, "lines": [1, 2]}, 2: {"w": 1, "K": 2, "lines": [3]},
                  5: {"w": 1, "K": 4, "lines": [8, 9]}}
        cx = {1: {"cost": 2, "refs": 1, "delta": 6}, 2: {"cost": None, "refs": 0, "delta": -2},
              5: {"cost": 4, "refs": 2, "delta": 16}}
        cy = {1: {"cost": 4, "refs": 2, "delta": 12}, 2: {"cost": None, "refs": 0, "delta": -2},
              5: {"cost": 2, "refs": 1, "delta": 8}}
        ms = c2regs.moves(blocks, cx, cy, 2)
        self.assertIn((2, "one more candidate referenced in block 5 (K 4 -> 5)"), ms)
        self.assertIn((2, "one fewer candidate referenced in block 1 (K 3 -> 2)"), ms)
        self.assertIn((2, "y: not live through block 2 (a shorter live range)"), ms)
        self.assertIn((6, "x: one more reference in block 2"), ms)
        self.assertEqual(ms, sorted(ms))
        self.assertTrue(all(w >= 2 for w, _ in ms))

    def test_views_and_lines(self):
        ps = [{"blocks": [{"n": 1, "w": 1, "K": 3, "lines": [1, 2]}], "before": {4: 0},
               "contrib": {4: [{"block": 1, "cost": 2, "refs": 1, "delta": 6},
                               {"block": 1, "cost": 2, "refs": 1, "delta": 6}]}}]
        v = c2regs.pass_views(ps)
        self.assertEqual(v[0]["prio"], {4: 12})
        self.assertEqual(v[0]["contrib"][4][1]["refs"], 2)
        self.assertEqual(c2regs.line_span([1, 2], 317), "317-318")
        self.assertEqual(c2regs.line_span([3], 317), "319")
        self.assertEqual(c2regs.line_span([], 317), "-")



class Scale(unittest.TestCase):
    """The forced and shifted scores are match's, the masked pair beside them, and a masked-only exact is named."""

    def test_scale_note(self):
        b = {"status": "DIFF", "masked": 76.9}
        f = {"status": "DIFF", "masked": 94.0}
        self.assertIn("as decomp.py match scores them; masked 76.9, 94.0", c2regs.scale_note(b, f))
        self.assertIn("masked: match's scorer unavailable", c2regs.scale_note({"status": None}, f))

    def test_masked_note(self):
        hidden = {"exact": False, "masked_exact": True, "status": "WRONG-REFERENT"}
        self.assertIn("masked-exact, but match says WRONG-REFERENT", c2regs.masked_note(hidden))
        self.assertEqual(c2regs.masked_note({"exact": True, "masked_exact": True, "status": "MATCH"}), "")
        self.assertEqual(c2regs.masked_note({"exact": False, "masked_exact": False, "status": "DIFF"}), "")

if __name__ == "__main__":
    unittest.main()
