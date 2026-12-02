"""Tests of decomp.claim_warnings: config/symbols.txt lines an identity claim can't stand on (no evidence, superseded
by an annotation, an address annotated under another name), with the toolchain's two aliases allowed.

    python -m unittest tools.tests.test_claim_warnings
"""

import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import decomp  # noqa: E402

SYMBOLS = ("# decorated-name address   # evidence\n"
           "_lseek 0x00868150   # OLDNAMES alias of the annotated __lseek\n"
           "??_EFoo@@UAEPAXI@Z 0x00401000   # weak external falling back on ??_G\n"
           "_bare 0x00402000\n"
           "?Bar@@YAXXZ 0x00403000   # claimed, since annotated\n"
           "?Baz@@YAXXZ 0x00404000   # a wrong identity\n")

ROWS = [{"addr": "0x868150", "symbol": "__lseek"},
        {"addr": "0x401000", "symbol": "??_GFoo@@UAEPAXI@Z"},
        {"addr": "0x403000", "symbol": "?Bar@@YAXXZ"},
        {"addr": "0x404000", "symbol": "?Other@@YAXXZ"}]


class ClaimWarnings(unittest.TestCase):
    def test_aliases(self):
        self.assertTrue(decomp.claim_alias("_lseek", "__lseek"))
        self.assertTrue(decomp.claim_alias("??_EFoo@@UAEPAXI@Z", "??_GFoo@@UAEPAXI@Z"))
        self.assertFalse(decomp.claim_alias("?Baz@@YAXXZ", "?Other@@YAXXZ"))

    def test_warnings(self):
        with tempfile.TemporaryDirectory() as d:
            (Path(d) / "symbols.txt").write_text(SYMBOLS, encoding="utf-8")
            saved = decomp.CONFIG
            decomp.CONFIG = Path(d)
            try:
                got = decomp.claim_warnings(ROWS)
            finally:
                decomp.CONFIG = saved
        text = "\n".join(got)
        self.assertIn("_bare 0x402000 has no evidence comment", text)
        self.assertIn("?Bar@@YAXXZ is now annotated", text)
        self.assertIn("?Baz@@YAXXZ claims 0x404000, annotated as ?Other@@YAXXZ", text)
        self.assertNotIn("_lseek", text)
        self.assertNotIn("??_EFoo", text)
        self.assertEqual(len(got), 3)


if __name__ == "__main__":
    unittest.main()
