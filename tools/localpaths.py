"""Where this machine keeps the evidence that lives outside the repository: one lookup for every tool.

    import localpaths
    localpaths.get("animonly")                  # the path as a str, or None when no value is given
    localpaths.get("demo", "fallback.exe")      # ... or the default
    localpaths.require("swon_funcs", "SWON's function export")   # exits with a message naming the key when unset
    localpaths.warn_missing("game_scripts", "the game's scripts", path)   # one stderr line per key and run

A value comes from the environment variable STBC_PATH_<KEY> (the key upper-cased: STBC_PATH_ANIMONLY), else from
config/local_paths.json, a flat {key: path} object. The keys name what they point to (`animonly`, `demo`,
`gamebryo_sdk`); docs/toolchain.md ("localpaths") lists them and the tools that read each. A tool that reads an
optional source and finds nothing there says so with warn_missing, so a missing directory never reads as missing
evidence.
"""

import json
import os
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
CONFIG = ROOT / "config" / "local_paths.json"
ENV_PREFIX = "STBC_PATH_"

_loaded = {}
_warned = set()


def env_name(key):
    return ENV_PREFIX + key.upper()


def load(config=None):
    """{key: path} of the config file (empty when it is absent); read once per file and run."""
    path = Path(config or CONFIG)
    if path not in _loaded:
        try:
            data = json.loads(path.read_text(encoding="utf-8"))
        except FileNotFoundError:
            data = {}
        except ValueError as e:
            raise SystemExit("%s: not valid JSON (%s)" % (path, e))
        if not isinstance(data, dict):
            raise SystemExit("%s: expected a {key: path} object" % path)
        _loaded[path] = {k: v for k, v in data.items() if isinstance(v, str)}
    return _loaded[path]


def get(key, default=None, config=None):
    """The path for `key`: STBC_PATH_<KEY>, else the config file's value, else `default`."""
    env = os.environ.get(env_name(key))
    if env:
        return env
    value = load(config).get(key)
    return value if value else default


def require(key, what, config=None):
    """get(key), or exit naming the key and the variable when neither gives a value."""
    value = get(key, config=config)
    if not value:
        raise SystemExit("no path for %s: set \"%s\" in %s or the environment variable %s"
                         % (what, key, Path(config or CONFIG), env_name(key)))
    return value


def warn_missing(key, what, path=None, out=None):
    """Print, once per key and run, that `what` (looked for at `path`) is missing and its evidence is left out."""
    if key in _warned:
        return
    _warned.add(key)
    where = path if path is not None else get(key)
    print("warning: %s not found (%s; local path \"%s\" in config/local_paths.json or %s): its evidence is left out"
          % (what, where or "no path set", key, env_name(key)), file=out or sys.stderr)
