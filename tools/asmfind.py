"""Where else retail has an instruction shape, in a matched function, and which line of our source produces it there.

    python tools/asmfind.py "mov dword ptr [r32 + disp], 0x01010101"   # matched functions holding the shape
    python tools/asmfind.py "{asm: fld1; fpatan}"                        # a lever key, pasted as written
    python tools/asmfind.py "fld dword; fstp dword" --all --limit 20     # every status, retail's bytes
    python tools/asmfind.py "cmp eax, -1; setne al" --ours               # our compiled objects instead of retail
    python tools/asmfind.py "neg; sbb; neg" --count                      # how many functions, per status

The pattern is the lever files' instruction key (docs/levers/README.md, "How entries are written"): one instruction
per `;`, mnemonic first; of the other words only registers (x87's as `st(1)`), numbers (by their 32-bit value) and
size words are compared, and any other word (`top`) stands for any operand. Extensions, used only where a key needs
them:
- an element with a comma compares its operands by position: `cmp top, ebx` wants ebx second (without a comma the
  words may sit in any operand, as the packet reads a key);
- class words: `r32`, `r16`, `r8`, `reg` (a general register of that width, any), `imm` (an immediate operand),
  `mem` (a memory operand), `disp` (a memory operand with a displacement);
- the mnemonic may be `*` (any instruction), `jcc` (any conditional jump), a glob (`fst*`) or alternatives
  (`je|jne`).

The corpus is retail's code of every annotated function (compiler-generated `_$E` initialisers left out unless
`--stubs`): matched under the rules by default, every status with `--all`. Each hit prints its address, the function,
its status and unit, the instructions, and for a function whose bytes are ours (MATCH, MATCH-PENDING, or any hit
under `--ours`) the source lines that produce them. Those come from a side compile of the unit with `/FAsc` into
build/asmfind/ (its `; Line N` markers, per code offset): the gated build is not touched, and each side object's code
sections and relocations are compared with the unit's gated object before a line is trusted (an option that moved a
byte would be reported, and the hit would fall back to the function's source with the instruction's offset).

Retail's disassembly is kept in build/asmfind/retail.pkl (retail never changes; a function whose extent changed is
disassembled again); ours in build/asmfind/ours.pkl per object, by the object's stamp; listings in
build/asmfind/cod/ by the unit's fingerprint. Run `decomp.py build` (or `match`) first: the statuses are the
report's.
"""

import argparse
import fnmatch
import hashlib
import json
import os
import pickle
import re
import sys
import time
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import coff  # noqa: E402
import decomp  # noqa: E402
import openwork  # noqa: E402
import vc6  # noqa: E402

HOME = decomp.BUILD / "asmfind"
RETAIL_CACHE = HOME / "retail.pkl"
OURS_CACHE = HOME / "ours.pkl"
LISTINGS = HOME / "cod"
CACHE_VERSION = 1

KEY = re.compile(r"^\s*\{asm:\s*(.*?)\}\s*$", re.S)
WORD = re.compile(r"-?[\w()]+")
X86_OPERAND_WORD = re.compile(r"^(?:e?[abcd]x|[abcd][lh]|e?[sd]i|e?[sb]p|st\(\d\)|st|-?0x[0-9a-f]+|-?\d+|byte|word|"
                              r"dword|qword|tbyte|xword|ptr)$")
NUMBER = re.compile(r"^-?(?:0x[0-9a-f]+|\d+)$")
OPERAND_NUMBER = re.compile(r"(?<![\w.])-?(?:0x[0-9a-f]+|\d+)(?![\w(])")
REGS = {
    "r32": "eax|ebx|ecx|edx|esi|edi|ebp|esp",
    "r16": "ax|bx|cx|dx|si|di|bp|sp",
    "r8": "al|bl|cl|dl|ah|bh|ch|dh",
}
REGS["reg"] = "|".join(REGS.values())
CLASS_WORDS = set(REGS) | {"imm", "mem", "disp"}


# ---------------------------------------------------------------------------
# the pattern

def operand_text(text):
    """Operands as a key reads them: lower case, a sign joined to its number (`[esp - 4]` -> `[esp -4]`), x87
    registers spelled `st(N)`. The same reading as tools/packet.py's lever keys."""
    text = re.sub(r"-\s+(?=\w)", "-", text.lower())
    return re.sub(r"\bst(\d)\b", r"st(\1)", text)


def number_value(word):
    sign, digits = (-1, word[1:]) if word.startswith("-") else (1, word)
    return sign * int(digits, 16 if digits.startswith("0x") else 10) & 0xFFFFFFFF


def split_operands(ops):
    return [o.strip() for o in ops.split(",")] if ops.strip() else []


def word_ok(word, text, operands):
    """One key word against an instruction's operand text (all of it, or the one operand a positional element
    names); operands is that text split, for the class words that judge a whole operand."""
    if word in REGS:
        return re.search(r"(?<!\w)(?:%s)(?![\w(])" % REGS[word], text) is not None
    if word == "imm":
        return any(NUMBER.match(o) for o in operands)
    if word == "mem":
        return "[" in text
    if word == "disp":
        return any(re.search(r"\[[^\]]*[-+]\s*-?(?:0x[0-9a-f]+|\d+)\]", o) or re.match(r"\[-?(0x[0-9a-f]+|\d+)\]", o)
                   for o in (re.sub(r"^.*?(\[)", r"\1", x) for x in operands if "[" in x))
    if NUMBER.match(word):
        value = number_value(word)
        return any(number_value(n) == value for n in OPERAND_NUMBER.findall(text))
    return re.search(r"(?<!\w)%s(?![\w(])" % re.escape(word), text) is not None


class Element:
    """One instruction of a pattern: a mnemonic test and the operand words, by position or in any operand."""

    def __init__(self, text):
        text = operand_text(text.strip())
        head, _, rest = text.partition(" ")
        self.text = text
        self.mnemonic = head
        if head == "*":
            self.mnem_ok = lambda m: True
        elif head == "jcc":
            self.mnem_ok = lambda m: m.startswith("j") and m != "jmp"
        elif "|" in head:
            alts = set(head.split("|"))
            self.mnem_ok = alts.__contains__
        elif "*" in head or "?" in head:
            self.mnem_ok = lambda m, h=head: fnmatch.fnmatchcase(m, h)
        else:
            self.mnem_ok = lambda m, h=head: m == h
        self.exact = head if re.fullmatch(r"[a-z0-9]+", head) and head != "jcc" else None
        keep = lambda s: [w for w in WORD.findall(s) if X86_OPERAND_WORD.match(w) or w in CLASS_WORDS]
        if "," in rest:
            self.positional = [keep(o) for o in rest.split(",")]
            self.words = None
        else:
            self.positional = None
            self.words = keep(rest)

    def matches(self, mnem, ops):
        if not self.mnem_ok(mnem):
            return False
        if self.positional is None:
            if not self.words:
                return True
            text = operand_text(ops)
            operands = split_operands(text)
            return all(word_ok(w, text, operands) for w in self.words)
        operands = split_operands(operand_text(ops))
        if len(operands) < len(self.positional):
            return False
        return all(word_ok(w, operands[i], [operands[i]]) for i, words in enumerate(self.positional) for w in words)


def parse(text):
    """A pattern's elements, from a key (`{asm: ...}` or its inside)."""
    m = KEY.match(text)
    body = m.group(1) if m else text
    out = [Element(e) for e in body.split(";") if e.strip()]
    if not out:
        raise ValueError("empty pattern: %r" % text)
    return out


def find(pattern, ins):
    """Start indexes where the pattern's elements match consecutive instructions [(offset, mnemonic, operands)]."""
    n = len(pattern)
    first = pattern[0]
    out = []
    for k in range(len(ins) - n + 1):
        if first.matches(ins[k][1], ins[k][2]) and all(
                e.matches(ins[k + j][1], ins[k + j][2]) for j, e in enumerate(pattern[1:], 1)):
            out.append(k)
    return out


# ---------------------------------------------------------------------------
# the corpus

def status_label(row):
    state = openwork.status_of(row)
    if state == "matched":
        return "MATCH"
    if state == "pending":
        return "MATCH-PENDING"
    if state in ("diff", "draft", "parked"):
        return "DIFF %.1f%s" % (row.get("score", 0.0), "" if state == "diff" else " (%s)" % state)
    return row["status"]


def bytes_are_ours(row):
    return openwork.status_of(row) in ("matched", "pending")


def corpus_rows(rows, every=False, stubs=False):
    """The report's rows to search, one per address (a matched row before another), in address order."""
    by_addr = {}
    for r in rows:
        if not r.get("size") or (r.get("static") and not stubs):
            continue
        state = openwork.status_of(r)
        if state == "broken" or (not every and state != "matched"):
            continue
        a = int(r["addr"], 16)
        if a not in by_addr or (state == "matched" and openwork.status_of(by_addr[a]) != "matched"):
            by_addr[a] = r
    return [by_addr[a] for a in sorted(by_addr)]


def load_pickle(path):
    try:
        with open(path, "rb") as f:
            data = pickle.load(f)
        if data.get("version") == CACHE_VERSION:
            return data
    except Exception:
        pass
    return {"version": CACHE_VERSION, "items": {}}


def save_pickle(path, data):
    path.parent.mkdir(parents=True, exist_ok=True)
    tmp = path.with_suffix(".tmp%d" % os.getpid())
    with open(tmp, "wb") as f:
        pickle.dump(data, f, protocol=pickle.HIGHEST_PROTOCOL)
    os.replace(tmp, path)


def disassemble(code, addr):
    return [(a - addr, m, o) for a, m, o in decomp.disasm(code, addr) if m not in ("int3", "nop")]


def retail_extent(img, row, starts):
    """A function's retail size: the report's for a function whose bytes are ours, else a scan of retail to its end
    (bounded by the next annotated or claimed start)."""
    addr = int(row["addr"], 16)
    if bytes_are_ours(row):
        return row["size"]
    import bisect
    i = bisect.bisect_right(starts, addr)
    stop = starts[i] if i < len(starts) else addr + openwork.SCAN_CAP
    return openwork.callees(img, addr, stop)[1] or row["size"]


def retail_corpus(sel, rows, claims):
    """{address: instructions} of retail's code for the selected rows, from the cache where the extent is known."""
    cache = load_pickle(RETAIL_CACHE)
    items = cache["items"]
    img = None
    starts = None
    out, dirty = {}, False
    for r in sel:
        addr = int(r["addr"], 16)
        if bytes_are_ours(r):
            span = (addr, r["size"])
        else:
            if starts is None:
                starts = sorted({int(x["addr"], 16) for x in rows} | {a for _, a, _ in claims})
            key = ("scan", addr)
            if key not in items:
                img = img or decomp.pe.Image(decomp.target_image())
                items[key] = retail_extent(img, r, starts)
                dirty = True
            span = (addr, items[key])
        if span not in items:
            img = img or decomp.pe.Image(decomp.target_image())
            items[span] = disassemble(img.read(*span) or b"", addr)
            dirty = True
        out[addr] = items[span]
    if dirty:
        save_pickle(RETAIL_CACHE, cache)
    return out


def our_corpus(sel):
    """{address: instructions} of our compiled code for the selected rows, read from build/obj."""
    cache = load_pickle(OURS_CACHE)
    items = cache["items"]
    by_unit = {}
    for r in sel:
        if r.get("symbol") and r["unit"] != "(headers)":
            by_unit.setdefault(r["unit"], []).append(r)
    out, dirty = {}, False
    for unit, rs in by_unit.items():
        obj = decomp.BUILD / "obj" / (unit + ".obj")
        try:
            stamp = decomp.file_stamp(obj)
        except OSError:
            continue
        entry = items.get(unit)
        if entry is None or entry[0] != stamp:
            entry = (stamp, {})
            items[unit] = entry
            dirty = True
        funcs = entry[1]
        missing = [r for r in rs if r["symbol"] not in funcs]
        if missing:
            o = coff.Coff(obj.read_bytes())
            by_name = {s.name: s for s in o.symbols.values() if s.defined}
            for r in missing:
                sym = by_name.get(r["symbol"])
                if sym is None:
                    funcs[r["symbol"]] = None
                    continue
                start, end = o.function_extent(sym)
                funcs[r["symbol"]] = disassemble(o.section(sym.section).data[start:end], 0)
            dirty = True
        for r in rs:
            if funcs.get(r["symbol"]) is not None:
                out[int(r["addr"], 16)] = funcs[r["symbol"]]
    if dirty:
        save_pickle(OURS_CACHE, cache)
    return out


# ---------------------------------------------------------------------------
# back to the source: the unit's /FAsc listing, from a side compile

LIST_FILE = re.compile(r"^; File (.+)$")
LIST_LINE = re.compile(r"^; (\d+)\s+:\s?(.*)$")
LIST_CODE = re.compile(r"^  ([0-9a-f]{5,8})\t")
LIST_PROC = re.compile(r"^(\S+)\s+PROC NEAR")
LIST_ENDP = re.compile(r"^(\S+)\s+ENDP")


def code_sections(o):
    return [(s.name, s.data, [(r[0], o.symbols[r[1]].name, r[2]) for r in s.relocs]) for s in o.sections
            if s.is_code]


def side_compile(unit):
    """(listing path or None, verdict): the unit compiled again with /FAsc into build/asmfind, its code compared
    with the gated object of the same fingerprint (else build/obj's). The verdict is "identical", "differs",
    "unverified" (no gated object to compare) or the compiler's error."""
    files = decomp.source_files()
    path = files.get(unit)
    if path is None:
        return None, "no unit %s" % unit
    fp = decomp.unit_fingerprint(unit, path)
    cod = LISTINGS / (fp + ".cod")
    verdict_file = LISTINGS / (fp + ".json")
    if cod.exists() and verdict_file.exists():
        return cod, json.loads(verdict_file.read_text())["verdict"]
    work = HOME / "work" / unit
    work.mkdir(parents=True, exist_ok=True)
    obj = work.with_suffix(".obj")
    lst = work.with_suffix(".cod")
    args = ["/c", *decomp.cl_args(unit, path, pch=work.with_suffix(".pch")), "/FAsc", "/Fa" + str(lst),
            "/Fo" + str(obj)]
    pch = decomp.fresh_pch(args)
    rc, out = vc6.run("cl", args, cwd=str(work), compiler=decomp.compiler_of(path))
    decomp.drop_pch(pch)
    if rc != 0 or not obj.exists() or not lst.exists():
        return None, "side compile failed: " + out.strip().splitlines()[-1] if out.strip() else "side compile failed"
    gated = decomp.OBJ_CACHE / (fp + ".obj")   # build/match's object of this very source and flags
    if not gated.exists():
        verdict = "unverified"
    else:
        same = code_sections(coff.Coff(obj.read_bytes())) == code_sections(coff.Coff(gated.read_bytes()))
        verdict = "identical" if same else "differs"
    LISTINGS.mkdir(parents=True, exist_ok=True)
    os.replace(lst, cod)
    verdict_file.write_text(json.dumps({"unit": unit, "verdict": verdict}))
    for f in (obj,):
        try:
            f.unlink()
        except OSError:
            pass
    return cod, verdict


_listing_memo = {}


def listing_lines(cod):
    """{decorated name: [(code offset, file, line, text)]} from a /FAsc listing. VC6 writes a `; File` marker when
    it switches files but not always when it comes back (a .cpp function after an inline from a header keeps the
    header's marker), so the file is only a candidate: source_line checks the text."""
    if cod in _listing_memo:
        return _listing_memo[cod]
    out, current, cur_file, cur_line, cur_text = {}, None, None, None, ""
    for text in cod.read_text(encoding="latin-1").splitlines():
        m = LIST_FILE.match(text)
        if m:
            cur_file = m.group(1).strip()
            continue
        m = LIST_PROC.match(text)
        if m:
            current = out.setdefault(m.group(1), [])
            continue
        if current is None:
            continue
        m = LIST_LINE.match(text)
        if m:
            cur_line, cur_text = int(m.group(1)), m.group(2)
            continue
        m = LIST_CODE.match(text)
        if m:
            current.append((int(m.group(1), 16), cur_file, cur_line, cur_text))
            continue
        if LIST_ENDP.match(text):
            current = None
    _listing_memo[cod] = out
    return out


def lines_at(table, offsets):
    """The (file, line, text) of the instructions at these offsets, in order, without repeats."""
    import bisect
    keys = [t[0] for t in table]
    out = []
    for off in offsets:
        i = bisect.bisect_right(keys, off) - 1
        if i >= 0 and table[i][2] is not None:
            pair = table[i][1:]
            if pair not in out:
                out.append(pair)
    return out


_text_memo = {}


def file_lines(p):
    if p not in _text_memo:
        try:
            _text_memo[p] = p.read_text(encoding="utf-8", errors="replace").splitlines()
        except OSError:
            _text_memo[p] = []
    return _text_memo[p]


def source_line(candidates, line, text):
    """"file:line  text": the first candidate file whose line holds the listing's text (else the text alone)."""
    want = text.strip()
    for c in candidates:
        if not c:
            continue
        p = Path(c)
        lines = file_lines(p)
        if 0 < line <= len(lines) and lines[line - 1].strip() == want:
            try:
                rel = p.resolve().relative_to(decomp.ROOT).as_posix()
            except ValueError:
                rel = str(c)
            return "%s:%d  %s" % (rel, line, want)
    return "?:%d  %s" % (line, want)


def function_source(addr):
    import funcsource as L
    try:
        path, ann = L.find_annotation(addr)
        lines = path.read_text(encoding="utf-8", errors="replace").splitlines()
        start, end = L.function_span([l + "\n" for l in lines], ann)
    except SystemExit:
        return None, []
    return path.relative_to(decomp.ROOT).as_posix(), list(enumerate(lines[start:end], start + 1))


# ---------------------------------------------------------------------------

def search(pattern, every=False, ours=False, stubs=False, unit=None):
    """[(row, [start indexes]), ...] and the corpus {address: instructions}."""
    rows, claims = openwork.load()
    sel = corpus_rows(rows, every or ours, stubs)
    if unit:
        sel = [r for r in sel if r["unit"] == unit or r["unit"].startswith(unit.rstrip("/") + "/")]
    corpus = our_corpus(sel) if ours else retail_corpus(sel, rows, claims)
    hits = []
    first = pattern[0]
    for r in sel:
        ins = corpus.get(int(r["addr"], 16))
        if not ins:
            continue
        if first.exact and not any(m == first.exact for _, m, _ in ins):
            continue
        ks = find(pattern, ins)
        if ks:
            hits.append((r, ks))
    return hits, corpus


def describe_hit(r, k, n, ins, ours, want_lines, out):
    addr = int(r["addr"], 16)
    off = ins[k][0]
    where = "+0x%x" % off if ours else "0x%X" % (addr + off)
    out.append("%s  %s (0x%X +0x%x)  %s  %s" % (where, r["name"], addr, off, status_label(r), r["unit"]))
    for o, m, ops in ins[k:k + n]:
        out.append("      %-7s %s" % (m, ops))
    if not want_lines:
        return
    if ours or bytes_are_ours(r):
        cod, verdict = side_compile(r["unit"]) if r["unit"] != "(headers)" else (None, "no unit")
        table = listing_lines(cod).get(r["symbol"]) if cod and verdict in ("identical", "unverified") else None
        if table:
            home = function_source(addr)[0]
            home = str(decomp.ROOT / home) if home else None
            for f, line, text in lines_at(table, [o for o, _, _ in ins[k:k + n]]):
                out.append("    > " + source_line([home, f], line, text))
            if verdict == "unverified":
                out.append("      (listing not checked against a gated object: build the unit first)")
            return
        why = verdict if cod is None or verdict == "differs" else "the listing has no %s" % r["symbol"]
        out.append("    (no line: %s)" % why)
    path, lines = function_source(addr)
    if path:
        out.append("    > in %s:%d-%d, instruction %d of %d (offset 0x%x): no line, the bytes are not ours" % (
            path, lines[0][0], lines[-1][0], k + 1, len(ins), off) if lines else "    > %s" % path)


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("pattern", help='an instruction pattern or lever key, e.g. "fld1; fpatan"')
    ap.add_argument("--all", action="store_true", help="every status, not only functions matched under the rules")
    ap.add_argument("--ours", action="store_true", help="search our compiled objects (every status)")
    ap.add_argument("--stubs", action="store_true", help="include the compiler-generated _$E initialisers")
    ap.add_argument("--unit", help="only this unit (or folder: game/, python/Objects)")
    ap.add_argument("--limit", type=int, default=10, help="hits printed in full, with source lines (default 10)")
    ap.add_argument("--no-lines", action="store_true", help="no side compile: skip the source lines")
    ap.add_argument("--count", action="store_true", help="only the counts per status")
    ap.add_argument("--time", action="store_true", help="print the time taken")
    args = ap.parse_args(argv)
    try:
        sys.stdout.reconfigure(encoding="utf-8")
    except AttributeError:
        pass
    t0 = time.time()
    try:
        pattern = parse(args.pattern)
    except ValueError as e:
        sys.exit(str(e))
    hits, corpus = search(pattern, args.all, args.ours, args.stubs, args.unit)
    t1 = time.time()
    nsites = sum(len(ks) for _, ks in hits)
    by_status = {}
    for r, ks in hits:
        s = status_label(r).split(" ")[0]
        by_status[s] = by_status.get(s, 0) + 1
    print("%s: %d sites in %d functions (%s) of %d searched%s" % (
        "; ".join(e.text for e in pattern), nsites, len(hits),
        ", ".join("%s %d" % kv for kv in sorted(by_status.items())) or "none", len(corpus),
        ", our objects" if args.ours else ""))
    if not args.count:
        out, shown = [], 0
        for r, ks in hits:
            for k in ks:
                if shown < args.limit:
                    describe_hit(r, k, len(pattern), corpus[int(r["addr"], 16)], args.ours, not args.no_lines, out)
                    shown += 1
        if nsites > shown:
            out.append("... %d more sites (--limit), by function:" % (nsites - shown))
            seen = 0
            for r, ks in hits:
                left = min(len(ks), seen + len(ks) - shown)
                seen += len(ks)
                if left > 0:
                    out.append("  0x%X %s  %s  %s  x%d" % (int(r["addr"], 16), r["name"], status_label(r), r["unit"],
                                                          left))
        print("\n".join(out))
    if args.time:
        print("(search %.1fs, total %.1fs)" % (t1 - t0, time.time() - t0))
    return 0


if __name__ == "__main__":
    sys.exit(main())
