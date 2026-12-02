"""Resolve the rebase conflicts a naming lane causes: one side renamed identifiers, the other changed code.

    python tools/rename_resolve.py [checkout]            resolve every unmerged file under src/ that qualifies
    python tools/rename_resolve.py --dry-run [checkout]  say what would be resolved, write nothing

A naming lane touches hundreds of lines without changing what any of them does, so a lane rebased over it (or it
over a matching lane) conflicts wherever both touched a line. Such a conflict has one right answer: the other
side's code, under the new names. For each unmerged file the three versions are read from the index (base, ours,
theirs). When one side is a rename of the base and nothing else (the same lines, each the same tokens, differing
only in identifiers), the file is rebuilt from the other side:

- a line the other side left as the base has it takes the renamed line;
- a line the other side changed or added keeps that side's text, with each identifier the rename changed
  everywhere in the file (one old name, one new name) renamed in it.

An identifier the rename changed in some places only (a class-scoped rename: `count` in one class, not in another
of the same file) is ambiguous on a line the other side wrote: the line is kept as written and listed, for a
reader to finish. A file where neither side is a pure rename is left unmerged and named.

The result is staged (`git add`); the rebase is continued by hand. It is a text merge: the build, `c2il changed`
and the gate still judge the result, as for any rebase.
"""

import argparse
import difflib
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
TOKEN = re.compile(r"[A-Za-z_][A-Za-z0-9_]*|\s+|.", re.S)
IDENT = re.compile(r"[A-Za-z_][A-Za-z0-9_]*\Z")


def tokens(line):
    return TOKEN.findall(line)


def rename_of(base, other):
    """How `other` renames `base`, or None when it is anything but a rename: both are lists of lines. Returns
    (pairs, sure, mixed): pairs the set of (old, new) identifier pairs seen, sure the {old: new} of the identifiers
    renamed at every one of their occurrences to one name, mixed the old names renamed at some occurrences only, or
    to more than one name."""
    if len(base) != len(other):
        return None
    seen = {}      # old -> set of what stands in its place (itself where it was left)
    pairs = set()
    for a, b in zip(base, other):
        if a == b:
            for t in tokens(a):
                if IDENT.match(t):
                    seen.setdefault(t, set()).add(t)
            continue
        ta, tb = tokens(a), tokens(b)
        if len(ta) != len(tb):
            return None
        for x, y in zip(ta, tb):
            if x == y:
                if IDENT.match(x):
                    seen.setdefault(x, set()).add(x)
            elif IDENT.match(x) and IDENT.match(y):
                seen.setdefault(x, set()).add(y)
                pairs.add((x, y))
            else:
                return None
    if not pairs:
        return None
    sure = {old: next(iter(new)) for old, new in seen.items() if len(new) == 1 and old not in new}
    mixed = {old for old, new in seen.items() if len(new) > 1}
    return pairs, sure, mixed


def apply_names(line, sure):
    return "".join(sure.get(t, t) for t in tokens(line))


def resolve(base, renamed, changed):
    """The merge of `renamed` (a pure rename of base) and `changed` (the other side), all lists of lines, or None
    when `renamed` isn't a rename of base. Returns (lines, doubts): doubts are (line number in the result, the
    ambiguous names on it) for lines the changed side wrote that hold a name renamed only in places."""
    how = rename_of(base, renamed)
    if how is None:
        return None
    _, sure, mixed = how
    out, doubts = [], []
    matcher = difflib.SequenceMatcher(None, base, changed, autojunk=False)
    for tag, i1, i2, j1, j2 in matcher.get_opcodes():
        if tag == "equal":
            out.extend(renamed[i1:i2])
            continue
        for line in changed[j1:j2]:   # replaced or inserted by the other side; a deleted stretch stays deleted
            names = sorted(t for t in set(tokens(line)) if t in mixed)
            out.append(apply_names(line, sure))
            if names:
                doubts.append((len(out), names))
    return out, doubts


def resolve_text(base, ours, theirs):
    """(text, doubts, which) for three versions of a file, or None. `which` names the side that was the rename.
    When both sides are pure renames of base, theirs is replayed over ours (ours' names stand where both renamed)."""
    b, o, t = (x.splitlines(keepends=True) for x in (base, ours, theirs))
    for renamed, changed, which in ((t, o, "theirs"), (o, t, "ours")):
        got = resolve(b, renamed, changed)
        if got is not None:
            return "".join(got[0]), got[1], which
    return None


def git(cwd, *args, check=True):
    r = subprocess.run(["git", *args], cwd=str(cwd), capture_output=True)
    if check and r.returncode != 0:
        raise SystemExit("git %s failed:\n%s" % (" ".join(args), r.stderr.decode("utf-8", "replace")))
    return r


def stage_text(cwd, stage, rel):
    r = git(cwd, "show", ":%d:%s" % (stage, rel), check=False)
    return None if r.returncode != 0 else r.stdout.decode("utf-8", "surrogateescape")


def unmerged(cwd):
    out = git(cwd, "diff", "--name-only", "--diff-filter=U").stdout.decode("utf-8", "replace")
    return [l.strip() for l in out.splitlines() if l.strip()]


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("checkout", nargs="?", default=".")
    ap.add_argument("--dry-run", action="store_true", help="write and stage nothing")
    args = ap.parse_args(argv)
    cwd = Path(args.checkout).resolve()
    paths = unmerged(cwd)
    if not paths:
        print("no unmerged paths in %s" % cwd)
        return 0
    left = 0
    for rel in paths:
        if not rel.startswith("src/"):
            print("LEFT     %s: not under src/ (cards, config and docs are resolved by their own rules)" % rel)
            left += 1
            continue
        base, ours, theirs = (stage_text(cwd, n, rel) for n in (1, 2, 3))
        if base is None or ours is None or theirs is None:
            print("LEFT     %s: added or deleted on one side" % rel)
            left += 1
            continue
        got = resolve_text(base, ours, theirs)
        if got is None:
            print("LEFT     %s: neither side is a rename and nothing else" % rel)
            left += 1
            continue
        text, doubts, which = got
        print("RESOLVED %s: %s is the rename; %d line(s) to read" % (rel, which, len(doubts)))
        for line, names in doubts:
            print("    %s:%d  renamed only in places: %s" % (rel, line, ", ".join(names)))
        if not args.dry_run:
            with open(cwd / rel, "w", encoding="utf-8", errors="surrogateescape", newline="") as f:
                f.write(text)
            git(cwd, "add", "--", rel)
    print("%d file(s) left unmerged" % left)
    return 1 if left else 0


if __name__ == "__main__":
    sys.exit(main())
