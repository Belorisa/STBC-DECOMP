"""Tests of c2memo.py's pure part: the verdict of each threading check and the functions a scan lists, on the
memo trace of game/ModelHelpers read from real compiles (docs/c2-backend.md, "Threading memo and the path's length").

    python -m unittest discover -s tools/tests
"""

import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import c2memo  # noqa: E402

ENABLE, DISABLE, UNSHARE = "?EnableGlossMaps@@YAXPAVNiAVObject@@PBD1@Z", "?DisableGlossMaps@@YAXPAVNiAVObject@@@Z", \
    "?UnshareTriShapeData@@YAXPAVNiObject@@_N@Z"

# the other state (src root of 37 characters in the .i's file names): DisableGlossMaps' back edge and label tuples sit
# where EnableGlossMaps' did, and the three passes of the late flow loop each refuse the retarget
COINCIDENT = [
    ("check", ENABLE, 0x025A027C, 0x025A0150, 0x0255197C, 0x02551850),
    ("store", ENABLE, 0x025A027C, 0x025A0150, 0, 0),
    ("check", DISABLE, 0x025A027C, 0x025A0150, 0x025A027C, 0x025A0150),
    ("check", DISABLE, 0x025A027C, 0x025A0150, 0x025A027C, 0x025A0150),
    ("check", DISABLE, 0x025A027C, 0x025A0150, 0x025A027C, 0x025A0150),
    ("check", UNSHARE, 0x025C071C, 0x025C05F0, 0x025A027C, 0x025A0150),
    ("store", UNSHARE, 0x025C071C, 0x025C05F0, 0, 0),
]

# retail's state (36 characters): the same shape on another page
APART = [
    ("check", ENABLE, 0x025A027C, 0x025A0150, 0x0255197C, 0x02551850),
    ("store", ENABLE, 0x025A027C, 0x025A0150, 0, 0),
    ("check", DISABLE, 0x025345E4, 0x025344B8, 0x025A027C, 0x025A0150),
    ("store", DISABLE, 0x025345E4, 0x025344B8, 0, 0),
    ("check", UNSHARE, 0x0256CCC4, 0x0256CB98, 0x025345E4, 0x025344B8),
    ("store", UNSHARE, 0x0256CCC4, 0x0256CB98, 0, 0),
]


class Classify(unittest.TestCase):
    def test_coincident_pair_is_skipped_at_every_pass(self):
        rows = c2memo.classify(COINCIDENT)
        self.assertEqual([r["verdict"] for r in rows if r["function"] == DISABLE], ["SKIP"] * 3)
        self.assertEqual([r["first"] for r in rows if r["function"] == DISABLE], [True, False, False])

    def test_apart_is_a_retarget_with_the_same_shape(self):
        rows = c2memo.classify(APART)
        d = next(r for r in rows if r["function"] == DISABLE)
        self.assertEqual(d["verdict"], "retarget")
        self.assertTrue(d["same_shape"])            # 0x12C between branch and label, as in EnableGlossMaps
        self.assertEqual(d["memo_function"], ENABLE)

    def test_first_check_of_a_unit_has_no_shape(self):
        rows = c2memo.classify([("check", ENABLE, 0x100, 0x10, 0, 0)])
        self.assertFalse(rows[0]["same_shape"])

    def test_other_distance_is_not_same_shape(self):
        rows = c2memo.classify([("store", ENABLE, 0x200, 0x100, 0, 0), ("check", DISABLE, 0x400, 0x200, 0x200, 0x100)])
        self.assertFalse(rows[0]["same_shape"])


class Summary(unittest.TestCase):
    def test_skip_outranks_same_shape(self):
        self.assertEqual(c2memo.summary(c2memo.classify(COINCIDENT)), {DISABLE: "SKIP", UNSHARE: "same-shape"})

    def test_apart(self):
        self.assertEqual(c2memo.summary(c2memo.classify(APART)), {DISABLE: "same-shape", UNSHARE: "same-shape"})


if __name__ == "__main__":
    unittest.main()
