"""Tests of sourcelink.py's source stamp on a temporary git repository (nothing is linked).

    python -m pytest tools/tests/test_sourcelink_stamp.py -q
"""

import shutil
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import sourcelink  # noqa: E402


def git(root, *args):
    subprocess.run(["git", "-C", str(root), "-c", "user.name=test", "-c", "user.email=test@example.invalid",
                    "-c", "commit.gpgsign=false"] + list(args), check=True, capture_output=True)


class SourceStamp(unittest.TestCase):
    def setUp(self):
        self.root = Path(tempfile.mkdtemp(prefix="sourcelink_"))
        git(self.root, "init", "-q")
        for rel in ("src/game/A.cpp", "config/project.json", "tools/x.py", "docs/notes.md"):
            p = self.root / rel
            p.parent.mkdir(parents=True, exist_ok=True)
            p.write_text("one\n")
        git(self.root, "add", "-A")
        git(self.root, "commit", "-q", "-m", "base")
        self.rev = subprocess.run(["git", "-C", str(self.root), "rev-parse", "HEAD"], capture_output=True,
                                  text=True, check=True).stdout.strip()

    def tearDown(self):
        shutil.rmtree(self.root, ignore_errors=True)

    def test_clean(self):
        s = sourcelink.source_stamp(self.root)
        self.assertEqual(s["rev"], self.rev)
        self.assertEqual(s["dirty"], [])
        self.assertTrue(s["time"])
        self.assertEqual(sourcelink.stamp_line(s), "linked from %s (clean)" % self.rev[:10])
        self.assertEqual(sourcelink.unclean(s), [])

    def test_dirty(self):
        (self.root / "src/game/A.cpp").write_text("two\n")
        (self.root / "src/game/New.cpp").write_text("new\n")        # untracked
        (self.root / "tools/x.py").write_text("two\n")
        (self.root / "docs/notes.md").write_text("two\n")           # outside the stamped paths
        s = sourcelink.source_stamp(self.root)
        self.assertEqual(s["dirty"], ["src/game/A.cpp", "src/game/New.cpp", "tools/x.py"])
        line = sourcelink.stamp_line(s)
        self.assertTrue(line.startswith("linked from %s + 3 uncommitted file(s): " % self.rev[:10]), line)
        self.assertIn("src/game/A.cpp", line)
        self.assertEqual(sourcelink.unclean(s), ["src/game/A.cpp", "src/game/New.cpp"])

    def test_tools_only_is_not_unclean(self):
        (self.root / "tools/x.py").write_text("two\n")
        s = sourcelink.source_stamp(self.root)
        self.assertEqual(s["dirty"], ["tools/x.py"])
        self.assertEqual(sourcelink.unclean(s), [])

    def test_rename_lists_the_new_path(self):
        git(self.root, "mv", "config/project.json", "config/renamed.json")
        s = sourcelink.source_stamp(self.root)
        self.assertEqual(s["dirty"], ["config/renamed.json"])

    def test_no_build_and_write(self):
        s = sourcelink.source_stamp(self.root, built=False)
        self.assertIn("--no-build", sourcelink.stamp_line(s))
        sourcelink.write_stamp(s, self.root)
        import json
        self.assertEqual(json.loads((self.root / sourcelink.STAMP).read_text())["rev"], self.rev)


if __name__ == "__main__":
    unittest.main()
