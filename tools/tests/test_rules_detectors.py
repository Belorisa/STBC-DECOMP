"""Tests of the [match] detectors of rules.check_function: each one fires on its pattern and stays silent on the
honest spelling beside it. A function counts as matched only when these find nothing, so a detector that silently
stops firing is a hole in the count.

    python -m unittest discover -s tools/tests
"""

import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import decomp  # noqa: E402
import rules  # noqa: E402

HEAD = "/*\n=====\nFoo::Bar\n\nA probe.\n=====\n*/\n// FUNCTION: STBC 0x00402000\n"


def findings(body, notes=""):
    """The [match] findings, as "<rule> <text>", of one function whose body lines are given."""
    text = HEAD + notes + "int Foo::Bar( int a, Foo *other ) {\n" + body + "}\n"
    with tempfile.TemporaryDirectory() as d:
        path = Path(d) / "probe.cpp"
        path.write_text(text, encoding="latin-1")
        entry = [e for e in decomp.scan_text("game/Probe", path, text) if e.kind == "FUNCTION"][0]
        saved = rules.active_lines
        rules.active_lines = lambda e: None    # no preprocessing: every line is checked
        try:
            out = rules.check_function(entry, {}, {})
        finally:
            rules.active_lines = saved
    return ["%s %s" % (f["rule"], f["text"]) for f in out if f["tier"] == "match"]


class Detectors(unittest.TestCase):
    def fires(self, body, rule, word, notes=""):
        got = findings(body, notes)
        self.assertTrue(any(g.startswith(rule) and word in g for g in got), "%s (%s) not reported: %r" % (
            rule, word, got))

    def silent(self, body, notes=""):
        self.assertEqual(findings(body, notes), [])

    def test_clean_function(self):
        self.silent("\tint b = a + 1;\n\treturn b;\n")

    def test_volatile(self):
        self.fires("\tvolatile int b = a;\n\treturn b;\n", "R17", "volatile")

    def test_empty_if(self):
        self.fires("\tif ( a ) { }\n\treturn a;\n", "R17", "empty if")
        self.fires("\tif ( a );\n\treturn a;\n", "R17", "empty if")
        self.fires("\tif ( a ) {\n\t\treturn 1;\n\t} else { }\n\treturn a;\n", "R17", "empty if")
        self.silent("\tif ( a ) {\n\t\treturn 1;\n\t}\n\treturn a;\n")

    def test_bare_semicolon(self):
        self.fires("\t;\n\treturn a;\n", "R17", "bare ';'")
        self.silent("\twhile ( other->Next( &a ) )\n\t\t;\n\treturn a;\n")

    def test_do_while_zero(self):
        self.fires("\tdo { a++; } while ( 0 );\n\treturn a;\n", "R17", "do { } while")

    def test_self_assignment(self):
        self.fires("\ta = a;\n\treturn a;\n", "R17", "self-assignment")
        self.silent("\tif ( a == a ) {\n\t\treturn 1;\n\t}\n\treturn a;\n")

    def test_self_assignment_under_a_bug_note(self):
        self.silent("\ta = a;\t// BUG: redundant: the value is stored over itself (retail's store at 0x402010)\n"
                    "\treturn a;\n")
        self.fires("\ta = a;\t// BUG:\n\treturn a;\n", "R17", "self-assignment")

    def test_plus_zero(self):
        self.fires("\treturn a + 0;\n", "R17", "'+ 0'")
        self.fires("\treturn a * 1;\n", "R17", "'+ 0'")
        self.silent("\treturn a + 10;\n")

    def test_unused_local(self):
        self.fires("\tint unused = 0;\n\treturn a;\n", "R17", "unused local unused")
        self.silent("\tint used = 0;\n\treturn a + used;\n")

    def test_offset_cast(self):
        self.fires("\treturn *(int *)( (char *)other + 0x20 );\n", "R4", "offset arithmetic")
        self.fires("\treturn *(int *)( (char *)this + 8 );\n", "R4", "offset arithmetic")
        self.silent("\treturn other->Bar( a, this );\n")

    def test_local_extern(self):
        self.fires("\textern int counter;\n\treturn counter + a;\n", "R2", "local extern")

    def test_inline_assembly(self):
        self.fires("\t__asm int 3\n\treturn a;\n", "R18", "inline assembly")

    def test_inline_assembly_under_its_note(self):
        self.silent("\t__asm int 3\n\treturn a;\n", notes="// ORIGINAL-ASM: the original's inline `__asm int 3`\n")

    def test_asm_note_of_a_later_function_does_not_excuse(self):
        # an in-class member's text runs on into the members annotated after it: their note is not this one's
        later = ("\t__asm int 3\n\treturn a;\n}\n\n// FUNCTION: STBC 0x00402100\n"
                 "// ORIGINAL-ASM: the next function's own\nint Foo::Baz( void ) {\n\t__asm int 3\n\treturn 0;\n")
        self.assertTrue(any(g.startswith("R18") for g in findings(later)))

    def test_reviewers_note(self):
        self.fires("\t// MATCH-PENDING: R17, a carrier local\n\tint b = a;\n\treturn b;\n", "R17", "marked MATCH-PENDING")

    def test_reviewers_note_without_a_rule_still_counts(self):
        self.fires("\t// MATCH-PENDING: a carrier local\n\tint b = a;\n\treturn b;\n", "R?", "without a rule")
        self.fires("\t// MATCH-PENDING: R33, no comment\n\tint b = a;\n\treturn b;\n", "R33", "not a [match] rule")

    def test_volatile_note_needs_its_evidence(self):
        self.fires("\tvolatile int b = a;\t// volatile:\n\treturn b;\n", "R17", "volatile")
        self.silent("\tvolatile int b = a;\t// volatile: the debug copy reloads it (AnimOnly 0x401000)\n\treturn b;\n")

    def test_multi_line_empty_if(self):
        self.fires("\tif ( a == 0 ) {\n\t}\n\treturn a;\n", "R17", "empty if")
        self.fires("\tif ( a ) {\n\t\treturn 1;\n\t} else {\n\t}\n\treturn a;\n", "R17", "empty if")
        self.fires("\tif ( a ) {\n\t\t// nothing to do\n\t}\n\treturn a;\n", "R17", "empty if")
        # an empty branch of a chain decides what the later branches see: real control flow
        self.silent("\tif ( a == 1 ) {\n\t\t// already there\n\t} else if ( a == 2 ) {\n\t\treturn 2;\n\t}\n\treturn a;\n")

    def test_lineage_note(self):
        note = "\t// LINEAGE: Gamebryo 1.1.2, NiBinaryLoadSave.h: the empty test above its assert\n"
        self.silent(note + "\tif ( a == 0 ) {\n\t}\n\treturn a;\n")
        self.fires("\t// LINEAGE:\n\tif ( a == 0 ) {\n\t}\n\treturn a;\n", "R17", "empty if")
        self.silent("\treturn other->Get( a - 0 );\t// LINEAGE: Gamebryo 1.2.2, NiFoo.cpp: `Get(i - 0)`\n")

    def test_minus_zero_and_friends(self):
        self.fires("\treturn other->Get( a - 0 );\n", "R17", "'- 0'")
        self.fires("\treturn a | 0;\n", "R17", "'- 0'")
        self.fires("\treturn a << 0;\n", "R17", "'- 0'")
        self.fires("\treturn a / 1;\n", "R17", "'- 0'")
        self.silent("\tfloat f = a - 0.5f;\n\treturn a - 0x10 + (int)f + ( a || 0 ) + a / 10;\n")
        self.silent("\ta |= 0x10;\n\ta -= 1;\n\treturn -a;\n")

    def test_void_use(self):
        self.fires("\t(void)other;\n\treturn a;\n", "R17", "'(void)'")
        self.silent("\t(void)other->Bar( a, this );\n\treturn a;\n")

    def test_if_on_a_constant(self):
        self.fires("\tif ( 0 ) {\n\t\treturn 1;\n\t}\n\treturn a;\n", "R17", "if on a constant")
        self.silent("\tif ( a == 0 ) {\n\t\treturn 1;\n\t}\n\treturn a;\n")

    def test_index_through_a_cast(self):
        self.fires("\treturn (int)( (float *)other )[5];\n", "R4", "constant index")
        self.silent("\tfloat *values = other->Values();\n\treturn (int)values[5];\n")

    def test_unused_local_forms(self):
        self.fires("\tfloat unused = (float)a;\n\treturn a;\n", "R17", "unused local unused")
        self.fires("\tchar unused[16];\n\treturn a;\n", "R17", "unused local unused")
        self.fires("\tint used = a, unused = 0;\n\treturn used;\n", "R17", "unused local unused")
        self.silent("\tint result = other->Bar( a, this );\n\treturn a;\n")      # the call is real code
        self.silent("\tchar path[16];\n\tstrcpy( path, \"file://x\" );\n\treturn a + path[0];\n")

    def test_comment_marker_inside_a_string(self):
        # "file://" once cut the line at its slashes, the brace with it, and the body ended early
        self.silent("\tchar path[16];\n\tif ( strncmp( other->name, \"file://\", 7 ) == 0 ) {\n\t\ta++;\n\t}\n"
                    "\tstrcpy( path, other->name );\n\treturn a + path[0];\n")


if __name__ == "__main__":
    unittest.main()
