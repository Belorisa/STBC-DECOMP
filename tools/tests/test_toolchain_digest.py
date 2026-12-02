"""Tests of the toolchain digest the gate checks (decomp.toolchain_digest, toolchain_problem).

    python -m unittest discover -s tools/tests
"""

import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import decomp  # noqa: E402


class Digest(unittest.TestCase):
    def tree(self, d):
        root = Path(d)
        (root / "VC98" / "Include").mkdir(parents=True)
        (root / "VC98" / "Include" / "stdio.h").write_bytes(b"int printf(const char *, ...);\n")
        (root / "VC98" / "Bin").mkdir()
        (root / "VC98" / "Bin" / "c2.dll").write_bytes(b"MZ\x00\x01")
        return root

    def test_same_tree_same_digest(self):
        with tempfile.TemporaryDirectory() as d:
            root = self.tree(d)
            self.assertEqual(decomp.toolchain_digest(root), decomp.toolchain_digest(root))
            self.assertEqual(decomp.toolchain_digest(root)[1], 2)

    def test_a_changed_header_changes_it(self):
        with tempfile.TemporaryDirectory() as d:
            root = self.tree(d)
            before = decomp.toolchain_digest(root)
            (root / "VC98" / "Include" / "stdio.h").write_bytes(b"int printf(const char *, ...); \n")
            self.assertNotEqual(decomp.toolchain_digest(root)[0], before[0])

    def test_an_added_or_renamed_file_changes_it(self):
        with tempfile.TemporaryDirectory() as d:
            root = self.tree(d)
            before = decomp.toolchain_digest(root)
            (root / "VC98" / "Include" / "extra.h").write_bytes(b"")
            added = decomp.toolchain_digest(root)
            self.assertNotEqual(added[0], before[0])
            (root / "VC98" / "Include" / "extra.h").rename(root / "VC98" / "Include" / "other.h")
            self.assertNotEqual(decomp.toolchain_digest(root)[0], added[0])

    def test_problem_names_a_mismatch_and_passes_the_recorded_one(self):
        with tempfile.TemporaryDirectory() as d:
            root = self.tree(d)
            digest, count = decomp.toolchain_digest(root)
            self.assertIsNone(decomp.toolchain_problem(root, {"sha1": digest, "files": count}))
            problem = decomp.toolchain_problem(root, {"sha1": "0" * 40, "files": count})
            self.assertIn("not the recorded toolchain", problem)

    def test_the_repository_records_this_toolchain(self):
        if not (decomp.ROOT / "tools" / "vc6").exists():
            self.skipTest("no toolchain in this checkout")
        self.assertIsNone(decomp.toolchain_problem())


if __name__ == "__main__":
    unittest.main()
