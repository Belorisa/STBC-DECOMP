"""Tests of permute.py's pure parts: the parser, the independence check and each rewrite on small functions.

    python -m unittest discover -s tools/tests -p test_permute.py
"""

import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import permute  # noqa: E402


def fn(body, sig="void F( int a, Thing *p ) {"):
    return permute.Function(sig + "\n" + body + "}", lang="cpp")


def labels(f, gen):
    return [label for label, _ in gen(f)]


def texts(f, gen):
    return [text for _, text in gen(f)]


class Parsing(unittest.TestCase):
    def test_statements_and_declarations(self):
        f = fn("\tint i;\n\tfloat x = 1.0f;\n\tThing *q = p->next;\n\tNiPoint3 pt;\n\tq->Run( i );\n"
               "\tif ( i ) {\n\t\treturn;\n\t}\n")
        kinds = [s.kind for s in f.body.kids]
        self.assertEqual(kinds, ["simple"] * 5 + ["if"])
        self.assertEqual(f.loc_types["i"], "scalar")
        self.assertEqual(f.loc_types["q"], "pointer")
        self.assertEqual(f.loc_types["pt"], "memory")
        self.assertEqual(f.loc_types["p"], "pointer")
        self.assertIsNone(f.body.kids[4].decl)

    def test_template_and_scoped_types(self):
        f = fn("\tNiPointer<NiNode> node = Make();\n\tTGString::Iterator it;\n")
        self.assertEqual(f.body.kids[0].decl.names, ["node"])
        self.assertEqual(f.body.kids[1].decl.names, ["it"])
        self.assertEqual(f.loc_types["node"], "memory")

    def test_preprocessor_line_refused(self):
        with self.assertRaises(ValueError):
            fn("#ifdef X\n\ta = 1;\n#endif\n")

    def test_void_detection(self):
        self.assertTrue(fn("").void)
        self.assertFalse(permute.Function("int F( void ) {\n\treturn 1;\n}").void)
        self.assertFalse(permute.Function("void *F( void ) {\n\treturn 0;\n}").void)
        self.assertTrue(permute.Function("Foo::Foo( int a ) {\n}").void)
        self.assertTrue(permute.Function("Foo::~Foo( void ) {\n}").void)


class Independence(unittest.TestCase):
    def pair(self, body, sig="void F( int a, Thing *p ) {"):
        f = fn(body, sig)
        return permute.independent(f, f.body.kids[-2], f.body.kids[-1])

    def test_locals_only(self):
        self.assertTrue(self.pair("\tint x;\n\tint y;\n\tx = a + 1;\n\ty = a * 2;\n"))

    def test_shared_write(self):
        self.assertFalse(self.pair("\tint x;\n\tint y;\n\tx = a + 1;\n\ty = x * 2;\n"))
        self.assertFalse(self.pair("\tint x;\n\tx = a + 1;\n\tx = 2;\n"))

    def test_calls_against_memory(self):
        # two calls never pass each other; a call and a store through a pointer neither
        self.assertFalse(self.pair("\tF1();\n\tF2();\n"))
        self.assertFalse(self.pair("\tF1();\n\tp->x = 1;\n"))
        self.assertFalse(self.pair("\tp->x = 1;\n\tint y = p->x;\n"))
        # a call's arguments and result count too
        self.assertFalse(self.pair("\tint y;\n\tp->x = 1;\n\ty = Get()->x;\n"))

    def test_distinct_members_never_alias(self):
        self.assertTrue(self.pair("\tint y;\n\tp->x = 1;\n\ty = p->y;\n"))
        self.assertTrue(self.pair("\tcount = 1;\n\tp->next = 0;\n"))
        self.assertTrue(self.pair("\tpt.x = 1.0f;\n\tp->y = 2;\n", "void F( Thing *p ) {\n\tNiPoint3 pt;\n"))
        # the same member through two pointers may be one location
        self.assertFalse(self.pair("\tp->x = 1;\n\tthis->x = 2;\n"))
        # a subscript or a deref can be anything; a path's subobjects belong to its member
        self.assertFalse(self.pair("\tp->items[a] = 1;\n\tp->count = 2;\n"))
        self.assertFalse(self.pair("\t*p = 1;\n\tcount = 2;\n", "void F( int *p ) {\n"))
        self.assertFalse(self.pair("\tp->box.min = 1;\n\tp->box = other;\n"))
        self.assertTrue(self.pair("\tp->box.min = 1;\n\tp->box.max = 2;\n"))
        self.assertTrue(self.pair("\ttop.left += a;\n\ttop.top += a;\n", "void F( int a ) {\n\tTGRect top;\n"))
        self.assertFalse(self.pair("\ttop.left += a;\n\tUse( &top );\n", "void F( int a ) {\n\tTGRect top;\n"))
        # the pointer read by a hop is a member load of its own
        self.assertFalse(self.pair("\tp->next->x = 1;\n\tp->next = 0;\n"))
        # a call and a local-only statement may
        self.assertTrue(self.pair("\tint x;\n\tF1();\n\tx = a;\n"))

    def test_two_memory_reads(self):
        self.assertTrue(self.pair("\tint x;\n\tint y;\n\tx = p->a;\n\ty = p->b;\n"))

    def test_address_taken_local_is_memory(self):
        self.assertFalse(self.pair("\tint x;\n\tGet( &x );\n\tF1();\n\tx = 1;\n"))

    def test_declaration_and_use(self):
        self.assertFalse(self.pair("\tint x = a;\n\tint y = x;\n"))

    def test_jumps_never_move(self):
        self.assertFalse(self.pair("\tint x;\n\tx = 1;\n\treturn;\n"))

    def test_class_object_declaration_is_a_call(self):
        self.assertFalse(self.pair("\tF1();\n\tNiPoint3 pt;\n"))

    def test_member_implicit_this(self):
        # an unqualified non-local name may be a member: memory
        self.assertFalse(self.pair("\tcount = 1;\n\tF1();\n"))


class Rewrites(unittest.TestCase):
    def test_early_exit_both_ways(self):
        f = fn("\tif ( p != NULL ) {\n\t\tp->Run();\n\t}\n")
        out = texts(f, permute.rw_early_exit)
        self.assertIn("void F( int a, Thing *p ) {\n\tif ( p == NULL ) {\n\t\treturn;\n\t}\n\tp->Run();\n}", out)
        g = permute.Function(out[0])
        back = texts(g, permute.rw_early_exit)
        self.assertIn("void F( int a, Thing *p ) {\n\tif ( p != NULL ) {\n\t\tp->Run();\n\t}\n}", back)

    def test_early_exit_needs_void(self):
        f = permute.Function("int F( Thing *p ) {\n\tif ( p ) {\n\t\tp->Run();\n\t}\n\treturn 0;\n}")
        self.assertEqual(texts(f, permute.rw_early_exit), [])

    def test_continue_in_loop(self):
        f = permute.Function("int F( Thing *p ) {\n\tfor ( ; p; p = p->next ) {\n\t\tif ( p->live ) {\n"
                             "\t\t\tp->Run();\n\t\t}\n\t}\n\treturn 0;\n}")
        out = texts(f, permute.rw_early_exit)
        self.assertTrue(any("if ( !p->live ) {\n\t\t\tcontinue;\n\t\t}\n\t\tp->Run();" in t for t in out))

    def test_negations(self):
        f = permute.Function("void F( int a, int b, Thing *p ) {\n\tif ( a < b ) {\n\t}\n\tif ( !p ) {\n\t}\n"
                             "\tif ( a && b ) {\n\t}\n}")
        conds = [s.cond for s in f.body.kids]
        self.assertEqual(permute.negations(f, *conds[0]), ["a >= b", "!( a < b )"])
        self.assertEqual(permute.negations(f, *conds[1]), ["p"])
        self.assertEqual(permute.negations(f, *conds[2]), ["!( a && b )"])

    def test_swap_keeps_comments_with_their_statement(self):
        f = fn("\tint x;\n\tint y;\n\t// the first\n\tx = a;\n\ty = 2;\n")
        out = [t for lbl, t in permute.rw_swap(f) if "x = a" in lbl and "y = 2" in lbl]
        self.assertIn("\ty = 2;\n\t// the first\n\tx = a;\n", out[0])

    def test_decl_moves(self):
        f = fn("\tint x;\n\tF1();\n\tx = a;\n\tG( x );\n")
        out = dict(permute.rw_decl_move(f))
        lbl = [k for k in out if "first use" in k][0]
        self.assertIn("\tF1();\n\tint x;\n\tx = a;\n", out[lbl])

    def test_decl_into_loop_only_when_first_use_assigns(self):
        good = fn("\tint x;\n\tfor ( a = 0; a < 4; a++ ) {\n\t\tx = a * 2;\n\t\tG( x );\n\t}\n")
        self.assertTrue(any("nested" in k for k in labels(good, permute.rw_decl_move)))
        bad = fn("\tint x;\n\tx = 0;\n\tfor ( a = 0; a < 4; a++ ) {\n\t\tx += a;\n\t}\n")
        self.assertFalse(any("nested" in k for k in labels(bad, permute.rw_decl_move)))

    def test_split_and_join(self):
        f = fn("\tint x = a + 1;\n\tG( x );\n")
        out = texts(f, permute.rw_decl_split)
        self.assertIn("\tint x;\n\tx = a + 1;\n", out[0])
        g = permute.Function(out[0])
        self.assertIn("\tint x = a + 1;\n", texts(g, permute.rw_decl_join)[0])
        # a class object isn't split: its constructor would become an assignment
        self.assertEqual(texts(fn("\tNiPoint3 v = Get();\n"), permute.rw_decl_split), [])

    def test_for_while(self):
        f = fn("\tint i;\n\tfor ( i = 0; i < a; i++ ) {\n\t\tG( i );\n\t}\n")
        w = texts(f, permute.rw_for_while)[0]
        self.assertIn("\ti = 0;\n\twhile ( i < a ) {\n\t\tG( i );\n\t\ti++;\n\t}", w)
        back = texts(permute.Function(w), permute.rw_for_while)
        self.assertIn("\tfor ( i = 0; i < a; i++ ) {\n\t\tG( i );\n\t}", back[0])
        # a continue would skip the step
        self.assertEqual(texts(fn("\tint i;\n\tfor ( i = 0; i < a; i++ ) {\n\t\tif ( i ) continue;\n\t}\n"),
                               permute.rw_for_while), [])

    def test_comparison_and_null(self):
        f = fn("\tif ( a < 4 && p != NULL ) {\n\t\tG();\n\t}\n")
        self.assertTrue(any("4 > a" in t for t in texts(f, permute.rw_cmp_swap)))
        self.assertTrue(any("a < 4 && p )" in t for t in texts(f, permute.rw_null_test)))
        g = fn("\tif ( !p ) {\n\t\tG();\n\t}\n")
        self.assertTrue(any("p == NULL" in t for t in texts(g, permute.rw_null_test)))
        # not for a non-pointer
        self.assertEqual(texts(fn("\tif ( a ) {\n\t\tG();\n\t}\n"), permute.rw_null_test), [])

    def test_compound(self):
        f = fn("\tint x;\n\tx = x + a * 2;\n\tx = x - a + 1;\n\tx -= a + 1;\n")
        out = labels(f, permute.rw_compound)
        self.assertTrue(any("x += a * 2" in o for o in out))
        self.assertFalse(any("x -= a + 1`" in o and "x = x - a + 1" in o for o in out))
        self.assertTrue(any("x = x - ( a + 1 )" in o for o in out))

    def test_incdec_and_commute(self):
        f = fn("\tint x;\n\ta++;\n\tx = a * 3;\n")
        self.assertTrue(any("++a;" in t for t in texts(f, permute.rw_incdec)))
        self.assertTrue(any("x = 3 * a;" in t for t in texts(f, permute.rw_commute)))

    def test_if_merge_and_split(self):
        f = fn("\tif ( a ) {\n\t\tif ( p->live ) {\n\t\t\tG();\n\t\t}\n\t}\n")
        out = texts(f, permute.rw_if_merge)
        self.assertTrue(any("if ( a && p->live ) {\n\t\tG();\n\t}" in t for t in out))
        g = permute.Function([t for t in out if "&&" in t][0])
        self.assertTrue(any("if ( a ) {\n\t\tif ( p->live ) {" in t for t in texts(g, permute.rw_if_merge)))

    def test_else_return(self):
        f = fn("\tif ( a ) {\n\t\tG();\n\t\treturn;\n\t} else {\n\t\tH();\n\t}\n")
        out = texts(f, permute.rw_else_return)
        self.assertTrue(any("\t\treturn;\n\t}\n\tH();\n" in t for t in out))

    def test_ternary_both_ways(self):
        f = fn("\tint x;\n\tx = a > 0 ? a : -a;\n\tG( x );\n")
        out = texts(f, permute.rw_ternary)
        self.assertIn("\tif ( a > 0 ) {\n\t\tx = a;\n\t} else {\n\t\tx = -a;\n\t}\n", out[0])
        back = texts(permute.Function(out[0]), permute.rw_ternary)
        self.assertIn("\tx = a > 0 ? a : -a;\n", back[0])
        r = permute.Function("int F( int a ) {\n\tif ( a ) {\n\t\treturn 1;\n\t} else {\n\t\treturn 2;\n\t}\n}")
        self.assertIn("\treturn a ? 1 : 2;\n", texts(r, permute.rw_ternary)[0])
        # an assignment inside an arm isn't a ternary's
        self.assertEqual(texts(fn("\tint x;\n\tx = a ? ( a = 1 ) : 2;\n"), permute.rw_ternary)[1:], [])

    def test_zero_test(self):
        f = fn("\tif ( a == 0 ) {\n\t\tG();\n\t}\n")
        self.assertTrue(any("if ( !a )" in t for t in texts(f, permute.rw_null_test)))

    def test_class_object_into_loop(self):
        f = permute.Function("void F( int n ) {\n\tNiPoint3 point;\n\tint i;\n\tfor ( i = 0; i < n; i++ ) {\n"
                             "\t\tpoint.x = Get();\n\t\tUse( point );\n\t}\n}")
        out = [t for lbl, t in permute.rw_decl_move(f) if "nested" in lbl]
        self.assertIn("\tfor ( i = 0; i < n; i++ ) {\n\t\tNiPoint3 point;\n\t\tpoint.x = Get();", out[0])

    def test_for_init(self):
        f = fn("\tG();\n\tfor ( int i = 0; i < a; i++ ) {\n\t\tH( i );\n\t}\n")
        out = texts(f, permute.rw_for_init)
        self.assertIn("\tG();\n\tint i;\n\tfor ( i = 0; i < a; i++ ) {", out[0])
        back = texts(permute.Function(out[0]), permute.rw_for_init)
        self.assertIn("\tG();\n\tfor ( int i = 0; i < a; i++ ) {", back[0])
        # not when the variable is used outside the loop
        g = fn("\tint i;\n\tfor ( i = 0; i < a; i++ ) {\n\t}\n\tH( i );\n")
        self.assertEqual(texts(g, permute.rw_for_init), [])

    def test_rewrites_dedupe_and_differ(self):
        f = fn("\tint x;\n\tx = a + 1;\n\tG( x );\n")
        out = permute.rewrites(f)
        self.assertEqual(len({t for _, t in out}), len(out))
        self.assertTrue(all(t != f.text for _, t in out))

    def test_rewrites_tagged_kinds(self):
        f = fn("\tint x;\n\tx = a + 1;\n\tif ( p != NULL ) {\n\t\tG( x );\n\t}\n")
        tagged = permute.rewrites_tagged(f)
        self.assertEqual([(l, t) for _, l, t in tagged], permute.rewrites(f))
        kinds = {k for k, _, _ in tagged}
        self.assertIn("null-test", kinds)
        self.assertIn("early-exit", kinds)
        self.assertTrue(kinds <= {k for k, _ in permute.GENERATORS})


class Guide(unittest.TestCase):
    """permute_guide.py: the focus filters, habits and internal consistency."""

    SRC = ("void F( int a, Thing *p ) {\n\tint x = a;\n\tint y = Get( p );\n\tG( x, y );\n"
           "\tif ( p != NULL ) {\n\t\tH( p );\n\t}\n}")

    def setUp(self):
        import permute_guide
        self.G = permute_guide
        self.f = permute.Function(self.SRC)
        self.tagged = permute.rewrites_tagged(self.f)

    def one(self, kind, needle=""):
        return next((k, l, t) for k, l, t in self.tagged if k == kind and needle in l)

    def test_changed_lines_counts_both_places_of_a_move(self):
        _, _, new = self.one("swap")
        gone, wrote = self.G.changed_lines(self.SRC, new)
        self.assertIn("int x = a;", gone + wrote)
        self.assertIn("int y = Get( p );", gone + wrote)
        self.assertNotIn("H( p );", gone + wrote)

    def test_schedule_focus_admits_only_its_lines(self):
        focus = self.G.Focus("schedule", lines=["\tint y = Get( p );"])
        k, _, swap = self.one("swap")
        self.assertTrue(focus.admits(k, self.SRC, swap)[0])
        k, _, nt = self.one("null-test")
        self.assertFalse(focus.admits(k, self.SRC, nt)[0])
        # a chain's own lines join its focus
        ok, grow = focus.admits("swap", self.SRC, swap)
        self.assertTrue(grow)

    def test_operands_focus_takes_a_first_reference_change(self):
        self.assertEqual(self.G.first_refs("x = b + a; y = a;", {"a", "b"}), ["b", "a"])
        focus = self.G.Focus("operands", lines=["G( x, y );"], names={"x", "y"})
        k, _, swap = self.one("swap")
        self.assertTrue(focus.admits(k, self.SRC, swap)[0])      # x and y now first referenced the other way
        k, _, nt = self.one("null-test")
        self.assertFalse(focus.admits(k, self.SRC, nt)[0])

    def test_inline_focus_keeps_cost_and_call_order_kinds(self):
        focus = self.G.Focus("inline")
        self.assertTrue(focus.admits("early-exit", "a", "b")[0])
        self.assertFalse(focus.admits("cmp-swap", "if ( a < b )", "if ( b > a )")[0])
        self.assertTrue(focus.admits("swap", "F( a );\nG( b );", "G( b );\nF( a );")[0])
        self.assertFalse(focus.admits("swap", "x = 1;\ny = 2;", "y = 2;\nx = 1;")[0])

    def test_register_focus_takes_lines_naming_a_candidate(self):
        focus = self.G.Focus("register", names={"y"})
        k, _, swap = self.one("swap")
        self.assertTrue(focus.admits(k, self.SRC, swap)[0])
        k, _, nt = self.one("null-test")
        self.assertFalse(focus.admits(k, self.SRC, nt)[0])

    def test_habit_moves_and_delta(self):
        self.assertEqual(self.G.habit_moves("incdec", "3: `i++` -> `++i`"), [(self.G.H_PRE, 1)])
        self.assertEqual(self.G.habit_moves("null-test", "4: `p` -> `p != NULL`"), [(self.G.H_POINTER, -1)])
        self.assertEqual(self.G.habit_moves("cmp-swap", "swap comparison 2: `i >= 0`"), [(self.G.H_CONST_LEFT, 1)])
        priors = {self.G.H_PRE: (2, 98)}
        self.assertLess(self.G.habit_delta(priors, "incdec", "3: `i++` -> `++i`"), -3)
        self.assertGreater(self.G.habit_delta(priors, "incdec", "3: `++i` -> `i++`"), 3)
        self.assertEqual(self.G.habit_delta({}, "swap", "swap `a` / `b`"), 0.0)

    def test_consistency_rejects_the_lone_spelling(self):
        loops = ("void F( int n ) {\n"
                 "\tfor ( int i = n - 1; i >= 0; i-- ) {\n\t\tA( i );\n\t}\n"
                 "\tfor ( int j = n - 1; j >= 0; j-- ) {\n\t\tB( j );\n\t}\n"
                 "\tfor ( int k = n - 1; k >= 0; k-- ) {\n\t\tC( k );\n\t}\n}")
        f = permute.Function(loops)
        swaps = [t for k, l, t in permute.rewrites_tagged(f) if k == "cmp-swap"]
        self.assertEqual(len(swaps), 3)
        for t in swaps:
            self.assertIn("loop condition", self.G.consistency_break(loops, t))
        all_three = loops.replace("i >= 0", "0 <= i").replace("j >= 0", "0 <= j").replace("k >= 0", "0 <= k")
        self.assertIsNone(self.G.consistency_break(loops, all_three))
        # a family spelt two ways already constrains nothing
        mixed = loops.replace("j >= 0", "0 <= j")
        self.assertIsNone(self.G.consistency_break(mixed, mixed.replace("i >= 0", "0 <= i")))

    def test_census_families(self):
        c = self.G.style_census("void F( Thing *p, int x ) {\n\tif ( p == NULL ) {\n\t\treturn;\n\t}\n"
                                "\tx += 2;\n\tx++;\n\tif ( !p ) {\n\t\treturn;\n\t}\n}")
        self.assertEqual(sorted(c["pointer test"]), ["explicit", "implicit"])
        self.assertEqual(c["compound"], ["compound"])
        self.assertEqual(c["increment"], ["postfix"])


class Group(unittest.TestCase):
    """permute_group.py's pure parts."""

    def setUp(self):
        import permute_group
        self.P = permute_group

    def test_definitions_in_a_header(self):
        lines = ["class R {", "public:", "\tfloat GetTop() const { return top; }",
                 "\tvoid Set( float t );", "\tint Count() const", "\t{", "\t\treturn n;", "\t}", "};",
                 "inline void R::Set( float t ) {", "\ttop = t;", "}"]
        self.assertEqual(self.P.definitions(lines), [("GetTop", 3, 3), ("Count", 5, 8), ("R::Set", 10, 12)])

    def test_calls_and_counts(self):
        self.assertTrue(self.P.calls("x = r.GetTop() + 1;", "TGRect::GetTop"))
        self.assertFalse(self.P.calls("x = r.GetTopmost();", "GetTop"))
        base = {1: 90.0, 2: 100.0}
        self.assertEqual(self.P.counts(base, {1: 95.0, 2: 100.0}), (True, 5.0, [1]))
        self.assertFalse(self.P.counts(base, {1: 99.0, 2: 99.9})[0])


class Witness(unittest.TestCase):
    def test_sibling_verdict(self):
        import permute_witness as W
        self.assertEqual(W.sibling_verdict(["a"], ["b"], ["b"]), "agrees")
        self.assertEqual(W.sibling_verdict(["a"], ["b"], ["a"]), "refuted")
        self.assertEqual(W.sibling_verdict(["a"], ["b"], ["c"]), "differs")
        self.assertEqual(W.cut(["push A", "ret", "int3"]), ["push A", "ret"])


if __name__ == "__main__":
    unittest.main()
