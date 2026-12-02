"""Tests of rules.bare_annotation: an annotation stack with no definition under it (a template instance retail kept
from the unit, as a `_$E`) is not given the next definition's text, so a MATCH-PENDING note further down stays with
its own function.

    python -m unittest discover -s tools/tests
"""

import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import decomp  # noqa: E402
import rules  # noqa: E402

TEXT = ("// The <list> instances retail kept from this unit.\n"
        "// FUNCTION: STBC 0x00401000 ??1?$list@H@std@@QAE@XZ\n"
        "// FUNCTION: STBC 0x00401010 ?erase@?$list@H@std@@QAEXXZ\n"
        "\n"
        "// DATA: STBC 0x00801000\n"
        "bool flag = true;\n"
        "\n"
        "/*\n=====\nFoo::Foo\n=====\n*/\n"
        "// FUNCTION: STBC 0x00402000\n"
        "Foo::Foo( void ) {\n"
        "\t// MATCH-PENDING: R17, a carrier\n"
        "\tint *p = &a;\n"
        "\t*p = 1;\n"
        "}\n")


class Bare(unittest.TestCase):
    def test_bare_stack_keeps_no_note(self):
        with tempfile.TemporaryDirectory() as d:
            path = Path(d) / "probe.cpp"
            path.write_text(TEXT, encoding="latin-1")
            entries = {e.addr: e for e in decomp.scan_text("game/Probe", path, TEXT) if e.kind == "FUNCTION"}
            self.assertTrue(rules.bare_annotation(entries[0x401000]))
            self.assertTrue(rules.bare_annotation(entries[0x401010]))
            self.assertFalse(rules.bare_annotation(entries[0x402000]))


if __name__ == "__main__":
    unittest.main()
