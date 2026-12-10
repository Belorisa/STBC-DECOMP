"""Tests of tools/schedwant.py (the scheduler's inverse): the replay against the real scheduler's recorded picks, the
graph changes, and the class it gives three recorded regions against retail's order.

    python -m unittest discover -s tools/tests -p test_schedwant.py
"""

import json
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import schedwant as W  # noqa: E402

DATA = Path(__file__).resolve().parent / "data" / "schedwant_regions.json"


def recorded():
    return json.loads(DATA.read_text(encoding="utf-8"))


def coded_order(g, picks):
    return [a for a, _ in picks if g.real(a) and not W.no_code(g, a) and not g.node[a]["text"].startswith("(")]


def moved_before(order, a, b):
    """order with node a taken out and put just before node b."""
    out = [x for x in order if x != a]
    out.insert(out.index(b), a)
    return out


class Replay(unittest.TestCase):
    def test_recorded_regions_replay_exactly(self):
        # the model gives the real scheduler's picks, node and cycle, on regions with x87 chains, no-code nodes,
        # memory edges and pairing
        for addr, reg in recorded().items():
            g = W.Graph.from_log(reg)
            traced = [(int(p["addr"]), p["cycle"]) for p in reg["picks"]]
            self.assertEqual(W.replay(g, {a: g.node[a]["prio"] for a in g.nodes}), traced, addr)

    def test_heights_from_the_graph(self):
        reg = recorded()["0x56AE80"]
        g = W.Graph.from_log(reg)
        hs = g.heights()
        for a in g.nodes:
            self.assertEqual(hs[a], g.node[a]["height"], g.label(a))

    def test_tie_goes_to_the_lower_sequence_number(self):
        u = 1 << 13
        nodes = [W._node(1, 0, "(e)", 2 * u, 2, real=False),
                 W._node(2, 1, "mov eax, [x]", u, 1, [(1, 0, 0x80000, 0)], reads=1),
                 W._node(3, 2, "mov ecx, [y]", u, 1, [(1, 0, 0x80000, 0)], reads=1),
                 W._node(4, 3, "(e)", 0, 0, [(2, 0, 0x80000, 0), (3, 0, 0x80000, 0)], real=False)]
        g = W.Graph(nodes, 1, 4)
        self.assertEqual(W.replay(g), [(2, 0), (3, 0)])
        self.assertEqual(W.replay(W.with_seq(g, [1, 3, 2, 4])), [(3, 0), (2, 0)])

    def test_float_u_pairs_only_with_fxch(self):
        nodes = [W._node(1, 0, "(e)", 0, 2, real=False),
                 W._node(2, 1, "fld [a]", 0, 1, [(1, 0, 0x80000, 0)], typ=0x4004, pcls=0x102),
                 W._node(3, 2, "fxch", 0, 1, [(1, 0, 0x80000, 0)], typ=0x4004, op=W.OP_FXCH, pcls=0x102),
                 W._node(5, 3, "mov eax, 1", 0, 1, [(1, 0, 0x80000, 0)]),
                 W._node(4, 4, "(e)", 0, 0, [(2, 0, 0x80000, 0)], real=False)]
        g = W.Graph(nodes, 1, 4)
        self.assertTrue(W.pairs(g, 2, 3))
        self.assertFalse(W.pairs(g, 2, 5))
        self.assertTrue(W.pairs(g, 5, 5))


class Changes(unittest.TestCase):
    def test_drop_node_joins_the_chain(self):
        nodes = [W._node(1, 0, "(e)", 0, 3, real=False), W._node(2, 1, "fld [a]", 0, 2, [(1, 0, 0, 0)]),
                 W._node(3, 2, "op162 r31", 0, 1, [(2, 1, 1, 0)]), W._node(4, 3, "fmul [b]", 0, 1, [(3, 1, 1, 0)]),
                 W._node(5, 4, "(e)", 0, 0, [(4, 1, 0x80000, 0)], real=False)]
        g = W.Graph(nodes, 1, 5)
        h = W.drop_node(g.copy(), 3)
        self.assertEqual(h.edges[(2, 4, "drop")][0], 2)
        self.assertNotIn(3, h.nodes)
        self.assertIn(3, g.nodes)                # the copy is independent

    def test_memory_lifts_takes_parallel_edges_together(self):
        # a store with two memory edges to later stores, each alone not lowering its height: only the pair does
        nodes = [W._node(1, 0, "(e)", 0, 3, real=False),
                 W._node(2, 1, "mov [p], esi", 0, 0, [(1, 0, 0, 0)]),
                 W._node(3, 2, "mov [a], 0", 0, 0, [(2, 0, 0x80, 0)]),
                 W._node(4, 3, "mov [b], 0", 0, 0, [(2, 0, 0x80, 0)]),
                 W._node(5, 4, "(e)", 0, 0, [(2, 0, 0x80000, 0), (3, 1, 0x80000, 0), (4, 1, 0x80000, 0)],
                         real=False)]
        g = W.Graph(nodes, 1, 5)
        lifts = W.memory_lifts(g, 2)
        self.assertEqual(len(lifts), 1)
        grp, change, lower = lifts[0]
        self.assertEqual(sorted(k[1] for k in grp), [3, 4])
        self.assertEqual((g.heights()[2], lower), (3, 1))
        self.assertEqual(change(g.copy()).heights()[2], 1)

    def test_seq_for_keeps_the_other_nodes_in_place(self):
        nodes = [W._node(a, a - 1, "n%d" % a, 0, 0) for a in range(1, 6)]
        g = W.Graph(nodes, 1, 5)
        self.assertEqual(W.seq_for(g, [4, 2]), [1, 4, 3, 2, 5])

    def test_retail_nodes_and_place(self):
        self.assertEqual(W.retail_nodes(["a", "b", "a"], ["a", "a", "b"], [10, 11, 12]), [10, 12, 11])
        self.assertIsNone(W.retail_nodes(["a"], ["c"], [1]))
        self.assertEqual(W.place({0: (0, 7), 2: (0, 8), 3: (1, 9)}, 2), {0: None, 1: (3, 3, {3: 9})})


class Classes(unittest.TestCase):
    def analyse(self, addr, retail):
        reg = recorded()[addr]
        g = W.Graph.from_log(reg)
        traced = [(int(p["addr"]), p["cycle"]) for p in reg["picks"]]
        ours = coded_order(g, traced)
        text_of = {a: g.node[a]["text"] for a in ours}
        want = retail(g, ours)
        return W.analyse_region(g, traced, text_of, [text_of[a] for a in want], want), g

    def by_seq(self, g, seq):
        return next(a for a in g.nodes if g.node[a]["seq"] == seq)

    def test_tie(self):
        # PlacementEditor::CreateSaveDialog: retail's fadd before the AddChild this load: our input order decides
        def retail(g, o):
            o = moved_before(o, self.by_seq(g, 9), self.by_seq(g, 5))       # fadd before mov ecx, [saveDialog]
            return moved_before(o, self.by_seq(g, 6), self.by_seq(g, 12))   # mov edx, [ecx] after push ecx
        res, g = self.analyse("0x49D020", retail)
        self.assertEqual(res["class"], "tie", res)

    def test_height(self):
        # ShieldClass::VirtualSlot29: retail loads the property first: 2 height levels short
        res, g = self.analyse("0x56AE80", lambda g, o: moved_before(o, self.by_seq(g, 1), self.by_seq(g, 4)))
        self.assertEqual(res["class"], "height", res)
        self.assertEqual(res["found"][0][0], "height:#1+2")

    def test_latency(self):
        # STButton::JustifyText: retail's fsubp before the vtable load: ready a cycle earlier
        res, g = self.analyse("0x519D00", lambda g, o: moved_before(o, self.by_seq(g, 9), self.by_seq(g, 1)))
        self.assertEqual(res["class"], "latency", res)
        self.assertIn("lat:#8>#9-1", [n for n, _ in res["found"]])

    def test_selftest(self):
        self.assertTrue(W._selftest())


if __name__ == "__main__":
    unittest.main()
