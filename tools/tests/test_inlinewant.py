"""Tests of tools/inlinewant.py: the replay against the compiler's own verdicts, the alignment of retail's calls, the
quantities and the need line. The cases in data/ were recorded from real compiles (inlinewant.py's case files):
PlayerReticleWindow::PlayerReticleWindow (0x511680), BridgeObjectClass::~BridgeObjectClass (0x6619E0) and
STNumericBar::HandleMouse (0x52B550).

    python -m unittest discover -s tools/tests
"""

import copy
import json
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import c2inline  # noqa: E402
import inlinewant as W  # noqa: E402

DATA = Path(__file__).resolve().parent / "data"


def case(name):
    return json.loads((DATA / ("inlinewant_%s.json" % name)).read_text(encoding="utf-8"))


def site(raw, cost=24, verdict="inline", nested=None, budget=0):
    return {"callee": raw, "raw": raw, "cost": cost, "budget": budget, "force": False, "limit": 8, "depth": 1,
            "params": 0, "args": 0, "verdict": verdict, "why": [], "share": None, "nested": nested}


class Replay(unittest.TestCase):
    def test_reproduces_the_compiler(self):
        for name in ("PlayerReticleWindow", "BridgeObjectClassDtor", "HandleMouse"):
            fn = case(name)["fn"]
            top, nodes = W.build_tree(fn)
            self.assertEqual(W.replay_check(fn, top, nodes), [], name)

    def test_agrees_with_c2inline(self):
        fn = case("PlayerReticleWindow")["fn"]
        top, nodes = W.build_tree(fn)
        res, _ = W.simulate(fn, top, nodes)
        ref = c2inline.simulate(copy.deepcopy(fn))
        mine = [res[n.id][0] for n in nodes if not n.borrowed]
        theirs = [s["sim"]["verdict"] for _, s, _ in c2inline.walk(ref["sites"])]
        self.assertEqual(mine, theirs)

    def test_a_wrong_record_is_reported_and_nothing_else(self):
        c = case("BridgeObjectClassDtor")
        c["fn"]["sites"][3]["budget"] += 7
        out = W.solve(c, pairs=False, seconds=5)
        self.assertEqual(out["status"], "unreproduced")
        self.assertIn("[4]", out["line"])
        self.assertNotIn("single", out)


class Retail(unittest.TestCase):
    def test_agree(self):
        out = W.solve(case("HandleMouse"), pairs=False, seconds=10)
        self.assertEqual(out["status"], "agree")

    def test_unknown_callee_counts_zero_only_without_unnamed_calls(self):
        c = {"retail": {"a": None, "b": 2}, "unnamed": []}
        self.assertEqual(W.known_counts(c), {"a": 0, "b": 2})
        c["unnamed"] = ["0x401000"]
        self.assertEqual(W.known_counts(c), {"b": 2})

    def test_embedding_unique_and_ambiguous(self):
        # a b a: retail calls "a" once; which "a" stays out depends on the order
        fn = {"own": 100, "sites": [site("a", 50), site("b", 50), site("a", 50)]}
        top, nodes = W.build_tree(fn)
        known = {"a": 1, "b": 1}
        self.assertEqual(W.embed(top, ["a", "b"], known), 1)       # the first a out, the second in
        self.assertEqual(W.embed(top, ["b", "a"], known), 1)
        self.assertEqual(W.embed(top, ["a"], {"a": 1, "b": 0}), 2)   # either a
        self.assertEqual(W.embed(top, ["a"], {"a": 1}), 4)           # and b, unknown, either way
        # an expansion's children appear only when it is expanded
        fn = {"own": 100, "sites": [site("p", 50, nested=[site("c", 50)]), site("c", 50)]}
        top, nodes = W.build_tree(fn)
        self.assertEqual(W.embed(top, ["p", "c"], {"p": 1, "c": 1}), 1)
        self.assertEqual(W.embed(top, ["c", "c"], {"p": 0, "c": 2}), 1)
        self.assertEqual(W.embed(top, ["c", "p"], {"p": 1, "c": 1}), 0)

    def test_retail_verdicts_of_the_destructor(self):
        c = case("BridgeObjectClassDtor")
        fn = c["fn"]
        top, nodes = W.build_tree(fn)
        res, _ = W.simulate(fn, top, nodes)
        known = W.known_counts(c)
        want, differ, note = W.retail_verdicts(c, top, nodes, res, known)
        self.assertEqual([W.nodes_callee(nodes, r) for r in differ], ["NiObject::DecRefCount"])
        byid = {n.id: n for n in nodes}
        flips = [c2inline.path_text(byid[i].path) for i, v in want.items()
                 if byid[i].raw in differ and v == "inline" and res[i][0] != "inline"]
        self.assertEqual(flips, ["27.1"])
        self.assertIn("embedded", note)


class Search(unittest.TestCase):
    def test_destructor_windows(self):
        out = W.solve(case("BridgeObjectClassDtor"), pairs=False, seconds=60)
        self.assertEqual(out["status"], "solved")
        self.assertIn("NiPointer<NiMaterialProperty>::~NiPointer<NiMaterialProperty> must cost at most 40 (ours 41)",
                      out["line"])
        keys = dict(out["single"])
        dec = [k for k in keys if "DecRefCount" in k][0]
        lo, hi = keys[dec][-1]
        self.assertEqual(68 + hi, 67)    # one tuple cheaper is enough; 68 isn't

    def test_reticle_window_needs_a_pair(self):
        c = case("PlayerReticleWindow")
        out = W.solve(c, pairs=False, seconds=60)
        self.assertEqual(out["status"], "none")
        fn = c["fn"]
        top, nodes = W.build_tree(fn)
        known = W.known_counts(c)
        seq = [r for r in c["retail_seq_raw"] if r in known]
        t = W.Target(known, seq)
        new = [n.raw for n in nodes if n.callee == "TGObject::operator new"][0]
        self.assertFalse(t.hit(fn, top, nodes, W.Edit()))
        self.assertFalse(t.hit(fn, top, nodes, W.Edit(cost={new: 14})))
        self.assertTrue(t.hit(fn, top, nodes, W.Edit(own=-38, cost={new: 14})))   # the pooled new at 47

    def test_sites_edit(self):
        fn = {"own": 100, "sites": [site("f", 24), site("g", 50), site("f", 24), site("h", 50)]}
        top, _ = W.build_tree(fn)
        self.assertEqual(W.div_edit(top, 3, 2), {(): {0: 2, 1: 2, 2: 2}})
        self.assertEqual(W.div_edit(top, 3, -1), {(): {0: -1, 1: -1}})     # the free site at index 2 goes
        self.assertIsNone(W.div_edit(top, 3, -3))

    def test_runs(self):
        self.assertEqual(W.runs([1, 2, 3, 7, 9, 10]), [(1, 3), (7, 7), (9, 10)])


if __name__ == "__main__":
    unittest.main()
