"""Tests of c2imm.py's pure part: the bucket walk's order, the ids the webs take from the free list, the replay of the
allocator's records, the frame list and the reload order, and the predicted edges and exact windows, on tables and
event streams read from real compiles (docs/c2-backend.md, "Candidate ids and the declaration count").

    python -m unittest discover -s tools/tests
"""

import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import c2imm  # noqa: E402


def imm(id_, bucket, number=None, freed=True, movable=False, kind="addr", name=None):
    return {"id": id_, "bucket": bucket, "number": number, "freed": freed, "movable": movable, "kind": kind,
            "name": name or "i%d" % id_}


# _wrap_ObjectGroup_ForceToGroup at k = 0 above its definition: only the "thisown" string moves
FORCE_TO_GROUP = [
    imm(1, 0, freed=False, kind="const"), imm(2, 1, freed=False, kind="const"),
    imm(9, 11, 8139), imm(5, 12, kind="const"), imm(8, 14, 10446, freed=False), imm(6, 28, 796),
    imm(10, 32, 29664, movable=True), imm(4, 45, 9837), imm(3, 57, 8313, freed=False), imm(7, 63, kind="const"),
]
FORCE_TO_GROUP_WEBS = [(7, "_args"), (4, "_group"), (10, "_created"), (6, "_object"), (5, "_length"), (9, "temp"),
                       (11, "_itemArgs")]

# WeaponSystem_GetTargetList at k = 0 above its definition: two string literals of the function move
GET_TARGET_LIST = [
    imm(1, 0, freed=False, kind="const"), imm(8, 1, freed=False, kind="const"),
    imm(2, 17, 33745, movable=True), imm(5, 22, 33750, movable=True), imm(4, 27, 33563), imm(3, 63, kind="const"),
]
GET_TARGET_LIST_WEBS = [(3, "_system"), (4, "_set"), (5, "temp"), (2, "_targets"), (9, "_pos")]


class WalkTest(unittest.TestCase):
    def test_walk_is_bucket_order_then_newest_first(self):
        imms = [imm(1, 5), imm(3, 5), imm(2, 0), imm(4, 9, freed=False)]
        self.assertEqual(c2imm.walk_order(imms), [2, 3, 1])

    def test_measured_free_order(self):
        self.assertEqual(c2imm.walk_order(FORCE_TO_GROUP), [9, 5, 6, 10, 4, 7])
        self.assertEqual(c2imm.walk_order(FORCE_TO_GROUP, 32), [10, 9, 5, 6, 4, 7])

    def test_webs_take_the_free_list_last_freed_first(self):
        ids = c2imm.web_ids(FORCE_TO_GROUP, FORCE_TO_GROUP_WEBS)
        self.assertEqual([i for i, _ in ids], [7, 4, 10, 6, 5, 9, 11])


class EdgeTest(unittest.TestCase):
    def test_predicted_edges_match_the_64_compiles(self):
        # measured with --measure: the walk changed at exactly these k
        self.assertEqual(c2imm.predicted_edges(FORCE_TO_GROUP), [14, 32, 44, 45, 61])
        self.assertEqual(c2imm.predicted_edges(GET_TARGET_LIST), [6, 10, 42, 46, 47])

    def test_pair_windows_are_the_exact_windows(self):
        # the bytes are exact where retail's order of the pair holds: k = 32-44 and 42-46, measured
        def window(imms, webs, a, b):
            names = [n for _, n in webs]
            i, j = names.index(a), names.index(b)
            return [k for k in range(64) if (lambda w: w[i][0] < w[j][0])(c2imm.web_ids(imms, webs, k))]
        self.assertEqual(c2imm.ranges(window(FORCE_TO_GROUP, FORCE_TO_GROUP_WEBS, "_object", "_length")), "32-44")
        self.assertEqual(c2imm.ranges(window(GET_TARGET_LIST, GET_TARGET_LIST_WEBS, "_set", "_targets")), "42-46")

    def test_no_movable_immediate_no_edge(self):
        fixed = [dict(m, movable=False) for m in FORCE_TO_GROUP]
        self.assertEqual(c2imm.predicted_edges(fixed), [])


DATA = Path(__file__).resolve().parent / "data"


def load(name):
    import json
    d = json.loads((DATA / ("c2imm_%s.json" % name)).read_text(encoding="utf-8"))
    c2imm.index_records(d["events"])
    return d


def states(d):
    return c2imm.predicted_states(d["events"], d["imms"], set(d["frame_ptrs"]), 0, 63)


# measured with --measure (64 compiles each): where the bytes change, and where they are exact
MEASURED = {
    "ForceToGroup": ([32, 45], "32-44"),
    "GetTargetList": ([42, 47], "42-46"),
    "CreateObject_top": ([5, 10, 20, 41, 44, 56], "0-4,10-19,41-43,56-63"),
    "SaveModuleState_top": ([3, 49, 50], "3-48,50-63"),
}


def expand(text):
    out = []
    for part in text.split(","):
        a, _, b = part.partition("-")
        out.extend(range(int(a), int(b or a) + 1))
    return out


class ReplayTest(unittest.TestCase):
    """The allocator's event streams traced at k = 0 (tools/tests/data/c2imm_*.json, written by --save)."""

    def test_replay_reproduces_the_traced_ids_and_frame_list(self):
        for name in MEASURED:
            d = load(name)
            ids = c2imm.replay_ids(d["events"])
            self.assertEqual(ids, {e["idx"]: e["id"] for e in d["events"] if e["t"] == "new"}, name)
            frame, _ = c2imm.predict_state(d["events"], ids, set(d["frame_ptrs"]))
            self.assertEqual(list(frame), d["frame_ptrs"], name)

    def test_predicted_byte_edges_are_the_measured_ones(self):
        for name, (edges, _) in MEASURED.items():
            self.assertEqual(c2imm.state_edges(states(load(name))), edges, name)

    def test_one_compile_per_state_gives_the_exact_window(self):
        for name, (_, window) in MEASURED.items():
            st = states(load(name))
            exact = set(expand(window))
            got, used = c2imm.exact_window(st, lambda k: k in exact)
            self.assertEqual(c2imm.ranges(got), window, name)
            self.assertEqual(len(used), 2, name)

    def test_the_deciding_pairs(self):
        d = load("ForceToGroup")
        st = states(d)
        names = dict(zip(d["frame_ptrs"], (x[0] for x in d["frame"])))
        self.assertEqual([names[p] for p in st[31][0]][3:5], ["_length", "_object"])
        self.assertEqual([names[p] for p in st[32][0]][3:5], ["_object", "_length"])
        d = load("GetTargetList")
        pname = {e["idx"]: e["name"] for e in d["events"] if e["t"] == "new"}
        st = states(d)
        self.assertEqual([pname[i] for i in st[41][1][0]], ["_pos", "_set"])
        self.assertEqual([pname[i] for i in st[42][1][0]], ["_set", "_pos"])


def new(ptr, id_, ret=0, parent=None):
    return {"t": "new", "ptr": ptr, "id": id_, "ret": ret, "parent": parent}


def free(ptr, ret=0):
    return {"t": "free", "ptr": ptr, "ret": ret}


class FreeListTest(unittest.TestCase):
    def test_last_freed_first_reused(self):
        ev = [new(1, 1), new(2, 2), new(3, 3), free(1), free(3), new(4, 3), new(5, 1), new(6, 4)]
        c2imm.index_records(ev)
        self.assertEqual(c2imm.replay_ids(ev), {0: 1, 1: 2, 2: 3, 3: 3, 4: 1, 5: 4})

    def test_a_round_makes_its_pieces_in_ascending_parent_id(self):
        nlr, rnd = c2imm.NLR_PIECE_RET, c2imm.ROUND_FREE_RET
        walk = c2imm.WALK_FREE_RET
        # two immediates freed by the walk, two webs taking their ids (2 and 1), one piece each in a round, the
        # piece of the web with the smaller id made first
        ev = [new(1, 1), new(2, 2), free(1, walk), free(2, walk), new(10, 2), new(11, 1),
              {"t": "round"}, new(21, 3, nlr, 11), new(20, 4, nlr, 10), free(11, rnd), free(10, rnd)]
        c2imm.index_records(ev)
        ids = c2imm.replay_ids(ev)
        self.assertEqual([ids[i] for i in range(6)], [1, 2, 2, 1, 3, 4])
        # the walk the other way round: the webs swap ids, so the pieces are made in the other order
        ids = c2imm.replay_ids(ev, [2, 1])
        self.assertEqual([ids[i] for i in range(6)], [1, 2, 1, 2, 4, 3])


class FrameListTest(unittest.TestCase):
    def unit(self, *refs):
        return [(n, [{"local": p, "size": s, "count": 1}]) for n, (p, s) in enumerate(refs)]

    def test_sorted_by_size_then_references_ties_in_the_order_reached(self):
        # a and b reach 2 references each; a reaches it first
        units = self.unit(("b", 4), ("a", 4), ("c", 1), ("a", 4), ("b", 4), ("d", 8))
        self.assertEqual(c2imm.frame_list(units), ["c", "a", "b", "d"])

    def test_a_reload_group_in_ascending_id_decides_the_tie(self):
        ev = [new(1, 5), new(2, 6), {"t": "group"},
              {"t": "enter", "piece": 1, "group": True, "tuple": 100, "home": "x"},
              {"t": "enter", "piece": 2, "group": True, "tuple": 101, "home": "y"},
              {"t": "frame", "local": "y", "tuple": 1, "size": 4},
              {"t": "frame", "local": "x", "tuple": 2, "size": 4},
              {"t": "frame", "local": "x", "tuple": 100, "size": 4},
              {"t": "frame", "local": "y", "tuple": 101, "size": 4}]
        c2imm.index_records(ev)
        self.assertEqual(c2imm.predict_state(ev, {0: 5, 1: 6}, {"x", "y"})[0], ("x", "y"))
        self.assertEqual(c2imm.predict_state(ev, {0: 7, 1: 6}, {"x", "y"})[0], ("y", "x"))


class MovableTest(unittest.TestCase):
    def test_a_number_grown_by_one_moves(self):
        base = [imm(1, 10, 100, kind="addr", name="a"), imm(2, 11, 200, kind="addr", name="b"),
                imm(3, 3, None, kind="const", name="3")]
        plus = [imm(1, 10, 100, kind="addr", name="a"), imm(2, 12, 201, kind="addr", name="b"),
                imm(3, 3, None, kind="const", name="3")]
        c2imm.mark_movable(base, plus)
        self.assertEqual([m["movable"] for m in base], [False, True, False])


if __name__ == "__main__":
    unittest.main()
