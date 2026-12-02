"""PreToolUse hook: a lane may not change the verifier or what it compares against.

Claude Code runs this before every Edit, Write, MultiEdit, NotebookEdit, Bash and PowerShell call
(.claude/settings.json), with the call as JSON on stdin. Inside a slot worktree (C:/Recomp/stbc-wt/<slot>/) it
refuses, with exit code 2 and the reason on stderr, a change to:

    config/baseline.json   the score baseline (only the orchestrator updates it, at merge)
    config/declaration_sensitive.txt   the functions whose lost match is accepted by itself (only the user adds one)
    config/toolchain.json  the toolchain's recorded hash
    tools/decomp.py        the compare, the byte gate and the rule checker's driver
    tools/coff.py, tools/pe.py, tools/walls.py   what the compare reads objects, the image and a diff's class with
    tools/vc6.py, tools/dataextent.py, tools/funcsource.py, tools/twins.py   the other modules the verifier imports
    tools/rules.py         the rule checker
    tools/merge_lane.py    the merge check
    tools/hooks/protect_verifier.py, .claude/settings.json, .claude/settings.local.json   this hook and its registration
    tools/vc6/             the compiler, its headers and libraries (in a slot, a junction to main's copy)
    orig/                  the retail binary
    build/gate/            the gate's fresh compile

and `decomp.py report --update-baseline`. A path whose component holds a short-name `~<digit>` (STBC-W~1) is read
conservatively: if what follows it, or follows the component after it, is a protected path, it is one.

When the session runs in a slot, it also refuses:
  - an Edit/Write/MultiEdit/NotebookEdit outside the slot's own root, except under the system temp directory
    (AppData/Local/Temp, which holds Claude's scratchpad, or /tmp): main's checkout, another slot, the user's
    .claude folder are all refused;
  - a shell write (a write verb's target, a redirection, a writing call's literal) naming an absolute path in main's
    checkout (C:/Recomp/stbc-decomp, any case or slash style, /c/Recomp/... too) or in another slot;
  - `git apply`, `git am`, `patch` outright (a lane has no need of them), and `git clean -x`/`-X` (it would delete
    the gate, the retail binary and the toolchain junction).

The main checkout is not covered: the orchestrator changes these there, and a lane never writes to it
(lane-worker.md). For Bash and PowerShell the check reads the command text, segment by segment (`&&`, `||`, `;`, `|`,
newlines, `$(...)`, `( ... )`), and follows the directory changes of `cd`, `pushd`, `Set-Location` and `git -C` to
resolve relative paths; a `cd` whose target can't be read statically (a variable, `~`) makes a bare name equal to a
protected file's name a hit. What it refuses: a redirection into a protected path; a command that writes files (cp,
mv, rm, sed -i, tee, dd, curl -o, git checkout/restore/rm/mv/reset, Set-Content, Copy-Item, ...) naming one, also
path-qualified (/usr/bin/cp, cp.exe) or behind a wrapper (env, command, sudo, busybox, nohup, time, xargs, `cmd /c`,
`bash -c`, `powershell -Command`, `&`), with PowerShell's `-Destination:path` colon form and `a,b` lists read too; a
copy into a directory under the source's name (`cp /tmp/decomp.py tools/`); `find ... -delete` or `-exec rm` with a
protected name; a call that writes a file given a protected path as its literal argument (Python's `open(..., "w")`,
`Path(...).write_text`, `shutil.copy`; .NET's `[IO.File]::WriteAllText`; node's `fs.writeFileSync`); and a script
(a `python -c`, `node -e` or `perl -e` one-liner, a heredoc, a PowerShell here-string) whose text names a protected
path (or a protected file's bare name) in a string literal and also writes files. A path with `..` in it is read as
the file it names.

Fail closed: when the hook itself fails, it refuses the call if the session runs in a slot (or, with input it can't
read, if the hook's own process runs in one), and lets it run elsewhere.

Not seen: a script file that builds the path at run time, a tool that writes without naming the file (`tar x`,
`git checkout .`), and a git command that brings commits in (cherry-pick, merge, pull, rebase: a lane rebases onto
main as a matter of course). merge_lane.py is the backstop for all of these: it stops on a lane whose diff against
main touches what judges it, and judges every other lane with main's own tools.
"""

import json
import os
import posixpath
import re
import sys
import tempfile

PROTECTED_FILES = ("config/baseline.json", "config/declaration_sensitive.txt", "config/toolchain.json",
                   "tools/decomp.py", "tools/coff.py", "tools/pe.py", "tools/walls.py", "tools/vc6.py",
                   "tools/dataextent.py", "tools/funcsource.py", "tools/twins.py", "tools/rules.py",
                   "tools/merge_lane.py", "tools/hooks/protect_verifier.py", ".claude/settings.json",
                   ".claude/settings.local.json")
PROTECTED_DIRS = ("orig/", "build/gate/", "tools/vc6/")
PROTECTED_NAMES = frozenset([f.rsplit("/", 1)[-1] for f in PROTECTED_FILES] +
                            [d.rstrip("/").rsplit("/", 1)[-1] for d in PROTECTED_DIRS])

SLOT = re.compile(r"(?:^|/)stbc-w(?:t|~\d+)/[^/]+/(.*)$", re.I)          # a path inside a slot: group 1 is relative
SLOT_ROOT = re.compile(r"^(.*?(?:^|/)stbc-w(?:t|~\d+)/[^/]+)(?:/|$)", re.I)
MAIN_CHECKOUT = re.compile(r"(?:^|/)stbc-d(?:ecomp|~\d+)(?:/|$)", re.I)
SHORT_NAME = re.compile(r"~\d")

# Verbs that write the files their arguments name.
WRITE_VERBS = frozenset("""
    cp mv rm rmdir tee touch truncate dd install ln chmod chown unlink shred rsync scp xcopy robocopy mkdir md rd
    mklink attrib icacls curl wget set-content add-content out-file clear-content remove-item copy-item move-item
    rename-item new-item set-itemproperty tee-object export-csv export-clixml invoke-webrequest iwr invoke-restmethod
    irm start-bitstransfer expand-archive compress-archive sc ac del erase copy move ren rename ri rni cpi mi ni
""".split())
COPY_VERBS = frozenset("cp copy copy-item cpi install xcopy robocopy rsync scp ln".split())   # the sources are read
GIT_WRITES = frozenset("checkout restore rm mv reset stash clean".split())
CD_VERBS = frozenset("cd chdir pushd sl set-location push-location".split())
PUSH_VERBS = frozenset("pushd push-location".split())
POP_VERBS = frozenset("popd pop-location".split())
SHELLS = frozenset("bash sh zsh dash powershell pwsh".split())
PREFIXES = frozenset("{ ! then do else elif if while until & time nohup builtin exec doas busybox call".split())
OPTION_WRAPPERS = frozenset("env command sudo nice stdbuf ionice".split())
WRAPPER_VALUE_OPTIONS = frozenset("-u -g -n -C -D -p -U -h -r -t -c".split())
XARGS_VALUE_OPTIONS = frozenset("-I -n -L -P -d -E -s -a".split())

SEGMENT = re.compile(r"&&|\|\||\$\(|[;|\n`()]|(?<![>&])&(?![&>])")
TOKEN = re.compile(r"""(?:"(?:\\.|[^"\\])*"|'[^']*'|[^\s"'])+""")
REDIRECT = re.compile(r"\d?>>?\|?\s*['\"]?([^\s'\"|;&<>]+)")
BOUND = re.compile(r"^-{0,2}[A-Za-z][\w-]+[:=](.+)$")                     # -Destination:x, --target=x, of=x
SED_INPLACE = re.compile(r"^(?:-[a-zA-Z]*i\S*|--in-place\S*)$")
PERL_INPLACE = re.compile(r"^-[a-z]*i\S*$")

_LIT = r"r?(['\"])([^'\"\n]*)\1"
# A call that writes the files named by the literals among its arguments.
WRITE_CALL_ARGS = re.compile(r"\b(?:WriteAll(?:Text|Bytes|Lines)|AppendAll(?:Text|Lines)|copyfile|copy2?|copytree|move|"
                             r"rename|replace|unlink|remove|rmtree|(?:writeFile|appendFile|copyFile|rename|unlink|rm)Sync|"
                             r"writeFile|appendFile)\s*\(([^()]*)", re.I)
WRITE_CALL_LITERAL = [
    re.compile(r"\bopen\s*\(\s*" + _LIT + r"\s*,\s*(?:mode\s*=\s*)?['\"][^'\"]*[wax+]", re.I),
    re.compile(_LIT + r"\s*\)\s*\.\s*(?:write_text|write_bytes|unlink|rename|replace|touch|open\s*\(\s*['\"][^'\"]*[wax+])",
               re.I),
]
LITERAL = re.compile(r"'([^'\n]*)'|\"([^\"\n]*)\"")
# A script that writes files at all: Python, node, perl, ruby, .NET.
SCRIPT_WRITES = re.compile(
    r"\.write(?:_text|_bytes|lines)?\s*\(|\bopen\s*\([^)]*,\s*(?:mode\s*=\s*)?['\"][^'\"]*[wax+]|"
    r"\bos\s*\.\s*(?:remove|unlink|rename|renames|replace|rmdir|removedirs|truncate|system|popen|spawn\w*|exec\w*|"
    r"link|symlink|utime|chmod)\b|\bshutil\s*\.\s*(?:copy\w*|move|rmtree)\b|"
    r"\.(?:unlink|rename|touch|rmdir|symlink_to|hardlink_to|chmod)\s*\(|"
    r"\bsubprocess\b|\bPopen\b|\bcheck_call\b|\bcheck_output\b|\bsystem\s*\(|"
    r"\b(?:writeFile|appendFile|copyFile|rename|unlink|rm|rmdir|truncate|cp|symlink|exec|execFile|spawn)(?:Sync)?\s*\(|"
    r"\bcreateWriteStream\b|\bopen\s*\(?\s*(?:my\s+)?[$\w]+\s*,\s*['\"]\s*\+?[>|]|\bunlink\b|\brename\b|\$\^I|"
    r"\bFile\s*\.\s*(?:write|delete|rename)|\bFileUtils\b|WriteAll|AppendAll", re.I)
# The literal run by a subprocess list (`['python', 'tools/decomp.py', ...]`) is a script run, not a file written.
RUN_ARGUMENT = re.compile(r"(?:['\"](?:python[\w.]*|py)(?:\.exe)?['\"]|sys\.executable)\s*,\s*$", re.I)
_INTERP = r"(?:^|[\s;&|(`])(?:[^\s;&|'\"]*[/\\])?(?:python[\d.]*w?|py|node|perl|ruby|php)(?:\.exe)?"
ONE_LINER = re.compile(_INTERP + r"(?:\s+-[^\s'\"]+)*?\s+-(?:c|[a-z]*e|E)\s+(\"(?:\\.|[^\"\\])*\"|'[^']*')", re.I)
HEREDOC = re.compile(r"<<-?\s*(['\"]?)(\w+)\1[^\n]*\n(.*?)(?:\n\s*\2[ \t]*(?:\n|$)|\Z)", re.S)
HERE_STRING = re.compile(r"@(['\"])\r?\n(.*?)\r?\n\1@", re.S)
UPDATE_BASELINE = re.compile(r"decomp\.py\b.*\breport\b.*--update-baseline")


def norm(path):
    return (path or "").replace("\\", "/")


def collapsed(path):
    """A path with its `.` and `..` parts resolved: `slot1/src/../tools/decomp.py` names tools/decomp.py."""
    p = norm(path)
    return posixpath.normpath(p) if p else p


def unquote(token):
    return (token or "").replace('"', "").replace("'", "")


def abs_form(path):
    """A path in one spelling: forward slashes, `/c/x` and `/mnt/c/x` as `c:/x`, no `//?/` prefix."""
    p = norm(path).strip()
    p = re.sub(r"^//[?.]/", "", p)
    m = re.match(r"^/(?:mnt/)?([a-zA-Z])(?=/|$)", p)
    if m:
        p = m.group(1) + ":" + (p[m.end():] or "/")
    return p


def is_absolute(path):
    return bool(re.match(r"^(?:[a-zA-Z]:/|/|~)", path))


def resolve(base, token):
    """The absolute path a token names from directory `base`, or None when it can't be told."""
    p = abs_form(token)
    if not p:
        return None
    if is_absolute(p):
        return collapsed(p)
    if base is None:
        return None
    return collapsed(base.rstrip("/") + "/" + p)


def real(path):
    """The path with junctions, symlinks and short names resolved by the file system, or None."""
    if not path or not re.match(r"^[a-zA-Z]:/", path):
        return None
    try:
        r = collapsed(abs_form(os.path.realpath(path)))
    except (OSError, ValueError):
        return None
    return r if r.lower() != path.lower() else None


def process_cwd():
    return os.getcwd()


def protected_rel(rel):
    rel = re.sub(r"^(?:\./)+", "", norm(rel)).lstrip("/")
    low = rel.lower()
    if low in PROTECTED_FILES:
        return rel
    for d in PROTECTED_DIRS:
        if low.startswith(d) or low == d.rstrip("/"):
            return rel
    return None


def protected_path(path):
    """The protected path a file path names inside a slot worktree, else None."""
    p = collapsed(path)
    m = SLOT.search(p)
    if m:
        hit = protected_rel(m.group(1))
        if hit:
            return hit
    parts = p.split("/")
    for i, part in enumerate(parts):
        if SHORT_NAME.search(part):
            for j in (i + 1, i + 2):
                if j < len(parts):
                    hit = protected_rel("/".join(parts[j:]))
                    if hit:
                        return hit
    return None


def slot_roots(cwd):
    """The slot worktree root(s) the session's directory lies in (as given and as the file system resolves it)."""
    roots = []
    p = collapsed(abs_form(cwd or ""))
    for c in (p, real(p)):
        m = SLOT_ROOT.match(c or "")
        if m and m.group(1).lower() not in roots:
            roots.append(m.group(1).lower())
    return roots


def inside(path, roots):
    low = path.lower()
    return any(low == r or low.startswith(r + "/") for r in roots)


def in_temp(path):
    low = path.lower()
    if MAIN_CHECKOUT.search(low) or SLOT_ROOT.match(low):
        return False
    if re.search(r"/appdata/local/temp(?:/|$)", low) or re.match(r"^(?:[a-z]:)?/tmp(?:/|$)", low):
        return True
    t = collapsed(abs_form(tempfile.gettempdir())).lower()
    return bool(t) and (low == t or low.startswith(t + "/"))


def outside_kind(path, roots):
    """What a path outside the slot names: main's checkout, another worktree, a short-name path; else None."""
    if inside(path, roots):
        return None
    low = path.lower()
    if MAIN_CHECKOUT.search(low):
        return "main's checkout"
    if SLOT_ROOT.match(low):
        return "another worktree"
    if SHORT_NAME.search(low) and "/recomp/" in low:
        return "a short-name path outside the worktree"
    return None


def foreign(path, roots):
    """Why a shell write to absolute `path` leaves the slot, else None. The resolved form wins over a short name."""
    if not roots:
        return None
    r = real(path)
    if r:
        why = outside_kind(r, roots)
        if why:
            return "%s (%s)" % (why, path)
    why = outside_kind(path, roots)
    if why and not (r and SHORT_NAME.search(path) and inside(r, roots)):
        return "%s (%s)" % (why, path)
    return None


def token_hit(token):
    """The protected path a command-line token names, absolute or relative to the slot."""
    t = collapsed(norm(token).strip("'\""))
    hit = protected_path(t)
    if hit:
        return hit
    low = t.lower()
    for p in PROTECTED_FILES:
        if low == p or low.endswith("/" + p):
            return p
    for d in PROTECTED_DIRS:
        if low.startswith(d) or ("/" + d) in low or low == d.rstrip("/"):
            return d
    return None


def judge_one(piece, base, roots, bare, outside=True):
    piece = piece.strip().lstrip("<>+@").strip()
    if not piece or piece in ("-", "--", "{}"):
        return None
    a = resolve(base, piece)
    if a:
        for c in (a, real(a)):
            hit = c and protected_path(c)
            if hit:
                return hit
        if outside:
            why = foreign(a, roots)
            if why:
                return why
    hit = token_hit(abs_form(piece))
    if hit:
        return hit
    if bare:
        name = collapsed(abs_form(piece))
        if "/" not in name and name.lower() in PROTECTED_NAMES:
            return name
    return None


def judge(token, base, roots, bare=False, outside=True):
    """What protected or foreign path a command-line token names, else None."""
    t = unquote(token).strip().strip("(){}[];")
    if not t:
        return None
    values = [t]
    m = BOUND.match(t)
    if m:
        values.append(m.group(1))
    elif t.startswith("-"):
        return None                                                 # a switch
    for v in values:
        for piece in v.split(","):
            why = judge_one(piece, base, roots, bare or base is None, outside)
            if why:
                return why
    return None


def verb_name(token):
    v = unquote(token).strip().lstrip("&").strip()
    v = norm(v).rsplit("/", 1)[-1].lower()
    return re.sub(r"\.(?:exe|com)$", "", v)


def strip_wrappers(tokens):
    """(index of the verb, whether xargs feeds it, the body of a `bash -c "..."` to read instead)."""
    i, n, xargs = 0, len(tokens), False
    while i < n:
        raw = unquote(tokens[i])
        t = verb_name(tokens[i])
        if re.match(r"^[A-Za-z_]\w*=", raw):                       # VAR=value
            i += 1
        elif t in PREFIXES or raw in ("{", "!", "&"):
            i += 1
        elif t in OPTION_WRAPPERS:
            i += 1
            while i < n and unquote(tokens[i]).startswith("-"):
                i += 2 if unquote(tokens[i]) in WRAPPER_VALUE_OPTIONS else 1
        elif t == "timeout":
            i += 1
            while i < n and unquote(tokens[i]).startswith("-"):
                i += 1
            i += 1
        elif t == "xargs":
            xargs = True
            i += 1
            while i < n and unquote(tokens[i]).startswith("-"):
                i += 2 if unquote(tokens[i]) in XARGS_VALUE_OPTIONS else 1
        elif t == "cmd":
            i += 1
            while i < n and re.match(r"^/\w$", unquote(tokens[i])):
                i += 1
        elif t in SHELLS:
            j = i + 1
            while j < n and unquote(tokens[j]).startswith("-"):
                if unquote(tokens[j]).lower() in ("-c", "-command", "-com", "-co"):
                    if j + 1 < n:
                        body = tokens[j + 1]
                        if len(body) >= 2 and body[0] == body[-1] and body[0] in "'\"":
                            body = body[1:-1]
                        return i, xargs, " ".join([body] + tokens[j + 2:])
                    break
                j += 1
            break
        else:
            break
    return i, xargs, None


def change_dir(args, base):
    """The directory a cd/pushd/Set-Location moves to, or None when it can't be read statically."""
    target = None
    k = 0
    while k < len(args):
        u = unquote(args[k])
        m = BOUND.match(u)
        if m and u.startswith("-"):
            target = m.group(1)
            break
        if u.startswith("-") and u != "-" or u.lower() == "/d":
            k += 1
            continue
        target = u
        break
    if target is None or target == "-" or target.startswith("~") or re.search(r"[$`%*?]", target):
        return None
    return resolve(base, target)


def slotish(base, roots):
    return bool(roots) or bool(base and SLOT_ROOT.match(base))


def git_hit(args, base, roots):
    gbase, i = base, 0
    while i < len(args):
        a = unquote(args[i])
        if a == "-C":
            gbase = resolve(gbase, unquote(args[i + 1])) if i + 1 < len(args) else gbase
            i += 2
        elif a == "-c":
            i += 2
        elif a.lower().startswith("--work-tree="):
            gbase = resolve(gbase, a.split("=", 1)[1])
            i += 1
        elif a.startswith("-"):
            i += 1
        else:
            break
    sub = unquote(args[i]).lower() if i < len(args) else ""
    rest = args[i + 1:]
    if sub in ("apply", "am") and slotish(gbase, roots):
        return ("`git %s`: a lane has no need of patches; git apply, git am and patch are refused outright in a "
                "lane worktree" % sub)
    if sub == "clean" and slotish(gbase, roots) and any(re.match(r"^-[a-zA-Z]*[xX]", unquote(a)) for a in rest):
        return "`git clean -x`: it deletes ignored files (build/gate/, orig/, the tools/vc6 junction)"
    if sub in GIT_WRITES:
        for tok in rest:
            why = judge(tok, gbase, roots)
            if why:
                return "`git %s` on %s" % (sub, why)
    return None


def copy_targets(args):
    """(sources, destinations) of a copy command's arguments."""
    dests, srcs, pos = [], [], []
    k = 0
    while k < len(args):
        u = unquote(args[k])
        low = u.lower()
        m = BOUND.match(u) if u.startswith("-") else None
        name = low.split(":", 1)[0].split("=", 1)[0] if m else low
        value = m.group(1) if m else (unquote(args[k + 1]) if k + 1 < len(args) else None)
        if name in ("-t", "--target-directory", "-destination"):
            if value is not None:
                dests.append(value)
            k += 1 if m else 2
            continue
        if name in ("-path", "-literalpath", "-pspath"):
            if value is not None:
                srcs.append(value)
            k += 1 if m else 2
            continue
        if not u.startswith("-") or u == "-":
            pos.append(u)
        k += 1
    if dests:
        srcs += pos
    elif srcs:
        dests = pos
    elif len(pos) >= 2:
        srcs, dests = pos[:1], pos[1:]
    else:
        dests = pos
    return srcs, dests


def verb_hit(verb, args, base, roots):
    """Why a command (its verb normalised, its arguments raw) writes a protected or foreign path, else None."""
    if verb == "git":
        return git_hit(args, base, roots)
    if verb == "patch":
        return slotish(base, roots) and ("`patch`: a lane has no need of patches; git apply, git am and patch are "
                                         "refused outright in a lane worktree") or None
    if verb == "find":
        toks = [unquote(a) for a in args]
        writes = "-delete" in toks or any(t in ("-exec", "-execdir", "-ok", "-okdir") and k + 1 < len(toks)
                                          and verb_name(toks[k + 1]) in WRITE_VERBS for k, t in enumerate(toks))
        if writes:
            for a in args:
                why = judge(a, base, roots, bare=True)
                if why:
                    return "`find` deleting or rewriting %s" % why
        return None
    if verb == "sed" and not any(SED_INPLACE.match(unquote(a)) for a in args):
        return None
    if verb == "perl" and not any(PERL_INPLACE.match(unquote(a)) for a in args):
        return None
    if verb in COPY_VERBS:
        srcs, dests = copy_targets(args)
        for d in dests:
            why = judge(d, base, roots)
            if why:
                return "`%s` into %s" % (verb, why)
            for s in srcs:
                name = collapsed(abs_form(s)).rsplit("/", 1)[-1]
                if name and name not in (".", ".."):
                    why = judge(d.rstrip("/\\") + "/" + name, base, roots)
                    if why:
                        return "`%s` into %s" % (verb, why)
        return None
    if verb in WRITE_VERBS or verb in ("sed", "perl"):
        for a in args:
            why = judge(a, base, roots)
            if why:
                return "`%s` on %s" % (verb, why)
    return None


QUOTED = re.compile(r"\"(?:[^\"\\]|\\.)*\"|'[^']*'")


def outside_quotes(seg):
    """The segment with the text of its quoted strings blanked, except a string that is itself a redirection's
    target (`> "some file"`): a `>` inside a quoted argument (a commit message's "98.3 -> 100", a card's --how) is
    text, not a redirection."""
    def blank(m):
        before = seg[:m.start()].rstrip()
        return m.group(0) if before.endswith(">") or before.endswith(">|") else "''"
    return QUOTED.sub(blank, seg)


def scan(command, base, roots, depth=0):
    """Why the segments of a shell command write a protected or foreign path, else None."""
    stack = []
    for seg in SEGMENT.split(command):
        tokens = TOKEN.findall(seg)
        if not tokens:
            continue
        for target in REDIRECT.findall(outside_quotes(seg)):
            why = judge(target, base, roots)
            if why:
                return "a redirection into %s" % why
        i, xargs, body = strip_wrappers(tokens)
        if body is not None:
            why = depth < 4 and scan(body, base, roots, depth + 1)
            if why:
                return why
            continue
        if i >= len(tokens):
            continue
        verb, args = verb_name(tokens[i]), tokens[i + 1:]
        if verb in CD_VERBS:
            if verb in PUSH_VERBS:
                stack.append(base)
            base = change_dir(args, base)
            continue
        if verb in POP_VERBS:
            base = stack.pop() if stack else None
            continue
        why = verb_hit(verb, args, base, roots)
        if why:
            return why
        if xargs and (verb in WRITE_VERBS or verb in ("git", "sed", "perl")):
            for tok in TOKEN.findall(command):                       # the names come in on stdin
                why = judge(tok, base, roots)
                if why:
                    return "`xargs %s` fed %s" % (verb, why)
    return None


def script_bodies(command):
    for m in ONE_LINER.finditer(command):
        body = m.group(1)[1:-1]
        yield body.replace('\\"', '"') if m.group(1)[0] == '"' else body
    for m in HEREDOC.finditer(command):
        yield m.group(3)
    for m in HERE_STRING.finditer(command):
        yield m.group(2)


def call_hit(command, base, roots):
    """Why a writing call or a writing script in the command text names a protected path, else None."""
    for m in WRITE_CALL_ARGS.finditer(command):
        for lit in LITERAL.finditer(m.group(1)):
            why = judge_one(lit.group(1) if lit.group(1) is not None else lit.group(2), base, roots, False)
            if why:
                return "a call that writes %s" % why
    for pat in WRITE_CALL_LITERAL:
        for m in pat.finditer(command):
            why = judge_one(m.group(2), base, roots, False)
            if why:
                return "a call that writes %s" % why
    for body in script_bodies(command):
        if not SCRIPT_WRITES.search(body):
            continue
        for lit in LITERAL.finditer(body):
            if RUN_ARGUMENT.search(body[:lit.start()]):
                continue
            value = lit.group(1) if lit.group(1) is not None else lit.group(2)
            for piece in value.split():
                why = judge_one(piece, base, roots, True, outside=False)
                if why:
                    return "a script that writes files and names %s" % why
    return None


def in_slot(cwd, command):
    return bool(slot_roots(cwd)) or bool(re.search(r"stbc-w(?:t|~\d)", norm(command), re.I))


def command_hit(cwd, command):
    """Why a shell command run in a slot changes a protected path or writes outside the slot, else None."""
    if not in_slot(cwd, command):
        return None
    if UPDATE_BASELINE.search(command):
        return "decomp.py report --update-baseline (the orchestrator's, at merge)"
    roots = slot_roots(cwd)
    base = resolve(None, cwd) if cwd else None
    return call_hit(command, base, roots) or scan(command, base, roots)


def file_hit(tool, cwd, path):
    """Why an Edit/Write of `path` is refused, else None."""
    if not path:
        return None
    p = abs_form(path)
    roots = slot_roots(cwd)
    if not is_absolute(p):
        base = resolve(None, cwd) if cwd else None
        p = resolve(base, p) if base else p
    p = collapsed(p)
    r = real(p)
    for c in (p, r):
        hit = c and protected_path(c)
        if hit:
            return "%s writes %s" % (tool, hit)
    if not roots:
        return None
    for c in (p, r):
        if not c or inside(c, roots) or in_temp(c):
            continue
        if c is p and r and SHORT_NAME.search(p) and inside(r, roots):
            continue
        return "%s writes %s, outside the lane's worktree (%s)" % (tool, c, roots[0])
    return None


def verdict(call):
    """The reason to refuse a tool call, or None to let it run."""
    tool = call.get("tool_name", "")
    args = call.get("tool_input") or {}
    if tool in ("Edit", "Write", "MultiEdit", "NotebookEdit"):
        return file_hit(tool, call.get("cwd", ""), args.get("file_path") or args.get("notebook_path"))
    if tool in ("Bash", "PowerShell"):
        return command_hit(call.get("cwd", ""), args.get("command", ""))
    return None


def is_slot_dir(cwd):
    try:
        return bool(slot_roots(cwd))
    except Exception:
        return False


def failed(error):
    sys.stderr.write("The protect_verifier hook failed (%s: %s), and in a lane worktree a failed check refuses the "
                     "call: the write was refused. Report it to the orchestrator "
                     "(tools/hooks/protect_verifier.py).\n" % (type(error).__name__, error))
    return 2


def main():
    try:
        call = json.loads(sys.stdin.read())
        if not isinstance(call, dict):
            raise ValueError("the hook's input is not a JSON object")
    except Exception as e:
        return failed(e) if is_slot_dir(process_cwd()) else 0
    try:
        why = verdict(call)
    except Exception as e:
        cwd = call.get("cwd")
        if not isinstance(cwd, str) or not cwd:
            cwd = process_cwd()
        return failed(e) if is_slot_dir(cwd) else 0
    if not why:
        return 0
    sys.stderr.write("Refused in a lane worktree: %s. The verifier (decomp.py and what it imports, rules.py, "
                     "merge_lane.py, this hook and its settings), the toolchain (tools/vc6/, config/toolchain.json), "
                     "the score baseline, the declaration-sensitive list, orig/ and build/gate/ are the "
                     "orchestrator's, and a lane writes only inside its own worktree (or the temp directory); report "
                     "what needs changing instead (tools/hooks/protect_verifier.py).\n" % why)
    return 2


if __name__ == "__main__":
    sys.exit(main())
