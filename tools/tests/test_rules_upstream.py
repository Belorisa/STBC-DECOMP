"""Tests of the upstream exemption of rules.check_function: a finding is skipped on a line that stands unchanged
in the unit's mirrored pristine file, at the place the two files pair it, and nowhere else.

    python -m unittest discover -s tools/tests
"""

import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import decomp  # noqa: E402
import rules  # noqa: E402

UPSTREAM = """int first( int a )
{
\ta = a;
\treturn a;
}

int second( int a )
{
\treturn a;
}
"""


def findings(ours):
    """The [match] findings of every annotated function of `ours`, a file whose pristine upstream is UPSTREAM."""
    with tempfile.TemporaryDirectory() as d:
        root = Path(d)
        path = root / "src" / "lib" / "probe.c"
        up = root / "upstream" / "lib" / "probe.c"
        path.parent.mkdir(parents=True)
        up.parent.mkdir(parents=True)
        path.write_text(ours, encoding="latin-1")
        up.write_text(UPSTREAM, encoding="latin-1")
        mod = {"path": "src/lib", "upstream": "upstream/lib", "upstream_exempt": ["R2", "R4", "R17"]}
        saved = decomp.ROOT, rules.active_lines
        decomp.ROOT, rules.active_lines = root, lambda e: None
        for cache in (rules._upstream_cache, rules._aligned_cache, rules._file_lines_cache, rules._macro_cache):
            cache.clear()
        try:
            out = []
            for e in decomp.scan_text("lib/probe", path, ours):
                if e.kind == "FUNCTION":
                    out += rules.check_function(e, mod, {})
        finally:
            decomp.ROOT, rules.active_lines = saved
    return ["%s %s" % (f["rule"], f["text"]) for f in out if f["tier"] == "match"]


class UpstreamExemption(unittest.TestCase):
    def test_surviving_line_is_exempt(self):
        ours = UPSTREAM.replace("int first", "// FUNCTION: STBC 0x00402000\nint first")
        self.assertEqual(findings(ours), [])

    def test_equal_line_elsewhere_is_not(self):
        # second() gains the self-assignment first() has upstream: equal text, but not surviving source
        ours = UPSTREAM.replace("int second", "// FUNCTION: STBC 0x00402000\nint second").replace(
            "{\n\treturn a;\n}\n", "{\n\ta = a;\n\treturn a;\n}\n")
        got = findings(ours)
        self.assertTrue(any("self-assignment" in g for g in got), got)


if __name__ == "__main__":
    unittest.main()
