"""Tests of evidencefit.py: names, need parsing, fit arithmetic, and the candidates of a small hand-made world.

    python -m unittest discover -s tools/tests
"""

import sys
import unittest
from collections import Counter, defaultdict
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import evidencefit as E  # noqa: E402


class Names(unittest.TestCase):
    def test_split(self):
        self.assertEqual(E.split_name("NiPoint3::operator="), ("NiPoint3", "operator="))
        self.assertEqual(E.split_name("NiTList<NiPointer<A> >::~NiTList<NiPointer<A> >"),
                         ("NiTList<NiPointer<A> >", "~NiTList<NiPointer<A> >"))
        self.assertEqual(E.split_name("NiKeyframeManager::Sequence::GetState"),
                         ("NiKeyframeManager::Sequence", "GetState"))
        self.assertEqual(E.split_name("NiFmod"), (None, "NiFmod"))

    def test_class_key(self):
        self.assertEqual(E.class_key("NiKeyframeManager::Sequence"), "Sequence")
        self.assertEqual(E.class_key("NiPointer<NiNode>"), "NiPointer<NiNode>")
        self.assertNotEqual(E.class_key("NiPointer<NiNode>"), E.class_key("NiPointer<NiAVObject>"))
        self.assertEqual(E.method_key("~NiPointer<NiNode>"), "~NiPointer")

    def test_in_classes(self):
        self.assertTrue(E.in_classes("NiSkinController::BoneVertex", {"NiSkinController"}))
        self.assertTrue(E.in_classes("NiPoint3", {"NiPoint3"}))
        self.assertFalse(E.in_classes("NiPointer<NiNode>", {"NiPointer"}))
        self.assertFalse(E.in_classes(None, {"NiPoint3"}))

    def test_special(self):
        self.assertTrue(E.special("NiPoint3::NiPoint3"))
        self.assertTrue(E.special("NiTList<A *>::~NiTList<A *>"))
        self.assertTrue(E.special("NiPoint3::operator-"))
        self.assertFalse(E.special("NiPoint3::Length"))

    def test_called_names(self):
        text = ('// a comment Foo( x )\nvoid A::B() {\n\tif ( x ) {\n\t\tobj->GetX( 1 );\n\t}\n'
                '\tNiTList<int>::Add<int>( y );\n\tz = "Bar( )";\n\t~Baz( );\n}\n')
        got = E.called_names(text)
        self.assertIn("GetX", got)
        self.assertIn("Add", got)
        self.assertIn("B", got)
        self.assertNotIn("Foo", got)     # in a comment
        self.assertNotIn("Bar", got)     # in a string
        self.assertNotIn("if", got)


class Needs(unittest.TestCase):
    def kinds(self, line):
        return [(n.kind, n.lo, n.hi, n.at) for n in E.needs_from_line(line, "card")]

    def test_sites_and_cost(self):
        got = E.needs_from_line("1..2 more top-level sites after [18]; or callee NiPoint3::operator= must cost "
                                "66..195 (ours 57)", "card")
        self.assertEqual((got[0].kind, got[0].lo, got[0].hi, got[0].at), ("sites", 1, 2, 18))
        self.assertEqual((got[1].kind, got[1].lo, got[1].hi, got[1].callee), ("cost", 66, 195, "NiPoint3::operator="))
        self.assertEqual(got[1].ours, 57)

    def test_fewer_and_spend(self):
        self.assertEqual(self.kinds("2..12 fewer free top-level sites before [32]"), [("sites", -12, -2, 32)])
        self.assertEqual(self.kinds("needs 822..1176 more units spent before site [9]"), [("spend", 822, 1176, 8)])
        self.assertEqual(self.kinds("needs 57..62 fewer units spent before site [7]"), [("spend", -62, -57, 6)])

    def test_own_and_bounds(self):
        self.assertEqual(self.kinds("own cost -108..-96 tuples (ours 1139)"), [("own", -108, -96, None)])
        n = E.needs_from_line("callee NiObject::DecRefCount must cost at least 71 (ours 68)", "card")[0]
        self.assertEqual((n.lo, n.hi), (71, 10 ** 6))
        n = E.needs_from_line("callee NiObject::DecRefCount must cost at most 59 (ours 68)", "card")[0]
        self.assertEqual((n.lo, n.hi), (0, 59))

    def test_unquantified(self):
        self.assertEqual(self.kinds("no single quantity; a pair: own cost +352 tuples (ours 268) with ...")[0][0],
                         "text")
        self.assertEqual(self.kinds("the out-of-line calls agree with retail's on every traced callee")[0][0],
                         "text")

    def test_survey(self):
        w = Stub()
        w.sites = {"?F@A@@QAEXXZ": {"name": "A::F", "costs": Counter({50: 2}), "matched": set(), "open": set(),
                                    "units": set()}}
        x = {"addr": "0x401000", "status": "solved", "line": "x",
             "single": [["sites@5", [[1, 1]]], ["cost:?F@A@@QAEXXZ", [[-18, -10]]], ["spend@2", [[30, 60]]]],
             "cands": [[1, "sites@5", "1 more top-level site after [5]"]]}
        got = E.needs_from_survey(x, w)
        self.assertEqual([(n.kind, n.lo, n.hi) for n in got], [("sites", 1, 1), ("cost", 32, 40), ("spend", 30, 60)])
        self.assertEqual(got[0].text, "1 more top-level site after [5]")


class Fit(unittest.TestCase):
    def cand(self, name="A::GetX", cost=None, inline=True, evidence=("tree",), raw=None):
        c = E.Cand(name, "pool", raw)
        c.cost, c.inline = cost, inline
        for k in evidence:
            c.add(k, "x")
        return c

    def test_sites(self):
        n = E.Need("sites", "", 1, 2, 18)
        self.assertEqual(E.fit_one(self.cand(cost=24), n)[0], "yes")
        self.assertEqual(E.fit_one(self.cand(inline=None), n)[0], "unchecked")
        self.assertEqual(E.fit_one(self.cand(inline=False), n)[0], "no")
        self.assertEqual(E.fit_one(self.cand(cost=24), E.Need("sites", "", -3, -1, 4))[0], "no")
        self.assertEqual(E.fit_one(self.cand(cost=24), E.Need("sites", "", 12, 60, 1))[0], "unchecked")

    def test_spend(self):
        n = E.Need("spend", "", 31, 67, 33)
        self.assertEqual(E.fit_one(self.cand(cost=50), n)[0], "yes")
        self.assertEqual(E.fit_one(self.cand(cost=30), n)[0], "no")      # free: spends nothing
        self.assertEqual(E.fit_one(self.cand(cost=90), n)[0], "no")
        self.assertEqual(E.fit_one(self.cand(cost=None), n)[0], "unchecked")
        self.assertEqual(E.fit_one(self.cand(cost=50), E.Need("spend", "", -60, -50, 3))[0], "no")

    def test_own_nocall(self):
        c = self.cand(evidence=("nocall",))
        self.assertEqual(E.fit_one(c, E.Need("own", "", -40, -20))[0], "yes")
        self.assertEqual(E.fit_one(c, E.Need("own", "", 20, 40))[0], "no")
        self.assertEqual(E.fit_one(self.cand(), E.Need("own", "", -40, -20))[0], "unchecked")

    def test_cost_overload(self):
        n = E.Need("cost", "", 66, 195, callee="NiPoint3::operator=")
        n.raw = "??4NiPoint3@@QAEAAV0@ABV0@@Z"
        other = self.cand("NiPoint3::operator=", cost=80, raw="??4NiPoint3@@QAEAAV0@ABQBM@Z")
        self.assertEqual(E.fit_one(other, n)[0], "yes")
        same = self.cand("NiPoint3::operator=", cost=57, raw=n.raw)
        self.assertEqual(E.fit_one(same, n)[0], "unchecked")
        self.assertIsNone(E.fit_one(self.cand("NiPoint3::Length", cost=57), n))

    def test_call(self):
        n = E.Need("callset", "", 1, callee="TGPool::Allocate", at="0x718010")
        c = E.Cand("TGPool::Allocate", "direct")
        c.add("retail-call", "x")
        self.assertEqual(E.fit_one(c, n)[0], "yes")
        self.assertIsNone(E.fit_one(self.cand("TGPool::Free"), n))

    def test_best_over_alternatives(self):
        c = self.cand(cost=50)
        E.fit(c, [E.Need("spend", "", 60, 90, 2), E.Need("sites", "", 1, 1, 5)])
        self.assertEqual(c.fit, "yes")
        c = self.cand(cost=50)
        E.fit(c, [E.Need("text", "register: ...")])
        self.assertEqual((c.fit, c.why), ("unchecked", "no quantified need"))


class Stub(E.World):
    """A World with nothing loaded: the tests fill what a case reads."""

    def __init__(self):
        self.rows, self.by_symbol, self.claims, self.claim_at = {}, {}, {}, {}
        self.where, self.header_addrs = {}, set()
        self.sites, self.fn_sites, self.parents = {}, {}, defaultdict(set)
        self.callset = {"functions": {}, "names": {}}
        self.survey = {}
        self.bases, self.declared, self.wrappers, self.scripts, self.gamebryo = {}, {}, set(), {}, {}
        self.sib, self.inverse, self.retail_calls, self.dt_names = {}, {}, {}, set()
        self.od_found, self.debug_pair, self.debug_name, self.debug_calls = {}, {}, {}, {}
        self.debug_raw, self.debug_paired, self.debug_alike = {}, set(), defaultdict(list)
        self.nocall = defaultdict(list)
        self.similar = None
        self.dt_objects, self.dt_note, self.dt_owner = None, "no DamageTool in the stub", None
        self.timing = {}


def world():
    w = Stub()
    w.rows = {
        0x500000: {"addr": "0x500000", "name": "Ship::Update", "unit": "game/Ship", "status": "DIFF",
                   "score": 80.0, "symbol": "?Update@Ship@@QAEXXZ", "wall": "inline"},
        0x400100: {"addr": "0x400100", "name": "Ship::GetSpeed", "unit": "game/Ship", "status": "MATCH",
                   "score": 100.0, "symbol": "?GetSpeed@Ship@@QAEMXZ"},
        0x400200: {"addr": "0x400200", "name": "Pool::Allocate", "unit": "game/Pool", "status": "MATCH",
                   "score": 100.0, "symbol": "?Allocate@Pool@@QAEPAXXZ"},
        0x400300: {"addr": "0x400300", "name": "Ship::Render", "unit": "game/Ship", "status": "MATCH",
                   "score": 100.0, "symbol": "?Render@Ship@@QAEXXZ"},
    }
    w.by_symbol = {r["symbol"]: a for a, r in w.rows.items()}
    w.header_addrs = {0x400100}
    w.sites = {
        "?GetSpeed@Ship@@QAEMXZ": {"name": "Ship::GetSpeed", "costs": Counter({24: 3}),
                                   "matched": {"Ship::Render"}, "open": set(), "units": {"game/Ship"}},
        "?GetMass@Ship@@QAEMXZ": {"name": "Ship::GetMass", "costs": Counter({24: 1}),
                                  "matched": set(), "open": {"Ship::Update"}, "units": set()},
    }
    w.callset = {"functions": {"0x500000": {"only_retail": {"0x400200": 1}, "ours": {}}},
                 "names": {"0x400200": ["Pool::Allocate", "src/game/Pool.cpp, MATCH", "?Allocate@Pool@@QAEPAXXZ"]}}
    w.retail_calls = {0x500000: {0x400200: 1}}
    w.wrappers = {"Ship_GetSpeed"}
    return w


class Candidates(unittest.TestCase):
    def test_direct_retail_call(self):
        w = world()
        got = E.direct_candidates(w, 0x500000, w.rows[0x500000], {"Update"}, {"Ship"})
        self.assertEqual([c.name for c in got], ["Pool::Allocate"])
        self.assertEqual(got[0].evidence[0][0], "retail-call")
        # once our source names it, it is no candidate
        self.assertEqual(E.direct_candidates(w, 0x500000, w.rows[0x500000], {"Allocate"}, {"Ship"}), [])

    def test_direct_count_difference(self):
        w = world()
        w.callset["functions"]["0x500000"]["ours"] = {"0x400200": 1}   # ours calls it once, retail once more
        got = E.direct_candidates(w, 0x500000, w.rows[0x500000], set(), {"Ship"})
        self.assertTrue(got[0].ours_calls)
        need = E.Need("callset", "", 1, callee="Pool::Allocate", at="0x400200")
        self.assertEqual(E.fit_one(got[0], need)[0], "unchecked")

    def test_direct_skips_what_ours_expands(self):
        w = world()
        w.fn_sites["?Update@Ship@@QAEXXZ"] = ["?Allocate@Pool@@QAEPAXXZ"]
        self.assertEqual(E.direct_candidates(w, 0x500000, w.rows[0x500000], set(), {"Ship"}), [])

    def test_pool_needs_evidence(self):
        w = world()
        got = {c.name: c for c in E.pool_candidates(w, 0x500000, w.rows[0x500000], {"Update"}, ["Ship"])}
        self.assertIn("Ship::GetSpeed", got)            # retail copy, a matched site, a wrapper
        self.assertNotIn("Ship::GetMass", got)          # only our open function has it: not evidenced
        kinds = {k for k, _ in got["Ship::GetSpeed"].evidence}
        self.assertEqual(kinds, {"copy", "tree", "swig"})

    def test_pool_absent_method(self):
        w = world()
        w.declared = {"Ship": {"GetSpeed", "Update"}}
        w.dt_names = {("Ship", "GetHullStrength")}
        got = {c.name: c for c in E.pool_candidates(w, 0x500000, w.rows[0x500000], set(), ["Ship"])}
        self.assertTrue(got["Ship::GetHullStrength"].absent)

    def test_analyse_verdict(self):
        w = world()
        w.survey[0x500000] = {"addr": "0x500000", "status": "solved", "line": "1 more top-level site after [3]",
                              "single": [["sites@3", [[1, 1]]]], "cands": [], "source": "test"}
        orig = E.function_text
        E.function_text = lambda *a, **k: "void Ship::Update() {\n}\n"
        try:
            r = E.analyse(w, 0x500000)
        finally:
            E.function_text = orig
        self.assertEqual(r["verdict"], "fit-direct")
        self.assertEqual(r["candidates"][0]["name"], "Pool::Allocate")
        self.assertEqual(r["candidates"][1]["name"], "Ship::GetSpeed")
        self.assertEqual(r["candidates"][1]["fit"], "yes")


class DamageToolStatics(unittest.TestCase):
    def world(self):
        w = world()
        # object 0 holds Ship::Update's DamageTool pair (0x41000) and two statics: one paired to retail's
        # Ship::Render, one paired to nothing (expanded at every retail use)
        w.dt_objects = [
            {"index": 0, "static": [("?Clamp@@YAMM@Z", 0x41100), ("?Render@Ship@@QAEXXZ", 0x41200)],
             "classes": Counter({"Ship": 3}), "units": Counter({"game/Ship": 3})},
            {"index": 1, "static": [("?Other@@YAXXZ", 0x51000)], "classes": Counter({"Pool": 1}),
             "units": Counter({"game/Pool": 1})},
        ]
        w.dt_owner = lambda a: 0 if 0x41000 <= a < 0x42000 else 1 if 0x51000 <= a < 0x52000 else None
        w.sib = {"damagetool": {"pairs": {"0x500000": ["0x41000", "symbol"]}}}
        w.inverse = {"damagetool": {"0x41200": "0x400300"}}
        return w

    def test_pair_object(self):
        w = self.world()
        got, note = E.dt_static_candidates(w, 0x500000, w.rows[0x500000], set(), "Ship")
        self.assertIn("object 0", note)
        self.assertIn("holds its DamageTool pair 0x41000", note)
        by = {c.raw: c for c in got}
        self.assertEqual(set(by), {"?Clamp@@YAMM@Z", "?Render@Ship@@QAEXXZ"})
        self.assertTrue(by["?Clamp@@YAMM@Z"].absent)
        self.assertIn("no retail address", by["?Clamp@@YAMM@Z"].evidence[0][1])
        self.assertFalse(by["?Render@Ship@@QAEXXZ"].absent)
        self.assertIn("retail 0x400300", by["?Render@Ship@@QAEXXZ"].evidence[0][1])

    def test_class_object_and_self(self):
        w = self.world()
        w.sib = {}
        # no pair: the object holding most of the class's functions; the function itself is never its own candidate
        got, note = E.dt_static_candidates(w, 0x400300, w.rows[0x400300], set(), "Ship")
        self.assertIn("holds 3 Ship functions", note)
        self.assertEqual([c.raw for c in got], ["?Clamp@@YAMM@Z"])

    def test_absent_executable(self):
        w = world()
        got, note = E.dt_static_candidates(w, 0x500000, w.rows[0x500000], set(), "Ship")
        self.assertEqual(got, [])
        self.assertEqual(note, "no DamageTool in the stub")


if __name__ == "__main__":
    unittest.main()
