"""A permuter restricted to reader-safe rewrites: variants of one function that a programmer could have typed.

    python tools/permute.py 0x41F350                         # breadth over single rewrites, then a beam
    python tools/permute.py 0x41F350 --minutes 5 --beam 6 --depth 3
    python tools/permute.py 0x41F350 --list                  # only print the rewrites it would try (no compile)
    python tools/permute.py 0x41F350 --write build/permute   # also save the exact and best variants as files

It takes the function's definition from src/, parses its body into statements (a token-level parser of its own: a
function's text, not the unit, so VC6's dialect never stands in the way), and generates variants by applying, alone
and then in small combinations, only rewrites that keep the meaning and read as ordinary code:

    early-exit       `if ( c ) { body }` ending a void function's (or a loop's) block  <->  `if ( !c ) { return; }`
                     (`continue;` in a loop) followed by the body
    else-return      `if ( c ) { ... return; } else { B }`  <->  the same without the `else`, B after the `if`
    if-invert        `if ( c ) A else B`  ->  `if ( !c ) B else A`
    if-merge         `if ( a ) { if ( b ) S }`  <->  `if ( a && b ) S`
    swap             two adjacent statements that are independent (below)
    decl-move        a declaration without initialiser moved to its first use, to the top of its block, or into the
                     nested block that holds every use (scalars and pointers only across blocks)
    decl-split/join  `T x = e;`  <->  `T x;` with `x = e;` where it stood (scalars and pointers)
    for-while        `for ( i; c; s ) B`  <->  `i; while ( c ) { B s; }` (no `continue` in B)
    cmp-swap         `a < b`  ->  `b > a` in a condition
    null-test        `p != NULL`  <->  `p`, `p == NULL`  <->  `!p` (the reverse only for a pointer local)
    compound         `x = x + e`  <->  `x += e`
    incdec           `i++;`  <->  `++i;`
    commute          `a + b`  ->  `b + a` (also `*`, `&`, `|`, `^`) as a whole right-hand side
    ternary          `x = c ? a : b;` / `return c ? a : b;`  <->  `if ( c ) ... else ...`
    for-init         `for ( int i = 0; ...)`  <->  `int i;` before the loop and `for ( i = 0; ...)`

It never adds a local, a cast, `volatile`, a statement of no meaning or a helper; the parentheses it writes are the
ones the grammar needs (`!( a && b )`). Two statements are independent when neither writes a local the other reads or
writes, neither declares a name the other uses, and at most one of them touches memory when that one writes it: a
call, a `new`/`delete`, a store through a pointer, a member or a global, and any address-taken, array, reference or
class-typed local count as memory. Jumps, labels, `__asm`, `try` and preprocessor lines never move, and a function
with a preprocessor line in its body isn't permuted.

The search compiles every single rewrite of the source (breadth), then keeps the best `--beam` distinct results
(by score, then raw-byte likeness), with a spread of half as many neutral ones (the base's own code: a rewrite can
matter only in combination), and applies every single rewrite to each of them, for `--depth` rounds or until
`--minutes` run out. Compiles go through trial.py's fast path (the preprocessed unit, ~0.3 s each, in parallel).

An exact variant is a clue like any trial's: it is applied in src/ and confirmed with `decomp.py match`, and it
counts only when it also passes the [match] rules (R17 included) and the reader test (docs/rulings.md, "Variant
trials and permuters", 2026-11-23).
"""
import argparse
import concurrent.futures
import difflib
import os
import re
import shutil
import sys
import time
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

# --- tokens ------------------------------------------------------------------------------------------------------------

TOKEN = re.compile(r"""
 (?P<ws>[ \t\r\n\f\v]+)
|(?P<comment>//[^\n]*|/\*.*?\*/)
|(?P<pp>\#[^\n]*(?:\\\n[^\n]*)*)
|(?P<str>L?"(?:\\.|[^"\\\n])*")
|(?P<chr>L?'(?:\\.|[^'\\\n])*')
|(?P<num>(?:0[xX][0-9a-fA-F]+|\d+\.?\d*(?:[eE][+-]?\d+)?|\.\d+(?:[eE][+-]?\d+)?)[uUlLfF]*)
|(?P<id>[A-Za-z_]\w*)
|(?P<punct>->\*|<<=|>>=|\.\.\.|->|\+\+|--|<<|>>|<=|>=|==|!=|&&|\|\||\+=|-=|\*=|/=|%=|&=|\^=|\|=|::|.)
""", re.S | re.X)


class Tok:
    __slots__ = ("kind", "text", "s", "e")

    def __init__(self, kind, text, s, e):
        self.kind, self.text, self.s, self.e = kind, text, s, e

    def __repr__(self):
        return "Tok(%s %r)" % (self.kind, self.text)


def tokenize(text):
    """The significant tokens of text (comments and whitespace dropped), and whether a preprocessor line occurs."""
    out, pp, pos = [], False, 0
    while pos < len(text):
        m = TOKEN.match(text, pos)
        kind = m.lastgroup
        if kind == "pp":
            line_start = text.rfind("\n", 0, pos) + 1
            if text[line_start:pos].strip():
                kind = "punct"     # a `#` inside a line (a stringising macro): not a directive
                m = re.compile(r"#").match(text, pos)
            else:
                pp = True
        if kind not in ("ws", "comment"):
            out.append(Tok(kind, m.group(0), m.start(), m.end()))
        pos = m.end()
    return out, pp


KEYWORDS = {
    "if", "else", "for", "while", "do", "switch", "case", "default", "return", "break", "continue", "goto", "sizeof",
    "new", "delete", "this", "true", "false", "const", "static", "volatile", "register", "unsigned", "signed",
    "struct", "class", "enum", "union", "typedef", "operator", "throw", "try", "catch", "__asm", "_asm", "__try",
    "__except", "__finally", "inline", "virtual", "extern", "auto", "typename", "template", "static_cast",
    "dynamic_cast", "reinterpret_cast", "const_cast",
}
BUILTIN_TYPES = {"int", "char", "short", "long", "float", "double", "bool", "void", "__int64", "unsigned", "signed",
                 "wchar_t", "__int8", "__int16", "__int32"}
QUALIFIERS = {"const", "static", "volatile", "register", "struct", "class", "enum", "union"}
SCALAR_TYPEDEFS = {"BYTE", "WORD", "DWORD", "UINT", "ULONG", "LONG", "BOOL", "INT", "size_t", "NiBool", "uchar",
                   "ushort", "uint", "ulong", "HRESULT", "LPARAM", "WPARAM", "HANDLE", "HWND", "FLOAT", "SHORT",
                   "USHORT", "CHAR", "UCHAR", "time_t"}
ASSIGN_OPS = {"=", "+=", "-=", "*=", "/=", "%=", "&=", "|=", "^=", "<<=", ">>="}
COMPARE_OPS = {"==", "!=", "<", ">", "<=", ">="}
SWAPPED = {"<": ">", ">": "<", "<=": ">=", ">=": "<=", "==": "==", "!=": "!="}
NEGATED = {"==": "!=", "!=": "==", "<": ">=", ">=": "<", ">": "<=", "<=": ">"}
PRECEDENCE = {"*": 13, "/": 13, "%": 13, "+": 12, "-": 12, "<<": 11, ">>": 11, "<": 10, ">": 10, "<=": 10,
              ">=": 10, "==": 9, "!=": 9, "&": 8, "^": 7, "|": 6, "&&": 5, "||": 4, "?": 3}
OPEN, CLOSE = "([{", ")]}"
ANY = "*"   # a memory location that can't be named


def match_brackets(toks):
    """Index of the partner of every bracket token."""
    pair, stack = {}, []
    for i, t in enumerate(toks):
        if t.kind != "punct":
            continue
        if t.text in OPEN:
            stack.append(i)
        elif t.text in CLOSE:
            if not stack:
                raise ValueError("unbalanced %s" % t.text)
            j = stack.pop()
            if OPEN.index(toks[j].text) != CLOSE.index(t.text):
                raise ValueError("mismatched %s" % t.text)
            pair[i], pair[j] = j, i
    if stack:
        raise ValueError("unclosed bracket")
    return pair


# --- statements --------------------------------------------------------------------------------------------------------

class Stmt:
    """A statement: kind, its first and last token (a, b), and its parts.
    block: kids. if: cond (a, b of the parenthesis contents), then, els. for: head (the three parts), body.
    while/switch: cond, body. do: body, cond. simple: decl (a Decl or None). jump: word. label, empty, opaque."""

    def __init__(self, kind, a, b, **kw):
        self.kind, self.a, self.b = kind, a, b
        self.kids = kw.get("kids", [])
        self.cond = kw.get("cond")
        self.then = kw.get("then")
        self.els = kw.get("els")
        self.body = kw.get("body")
        self.head = kw.get("head")
        self.decl = kw.get("decl")
        self.word = kw.get("word")

    def __repr__(self):
        return "Stmt(%s %d-%d)" % (self.kind, self.a, self.b)


class Decl:
    """A simple declaration: its type tokens (ta..tb), declarators [(name, name index, init index or None, end
    index, pointer, array, reference)], and whether its type is a scalar or a pointer (movable across blocks)."""

    def __init__(self, ta, tb, declarators, type_scalar, quals):
        self.ta, self.tb, self.declarators, self.type_scalar, self.quals = ta, tb, declarators, type_scalar, quals

    @property
    def names(self):
        return [d[0] for d in self.declarators]

    def scalar(self, k=0):
        n, ni, ini, end, ptr, arr, ref = self.declarators[k]
        return not arr and not ref and (ptr or self.type_scalar)


class Parser:
    def __init__(self, toks, scalar_types=()):
        self.t = toks
        self.pair = match_brackets(toks)
        self.scalar_types = set(SCALAR_TYPEDEFS) | set(scalar_types)

    def text(self, i):
        return self.t[i].text if 0 <= i < len(self.t) else ""

    def block(self, i):
        j = self.pair[i]
        kids, k = [], i + 1
        while k < j:
            s = self.stmt(k)
            kids.append(s)
            k = s.b + 1
        return Stmt("block", i, j, kids=kids)

    def to_semicolon(self, i):
        k = i
        while k < len(self.t):
            x = self.t[k]
            if x.kind == "punct" and x.text in OPEN:
                k = self.pair[k] + 1
                continue
            if x.kind == "punct" and x.text == ";":
                return k
            if x.kind == "punct" and x.text in CLOSE:
                raise ValueError("statement without ';'")
            k += 1
        raise ValueError("statement runs off the end")

    def stmt(self, i):
        t = self.t[i]
        w = t.text
        if t.kind == "punct" and w == "{":
            return self.block(i)
        if t.kind == "punct" and w == ";":
            return Stmt("empty", i, i)
        if t.kind == "id":
            if w == "if":
                c = self.pair[i + 1]
                then = self.stmt(c + 1)
                els = None
                if self.text(then.b + 1) == "else":
                    els = self.stmt(then.b + 2)
                return Stmt("if", i, (els or then).b, cond=(i + 2, c - 1), then=then, els=els)
            if w in ("while", "switch"):
                c = self.pair[i + 1]
                body = self.stmt(c + 1)
                return Stmt(w, i, body.b, cond=(i + 2, c - 1), body=body)
            if w == "for":
                c = self.pair[i + 1]
                semis, k = [], i + 2
                while k < c:
                    if self.t[k].text in OPEN and self.t[k].kind == "punct":
                        k = self.pair[k] + 1
                        continue
                    if self.t[k].text == ";":
                        semis.append(k)
                    k += 1
                if len(semis) != 2:
                    raise ValueError("for without two ';'")
                head = ((i + 2, semis[0] - 1), (semis[0] + 1, semis[1] - 1), (semis[1] + 1, c - 1))
                body = self.stmt(c + 1)
                return Stmt("for", i, body.b, head=head, body=body)
            if w == "do":
                body = self.stmt(i + 1)
                k = body.b + 1
                if self.text(k) != "while":
                    raise ValueError("do without while")
                c = self.pair[k + 1]
                return Stmt("do", i, c + 1, body=body, cond=(k + 2, c - 1))
            if w in ("return", "break", "continue", "goto", "throw"):
                return Stmt("jump", i, self.to_semicolon(i), word=w)
            if w in ("case", "default"):
                k = i
                while self.text(k) != ":":
                    k += 1
                return Stmt("label", i, k)
            if w in ("__asm", "_asm"):
                if self.text(i + 1) == "{":
                    return Stmt("opaque", i, self.pair[i + 1])
                raise ValueError("an __asm line without braces")
            if w in ("try", "__try"):
                k = self.pair[i + 1]
                while self.text(k + 1) in ("catch", "__except", "__finally"):
                    k += 1
                    if self.text(k + 1) == "(":
                        k = self.pair[k + 1]
                    k = self.pair[k + 1]
                return Stmt("opaque", i, k)
            if w not in KEYWORDS and self.text(i + 1) == ":":
                return Stmt("label", i, i + 1)
        end = self.to_semicolon(i)
        return Stmt("simple", i, end, decl=self.declaration(i, end))

    def declaration(self, a, end):
        """A Decl when tokens a..end (end the ';') declare, else None."""
        t, k = self.t, a
        quals = []
        while k < end and t[k].text in QUALIFIERS:
            quals.append(t[k].text)
            k += 1
        ta = k
        if k >= end or t[k].kind != "id" or (t[k].text in KEYWORDS and t[k].text not in BUILTIN_TYPES):
            return None
        scalar = False
        if t[k].text in BUILTIN_TYPES:
            while k < end and t[k].text in BUILTIN_TYPES:
                k += 1
            scalar = True
        else:
            scalar = t[k].text in self.scalar_types or "enum" in quals
            k += 1
            while k + 1 < end and t[k].text == "::" and t[k + 1].kind == "id":
                k += 2
                scalar = False
            if k < end and t[k].text == "<":
                depth, j = 0, k
                while j < end:
                    if t[j].text == "<":
                        depth += 1
                    elif t[j].text == ">":
                        depth -= 1
                        if depth == 0:
                            break
                    elif t[j].text == ">>":
                        depth -= 2
                        if depth <= 0:
                            break
                    j += 1
                if j >= end:
                    return None
                k = j + 1
                scalar = False
        tb = k - 1
        while k < end and t[k].text == "const":
            k += 1
        decls = []
        while True:
            ptr = ref = arr = False
            while k < end and t[k].text in ("*", "&", "const"):
                ptr |= t[k].text == "*"
                ref |= t[k].text == "&"
                k += 1
            if k >= end or t[k].kind != "id" or t[k].text in KEYWORDS:
                return None
            ni = k
            k += 1
            init = None
            if k < end and t[k].text == "[":
                arr = True
                while k < end and t[k].text == "[":
                    k = self.pair[k] + 1
            if k < end and t[k].text == "(":
                init = k
                k = self.pair[k] + 1
            elif k < end and t[k].text == "=":
                init = k
                while k < end and t[k].text != ",":
                    if t[k].text in OPEN:
                        k = self.pair[k]
                    k += 1
            if k < end and t[k].text != ",":
                return None
            decls.append((t[ni].text, ni, init, k - 1, ptr, arr, ref))
            if k >= end:
                break
            k += 1
        # `a * b;` and `a & b;` would read as declarations; they are statements without effect, never written
        return Decl(ta, tb, decls, scalar, quals)


def find_body(toks, pair):
    """Index of the body's opening brace: the first `{` at parenthesis depth 0."""
    k = 0
    while k < len(toks):
        if toks[k].kind == "punct" and toks[k].text == "(":
            k = pair[k] + 1
            continue
        if toks[k].kind == "punct" and toks[k].text == "{":
            return k
        k += 1
    raise ValueError("no body")


class Function:
    """A parsed definition: its text, tokens, body, parameters and locals."""

    def __init__(self, text, scalar_types=(), lang="cpp"):
        self.text, self.lang = text, lang
        self.toks, pp = tokenize(text)
        if pp:
            raise ValueError("a preprocessor line in the function")
        self.p = Parser(self.toks, scalar_types)
        self.pair = self.p.pair
        bi = find_body(self.toks, self.pair)
        self.body = self.p.block(bi)
        self.void = self.returns_void(bi)
        self.params = self.parameters(bi)
        self.decls = {}
        self.loc_types = dict(self.params)        # name -> 'scalar' | 'pointer' | 'memory'
        for s in self.walk():
            if s.kind == "simple" and s.decl is not None:
                for k, d in enumerate(s.decl.declarators):
                    self.decls.setdefault(d[0], s)
                    if d[5] or d[6] or "static" in s.decl.quals:
                        kind = "memory"
                    elif d[4]:
                        kind = "pointer"
                    elif s.decl.type_scalar:
                        kind = "scalar"
                    else:
                        kind = "memory"
                    if d[0] in self.loc_types and self.loc_types[d[0]] != kind:
                        kind = "memory"     # the same name declared twice with different types: be careful
                    self.loc_types[d[0]] = kind
        self.address_taken = self.taken()

    def returns_void(self, bi):
        t = self.toks
        k = 0
        while k < bi and not (t[k].text == "(" and t[k].kind == "punct"):
            k += 1
        sig = [x.text for x in t[:k]]
        if "~" in sig:
            return True
        if len(sig) >= 3 and sig[-2] == "::" and sig[-1] == sig[-3]:
            return True     # a constructor
        for i, w in enumerate(sig):
            if w == "void" and (i + 1 >= len(sig) or sig[i + 1] != "*"):
                return True
        return False

    def parameters(self, bi):
        t = self.toks
        k = 0
        while k < bi and not (t[k].text == "(" and t[k].kind == "punct"):
            k += 1
        if k >= bi:
            return {}
        c = self.pair[k]
        out = {"this": "pointer"}
        parts, cur = [], []
        j = k + 1
        while j < c:
            if t[j].text == ",":
                parts.append(cur)
                cur = []
            else:
                if t[j].text in OPEN:
                    cur.extend(t[j:self.pair[j] + 1])
                    j = self.pair[j] + 1
                    continue
                cur.append(t[j])
            j += 1
        parts.append(cur)
        for part in parts:
            words = [x.text for x in part]
            if "=" in words:
                words = words[:words.index("=")]
            names = [w for w in words if re.match(r"[A-Za-z_]\w*$", w) and w not in KEYWORDS]
            if len(names) < 2 and not (names and any(w in BUILTIN_TYPES for w in words)):
                continue
            name = names[-1]
            if "&" in words or "[" in words:
                out[name] = "memory"
            elif "*" in words:
                out[name] = "pointer"
            elif any(w in BUILTIN_TYPES or w in self.p.scalar_types for w in words[:-1]):
                out[name] = "scalar"
            else:
                out[name] = "memory"
        return out

    def taken(self):
        """Locals whose address is taken (`&x` as a unary operator)."""
        out = set()
        t = self.toks
        for i, x in enumerate(t[:-1]):
            if x.text == "&" and x.kind == "punct" and t[i + 1].kind == "id":
                prev = t[i - 1] if i > 0 else None
                if prev is None or prev.kind == "punct" and prev.text not in (")", "]") or \
                        prev.kind == "id" and prev.text in ("return", "sizeof"):
                    out.add(t[i + 1].text)
        return out

    def walk(self, s=None):
        s = s or self.body
        yield s
        for c in (s.kids or []):
            yield from self.walk(c)
        for c in (s.then, s.els, s.body):
            if c is not None:
                yield from self.walk(c)

    def blocks(self):
        """Every block statement with its parent (None for the body) and the role it plays there."""
        out = []

        def visit(s, parent, role):
            if s.kind == "block":
                out.append((s, parent, role))
            for c in (s.kids or []):
                visit(c, s, "kid")
            if s.then is not None:
                visit(s.then, s, "then")
            if s.els is not None:
                visit(s.els, s, "els")
            if s.body is not None:
                visit(s.body, s, "body")
        visit(self.body, None, "body")
        return out

    def src(self, a, b):
        """The text of tokens a..b."""
        return self.text[self.toks[a].s:self.toks[b].e]

    # --- effects ---

    def local_kind(self, name):
        if name in self.address_taken:
            return "memory"
        return self.loc_types.get(name)

    def effects(self, a, b):
        """(local reads, local writes, names mentioned, declared names, memory read, memory written, calls,
        movable) of tokens a..b. Memory is a set of keys: the member or object a location belongs to (the name after
        the last `->` of an access path, else the path's base, with the `.` members after it: `p->a.b` is `a.b`, `pt.x`
        is `pt.x`, an unqualified
        member or global its own name), or ANY for what can't be named (a call, `*p`, a subscript, `new`)."""
        t = self.toks
        rd, wr, names, declared = set(), set(), set(), set()
        mr, mw = set(), set()
        call = False
        movable = True
        i = a
        while i <= b:
            x = t[i]
            if x.kind == "id":
                w = x.text
                names.add(w)
                if w in ("return", "break", "continue", "goto", "throw", "case", "default", "__asm", "_asm",
                         "try", "__try"):
                    movable = False
                if w in ("new", "delete"):
                    call = True
                if w in KEYWORDS and w != "this" or w in BUILTIN_TYPES:
                    i += 1
                    continue
                if i > a and t[i - 1].text in (".", "->"):
                    # a member of something a subscript or a call gave: not nameable
                    mr.add(ANY)
                    if self.is_written(i, a, b):
                        mw.add(ANY)
                    i += 1
                    continue
                i = self.access(i, a, b, rd, wr, mr, mw, names) + 1
                continue
            if x.kind == "punct":
                if x.text == "*" and self.unary(i, a):
                    mr.add(ANY)
                    if self.deref_written(i, a, b):
                        mw.add(ANY)
                if x.text == "(" and i > a and t[i - 1].text in (")", "]"):
                    call = True
            i += 1
        s = self.stmt_at(a)
        if s is not None and s.kind == "simple" and s.decl is not None and s.b == b:
            declared = set(s.decl.names)
            if not s.decl.type_scalar or any(d[2] is not None and t[d[2]].text == "(" for d in s.decl.declarators):
                # a class object: its constructor and destructor run where it stands
                if not all(d[4] for d in s.decl.declarators):
                    call = True
        if call:
            mr.add(ANY)
            mw.add(ANY)
        return rd, wr, names, declared, mr, mw, call, movable

    def access(self, i, a, b, rd, wr, mr, mw, names):
        """Record the access path that starts with identifier i (`p->a.b[k]`, `count`, `Foo::bar`, `F( x )`);
        returns its last token. Subscripts and arguments are left to the caller's scan (it resumes inside them)."""
        t = self.toks
        j = i
        while j + 2 <= b and t[j + 1].text == "::" and t[j + 2].kind == "id":
            j += 2
        base = t[i].text if j == i else self.src(i, j)
        hops = []           # (op, token index of the member or bracket)
        k = j
        while k + 1 <= b:
            n = t[k + 1].text
            if n in (".", "->") and k + 2 <= b and t[k + 2].kind == "id":
                hops.append((n, k + 2))
                names.add(t[k + 2].text)
                k += 2
            elif n == "[":
                hops.append(("[", k + 1))
                break       # the subscript's contents are scanned by the caller; the path ends here for us
            elif n == "(":
                hops.append(("(", k + 1))
                break
            else:
                break
        end = k
        after = t[k + 1].text if k + 1 <= b else ""
        if hops and hops[-1][0] in ("[", "("):
            close = self.pair[hops[-1][1]]
            after = t[close + 1].text if close + 1 <= b else ""
        before = t[i - 1].text if i > a else ""
        written = after in ASSIGN_OPS or after in ("++", "--") or before in ("++", "--")
        also_read = after in ASSIGN_OPS and after != "=" or after in ("++", "--") or before in ("++", "--")
        if hops and hops[-1][0] == "(":
            # a call: of a function, a method or through a pointer
            mr.add(ANY)
            mw.add(ANY)
        kind = self.local_kind(base)
        # the base itself
        if kind in ("scalar", "pointer") or base == "this":
            if not hops:
                if base != "this":
                    if written:
                        wr.add(base)
                        if also_read:
                            rd.add(base)
                    else:
                        rd.add(base)
                return end
            rd.add(base)
        # each `->` hop reads the pointer before it; the final location's key
        key = None
        for n, (op, at_) in enumerate(hops):
            if op == "->":
                if key is not None:
                    mr.add(key)
                key = t[at_].text
            elif op == "." and key != ANY:
                key = (base if key is None else key) + "." + t[at_].text
            elif op == "[":
                key = ANY
        if key is None:
            key = base          # a member, a global or a class-typed local, named whole
        if kind == "pointer" and hops and hops[0][0] == "[":
            key = ANY
        if hops and hops[-1][0] == "(":
            return end
        if written:
            mw.add(key)
            if also_read:
                mr.add(key)
        else:
            mr.add(key)
        return end

    def stmt_at(self, a):
        for s in self.walk():
            if s.a == a and s.kind != "block" or s.a == a and s.kind == "block":
                return s
        return None

    def unary(self, i, a):
        if i == a:
            return True
        p = self.toks[i - 1]
        return p.kind == "punct" and p.text not in (")", "]") or p.kind == "id" and p.text in ("return",)

    def compound_or_incdec(self, i, a, b):
        t = self.toks
        if i > a and t[i - 1].text in ("++", "--"):
            return True
        j = self.postfix_end(i, b)
        return j + 1 <= b and (t[j + 1].text in ("++", "--") or t[j + 1].text in ASSIGN_OPS and t[j + 1].text != "=")

    def postfix_end(self, i, b):
        """The last token of the postfix expression that starts with identifier i (member accesses, subscripts)."""
        t, j = self.toks, i
        while j + 1 <= b:
            n = t[j + 1].text
            if n in (".", "->") and j + 2 <= b and t[j + 2].kind == "id":
                j += 2
            elif n == "[":
                j = self.pair[j + 1]
            else:
                break
        return j

    def is_written(self, i, a, b):
        """Is the identifier at i the whole left side of an assignment or the operand of ++/--?"""
        t = self.toks
        if i > a and t[i - 1].text in ("++", "--"):
            return True
        nxt = t[i + 1].text if i + 1 <= b else ""
        return nxt in ASSIGN_OPS or nxt in ("++", "--")

    def deref_written(self, i, a, b):
        """A `*p = ...` or `a[i] = ...` store."""
        t = self.toks
        if t[i].text == "[":
            j = self.pair[i]
            nxt = t[j + 1].text if j + 1 <= b else ""
            return nxt in ASSIGN_OPS or nxt in ("++", "--")
        if t[i].text == "*" and self.unary(i, a) and i + 1 <= b and t[i + 1].kind == "id":
            j = self.postfix_end(i + 1, b)
            nxt = t[j + 1].text if j + 1 <= b else ""
            return nxt in ASSIGN_OPS or nxt in ("++", "--")
        return False


def independent(f, s1, s2):
    """May the adjacent statements s1, s2 change places without changing what the function does?"""
    r1, w1, n1, d1, mr1, mw1, c1, m1 = f.effects(s1.a, s1.b)
    r2, w2, n2, d2, mr2, mw2, c2, m2 = f.effects(s2.a, s2.b)
    if not (m1 and m2):
        return False
    if s1.kind in ("label", "empty", "opaque", "jump") or s2.kind in ("label", "empty", "opaque", "jump"):
        return False
    if w1 & (r2 | w2) or w2 & r1:
        return False
    if d1 & n2 or d2 & n1:
        return False
    if conflict(mw1, mr2 | mw2) or conflict(mw2, mr1):
        return False
    return True


def conflict(xs, ys):
    """May a location of xs be one of ys? Equal keys may, and a member path its own subobject's (`box` and
    `box.min`); ANY may be anything."""
    return any(x == y or x == ANY or y == ANY or x.startswith(y + ".") or y.startswith(x + ".")
               for x in xs for y in ys)


# --- text editing ------------------------------------------------------------------------------------------------------

def line_span(text, s, e):
    """The span of a statement for moving it as whole lines: from its line's start (taking the comment lines
    directly above it) to past its line's end, when it owns its lines; else its own characters."""
    ls = text.rfind("\n", 0, s) + 1
    if text[ls:s].strip():
        return s, e, False
    le = text.find("\n", e)
    le = len(text) if le < 0 else le
    rest = text[e:le].strip()
    if rest and not rest.startswith("//"):
        return s, e, False
    start = ls
    while start > 0:
        pls = text.rfind("\n", 0, start - 1) + 1
        line = text[pls:start - 1].strip()
        if line.startswith("//"):
            start = pls
        else:
            break
    return start, min(le + 1, len(text)), True


def indent_of(text, s):
    ls = text.rfind("\n", 0, s) + 1
    return re.match(r"[ \t]*", text[ls:]).group(0)


def reindent(chunk, delta):
    """Shift every line of chunk by delta tabs (delta -1 removes one tab or four spaces)."""
    out = []
    for line in chunk.split("\n"):
        if not line.strip():
            out.append(line)
        elif delta > 0:
            out.append("\t" * delta + line)
        elif line.startswith("\t"):
            out.append(line[1:])
        elif line.startswith("    "):
            out.append(line[4:])
        else:
            out.append(line)
    return "\n".join(out)


def apply_edits(text, edits):
    for s, e, r in sorted(edits, key=lambda x: (x[0], x[1]), reverse=True):
        text = text[:s] + r + text[e:]
    return text


def inner_text(f, block):
    """The lines between a block's braces, as whole lines."""
    t = f.toks
    s = f.text.find("\n", t[block.a].e)
    s = t[block.a].e if s < 0 or s > t[block.b].s else s + 1
    e = f.text.rfind("\n", 0, t[block.b].s)
    e = t[block.b].s if e < s else e + 1
    return f.text[s:e]


def stmt_text_lines(f, stmt):
    s, e, whole = line_span(f.text, f.toks[stmt.a].s, f.toks[stmt.b].e)
    return s, e, whole


# --- expressions -------------------------------------------------------------------------------------------------------

def top_level_ops(f, a, b):
    """(index, op) of the binary operators at the top level of tokens a..b."""
    t, out, k = f.toks, [], a
    while k <= b:
        x = t[k]
        if x.kind == "punct" and x.text in OPEN:
            k = f.pair[k] + 1
            continue
        if x.kind == "punct" and (x.text in PRECEDENCE or x.text in ASSIGN_OPS or x.text == ","):
            if k > a and not unary_at(f, k, a):
                out.append((k, x.text))
        k += 1
    return out


def unary_at(f, k, a):
    p = f.toks[k - 1]
    if p.kind == "punct" and p.text not in (")", "]") and p.text not in ("++", "--"):
        return True
    return p.kind == "id" and p.text in ("return", "sizeof", "case", "new", "delete")


def is_postfix(f, a, b):
    """Is a..b one postfix expression (a name, a member chain, a call, a subscript) with no operator around it?"""
    if a > b:
        return False
    if top_level_ops(f, a, b):
        return False
    t = f.toks
    if t[a].kind == "punct" and t[a].text not in ("(",):
        return False
    if t[a].kind == "id" and t[a].text in ("new", "delete", "sizeof"):
        return False
    for k in range(a, b + 1):
        if t[k].text == "?":
            return False
    if t[a].text == "(":
        return False        # a cast or a parenthesised expression: leave it alone
    return True


def negations(f, a, b):
    """Ordinary spellings of the negation of the condition a..b."""
    t = f.toks
    src = f.src(a, b)
    ops = top_level_ops(f, a, b)
    if t[a].text == "!" and is_postfix(f, a + 1, b):
        return [f.src(a + 1, b)]
    if t[a].text == "!" and t[a + 1].text == "(" and f.pair[a + 1] == b:
        return [f.src(a + 2, b - 1).strip()]
    if not ops:
        if is_postfix(f, a, b):
            out = ["!" + src]
            return out
        return ["!( %s )" % src]
    if len(ops) == 1 and ops[0][1] in NEGATED:
        k, op = ops[0]
        flipped = f.text[t[a].s:t[k].s] + NEGATED[op] + f.text[t[k].e:t[b].e]
        # `!( a < b )` is how a float comparison's negation reads (it isn't `a >= b` for a NaN); `!( a != b )` isn't
        return [flipped] if op in ("==", "!=") else [flipped, "!( %s )" % src]
    return ["!( %s )" % src]


# --- rewrites ----------------------------------------------------------------------------------------------------------

GENERATORS = None     # filled below the generators: (kind, generator)


def rewrites(f):
    """Every single rewrite of the function: (label, new text)."""
    return [(label, text) for _, label, text in rewrites_tagged(f)]


def rewrites_tagged(f):
    """Every single rewrite of the function: (kind, label, new text); kind names its generator (`swap`,
    `cmp-swap`, ...), which the guided search (tools/permute_guide.py) filters and ranks by."""
    out = []
    for kind, gen in GENERATORS:
        try:
            out.extend((kind, label, text) for label, text in gen(f))
        except (ValueError, IndexError, KeyError):
            continue
    seen, uniq = set(), []
    for kind, label, text in out:
        if text != f.text and text not in seen:
            seen.add(text)
            uniq.append((kind, label, text))
    return uniq


def where(f, s):
    """A short location for labels: the statement's first line, abbreviated."""
    line = f.text[f.toks[s.a].s:].split("\n", 1)[0].strip()
    return "%d: %s" % (at(f, s.a), line[:48])


def at(f, i):
    """The line (1-based, within the definition) of token i."""
    return f.text.count("\n", 0, f.toks[i].s) + 1


def exit_word(parent_role, f, block, parent):
    """`return` for the function body of a void function, `continue` for a loop body, else None."""
    if parent is None:
        return "return" if f.void else None
    if parent.kind in ("for", "while", "do") and parent.body is block:
        return "continue"
    return None


def block_of(f, s):
    for blk, parent, role in f.blocks():
        if s in blk.kids:
            return blk, parent
    return None, None


def rw_early_exit(f):
    out = []
    for blk, parent, role in f.blocks():
        word = exit_word(role, f, blk, parent)
        if word is None or not blk.kids:
            continue
        # forward: the block's last statement is `if ( c ) { body }` with no else
        last = blk.kids[-1]
        if last.kind == "if" and last.els is None and last.then.kind == "block" and last.then.kids:
            ind = indent_of(f.text, f.toks[last.a].s)
            body = reindent(inner_text(f, last.then), -1)
            s, e, whole = stmt_text_lines(f, last)
            if whole:
                for neg in negations(f, *last.cond):
                    new = "%sif ( %s ) {\n%s\t%s;\n%s}\n%s" % (ind, neg, ind, word, ind, body)
                    out.append(("early-exit at `%s`" % where(f, last), apply_edits(f.text, [(s, e, new)])))
        # reverse: `if ( c ) return;` (or `{ return; }`) followed by the rest of the block
        for k, s1 in enumerate(blk.kids[:-1]):
            if s1.kind != "if" or s1.els is not None:
                continue
            th = s1.then
            if th.kind == "block" and len(th.kids) == 1:
                th = th.kids[0]
            if not (th.kind == "jump" and th.word == word and th.b == th.a + 1):
                continue
            rest = blk.kids[k + 1:]
            if any(r.kind == "label" for r in rest):
                continue
            if word == "return" and any(r.kind == "simple" and r.decl is not None for r in rest) and f.lang == "c":
                continue
            ind = indent_of(f.text, f.toks[s1.a].s)
            s, _, whole = stmt_text_lines(f, s1)
            _, e, whole2 = stmt_text_lines(f, rest[-1])
            if not (whole and whole2):
                continue
            rest_text = f.text[stmt_text_lines(f, rest[0])[0]:e]
            if not rest_text.endswith("\n"):
                rest_text += "\n"
            for neg in negations(f, *s1.cond):
                new = "%sif ( %s ) {\n%s%s}\n" % (ind, neg, reindent(rest_text, 1), ind)
                out.append(("nest at `%s`" % where(f, s1), apply_edits(f.text, [(s, e, new)])))
    return out


def ends_in_jump(s):
    if s.kind == "jump":
        return True
    if s.kind == "block" and s.kids:
        return ends_in_jump(s.kids[-1])
    return False


def rw_else_return(f):
    out = []
    for blk, parent, role in f.blocks():
        for k, s1 in enumerate(blk.kids):
            if s1.kind != "if":
                continue
            # drop the else: `if ( c ) { ... return; } else { B }` -> B after the if
            if s1.els is not None and s1.els.kind == "block" and s1.then.kind == "block" and ends_in_jump(s1.then):
                t = f.toks
                then_end = t[s1.then.b].e
                body = reindent(inner_text(f, s1.els), -1)
                _, e, whole = stmt_text_lines(f, s1)
                if whole:
                    new = "\n" + body
                    out.append(("drop else at `%s`" % where(f, s1),
                                apply_edits(f.text, [(then_end, e, new)])))
            # add the else: `if ( c ) { ... return; }` followed by the rest of the block
            if s1.els is None and s1.then.kind == "block" and ends_in_jump(s1.then) and k + 1 < len(blk.kids):
                rest = blk.kids[k + 1:]
                if any(r.kind == "label" for r in rest) or any(r.kind == "simple" and r.decl for r in rest):
                    continue
                ind = indent_of(f.text, f.toks[s1.a].s)
                rs = stmt_text_lines(f, rest[0])
                re_ = stmt_text_lines(f, rest[-1])
                if not (rs[2] and re_[2]):
                    continue
                rest_text = f.text[rs[0]:re_[1]]
                if not rest_text.endswith("\n"):
                    rest_text += "\n"
                then_end = f.toks[s1.then.b].e
                new = " else {\n%s%s}\n" % (reindent(rest_text, 1), ind)
                _, e1, _ = stmt_text_lines(f, s1)
                out.append(("add else at `%s`" % where(f, s1),
                            apply_edits(f.text, [(then_end, re_[1], new)])))
    return out


def rw_if_invert(f):
    out = []
    for s in f.walk():
        if s.kind != "if" or s.els is None or s.els.kind == "if":
            continue
        if s.then.kind != "block" or s.els.kind != "block":
            continue
        t = f.toks
        a_txt = f.text[t[s.then.a].s:t[s.then.b].e]
        b_txt = f.text[t[s.els.a].s:t[s.els.b].e]
        for neg in negations(f, *s.cond):
            edits = [(t[s.cond[0]].s, t[s.cond[1]].e, neg), (t[s.then.a].s, t[s.then.b].e, b_txt),
                     (t[s.els.a].s, t[s.els.b].e, a_txt)]
            out.append(("invert if at `%s`" % where(f, s), apply_edits(f.text, edits)))
    return out


def has_top_or(f, a, b):
    return any(op in ("||", "?", ",") or op in ASSIGN_OPS for _, op in top_level_ops(f, a, b))


def rw_if_merge(f):
    out = []
    t = f.toks
    for s in f.walk():
        if s.kind != "if" or s.els is not None:
            continue
        inner = s.then
        if inner.kind == "block" and len(inner.kids) == 1:
            inner = inner.kids[0]
        if inner.kind == "if" and inner.els is None:
            ca = f.src(*s.cond)
            cb = f.src(*inner.cond)
            if has_top_or(f, *s.cond):
                ca = "( %s )" % ca
            if has_top_or(f, *inner.cond):
                cb = "( %s )" % cb
            body = inner.then
            if body.kind == "block":
                body_txt = reindent(f.text[t[body.a].s:t[body.b].e], -1 if s.then.kind == "block" else 0)
            else:
                body_txt = f.text[t[body.a].s:t[body.b].e]
            new = "if ( %s && %s ) %s" % (ca, cb, body_txt)
            out.append(("merge ifs at `%s`" % where(f, s), apply_edits(f.text, [(t[s.a].s, t[s.b].e, new)])))
        # split: `if ( a && b ) S` -> `if ( a ) { if ( b ) S }`
        ops = top_level_ops(f, *s.cond)
        if ops and all(op == "&&" for _, op in ops) and s.then.kind == "block":
            k = ops[-1][0]
            ca = f.text[t[s.cond[0]].s:t[k - 1].e]
            cb = f.text[t[k + 1].s:t[s.cond[1]].e]
            ind = indent_of(f.text, t[s.a].s)
            body = reindent(f.text[t[s.then.a].s:t[s.then.b].e], 1)
            new = "if ( %s ) {\n%s\tif ( %s ) %s\n%s}" % (ca, ind, cb, body.lstrip("\t"), ind)
            out.append(("split if at `%s`" % where(f, s), apply_edits(f.text, [(t[s.a].s, t[s.b].e, new)])))
    return out


def rw_swap(f):
    out = []
    for blk, parent, role in f.blocks():
        kids = blk.kids
        for k in range(len(kids) - 1):
            s1, s2 = kids[k], kids[k + 1]
            if not independent(f, s1, s2):
                continue
            if f.lang == "c" and (s1.decl is not None) != (s2.decl is not None):
                continue
            a1, e1, w1 = stmt_text_lines(f, s1)
            a2, e2, w2 = stmt_text_lines(f, s2)
            if w1 and w2:
                gap = f.text[e1:a2]
                new = f.text[a2:e2] + gap + f.text[a1:e1]
                out.append(("swap `%s` / `%s`" % (where(f, s1), where(f, s2)), apply_edits(f.text, [(a1, e2, new)])))
            else:
                t = f.toks
                x1, x2 = f.text[t[s1.a].s:t[s1.b].e], f.text[t[s2.a].s:t[s2.b].e]
                out.append(("swap `%s` / `%s`" % (where(f, s1), where(f, s2)),
                            apply_edits(f.text, [(t[s1.a].s, t[s1.b].e, x2), (t[s2.a].s, t[s2.b].e, x1)])))
    return out


def mentions(f, s, name):
    return any(f.toks[i].kind == "id" and f.toks[i].text == name for i in range(s.a, s.b + 1))


def plain_decl(s):
    """A single-declarator declaration without initialiser."""
    return s.kind == "simple" and s.decl is not None and len(s.decl.declarators) == 1 and \
        s.decl.declarators[0][2] is None and "static" not in s.decl.quals


def move_line(f, s, dest_before):
    """The text with statement s's lines moved to just before statement dest_before's lines (or, with
    ('end', block), before the block's closing brace's line)."""
    a, e, w = stmt_text_lines(f, s)
    if not w:
        return None
    chunk = f.text[a:e]
    if isinstance(dest_before, tuple):
        blk = dest_before[1]
        d = f.text.rfind("\n", 0, f.toks[blk.b].s) + 1
        ind_new = indent_of(f.text, f.toks[blk.b].s) + "\t"
    else:
        d, _, w2 = stmt_text_lines(f, dest_before)
        if not w2:
            return None
        ind_new = indent_of(f.text, f.toks[dest_before.a].s)
    ind_old = indent_of(f.text, f.toks[s.a].s)
    if ind_new != ind_old:
        chunk = "\n".join(ind_new + l[len(ind_old):] if l.startswith(ind_old) else l for l in chunk.split("\n"))
        if chunk.endswith(ind_new):
            chunk = chunk[:-len(ind_new)]
    if a <= d < e:
        return None
    if d < a:
        return f.text[:d] + chunk + f.text[d:a] + f.text[e:]
    return f.text[:a] + f.text[e:d] + chunk + f.text[d:]


def rw_decl_move(f):
    out = []
    for blk, parent, role in f.blocks():
        kids = blk.kids
        top = 0
        while top < len(kids) and kids[top].kind == "simple" and kids[top].decl is not None:
            top += 1
        for k, s in enumerate(kids):
            if not plain_decl(s):
                continue
            name = s.decl.names[0]
            uses = [j for j in range(k + 1, len(kids)) if mentions(f, kids[j], name)]
            if not uses:
                continue
            first = uses[0]
            # to the first use
            if first > k + 1 and f.lang != "c":
                txt = move_line(f, s, kids[first])
                if txt:
                    out.append(("move decl `%s` to its first use (line %d)" % (name, at(f, kids[first].a)), txt))
            # to the block's top (after the leading declarations)
            if k > top:
                txt = move_line(f, s, kids[top])
                if txt:
                    out.append(("move decl `%s` to its block's top" % name, txt))
            # into the nested block that holds every use
            if len(uses) == 1:
                holder = kids[uses[0]]
                inner = None
                if holder.kind in ("for", "while") and holder.body.kind == "block":
                    inner = holder.body
                    if holder.kind == "for" and any(f.toks[i].text == name for i in range(holder.a, holder.body.a)):
                        inner = None
                elif holder.kind == "if" and holder.els is None and holder.then.kind == "block" and \
                        not any(f.toks[i].text == name for i in range(holder.a, holder.then.a)):
                    inner = holder.then
                if inner is not None and inner.kids and first_is_assignment(f, inner, name):
                    ik = inner.kids
                    itop = 0
                    while itop < len(ik) and ik[itop].kind == "simple" and ik[itop].decl is not None:
                        itop += 1
                    dest = ik[itop] if itop < len(ik) else ("end", inner)
                    txt = move_line(f, s, dest)
                    if txt:
                        out.append(("move decl `%s` into the nested block" % name, txt))
        # out of a nested block: a scalar declared in a loop or if body goes to the enclosing block's top
        if parent is not None and parent.kind in ("for", "while", "if") and role in ("body", "then"):
            outer, _ = block_of(f, parent)
            if outer is None:
                continue
            for s in kids:
                if not plain_decl(s) or not s.decl.scalar():
                    continue
                name = s.decl.names[0]
                if f.loc_types.get(name) is None or sum(1 for x in f.walk() if x.kind == "simple" and x.decl
                                                        and name in x.decl.names) > 1:
                    continue
                if any(mentions(f, o, name) for o in outer.kids if o is not parent):
                    continue
                ok = outer.kids
                otop = 0
                while otop < len(ok) and ok[otop].kind == "simple" and ok[otop].decl is not None:
                    otop += 1
                dest = ok[otop] if otop < len(ok) else ("end", outer)
                if dest is parent or not isinstance(dest, tuple) and dest.a <= parent.a:
                    txt = move_line(f, s, dest if dest is not parent else parent)
                    if txt:
                        out.append(("move decl `%s` out of the nested block" % name, txt))
    return out


def first_is_assignment(f, block, name):
    """Is the first mention of name in block a plain `name = ...` statement (so its value never crosses an
    iteration)?"""
    t = f.toks
    for s in block.kids:
        if mentions(f, s, name):
            if s.kind != "simple" or s.decl is not None or t[s.a].text != name:
                return False
            k = s.a + 1
            if t[k].text == "." and f.loc_types.get(name) == "memory":
                k += 2          # a class object's member: `point.x = ...`
            return t[k].text == "=" and not any(t[i].text == name for i in range(k + 1, s.b + 1))
    return False


def rw_decl_split(f):
    out = []
    t = f.toks
    for blk, parent, role in f.blocks():
        kids = blk.kids
        top = 0
        while top < len(kids) and kids[top].kind == "simple" and kids[top].decl is not None:
            top += 1
        for k, s in enumerate(kids):
            if s.kind != "simple" or s.decl is None or len(s.decl.declarators) != 1:
                continue
            name, ni, init, end, ptr, arr, ref = s.decl.declarators[0]
            if init is None or t[init].text != "=" or not s.decl.scalar() or "const" in s.decl.quals or \
                    "static" in s.decl.quals or any(t[i].text == "const" for i in range(s.decl.tb, ni)):
                continue
            decl_txt = f.text[t[s.a].s:t[ni].e] + ";"
            assign_txt = name + " " + f.text[t[init].s:t[s.b].e]
            ind = indent_of(f.text, t[s.a].s)
            # in place: `T x;` then `x = e;`
            if f.lang != "c" or k < top:
                a, e, w = stmt_text_lines(f, s)
                if w:
                    new = "%s%s\n%s%s\n" % (ind, decl_txt, ind, assign_txt)
                    if f.lang != "c" or k + 1 >= top:
                        out.append(("split decl `%s`" % name, apply_edits(f.text, [(a, e, new)])))
            # the declaration to the block's top, the assignment where it stood
            if k > top:
                a, e, w = stmt_text_lines(f, s)
                d, _, w2 = stmt_text_lines(f, kids[top]) if top < len(kids) else (None, None, False)
                if w and w2 and top < k:
                    new_assign = "%s%s\n" % (ind, assign_txt)
                    top_ind = indent_of(f.text, t[kids[top].a].s)
                    txt = f.text[:d] + top_ind + decl_txt + "\n" + f.text[d:a] + new_assign + f.text[e:]
                    out.append(("split decl `%s` to its block's top" % name, txt))
    return out


def rw_decl_join(f):
    out = []
    t = f.toks
    for blk, parent, role in f.blocks():
        kids = blk.kids
        for k, s in enumerate(kids):
            if not plain_decl(s) or not s.decl.scalar():
                continue
            name = s.decl.names[0]
            if any(t[i].text == "[" for i in range(s.a, s.b)):
                continue
            for j in range(k + 1, len(kids)):
                x = kids[j]
                if not mentions(f, x, name):
                    continue
                if x.kind == "simple" and x.decl is None and t[x.a].text == name and t[x.a + 1].text == "=" and \
                        not any(t[i].text == name for i in range(x.a + 2, x.b + 1)):
                    if f.lang == "c" and any(kids[m].decl is None for m in range(k, j)):
                        break
                    decl_txt = f.text[t[s.a].s:t[s.b].s].rstrip()
                    a, e, w = stmt_text_lines(f, s)
                    if not w:
                        break
                    new_x = decl_txt + " " + f.text[t[x.a + 1].s:t[x.b].e]
                    out.append(("join decl `%s` with its assignment" % name,
                                apply_edits(f.text, [(a, e, ""), (t[x.a].s, t[x.b].e, new_x)])))
                break
    return out


def has_continue(f, s):
    """A `continue` that belongs to loop s (not to a loop nested in it)."""
    def visit(x):
        if x.kind == "jump" and x.word == "continue":
            return True
        if x.kind in ("for", "while", "do"):
            return False
        for c in (x.kids or []) + [c for c in (x.then, x.els, x.body) if c is not None]:
            if visit(c):
                return True
        return False
    return visit(s.body)


def rw_for_init(f):
    """`for ( int i = 0; ...)`  <->  `int i;` before the loop (or at its block's top) with `for ( i = 0; ...)`."""
    out = []
    t = f.toks
    for blk, parent, role in f.blocks():
        kids = blk.kids
        top = 0
        while top < len(kids) and kids[top].kind == "simple" and kids[top].decl is not None:
            top += 1
        for k, s in enumerate(kids):
            if s.kind != "for":
                continue
            ia, ib = s.head[0]
            if ia > ib:
                continue
            d = f.p.declaration(ia, ib + 1)
            if d is not None:
                # hoist: the declaration goes before the loop, the loop assigns
                if len(d.declarators) != 1 or d.declarators[0][2] is None or t[d.declarators[0][2]].text != "=":
                    continue
                name, ni = d.declarators[0][0], d.declarators[0][1]
                decl_txt = f.text[t[ia].s:t[ni].e] + ";"
                ind = indent_of(f.text, t[s.a].s)
                a, _, whole = stmt_text_lines(f, s)
                if not whole:
                    continue
                out.append(("for-init `%s` declared before the loop" % name,
                            f.text[:a] + ind + decl_txt + "\n" + f.text[a:t[ia].s] + f.text[t[ni].s:]))
                if k > top and top < len(kids) and f.lang != "c":
                    d0, _, w0 = stmt_text_lines(f, kids[top])
                    if w0:
                        top_ind = indent_of(f.text, t[kids[top].a].s)
                        out.append(("for-init `%s` declared at its block's top" % name,
                                    f.text[:d0] + top_ind + decl_txt + "\n" + f.text[d0:t[ia].s] +
                                    f.text[t[ni].s:]))
                continue
            # fold: `int i;` used by this loop only, the loop's init `i = e`
            if t[ia].kind != "id" or ia + 1 > ib or t[ia + 1].text != "=" or f.lang == "c":
                continue
            name = t[ia].text
            decl = next((x for x in kids[:k] if plain_decl(x) and x.decl.names == [name]), None)
            if decl is None or not decl.decl.scalar():
                continue
            others = [x for x in kids if x is not decl and x is not s and mentions(f, x, name)]
            if others:
                continue
            type_txt = f.text[t[decl.a].s:t[decl.decl.declarators[0][1]].s]
            a, e, whole = stmt_text_lines(f, decl)
            if not whole:
                continue
            out.append(("for-init `%s` declared in the loop" % name,
                        apply_edits(f.text, [(a, e, ""), (t[ia].s, t[ia].s, type_txt)])))
    return out


def rw_for_while(f):
    out = []
    t = f.toks
    for s in f.walk():
        if s.kind == "for" and s.body.kind == "block" and not has_continue(f, s):
            (ia, ib), (ca, cb), (sa, sb) = s.head
            if ia > ib or ca > cb or sa > sb:
                continue
            if f.p.declaration(ia, ib + 1) is not None:
                continue        # `for ( int i = 0; ...)`: the scope would change under VC6's rule too
            ind = indent_of(f.text, t[s.a].s)
            init, cond, step = f.src(ia, ib), f.src(ca, cb), f.src(sa, sb)
            body = inner_text(f, s.body)
            new = "%s;\n%swhile ( %s ) {\n%s%s\t%s;\n%s}" % (init, ind, cond, body, ind, step, ind)
            out.append(("for -> while at `%s`" % where(f, s), apply_edits(f.text, [(t[s.a].s, t[s.b].e, new)])))
    for blk, parent, role in f.blocks():
        kids = blk.kids
        for k in range(1, len(kids)):
            w = kids[k]
            if w.kind != "while" or w.body.kind != "block" or not w.body.kids or has_continue(f, w):
                continue
            init, step = kids[k - 1], w.body.kids[-1]
            if init.kind != "simple" or init.decl is not None or step.kind != "simple" or step.decl is not None:
                continue
            _, wi, _, _, _, _, _, _ = f.effects(init.a, init.b)
            _, ws, _, _, _, _, _, _ = f.effects(step.a, step.b)
            if not (wi & ws):
                continue
            ind = indent_of(f.text, t[init.a].s)
            a, _, w1 = stmt_text_lines(f, init)
            sa_, se_, w2 = stmt_text_lines(f, step)
            if not (w1 and w2):
                continue
            body_inner = inner_text(f, w.body)
            rel_s = sa_ - (f.text.find("\n", t[w.body.a].e) + 1)
            body_inner = body_inner[:rel_s] + body_inner[rel_s + (se_ - sa_):]
            new = "%sfor ( %s; %s; %s ) {\n%s%s}" % (ind, f.src(init.a, init.b - 1), f.src(*w.cond),
                                                     f.src(step.a, step.b - 1), body_inner, ind)
            out.append(("while -> for at `%s`" % where(f, w), apply_edits(f.text, [(a, t[w.b].e, new)])))
    return out


def conditions(f):
    """(a, b) spans of every condition: if/while/do conditions and a for's middle part."""
    for s in f.walk():
        if s.kind in ("if", "while", "do") and s.cond[0] <= s.cond[1]:
            yield s.cond
        elif s.kind == "for" and s.head[1][0] <= s.head[1][1]:
            yield s.head[1]


def condition_parts(f, a, b):
    """The operands of a condition's top-level && / || chain."""
    ops = [k for k, op in top_level_ops(f, a, b) if op in ("&&", "||")]
    if any(op not in ("&&", "||") and PRECEDENCE.get(op, 0) < 5 for _, op in top_level_ops(f, a, b)):
        return []
    parts, s = [], a
    for k in ops:
        parts.append((s, k - 1))
        s = k + 1
    parts.append((s, b))
    return parts


def rw_cmp_swap(f):
    out = []
    t = f.toks
    for ca, cb in conditions(f):
        for a, b in condition_parts(f, ca, cb):
            if t[a].text == "(" and f.pair[a] == b:
                a, b = a + 1, b - 1
            ops = top_level_ops(f, a, b)
            if len(ops) != 1 or ops[0][1] not in SWAPPED:
                continue
            k, op = ops[0]
            left, right = f.src(a, k - 1), f.src(k + 1, b)
            new = "%s %s %s" % (right, SWAPPED[op], left)
            out.append(("swap comparison %d: `%s`" % (at(f, a), f.src(a, b)), apply_edits(f.text, [(t[a].s, t[b].e, new)])))
    return out


def rw_null_test(f):
    out = []
    t = f.toks
    for ca, cb in conditions(f):
        for a, b in condition_parts(f, ca, cb):
            ops = top_level_ops(f, a, b)
            if len(ops) == 1 and ops[0][1] in ("==", "!="):
                k, op = ops[0]
                if t[b].text in ("NULL", "0") and k + 1 == b:
                    x = (a, k - 1)
                elif t[a].text in ("NULL", "0") and k - 1 == a:
                    x = (k + 1, b)
                else:
                    continue
                if not is_postfix(f, *x):
                    continue
                new = f.src(*x) if op == "!=" else "!" + f.src(*x)
                out.append(("null test %d: `%s` -> `%s`" % (at(f, a), f.src(a, b), new),
                            apply_edits(f.text, [(t[a].s, t[b].e, new)])))
            elif not ops:
                neg = t[a].text == "!"
                x = (a + 1, b) if neg else (a, b)
                if x[0] != x[1] or f.local_kind(t[x[0]].text) != "pointer" and \
                        f.loc_types.get(t[x[0]].text) != "pointer":
                    continue
                new = "%s %s NULL" % (t[x[0]].text, "==" if neg else "!=")
                out.append(("null test %d: `%s` -> `%s`" % (at(f, a), f.src(a, b), new),
                            apply_edits(f.text, [(t[a].s, t[b].e, new)])))
    return out


def simple_statements(f):
    for s in f.walk():
        if s.kind == "simple" and s.decl is None:
            yield s


def lhs_end(f, s):
    """The assignment operator's index of an expression statement `lhs op= rhs;`, or None."""
    ops = top_level_ops(f, s.a, s.b - 1)
    if ops and ops[0][1] in ASSIGN_OPS and all(op not in ASSIGN_OPS for _, op in ops[1:]):
        return ops[0][0]
    return None


def rw_compound(f):
    out = []
    t = f.toks
    for s in simple_statements(f):
        k = lhs_end(f, s)
        if k is None:
            continue
        lhs = [x.text for x in t[s.a:k]]
        rhs_a, rhs_b = k + 1, s.b - 1
        if t[k].text == "=":
            n = len(lhs)
            if [x.text for x in t[rhs_a:rhs_a + n]] != lhs:
                continue
            ops = top_level_ops(f, rhs_a, rhs_b)
            if not ops or ops[0][0] != rhs_a + n:
                continue
            op = ops[0][1]
            if op not in ("+", "-", "*", "/", "%", "|", "&", "^", "<<", ">>"):
                continue
            if any(PRECEDENCE.get(o, 0) <= PRECEDENCE[op] for _, o in ops[1:]):
                continue
            new = "%s %s= %s" % (f.src(s.a, k - 1), op, f.src(rhs_a + n + 1, rhs_b))
            out.append(("%d: `%s` -> `%s`" % (at(f, s.a), f.src(s.a, s.b - 1), new),
                        apply_edits(f.text, [(t[s.a].s, t[s.b - 1].e, new)])))
        elif t[k].text in ASSIGN_OPS:
            op = t[k].text[:-1]
            ops = top_level_ops(f, rhs_a, rhs_b)
            e = f.src(rhs_a, rhs_b)
            if any(PRECEDENCE.get(o, 0) <= PRECEDENCE.get(op, 0) for _, o in ops):
                e = "( %s )" % e
            lhs_t = f.src(s.a, k - 1)
            new = "%s = %s %s %s" % (lhs_t, lhs_t, op, e)
            out.append(("%d: `%s` -> `%s`" % (at(f, s.a), f.src(s.a, s.b - 1), new),
                        apply_edits(f.text, [(t[s.a].s, t[s.b - 1].e, new)])))
    return out


def rw_incdec(f):
    out = []
    t = f.toks
    spans = [(s.a, s.b - 1) for s in simple_statements(f)]
    spans += [s.head[2] for s in f.walk() if s.kind == "for" and s.head[2][0] <= s.head[2][1]]
    for a, b in spans:
        if t[b].text in ("++", "--") and is_postfix(f, a, b - 1) and t[a].kind == "id":
            new = t[b].text + f.src(a, b - 1)
        elif t[a].text in ("++", "--") and is_postfix(f, a + 1, b) and t[a + 1].kind == "id":
            new = f.src(a + 1, b) + t[a].text
        else:
            continue
        out.append(("%d: `%s` -> `%s`" % (at(f, a), f.src(a, b), new), apply_edits(f.text, [(t[a].s, t[b].e, new)])))
    return out


COMMUTATIVE = ("+", "*", "&", "|", "^")


def rw_commute(f):
    out = []
    t = f.toks
    spans = []
    for s in f.walk():
        if s.kind == "simple" and s.decl is None:
            k = lhs_end(f, s)
            if k is not None and t[k].text == "=":
                spans.append((k + 1, s.b - 1))
        elif s.kind == "simple" and s.decl is not None:
            for d in s.decl.declarators:
                if d[2] is not None and t[d[2]].text == "=":
                    spans.append((d[2] + 1, d[3]))
        elif s.kind == "jump" and s.word == "return" and s.b > s.a + 1:
            spans.append((s.a + 1, s.b - 1))
    for a, b in spans:
        ops = top_level_ops(f, a, b)
        if len(ops) != 1 or ops[0][1] not in COMMUTATIVE:
            continue
        k, op = ops[0]
        left, right = f.src(a, k - 1), f.src(k + 1, b)
        new = "%s %s %s" % (right, op, left)
        out.append(("commute %d: `%s`" % (at(f, a), f.src(a, b)), apply_edits(f.text, [(t[a].s, t[b].e, new)])))
    return out


def ternary_parts(f, a, b):
    """(question, colon) indices of a top-level `c ? x : y` spanning a..b, or None."""
    t = f.toks
    q = next((k for k, op in top_level_ops(f, a, b) if op == "?"), None)
    if q is None or any(op in ASSIGN_OPS or op == "," for _, op in top_level_ops(f, a, b)):
        return None
    depth, k = 0, q + 1
    while k <= b:
        x = t[k]
        if x.kind == "punct" and x.text in OPEN:
            k = f.pair[k] + 1
            continue
        if x.text == "?":
            depth += 1
        elif x.text == ":":
            if depth == 0:
                return q, k
            depth -= 1
        k += 1
    return None


def single(f, s):
    """The one statement a branch holds (a braced block of one, or the statement itself)."""
    if s.kind == "block":
        return s.kids[0] if len(s.kids) == 1 else None
    return s


def rw_ternary(f):
    """`x = c ? a : b;`  <->  `if ( c ) { x = a; } else { x = b; }`, and the same for `return`."""
    out = []
    t = f.toks
    for s in f.walk():
        ind = None
        if s.kind == "simple" and s.decl is None:
            k = lhs_end(f, s)
            if k is None or t[k].text != "=":
                continue
            parts = ternary_parts(f, k + 1, s.b - 1)
            if parts is None:
                continue
            q, c = parts
            lhs = f.src(s.a, k - 1)
            arms = ("%s = %s;" % (lhs, f.src(q + 1, c - 1)), "%s = %s;" % (lhs, f.src(c + 1, s.b - 1)))
            cond = f.src(k + 1, q - 1)
        elif s.kind == "jump" and s.word == "return" and s.b > s.a + 1:
            parts = ternary_parts(f, s.a + 1, s.b - 1)
            if parts is None:
                continue
            q, c = parts
            arms = ("return %s;" % f.src(q + 1, c - 1), "return %s;" % f.src(c + 1, s.b - 1))
            cond = f.src(s.a + 1, q - 1)
        elif s.kind == "if" and s.els is not None:
            x, y = single(f, s.then), single(f, s.els)
            if x is None or y is None:
                continue
            if x.kind == "simple" and y.kind == "simple" and x.decl is None and y.decl is None:
                kx, ky = lhs_end(f, x), lhs_end(f, y)
                if kx is None or ky is None or t[kx].text != "=" or t[ky].text != "=" or \
                        f.src(x.a, kx - 1) != f.src(y.a, ky - 1):
                    continue
                new = "%s = %s ? %s : %s;" % (f.src(x.a, kx - 1), f.src(*s.cond), f.src(kx + 1, x.b - 1),
                                             f.src(ky + 1, y.b - 1))
            elif x.kind == "jump" and y.kind == "jump" and x.word == y.word == "return" and x.b > x.a + 1 and \
                    y.b > y.a + 1:
                new = "return %s ? %s : %s;" % (f.src(*s.cond), f.src(x.a + 1, x.b - 1), f.src(y.a + 1, y.b - 1))
            else:
                continue
            out.append(("if/else -> ?: at `%s`" % where(f, s), apply_edits(f.text, [(t[s.a].s, t[s.b].e, new)])))
            continue
        else:
            continue
        ind = indent_of(f.text, t[s.a].s)
        new = "if ( %s ) {\n%s\t%s\n%s} else {\n%s\t%s\n%s}" % (cond, ind, arms[0], ind, ind, arms[1], ind)
        out.append(("?: -> if/else at `%s`" % where(f, s), apply_edits(f.text, [(t[s.a].s, t[s.b].e, new)])))
    return out


GENERATORS = (("early-exit", rw_early_exit), ("else-return", rw_else_return), ("if-invert", rw_if_invert),
              ("if-merge", rw_if_merge), ("swap", rw_swap), ("decl-move", rw_decl_move), ("decl-split", rw_decl_split),
              ("decl-join", rw_decl_join), ("for-while", rw_for_while), ("cmp-swap", rw_cmp_swap),
              ("null-test", rw_null_test), ("compound", rw_compound), ("incdec", rw_incdec), ("commute", rw_commute),
              ("ternary", rw_ternary), ("for-init", rw_for_init))


# --- the search --------------------------------------------------------------------------------------------------------

def scalar_typedefs(pre):
    """Typedef names of builtin scalars and pointers, and enum names, in the preprocessed unit."""
    out = set()
    for m in re.finditer(r"\btypedef\s+(?:unsigned\s+|signed\s+|const\s+)*(?:char|short|int|long|float|double|"
                         r"__int64|bool|void\s*\*)\s*\**\s*(\w+)\s*;", pre):
        out.add(m.group(1))
    for m in re.finditer(r"\btypedef\s+[\w:]+\s*\*\s*(\w+)\s*;", pre):
        out.add(m.group(1))
    for m in re.finditer(r"\benum\s+(\w+)\s*\{", pre):
        out.add(m.group(1))
    for m in re.finditer(r"\btypedef\s+enum\s*\w*\s*\{[^}]*\}\s*(\w+)\s*;", pre):
        out.add(m.group(1))
    return out


def normal(text):
    return re.sub(r"\s+", " ", text).strip()


class Search:
    def __init__(self, addr, jobs, out=print):
        import decomp
        import pe
        import trial
        self.decomp, self.trial, self.out = decomp, trial, out
        self.addr = addr
        unit, path, entry = trial.find_entry(addr)
        if entry is None:
            raise SystemExit("0x%X: no annotated function" % addr)
        self.unit, self.path, self.entry = unit, path, entry
        self.lines = Path(entry.path).read_text(encoding="latin-1").split("\n")
        self.first, self.last = trial.definition_span(self.lines, entry)
        if Path(entry.path).resolve() != path.resolve():
            self.last = trial.braced_end(self.lines, self.first) or self.last
        self.original = "\n".join(self.lines[self.first - 1:self.last])
        self.pre = trial.preprocess(unit, path)
        self.span = trial.preprocessed_span(self.pre, entry.path, self.first, self.last)
        if not self.span:
            raise SystemExit("the definition's lines aren't in the preprocessed unit")
        self.known = set(trial.IDENT.findall(self.pre)) | KEYWORDS
        self.img = pe.Image(decomp.target_image())
        self.scalars = scalar_typedefs(self.pre)
        self.lang = "c" if path.suffix.lower() == ".c" else "cpp"
        self.jobs = jobs
        self.work = trial.WORK / ("permute_%X_%d" % (addr, os.getpid()))
        self.n = 0
        self.compiled = 0

    def evaluate(self, texts):
        """Compile texts (a list), in parallel; results in order."""
        def one(i, text):
            d = self.work / str(i)
            try:
                return self.trial.run_variant(self.img, self.unit, self.path, self.entry, self.pre, self.known,
                                              self.span, self.lines, self.first, self.last, str(i), text, d)
            finally:
                shutil.rmtree(d, ignore_errors=True)
        idx = list(range(self.n, self.n + len(texts)))
        self.n += len(texts)
        with concurrent.futures.ThreadPoolExecutor(self.jobs) as ex:
            res = list(ex.map(one, idx, texts))
        self.compiled += len(texts)
        return res

    def close(self):
        shutil.rmtree(self.work, ignore_errors=True)


def likeness(r):
    if r.get("bytes") is None:
        return 0.0
    return difflib.SequenceMatcher(None, r["bytes"], r["retail"][:len(r["bytes"])], autojunk=False).ratio() - \
        abs(len(r["bytes"]) - len(r["retail"])) * 0.0


def run(addr, minutes=10.0, beam=8, depth=3, jobs=None, out=print, write=None, list_only=False, mode="auto",
        witness=True, focus=None):
    """Search; returns a summary dict (base, best, exact, refuted, mode, counts, compiled, seconds)."""
    import permute_guide as G
    t0 = time.time()
    se = Search(addr, jobs or os.cpu_count() or 4, out)
    try:
        f0 = Function(se.original, se.scalars, se.lang)
    except ValueError as e:
        out("0x%X: not parsed: %s" % (addr, e))
        return {"addr": addr, "error": str(e)}
    if focus is None:
        focus = G.Focus("full", reason="--mode full") if mode == "full" else G.diagnose(addr)
    try:
        priors = G.module_priors(se.unit.split("/")[0])
    except Exception:   # noqa: BLE001 - the priors only order the work
        priors = {}
    stats = {"generated": 0, "focus": 0, "style": 0}
    style_rejects = []

    def expand(chain, text, f, extra, prior, seen):
        got = []
        for kind, label, new in rewrites_tagged(f):
            key = normal(new)
            if key in seen:
                continue
            seen.add(key)
            stats["generated"] += 1
            why = G.consistency_break(se.original, new, se.lang)
            if why:
                stats["style"] += 1
                style_rejects.append((chain + (label,), why))
                continue
            ok, grow = focus.admits(kind, text, new, extra)
            if not ok:
                stats["focus"] += 1
                continue
            got.append((chain + (label,), new, extra | grow, prior + G.habit_delta(priors, kind, label)))
        return got

    seen = {normal(se.original)}
    first = expand((), se.original, f0, frozenset(), 0.0, seen)
    fallback = False
    if not first and focus.mode != "full":
        fallback = True
        out("0x%X: focus %s admits no rewrite (%s): the full set" % (addr, focus.mode, focus.reason))
        focus = G.Focus("full", reason="fallback from %s: %s" % (focus.mode, focus.reason))
        stats.update(generated=0, focus=0, style=0)
        del style_rejects[:]
        seen = {normal(se.original)}
        first = expand((), se.original, f0, frozenset(), 0.0, seen)
    singles = stats["generated"]
    if list_only:
        out("0x%X: mode %s (%s)" % (addr, focus.mode, focus.reason))
        for chain, _, _, prior in sorted(first, key=lambda c: -c[3]):
            out("  %+.2f  %s" % (prior, chain[-1]))
        for chain, why in style_rejects:
            out("  style  %s: %s" % (chain[-1], why))
        out("%d single rewrites: %d admitted, %d outside the focus, %d break the function's own style"
            % (singles, len(first), stats["focus"], stats["style"]))
        se.close()
        return {"addr": addr, "rewrites": singles, "admitted": len(first), "mode": focus.mode}
    base = se.evaluate([se.original])[0]
    if base["score"] is None:
        raise SystemExit("the source doesn't compile on the fast path: %s" % base.get("error"))
    out("0x%X %s (%s): base %.1f%s; mode %s%s (%s); %d single rewrites, %d admitted (%d outside the focus, %d "
        "break the function's style)" % (addr, se.entry.name or se.entry.decorated, se.unit, base["score"],
                                         "  exact" if base["exact"] else "", focus.mode,
                                         " (fallback)" if fallback else "", focus.reason[:120], singles, len(first),
                                         stats["focus"], stats["style"]))
    byte_seen = {base["bytes"]: ()}
    pool = []           # (score, prior, likeness, chain, text, chain focus)
    deadline = t0 + minutes * 60
    accepted, refuted = [], []
    exact_texts = set()
    level = 0
    cands = first
    frontier = None
    while level < depth and time.time() < deadline and not accepted:
        level += 1
        if frontier is not None:
            cands = []
            for chain, text, f, extra, prior in frontier:
                if f is None:
                    try:
                        f = Function(text, se.scalars, se.lang)
                    except ValueError:
                        continue
                cands.extend(expand(chain, text, f, extra, prior, seen))
        if not cands:
            break
        cands.sort(key=lambda c: -c[3])     # the module's habits first: under the time cap they compile first
        results = []
        chunk = max(se.jobs * 4, 16)
        for i in range(0, len(cands), chunk):
            if time.time() > deadline:
                break
            part = cands[i:i + chunk]
            for (chain, new, extra, prior), r in zip(part, se.evaluate([c[1] for c in part])):
                results.append((chain, new, extra, prior, r))
        fresh, neutral = [], []
        for chain, new, extra, prior, r in results:
            if r["score"] is None:
                continue
            if r.get("exact") and normal(new) not in exact_texts:
                exact_texts.add(normal(new))
                notes, bad = [], False
                if witness and len(accepted) + len(refuted) < 8:
                    import permute_witness as W
                    bad, notes = W.check(se, se.original, base, new, se.work / "witness")
                (refuted if bad else accepted).append((chain, new, r, notes))
                continue
            b = r["bytes"]
            if b == base["bytes"]:
                neutral.append((chain, new, extra, prior))
                continue
            if b in byte_seen and len(byte_seen[b]) <= len(chain):
                continue
            byte_seen[b] = chain
            fresh.append((r["score"], prior, likeness(r), chain, new, extra))
        pool.extend(fresh)
        pool.sort(key=lambda x: (-x[0], -x[1], -x[2], len(x[3])))
        out("  level %d: %d variants compiled, %d distinct codes; best %.1f  (%.0f s)" % (
            level, len(results), len(fresh), pool[0][0] if pool else base["score"], time.time() - t0))
        frontier = [(c, n, None, e, p) for s, p, l, c, n, e in pool if len(c) == level][:beam]
        k = max(1, beam // 2)
        neutral.sort(key=lambda c: -c[3])
        frontier += [(c, n, None, e, p) for c, n, e, p in neutral[::max(1, len(neutral) // k)][:k]]
        if not frontier:
            break
    secs = time.time() - t0
    out("  %d compiles in %.0f s (%.0f a minute); generated %d, %d outside the focus, %d break the style" % (
        se.compiled, secs, se.compiled / secs * 60 if secs else 0, stats["generated"], stats["focus"],
        stats["style"]))
    for chain, new, r, notes in refuted:
        out("  REFUTED exact: " + " + ".join(chain))
        for n in notes:
            out("      " + n)
    for chain, new, r, notes in accepted[:3]:
        out("  EXACT (masked): " + " + ".join(chain))
        for n in notes:
            out("      witness " + n)
        out(diff_text(se.original, new))
    if not accepted:
        for s, p, l, chain, new, e in pool[:5]:
            out("  %5.1f  %+.2f  %s" % (s, p, " + ".join(chain)))
    if write:
        wd = Path(write)
        wd.mkdir(parents=True, exist_ok=True)
        best = [(c, n) for c, n, r, _ in accepted] + [(c, n) for c, n, r, _ in refuted] + \
            [(c, n) for s, p, l, c, n, e in pool[:5]]
        for i, (c, n) in enumerate(best):
            with open(wd / ("%X_%d.cpp" % (addr, i)), "w", encoding="latin-1", newline="") as fh:
                fh.write(n + "\n")
        out("  wrote %d variants under %s" % (len(best), wd))
    se.close()
    return {"addr": addr, "base": base["score"], "mode": focus.mode, "fallback": fallback, "reason": focus.reason,
            "singles": singles, "admitted": len(first), "generated": stats["generated"],
            "focus_cut": stats["focus"], "style_cut": stats["style"],
            "best": 100.0 if accepted else max([base["score"]] + [p[0] for p in pool[:1]]),
            "best_chain": accepted[0][0] if accepted else (pool[0][3] if pool else ()),
            "best_text": accepted[0][1] if accepted else (pool[0][4] if pool else None),
            "exact": [(c, n, notes) for c, n, r, notes in accepted],
            "refuted": [(c, n, notes) for c, n, r, notes in refuted],
            "compiled": se.compiled, "seconds": secs}


def diff_text(a, b):
    return "\n".join("    " + l.rstrip("\n") for l in difflib.unified_diff(a.split("\n"), b.split("\n"), "source",
                                                                           "variant", n=1, lineterm=""))


def main(argv=None, out=print):
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("addr", nargs="*", help="annotated functions (0x...)")
    ap.add_argument("--minutes", type=float, default=10.0, help="time cap per function (default 10)")
    ap.add_argument("--beam", type=int, default=8, help="distinct results carried to the next level (default 8)")
    ap.add_argument("--depth", type=int, default=3, help="rewrites combined at most (default 3)")
    ap.add_argument("--jobs", type=int, default=os.cpu_count() or 4)
    ap.add_argument("--list", action="store_true", help="print the single rewrites and stop")
    ap.add_argument("--write", help="directory for the exact and best variants")
    ap.add_argument("--mode", choices=("auto", "full"), default="auto",
                    help="auto (default): the diagnosis picks the rewrites (tools/permute_guide.py); full: v1's set")
    ap.add_argument("--no-witness", action="store_true", help="don't check exact candidates against AnimOnly and "
                                                                "the sibling builds (tools/permute_witness.py)")
    ap.add_argument("--group", help="a card group (hdr-*): permute the header definitions its members share")
    ap.add_argument("--shared", action="append", metavar="HEADER[:NAME]",
                    help="with --group or several addresses: the shared header (and definition) to permute")
    ap.add_argument("--json", help="append each function's summary to this file (one JSON object a line)")
    a = ap.parse_args(argv)
    if a.group or a.shared:
        import permute_group
        res = permute_group.run(a.addr, a.group, a.shared, a.minutes, a.beam, min(a.depth, 2), a.jobs, out,
                                a.write)
        if a.json:
            write_json(a.json, res)
        return 0
    if not a.addr:
        ap.error("name a function, or --group")
    for x in a.addr:
        try:
            res = run(int(x, 16), a.minutes, a.beam, a.depth, a.jobs, out, a.write, a.list, a.mode,
                      not a.no_witness)
        except SystemExit as e:
            out("0x%X: %s" % (int(x, 16), e))
            res = {"addr": int(x, 16), "error": str(e)}
        if a.json:
            write_json(a.json, res)
    return 0


def write_json(path, res):
    import json
    with open(path, "a", encoding="utf-8") as fh:
        fh.write(json.dumps(res, default=list) + "\n")


if __name__ == "__main__":
    sys.exit(main())
