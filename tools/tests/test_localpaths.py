"""Tests of localpaths.py: the config file's value, the STBC_PATH_<KEY> override, a missing key, the warning.

    python -m pytest tools/tests/test_localpaths.py -q
"""

import io
import json
import os
import shutil
import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import localpaths  # noqa: E402


class LocalPaths(unittest.TestCase):
    def setUp(self):
        self.tmp = Path(tempfile.mkdtemp(prefix="localpaths_"))
        self.config = self.tmp / "local_paths.json"
        self.config.write_text(json.dumps({"animonly": "D:/sdk/AnimOnly.exe", "empty": ""}))
        self.env = {k: os.environ.pop(k) for k in list(os.environ) if k.startswith(localpaths.ENV_PREFIX)}

    def tearDown(self):
        for k in [k for k in os.environ if k.startswith(localpaths.ENV_PREFIX)]:
            del os.environ[k]
        os.environ.update(self.env)
        localpaths._loaded.pop(self.config, None)
        shutil.rmtree(self.tmp, ignore_errors=True)

    def test_file_value(self):
        self.assertEqual(localpaths.get("animonly", config=self.config), "D:/sdk/AnimOnly.exe")

    def test_env_override(self):
        os.environ["STBC_PATH_ANIMONLY"] = "E:/other/AnimOnly.exe"
        self.assertEqual(localpaths.get("animonly", config=self.config), "E:/other/AnimOnly.exe")
        self.assertEqual(localpaths.env_name("gamebryo_sdk"), "STBC_PATH_GAMEBRYO_SDK")

    def test_missing_key(self):
        self.assertIsNone(localpaths.get("nothing", config=self.config))
        self.assertEqual(localpaths.get("nothing", "fallback", config=self.config), "fallback")
        self.assertEqual(localpaths.get("empty", "fallback", config=self.config), "fallback")
        with self.assertRaises(SystemExit) as e:
            localpaths.require("nothing", "a thing", config=self.config)
        self.assertIn("STBC_PATH_NOTHING", str(e.exception))

    def test_missing_file(self):
        self.assertIsNone(localpaths.get("animonly", config=self.tmp / "absent.json"))

    def test_warn_once_per_key(self):
        out = io.StringIO()
        localpaths._warned.discard("test_key")
        localpaths.warn_missing("test_key", "a test source", "X:/nowhere", out=out)
        localpaths.warn_missing("test_key", "a test source", "X:/nowhere", out=out)
        lines = out.getvalue().splitlines()
        self.assertEqual(len(lines), 1)
        self.assertIn("a test source", lines[0])
        self.assertIn("test_key", lines[0])
        self.assertIn("STBC_PATH_TEST_KEY", lines[0])

    def test_repository_config_is_flat(self):
        data = json.loads(localpaths.CONFIG.read_text(encoding="utf-8"))
        self.assertTrue(all(isinstance(k, str) and isinstance(v, str) for k, v in data.items()))


if __name__ == "__main__":
    unittest.main()
