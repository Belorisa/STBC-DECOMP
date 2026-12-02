"""Smoke tests of swonpair.py: a small export of the same shape, and the real export when this machine has it.

    python -m pytest tools/tests/test_swonpair.py -q
"""

import contextlib
import io
import os
import shutil
import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import swonpair  # noqa: E402

# entry, size, name, called entries, strings joined by " || "
SAMPLE = (
    "00d343c0\t176\tFUN_00d343c0\t\tTGTimerManager::TGTimerManager || c:\\tesla\\current\\code\\common\\TGTimerManager.cpp\n"
    "00d34ae2\t800\tFUN_00d34ae2\t00d343c0\tTGTimerManager::ProcessTimers || m_pTimerQueue != NULL || "
    "c:\\tesla\\current\\code\\common\\TGTimerManager.cpp\n"
    "00d40000\t12\tFUN_00d40000\t\t\n"
)


def run(argv):
    out, err = io.StringIO(), io.StringIO()
    with contextlib.redirect_stdout(out), contextlib.redirect_stderr(err):
        rc = swonpair.main(argv)
    return rc, out.getvalue(), err.getvalue()


class SwonPair(unittest.TestCase):
    def setUp(self):
        self.tmp = Path(tempfile.mkdtemp(prefix="swonpair_"))
        self.tsv = self.tmp / "funcs.tsv"
        self.tsv.write_text(SAMPLE, encoding="utf-8")

    def tearDown(self):
        shutil.rmtree(self.tmp, ignore_errors=True)

    def test_load(self):
        funcs = swonpair.load_swon(str(self.tsv))
        self.assertEqual(len(funcs), 2)   # a function without strings is skipped
        self.assertEqual(funcs[1]["names"], [("TGTimerManager", "ProcessTimers")])
        self.assertEqual(funcs[1]["files"], ["TGTimerManager.cpp"])
        self.assertEqual(funcs[1]["members"], ["m_pTimerQueue"])

    def test_file_and_members(self):
        rc, out, _ = run(["file", "TGTimerManager.cpp", "--tsv", str(self.tsv)])
        self.assertFalse(rc)
        self.assertIn("0xD34AE2", out)
        rc, out, _ = run(["members", "TGTimerManager", "--tsv", str(self.tsv)])
        self.assertIn("m_pTimerQueue", out)

    def test_missing_export(self):
        rc, out, err = run(["classes", "--tsv", str(self.tmp / "absent.tsv")])
        self.assertEqual(rc, 2)
        self.assertIn("swon_funcs", err)

    def test_real_export(self):
        path = swonpair.tsv_path()
        if not path or not os.path.isfile(path):
            self.skipTest("SWON's export (local path \"swon_funcs\") is not on this machine")
        rc, out, _ = run(["file", "TGTimerManager.cpp"])
        self.assertFalse(rc)
        self.assertTrue(out.strip())


if __name__ == "__main__":
    unittest.main()
