"""Tests of tools/c2keys.py: the allocator model (blocks of 32 per class, the temp and frame free lists, the lazy hash
block, SymFree's choice of list) and the replay's edits on hand-made streams; and, when the toolchain is present, live
compiles of a scratch file checking that the replay reproduces every traced key, the reader's order (dummy key 0,
parameters in reverse declaration order, locals at first reference), the inliner's reuse of a spliced callee's
parameter keys, and that an edit predicted by the replay gives the keys a compile of the edited source traces.

    python -m unittest discover -s tools/tests -p test_c2keys.py
"""

import io
import os
import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import c2keys as K  # noqa: E402


class Model(unittest.TestCase):
    def test_classes(self):
        self.assertEqual([K.class_of(k) for k in (0, 3, 4, 5, 6, 7, 8, 9, 11, 15)],
                         ["temp", "temp", "frame", "frame", "temp", "global", "global", "other", "other", "hash"])
        self.assertIsNone(K.class_of(13))

    def test_initial_blocks_and_lazy_hash(self):
        a = K.Allocator()
        self.assertEqual([a.alloc(c) for c in ("frame", "global", "temp", "other")], [0, 32, 64, 96])
        self.assertEqual(a.alloc("hash"), 128)          # the hash block is taken at its first symbol
        self.assertEqual(a.alloc("frame"), 1)

    def test_a_full_block_takes_the_next_32_keys(self):
        a = K.Allocator()
        keys = [a.alloc("temp") for _ in range(33)]
        self.assertEqual(keys[31], 95)
        self.assertEqual(keys[32], 128)
        self.assertEqual(a.alloc("hash"), 160)

    def test_free_lists_are_lifo_and_only_temp_and_frame(self):
        a = K.Allocator()
        t = [a.alloc("temp") for _ in range(3)]          # 64 65 66
        a.release(3, [t[0], t[2]])                       # a temporary chain: the temp list
        self.assertEqual(a.alloc("temp"), 66)
        self.assertEqual(a.alloc("temp"), 64)
        self.assertEqual(a.alloc("temp"), 67)
        g = a.alloc("global")
        a.release(7, [g])                                # any other head: the frame list
        self.assertEqual(a.alloc("global"), 33)          # global has no list
        self.assertEqual(a.alloc("frame"), g)            # the freed global key comes back as a frame key

    def test_replay_and_edits(self):
        ev = [("alloc", "dummy", "frame"), ("alloc", "b", "frame"), ("alloc", "a", "frame"),
              ("alloc", "t1", "temp"), ("alloc", "x", "frame"), ("free", 5, ["a"]), ("alloc", "c", "frame"),
              ("alloc", "y", "frame")]
        k = K.replay(ev)
        self.assertEqual((k["dummy"], k["b"], k["a"], k["t1"], k["x"], k["c"], k["y"]), (0, 1, 2, 64, 3, 2, 4))
        k = K.replay(ev, [("ins", 4, "frame", 2)])       # two locals first referenced before x
        self.assertEqual((k["x"], k["c"], k["y"]), (5, 2, 6))
        k = K.replay(ev, [("del", "x")])
        self.assertEqual((k["c"], k["y"]), (2, 3))
        k = K.replay(ev, [("move", "y", 4)])             # y first referenced before x
        self.assertEqual((k["y"], k["x"], k["c"]), (3, 4, 2))

    def test_hash_insertions_move_only_later_hash_keys(self):
        ev = [("alloc", "h1", "hash"), ("alloc", "t", "temp"), ("alloc", "h2", "hash"), ("free", 3, ["h1"]),
              ("alloc", "u", "temp")]
        k = K.replay(ev)
        self.assertEqual((k["h1"], k["t"], k["h2"], k["u"]), (128, 64, 129, 128))   # a freed hash key: a temporary's
        k = K.replay(ev, [("ins", 2, "hash", 2)])
        self.assertEqual((k["h1"], k["h2"], k["u"]), (128, 131, 128))

    def test_verdict_and_flips(self):
        leaf = lambda n: K.c2addr.Term("leaf", "v", number=n, var_kind=4, node_kind=2)
        c = {"label": "S1", "ta": leaf(4), "tb": leaf(1), "wa": 0x10080, "wb": 0x10020, "res": -1,
             "sids": {4: "d", 1: "s"}, "pos": 9}
        self.assertEqual(K.verdict(*K.recomputed(c, {"d": 4, "s": 1})), -1)
        self.assertEqual(K.flips_under([c], {"d": 4, "s": 1}, {"d": 0, "s": 1}), ["S1"])
        self.assertEqual(K.flips_under([c], {"d": 4, "s": 1}, {"d": 5, "s": 1}), [])


LIVE = (Path(K.__file__).parent / "vc6" / "VC98" / "BIN" / "C2.DLL").exists() and sys.platform == "win32"

PROBE = r"""
struct V { float x, y, z; };
V *G1();
V *G2();
float F();
inline float Dot( const V &a, const V &b ) { return a.x * b.x + a.y * b.y + a.z * b.z; }

float h( float a, float b ) { return a * b; }

float k( const V &p, const V &q, float s ) {
	float d = Dot( p, q );
	float e = Dot( q, p );
	return d * s + e;
}

float m() {
	V *p = G1();
%s	V *q = G2();
	return p->x + q->x;
}
"""


def trace(source, name):
    import c2dbg
    import c2trace
    import vc6
    d = tempfile.mkdtemp()
    path = os.path.join(d, "probe.cpp")
    with open(path, "w", newline="") as f:
        f.write(source)
    tracer = c2trace.InlineTracer(lambda raw, n: name in n, {"inline"}, out=io.StringIO())
    tracer = K.extend(tracer, {"keys"})
    c2trace.OUT.mkdir(parents=True, exist_ok=True)
    dbg = c2dbg.Debugger(c2trace.build_command(path, ["/O2", "/GX"]), env=vc6.env(), cwd=str(c2trace.OUT))
    dbg.on_module("c2.dll", lambda base: tracer.install(dbg, base))
    dbg.run()
    return {s.name: s for s in tracer.key_streams}


def named(stream):
    return {K.sym_text(v): v["key"] for v in stream.syms.values() if v["name"]}


@unittest.skipUnless(LIVE, "needs tools/vc6")
class Live(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.base = trace(PROBE % "", "")
        cls.edited = trace(PROBE % "\tfloat t = F();\n\tt = t * t;\n", "m(")

    def stream(self, part, which=None):
        return next(s for n, s in (which or self.base).items() if part in n)

    def test_replay_reproduces_every_key(self):
        for s in self.base.values():
            ok, n, bad = s.check()
            self.assertEqual(ok, n, "%s: %s" % (s.name, bad))

    def test_parameters_in_reverse_order_after_the_dummy(self):
        s = self.stream("h(")
        keys = [(K.sym_text(s.syms[e[1]]), s.syms[e[1]]["key"]) for e in s.events if e[0] == "alloc"][:3]
        self.assertEqual(keys, [("dummy", 0), ("param b", 1), ("param a", 2)])

    def test_inline_parameters_are_freed_at_the_splice_and_reused(self):
        s = self.stream("k(")
        a_keys = [v["key"] for v in s.syms.values() if v["name"] == "a" and v["phase"].startswith("inline")]
        self.assertEqual(len(a_keys), 2)
        self.assertEqual(a_keys[0], a_keys[1])
        self.assertTrue(any(e[0] == "free" and e[3] == "splice parameter" for e in s.events))

    def test_a_predicted_edit_gives_the_traced_keys(self):
        s = self.stream("m(")
        q = next(sid for sid, v in s.syms.items() if v["name"] == "q")
        pos = s.syms[q]["ev"]
        predicted = K.replay([e[:3] for e in s.events], [("ins", pos, "frame", 1)])
        got = named(self.stream("m(", self.edited))
        self.assertEqual(got["q"], predicted[q])
        self.assertEqual(got["p"], named(s)["p"])


if __name__ == "__main__":
    unittest.main()
