"""Refresh the public export (worktree C:/Recomp/stbc-export, branch export/public) from a private commit.

What the export leaves out: Microsoft's runtime source (src/crt, src/cpprt, upstream/vc6-crt, upstream/vc6-cpprt).
In its place config/symbols.txt gets one identity line per runtime function (decorated name, address, unit), read
from the private build's report, plus the runtime data entries the previous export carried. config/baseline.json
keeps only addresses still annotated in the export's src/, and config/exceptions.md drops the runtime's rows. The
export's own files (LICENSE.md, NOTICE.md, requirements.txt) are kept from its last commit.

    python tools/export_public.py [--rev main] [--export C:/Recomp/stbc-export]

It stages the result in the export worktree and commits nothing: build, gate and scan there first, then commit
with the public identity (`git -c user.name=Belorisa -c user.email=Belorisa@users.noreply.github.com commit`).
"""
import argparse
import json
import os
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
LEFT_OUT = ("src/crt", "src/cpprt", "upstream/vc6-crt", "upstream/vc6-cpprt")
EXPORT_ONLY = ("LICENSE.md", "NOTICE.md", "requirements.txt")
RUNTIME_UNITS = ("crt/", "cpprt/")
HEADER = ("# MSVC6 runtime (LIBCMT, LIBCPMT): identities only. The runtime's source is Microsoft's and is not part of "
          "this\n# tree; each name was matched against retail from the VC6 CRT source (the unit named), which a VC6 "
          "install ships.\n")
MARK = "# VC6 runtime"


def git(cwd, *args, **kw):
    return subprocess.run(["git", *args], cwd=str(cwd), check=True, capture_output=True, text=True,
                          encoding="utf-8", errors="replace", **kw).stdout


def runtime_functions(report):
    funcs = json.load(open(report, encoding="utf-8"))["functions"]
    funcs = funcs.values() if isinstance(funcs, dict) else funcs
    out = {}
    for f in funcs:
        if f.get("unit", "").startswith(RUNTIME_UNITS) and f.get("symbol"):
            out[int(f["addr"], 16)] = (f["symbol"], f["unit"])
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--rev", default="main")
    ap.add_argument("--export", default="C:/Recomp/stbc-export")
    ap.add_argument("--report", default=str(ROOT / "build" / "report.json"),
                    help="the private build's report at --rev (decorated names of the runtime functions)")
    a = ap.parse_args()
    exp = Path(a.export)
    if git(exp, "status", "--porcelain", "--untracked-files=no").strip():
        sys.exit("the export worktree has uncommitted changes")
    rev = git(ROOT, "rev-parse", a.rev).strip()
    old_symbols = git(exp, "show", "HEAD:config/symbols.txt")
    old_runtime_data = [l for l in old_symbols.splitlines() if MARK in l and not l.startswith("#")]

    # The private tree at rev, minus the runtime; the export's own files kept.
    git(exp, "rm", "-rq", "--", ".")
    git(exp, "checkout", rev, "--", ".")
    git(exp, "rm", "-rqf", "--ignore-unmatch", "--", *LEFT_OUT)
    git(exp, "checkout", "HEAD", "--", *EXPORT_ONLY)

    # symbols.txt: the runtime's identities.
    funcs = runtime_functions(a.report)
    have = {int(l.split()[1], 16) for l in old_runtime_data if len(l.split()) > 1}
    lines = ["%s 0x%08x   %s, %s" % (sym, addr, MARK, unit) for addr, (sym, unit) in sorted(funcs.items())]
    lines += [l for l in old_runtime_data if int(l.split()[1], 16) not in funcs]  # data and anything kept
    sym_path = exp / "config" / "symbols.txt"
    text = sym_path.read_bytes().decode("utf-8")
    if not text.endswith("\n"):
        text += "\n"
    text += "\n" + HEADER + "\n".join(sorted(set(lines), key=lambda l: int(l.split()[1], 16))) + "\n"
    sym_path.write_bytes(text.encode("utf-8"))

    # exceptions.md: the runtime's rows go.
    exc_path = exp / "config" / "exceptions.md"
    rows = exc_path.read_bytes().decode("utf-8").split("\n")
    keep = [r for r in rows if not re.search(r"\(`src/(crt|cpprt)/", r)]
    exc_path.write_bytes("\n".join(keep).encode("utf-8"))

    # baseline.json: only addresses still annotated in the export's src/.
    annotated = set()
    for p in (exp / "src").rglob("*"):
        if p.suffix.lower() in (".c", ".cpp", ".h", ".hpp", ".inl"):
            for m in re.finditer(r"// (?:FUNCTION|DATA): STBC 0x([0-9a-fA-F]+)", p.read_text("latin-1")):
                annotated.add(int(m.group(1), 16))
    base_path = exp / "config" / "baseline.json"
    base = json.loads(base_path.read_bytes().decode("utf-8"))
    dropped = [k for k in base if k.startswith("0x") and int(k, 16) not in annotated]
    for k in dropped:
        del base[k]
    base_path.write_bytes((json.dumps(base, indent=1, sort_keys=False) + "\n").encode("utf-8"))

    # Personal paths: a scratch folder under the user's profile becomes build/swig/ in the SWIG scripts (where they
    # write) and <scratchpad>/ elsewhere; then nothing may name the user.
    user = os.environ.get("USERNAME") or Path.home().name
    scratch = re.compile(r"C:[/\\]Users[/\\]%s[/\\](?:[^\s'\"]*?[/\\])?scratchpad[/\\]" % re.escape(user), re.I)
    for name in git(exp, "grep", "-l", "-I", "-i", "--cached", "-e", user).split():
        p = exp / name
        data = p.read_bytes().decode("utf-8", errors="surrogateescape")
        repl = "build/swig/" if name.startswith("tools/swig/") else "<scratchpad>/"
        p.write_bytes(scratch.sub(repl, data).encode("utf-8", errors="surrogateescape"))
    git(exp, "add", "-A", "--", ".")
    left = subprocess.run(["git", "grep", "-n", "-I", "-i", "--cached", "-e", user], cwd=str(exp),
                          capture_output=True, text=True, errors="replace").stdout
    if left.strip():
        sys.exit("the user's name is still in the export:\n" + left[:2000])
    print("export staged from %s: %d runtime functions in symbols.txt (%d data kept), %d exceptions rows dropped, "
          "%d baseline rows dropped" % (rev[:10], len(funcs), len(lines) - len(funcs), len(rows) - len(keep),
                                         len(dropped)))


if __name__ == "__main__":
    main()
