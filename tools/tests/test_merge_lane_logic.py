"""Tests of merge_lane.py's acceptance logic: the symbols.txt conflict resolution, the judge paths a lane may not
change unread, the merge's subject and prune's own-checkout guard.

    python -m unittest discover -s tools/tests
"""

import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import merge_lane  # noqa: E402

BASE = "_a 0x00401000  # evidence a\n_b 0x00402000  # evidence b\n_c 0x00403000  # evidence c\n"


def resolved(conflict, stages=None):
    with tempfile.TemporaryDirectory() as d:
        path = Path(d) / "symbols.txt"
        path.write_text(conflict, encoding="utf-8")
        clashes = merge_lane.resolve_symbols(path, stages)
        return path.read_text(encoding="utf-8").splitlines(), clashes


class SymbolsConflict(unittest.TestCase):
    def test_union_of_two_additions(self):
        lines, clashes = resolved("_a 0x00401000\n<<<<<<< main\n_x 0x00409000\n=======\n_y 0x0040A000\n>>>>>>> lane\n")
        self.assertEqual(lines, ["_a 0x00401000", "_x 0x00409000", "_y 0x0040A000"])
        self.assertEqual(clashes, [])

    def test_two_addresses_for_one_new_name_clash(self):
        _, clashes = resolved("<<<<<<< main\n_x 0x00409000\n=======\n_x 0x0040A000\n>>>>>>> lane\n")
        self.assertEqual(len(clashes), 1)

    def test_claim_the_lane_removed_stays_removed(self):
        # main adds _x beside _b; the lane deleted _b there (its annotation defines it now)
        ours = BASE.replace("_b 0x00402000  # evidence b\n", "_b 0x00402000  # evidence b\n_x 0x00409000\n")
        theirs = BASE.replace("_b 0x00402000  # evidence b\n", "")
        conflict = ("_a 0x00401000  # evidence a\n<<<<<<< main\n_b 0x00402000  # evidence b\n_x 0x00409000\n"
                    "=======\n>>>>>>> lane\n_c 0x00403000  # evidence c\n")
        lines, clashes = resolved(conflict, (BASE, ours, theirs))
        self.assertEqual([l.split()[0] for l in lines], ["_a", "_x", "_c"])
        self.assertEqual(clashes, [])
        # without the stages the union brings the deleted claim back: what the stages are for
        self.assertIn("_b", [l.split()[0] for l in resolved(conflict)[0]])

    def test_claim_one_side_moved_follows_it(self):
        ours = BASE
        theirs = BASE.replace("_b 0x00402000  # evidence b", "_b 0x00402010  # corrected")
        conflict = ("_a 0x00401000  # evidence a\n<<<<<<< main\n_b 0x00402000  # evidence b\n=======\n"
                    "_b 0x00402010  # corrected\n>>>>>>> lane\n_c 0x00403000  # evidence c\n")
        lines, clashes = resolved(conflict, (BASE, ours, theirs))
        self.assertEqual(lines[1], "_b 0x00402010  # corrected")
        self.assertEqual((len(lines), clashes), (3, []))

    def test_removed_on_one_side_and_moved_on_the_other_clashes(self):
        final, clashes = merge_lane.settle_claims({"_b": 0x402000}, {"_b": 0x402010}, {})
        self.assertEqual(len(clashes), 1)
        self.assertEqual(final["_b"], 0x402010)


class Subject(unittest.TestCase):
    def test_merge_subject(self):
        merge_lane.require_subject("merge: lane/x (3 matched)\n\nbody")
        for bad in ("match: lane/x", "merge:", "", "lane/x merged"):
            with self.assertRaises(merge_lane.Stop):
                merge_lane.require_subject(bad)


def run(cwd, *args):
    subprocess.run(["git", *args], cwd=str(cwd), check=True, capture_output=True)


class Judges(unittest.TestCase):
    """require_judges in a scratch repository: main, and a lane branch that changes one path."""

    def lane(self, d, path):
        root = Path(d)
        run(root, "init", "-q", "-b", "main")
        run(root, "config", "user.email", "t@example.invalid")
        run(root, "config", "user.name", "t")
        for rel in ("src/a.cpp", "tools/decomp.py", "config/baseline.json", "AGENTS.md", "docs/rulings.md",
                    "docs/rulings-cases.md"):
            (root / rel).parent.mkdir(parents=True, exist_ok=True)
            (root / rel).write_text("one\n")
        run(root, "add", "-A")
        run(root, "commit", "-q", "-m", "base")
        run(root, "checkout", "-q", "-b", "lane/x")
        (root / path).write_text("two\n")
        run(root, "commit", "-q", "-am", "lane")
        return root

    def test_source_only_lane_passes(self):
        with tempfile.TemporaryDirectory() as d:
            merge_lane.require_judges(self.lane(d, "src/a.cpp"), "main", False)

    def test_judge_paths_need_allow_tooling(self):
        for path in ("tools/decomp.py", "AGENTS.md", "docs/rulings.md", "docs/rulings-cases.md"):
            with tempfile.TemporaryDirectory() as d:
                root = self.lane(d, path)
                with self.assertRaises(merge_lane.Stop):
                    merge_lane.require_judges(root, "main", False)
                merge_lane.require_judges(root, "main", True)

    def test_baseline_is_never_a_lanes(self):
        with tempfile.TemporaryDirectory() as d:
            root = self.lane(d, "config/baseline.json")
            with self.assertRaises(merge_lane.Stop):
                merge_lane.require_judges(root, "main", True)


class Prune(unittest.TestCase):
    def test_refuses_another_checkouts_decomp(self):
        import decomp  # noqa: F401  (this checkout's, as the merge process has it loaded)
        with tempfile.TemporaryDirectory() as d:
            with self.assertRaises(merge_lane.Stop):
                merge_lane.prune(Path(d))


if __name__ == "__main__":
    unittest.main()
