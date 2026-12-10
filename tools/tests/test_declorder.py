"""Tests of declorder.py's pure parts: the runs of declarations, which pairs keep their order, the nearest-first
orders and the rendering.

    python -m unittest discover -s tools/tests
"""

import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import declorder  # noqa: E402

# BinaryVoxelizer::SliceData::CollectInsideSliceRanges before its declarations were reordered (the exact order is
# block run row last start blocks i j: distance 4 from this one)
VOXEL = """int BinaryVoxelizer::SliceData::CollectInsideSliceRanges( NiBinaryVoxelData::Slice::Range *runs ) const {
\tif ( solidCount < 1 ) {
\t\treturn 0;
\t}

\tconst SliceData::SliceChunk *block = solidHead;
\tint start = block->ys[0];
\tint row = 0;
\tint run = 0;
\tint last = block->ys[0] - 1;
\tint blocks = solidCount / 32;
\tint i;
\tint j;
\tfor ( i = 0; i < blocks; i++ ) {
\t\tint a = 1;
\t\tint b = Get( a );
\t\tint c, d;
\t\tc = d = b;
\t}
\treturn run;
}""".split("\n")


def names(run):
    return [run["stmts"][k]["decls"][j]["name"] for k, j in run["items"]]


class Runs(unittest.TestCase):
    def test_runs(self):
        runs = declorder.find_runs(VOXEL)
        self.assertEqual([names(r) for r in runs], [["block", "start", "row", "run", "last", "blocks", "i", "j"],
                                                    ["a", "b", "c", "d"]])

    def test_not_declarations(self):
        for code in ("return x", "x = y", "delete p", "p->x = 3", "i++", "static int n = 0", "goto out",
                     "void (*fn)( int )", "else x = 1"):
            self.assertIsNone(declorder.parse_decl(code), code)

    def test_kinds(self):
        k = lambda s: declorder.parse_decl(s)[1][0]["kind"]
        self.assertEqual(k("int a = 0"), "const")
        self.assertEqual(k("float f = -1.0f"), "const")
        self.assertEqual(k("Foo *p = NULL"), "const")
        self.assertEqual(k("int n = count / 32"), "plain")
        self.assertEqual(k("int n = Count()"), "call")
        self.assertEqual(k("int s = sizeof( Foo )"), "const")
        self.assertEqual(k("NiPoint3 v( 1.0f, 0.0f, 0.0f )"), "call")
        self.assertEqual(k("int s = pixels->GetRowStride()"), "getter")
        self.assertEqual(k("Foo *p = list.GetAt( 0 )"), "call")
        self.assertTrue(declorder.parse_decl("NiPoint3 v")[1][0]["object"])

    def test_getters(self):
        lines = ["void F() {", "\tint a = p->GetA();", "\tint b = p->GetB();", "\tint c = Make();", "}"]
        run = declorder.find_runs(lines)[0]
        a, b, c = run["items"]
        self.assertTrue(declorder.constrained(run, a, b))
        self.assertFalse(declorder.constrained(run, a, b, getters=True))
        self.assertTrue(declorder.constrained(run, b, c, calls=True, getters=True))
        self.assertFalse(declorder.parse_decl("NiPoint3 *v")[1][0]["object"])
        self.assertFalse(declorder.parse_decl("unsigned short v")[1][0]["object"])


class Orders(unittest.TestCase):
    def test_constraints(self):
        run = declorder.find_runs(VOXEL)[1]
        a, b, c, d = run["items"]
        self.assertTrue(declorder.constrained(run, a, b))           # b's initialiser names a
        self.assertTrue(declorder.constrained(run, b, c))           # a call is pinned by default
        self.assertFalse(declorder.constrained(run, b, c, calls=True))
        self.assertFalse(declorder.constrained(run, c, d))

    def test_nearest_first(self):
        runs = declorder.find_runs(VOXEL)
        got = declorder.orders(runs, 300)
        self.assertEqual(got[0][1], 0)
        self.assertEqual([d for _, d in got], sorted(d for _, d in got))
        want = ["block", "run", "row", "last", "start", "blocks", "i", "j"]
        hit = [d for st, d in got if [names(runs[0])[i] for i in st[0]] == want]
        self.assertEqual(hit, [4])
        for st, _ in got:   # last and start stay after block
            order = [names(runs[0])[i] for i in st[0]]
            self.assertLess(order.index("block"), order.index("last"))
            self.assertLess(order.index("block"), order.index("start"))

    def test_render(self):
        runs = declorder.find_runs(VOXEL)
        same = declorder.render(VOXEL, runs, tuple(tuple(range(len(r["items"]))) for r in runs))
        self.assertEqual(same, VOXEL)
        swapped = declorder.render(VOXEL, runs, ((0, 1, 2, 3, 4, 5, 7, 6), (0, 1, 3, 2)))
        self.assertIn("\tint j;", swapped)
        self.assertIn("\t\tint d, c;", swapped)
        self.assertEqual(len(swapped), len(VOXEL))
        split = declorder.render(VOXEL, runs, ((0, 1, 2, 3, 4, 5, 6, 7), (0, 2, 1, 3)))
        text = "\n".join(split)
        self.assertIn("\t\tint c;\n\t\tint b = Get( a );\n\t\tint d;\n", text)
        self.assertEqual(text.count("\n"), len(VOXEL))


if __name__ == "__main__":
    unittest.main()
