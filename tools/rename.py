"""Rename a class's member, method, virtual slot, nested enum constant or a method's parameter across src/, then prove
it byte-neutral.

    python tools/rename.py TGObject::VirtualSlot08 NewPythonShadow --dry-run   # what would change, and what is unsure
    python tools/rename.py ShipClass::unknown1C alertLevel                    # rename, then `c2il changed --rev HEAD`
    python tools/rename.py "ShipClass::SetSpeed(arg1)" speed                  # a parameter of one method
    python tools/rename.py TGObject::id objectID -v --no-check                # list every site, skip the IL check
    python tools/rename.py SortedArray TGSortedList --class                   # a class's own name

Token level, not a parser. Each source file under src/ (.h .hpp .inl .c .cpp) is read with comments and literals
blanked (names.blank); every whole-word occurrence of the old name is then one of:

- renamed: `X::old` with X in the family; a bare use inside a family class's body or one of its out-of-line member
  functions (`X::f(...) { ... old ... }`, constructor initialiser lists included); `expr->old` / `expr.old` whose
  object type resolves to a family class (`this`, a local, a parameter, a member, a global, a cast `(T *)`, a call's
  declared return type, chains of these; `NiPointer<T>` and `TPtr` read as T); a member access whose type doesn't
  resolve when no class outside the family declares the name (marked `inferred`);
- left alone: the same name on another class (qualified by it, inside its body or methods, or through an object of
  that type), or a bare use outside any family scope (a global, a free function's local);
- ambiguous, listed for the worker to settle: a member access whose type doesn't resolve while another class
  declares the name too, and a bare use inside a family scope that a local or parameter of that name may shadow.

A local or parameter shadows the name from its declaration on: a type word at the start of a statement (after `;`,
`{`, `}` or a `for`/`catch` parenthesis) or of a parameter, then the name. `a * name` and `a & name` elsewhere are
expressions. A member pointer to a function (`void ( X::*name )( int )`, or through a typedef) is a data member; its
uses `( this->*name )( ... )`, `( p->*p->name )( ... )` and `&X::method` are ordinary sites. The enumerators of an
enum nested in the class are its names (`X::VALUE`, or bare inside the family).

An object's type follows typedefs and class templates: `TGSortedList<SetClass, char *> sets` is an instance of
TGSortedList (so `sets.GetItem( name )` is TGSortedList's), and a member typed by the template's own parameter reads
as the argument (`T *GetItem( KEY )` on that instance returns a SetClass); `NiPointer<T>` reads as T.

With --class the target is a class's own name: every whole token of it in code and comments (refused when the new
name appears anywhere already), the decorated names of annotations (`??0?$Old@...`, `?f@Old@@`, `PAVOld@@`) and the
include guard of its header when the guard spells the name (`__OLD_H__`); file names and #include lines are printed
for the worker.

The family is the class that declares the name (the nearest of the given class and its bases) and every class
derived from it. A virtual is renamed from the topmost base that declares it, with every override below; a data
member or non-virtual method leaves out a derived class that redeclares the name (a shadow), and its subclasses.
A parameter (`Class::Method(param)`) is renamed in Class's own declarations and definitions of Method only.

Also renamed: `X::old` written in comments (X in the family), and the decorated names of FUNCTION/DATA annotations
(`?old@X@@...`). String literals never change (they are evidence). Only src/ is written: config/, build/, orig/,
upstream/ and cards/ never are; mentions in config/ (symbols.txt, vtables.txt, exceptions.md) are printed for the
worker to settle by hand. The rename is refused when a family class or a base already declares the new name.
It is refused as well when the new name would be captured: a member renamed to the name of a parameter or local of
a function that uses it bare (`unknown10 = needUpdate` would become `needUpdate = needUpdate`), or a parameter renamed
to a name its function already uses bare (a member it writes). The sites are listed; rename the parameter or local
first (`name_`), or pass --force. The IL check can't be relied on for these: an inline nothing calls has no code.
Unless --no-check or --dry-run, `c2il changed --rev HEAD` runs afterwards: every unit the edit reaches must read
`identical`, `same code`, `same object` (its code IL differs, its object doesn't) or `reordered`; a renamed method changes a decorated name, which the build's relocations check. When a
unit reads `different` or `error` (or the check is interrupted), the units are listed and every file the rename wrote
is restored to its content before it (kept in memory; other uncommitted edits are left alone), exit 1; --keep leaves
the failed rename in the tree for inspection. --no-check prints that the rename was not checked.

A writing run holds build/rename.lock in the worktree (its pid, start time and target) from the scan to the end of the
check: a second run in the same worktree is refused while the first is alive (each would otherwise restore the files
it wrote, undoing the other's rename); a lock whose process is gone is taken over. --dry-run takes no lock.
"""
import argparse
import bisect
import collections
import os
import re
import sys
import time
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import names  # noqa: E402

SOURCE_SUFFIXES = (".h", ".hpp", ".inl", ".c", ".cpp")
KEYWORDS = {"return", "delete", "new", "case", "else", "goto", "throw", "sizeof", "typedef", "using", "namespace",
            "operator", "if", "while", "for", "switch", "do", "public", "private", "protected", "class", "struct",
            "union", "enum", "template", "typename", "virtual", "static", "const", "inline", "extern", "volatile",
            "mutable", "unsigned", "signed", "register", "friend", "explicit", "this", "default"}
QUALIFIERS = {"virtual", "static", "const", "inline", "mutable", "volatile", "extern", "explicit", "struct", "class",
              "union", "enum", "unsigned", "signed", "register", "__cdecl", "__stdcall", "__fastcall", "__thiscall"}
COMMENT_OR_LITERAL = re.compile(r'(//[^\n]*|/\*.*?\*/)|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'', re.S)
ANNOTATION_LINE = re.compile(r"^[ \t]*//[ \t]*(?:FUNCTION|DATA):[^\n]*", re.M)
METHOD_HEAD = re.compile(r"\b(\w+)\s*::\s*(~?\w+|operator\s*[^\s(]+)\s*\(")
# A type: qualifiers, its word, and a template's arguments (one level of nesting): groups (name, arguments).
TYPE_WORD = (r"(?:(?:const|volatile|struct|class|unsigned|signed)\s+)*(\w+)"
             r"(?:\s*<((?:[^<>;{}()]|<[^<>;{}()]*>)*)>)?")
POINTER_TEMPLATES = {"NiPointer"}   # a smart pointer reads as the class it points to


# ---------------------------------------------------------------------------
# scanning

def statements(body):
    """[(name, virtual, function, statement)] of the declarations at a class body's own depth: inline function
    bodies, nested types and initialisers skipped; typedefs, friends, enums and nested types left out."""
    out, stmts = [], []
    i, start, paren = 0, 0, 0
    while i < len(body):
        c = body[i]
        if c == "(":
            paren += 1
        elif c == ")":
            paren -= 1
        elif c == "{" and paren == 0:
            j = names.match_brace(body, i)
            head = body[start:i]
            if "(" in head:
                stmts.append(head)   # an inline function: its body ends the statement
                i = start = j + 1
                continue
            i = j + 1
            continue
        elif c == ";" and paren == 0:
            stmts.append(body[start:i])
            start = i + 1
        elif c == ":" and paren == 0 and re.search(r"\b(?:public|protected|private)\s*$", body[start:i]):
            start = i + 1
        i += 1
    for s in stmts:
        s = " ".join(s.split())
        e = re.match(r"(?:typedef\s+)?enum\b[^{]*\{(.*)\}", s)
        if e:   # a nested enum: its enumerators are the class's names (`Class::VALUE`)
            for part in e.group(1).split(","):
                m = re.match(r"\s*(\w+)", part)
                if m:
                    out.append((m.group(1), False, False, "enum " + part.strip()))
            continue
        if not s or re.match(r"(?:typedef|friend|enum|using|template|class|struct|union)\b", s):
            continue
        virtual = bool(re.match(r"(?:static\s+|inline\s+)*virtual\b", s))
        if "(" in s:
            # a pointer to function, or to member function: `void (*name)( int );`, `void ( X::*name )( int );`
            p = re.match(r"[^(]*\(\s*(?:\w+\s*::\s*)?[*&]\s*(\w+)\s*\)\s*\(", s)
            if p:
                out.append((p.group(1), False, False, s))
                continue
            m = re.search(r"(~?\w+|operator\s*\S+?)\s*\(", s)
            head = s[:m.start()] if m else ""
            if m and "(" not in head:
                out.append((m.group(1), virtual, True, s))
            continue
        decl = re.sub(r"\[[^\]]*\]|=.*$|:\s*\w+\s*$", "", s)
        for part in decl.split(","):
            m = re.search(r"(\w+)\s*$", part)
            if m and m.group(1) not in KEYWORDS and not re.fullmatch(r"int|char|long|short|float|double|bool|void",
                                                                       m.group(1)):
                out.append((m.group(1), False, False, s))
    return out


def split_args(args):
    """A template's argument list split at its own commas, each argument cleaned to its type word(s):
    `SetClass, char *` -> ['SetClass', 'char']."""
    out, depth, cur = [], 0, ""
    for c in args:
        if c == "," and depth == 0:
            out.append(cur)
            cur = ""
            continue
        depth += {"<": 1, ">": -1}.get(c, 0)
        cur += c
    out.append(cur)
    clean = []
    for a in out:
        a = re.sub(r"\b(?:const|volatile|struct|class|typename)\b|[*&]", " ", a)
        clean.append("".join(a.split()))
    return [a for a in clean if a]


def type_name(name, args):
    """The type string of a type word and its template arguments (None for none): `NiPointer<T>` reads as T, any
    other template keeps its arguments, `TGSortedList<SetClass,char>`."""
    if args is None:
        return name
    parts = split_args(args)
    if name in POINTER_TEMPLATES and parts:
        return parts[0]
    return "%s<%s>" % (name, ",".join(parts))


def split_type(t):
    """(base word, [arguments]) of a type string."""
    m = re.fullmatch(r"([~?]?\w+)\s*(?:<(.*)>)?", t or "")
    if not m:
        return t, []
    return m.group(1), split_args(m.group(2)) if m.group(2) is not None else []


def bare(t):
    """A type string's class word, without its template arguments or a guess's `~`."""
    return split_type(t)[0].lstrip("~?") if t else t


def type_of_statement(stmt, name):
    """The class-like type a declaration statement gives `name` (`TGObject *` -> TGObject, `NiPointer<T>` -> T,
    `TGSortedList<SetClass, char *>` -> TGSortedList<SetClass,char>), or None."""
    m = re.search(r"\b%s\b" % re.escape(name), stmt)
    head = (stmt[:m.start()] if m else stmt).rstrip(" \t*&")
    head = re.sub(r"(?:\b(?:const|volatile)\s*)+$", "", head).rstrip(" \t*&")
    args = None
    if head.endswith(">"):
        depth, k = 0, len(head) - 1
        while k >= 0:
            depth += {">": 1, "<": -1}.get(head[k], 0)
            if depth == 0:
                break
            k -= 1
        args, head = head[k + 1:-1], head[:k].rstrip()
    w = re.search(r"(\w+)$", head)
    if not w or w.group(1) in KEYWORDS or w.group(1) in QUALIFIERS:
        return None
    return type_name(w.group(1), args)


class Tree:
    """The source files under root/src, blanked, with their classes and out-of-line member functions."""

    def __init__(self, root):
        self.root = Path(root)
        self.raw, self.code = {}, {}
        for p in sorted((self.root / "src").rglob("*")):
            if p.suffix.lower() in SOURCE_SUFFIXES and p.is_file():
                with open(p, encoding="latin-1", newline="") as f:
                    self.raw[p] = f.read()
                self.code[p] = names.blank(self.raw[p])
        self.bodies = collections.defaultdict(list)   # class -> [(path, start, end)]
        self.bases = {}
        self.decls = collections.defaultdict(dict)    # class -> {name: [(virtual, function, statement)]}
        self.spans = {}                                # path -> [(start, end, class)] class bodies
        self.defs = {}                                 # path -> [(start, open paren, end, class, method)]
        for p, code in self.code.items():
            spans = []
            for name, bases, s, e in names.class_bodies(code):
                spans.append((s, e, name))
                self.bodies[name].append((p, s, e))
                if bases and name not in self.bases:
                    self.bases[name] = bases
                for n, virtual, function, stmt in statements(code[s:e]):
                    self.decls[name].setdefault(n, []).append((virtual, function, stmt))
            self.spans[p] = spans
            self.defs[p] = self.method_defs(code)
        self.typedefs = self.typedef_types()
        self.tparams = self.template_params()
        self.globals = self.global_types()

    @staticmethod
    def method_defs(code):
        out = []
        for m in METHOD_HEAD.finditer(code):
            close = match_paren(code, m.end() - 1)
            k = close + 1
            rest = code[k:k + 400]
            t = re.match(r"\s*(?:const\b\s*)?(?:throw\s*\([^)]*\)\s*)?", rest)
            k += t.end()
            if k < len(code) and code[k] == ":" and code[k:k + 2] != "::":   # a constructor's initialiser list
                depth = 0
                while k < len(code) and not (code[k] == "{" and depth == 0) and code[k] != ";":
                    depth += {"(": 1, ")": -1}.get(code[k], 0)
                    k += 1
            if k < len(code) and code[k] == "{":
                out.append((m.start(), m.end() - 1, names.match_brace(code, k), m.group(1), m.group(2)))
        return out

    def typedef_types(self):
        """name -> type string of every `typedef T name;` (file or class scope; a pointer typedef reads as T)."""
        out = {}
        pat = re.compile(r"\btypedef\s+" + TYPE_WORD + r"\s*[*&\s]*(\w+)\s*;")
        for code in self.code.values():
            for m in pat.finditer(code):
                if m.group(1) not in KEYWORDS:
                    out.setdefault(m.group(3), type_name(m.group(1), m.group(2)))
        return out

    def template_params(self):
        """class -> [parameter names] of each class template (`template <class T, class KEY> class X {`)."""
        out = {}
        for p, code in self.code.items():
            for s, e, name in self.spans[p]:
                head = code[max(0, s - 400):s]
                m = re.search(r"template\s*<([^<>]*)>\s*(?:class|struct)\s+%s\b[^;{}]*\{$" % re.escape(name), head)
                if m and name not in out:
                    out[name] = [re.search(r"(\w+)\s*(?:=[^,]*)?$", a.strip()).group(1)
                                 for a in m.group(1).split(",") if re.search(r"\w", a)]
        return out

    def global_types(self):
        """name -> {type} of the declarations at file scope (outside every brace)."""
        out = collections.defaultdict(set)
        pat = re.compile(r"(?:^|;|\})\s*(?:extern\s+|static\s+)*" + TYPE_WORD + r"\s*[*&\s]\s*[*&\s]*(\w+)\s*"
                         r"(?:\[[^\]]*\]\s*)?[;=]")
        for p, code in self.code.items():
            depth0 = top_level(code)
            for m in pat.finditer(code):
                if depth0(m.start(3)):
                    if m.group(1) not in KEYWORDS:
                        out[m.group(3)].add(type_name(m.group(1), m.group(2)))
        return out

    # hierarchy -------------------------------------------------------------

    def ancestors(self, cls):
        return names.ancestors(bare(cls), self.bases)

    def subclasses(self, cls):
        return names.sub_classes(cls, self.bases)

    def declares(self, cls, name):
        return name in self.decls.get(cls, {})

    def is_virtual(self, cls, name):
        return any(v for v, _, _ in self.decls.get(cls, {}).get(name, []))

    def member_type(self, cls, name):
        """The type of member (or method's return) `name` as cls or its nearest base declares it. cls may be a
        template instance (`TGSortedList<SetClass,char>`): a type naming the template's own parameter reads as its
        argument (`T *GetItem( KEY )` -> SetClass); a parameter left over (a base's) reads as a guess, `~` and the
        first argument."""
        cls = self.resolve(cls)
        base, args = split_type(cls)
        for c in self.ancestors(base):
            params = self.tparams.get(c, [])
            for _, _, stmt in self.decls.get(c, {}).get(name, []):
                t = type_of_statement(stmt, name)
                if not t:
                    continue
                if c == base and args and params:
                    mapping = dict(zip(params, args))
                    t = re.sub(r"\b\w+\b", lambda w: mapping.get(w.group(0), w.group(0)), t)
                elif bare(t) in params:
                    return ("~" + args[0]) if args else None
                return t
        return None

    def resolve(self, t):
        """A type string with typedefs followed (a few levels)."""
        for _ in range(6):
            if t in self.typedefs:
                t = self.typedefs[t]
            else:
                break
        return t

    def class_of_type(self, t):
        """A type string as a class of the tree: T (with its template arguments, when it has some), NiPointer<T>
        already unwrapped, TPtr -> T, a typedef followed; a template outside the tree reads as a guess, `~` and its
        first argument's class (a container's element)."""
        if t is None:
            return None
        if t.startswith("~"):
            inner = self.class_of_type(t[1:])
            return "~" + bare(inner) if inner else None
        t = self.resolve(t)
        base, args = split_type(t)
        if base in self.bodies:
            return t
        if base.endswith("Ptr") and base[:-3] in self.bodies:
            return base[:-3]
        if args:
            inner = self.class_of_type(args[0])
            return "~" + bare(inner) if inner else None
        return None


def match_paren(code, i):
    """Index of the ')' closing the '(' at i."""
    depth = 0
    while i < len(code):
        if code[i] == "(":
            depth += 1
        elif code[i] == ")":
            depth -= 1
            if depth == 0:
                return i
        i += 1
    return len(code) - 1


def match_back(code, i, open_c, close_c):
    """Index of the opening bracket matching the closing one at i."""
    depth = 0
    while i >= 0:
        if code[i] == close_c:
            depth += 1
        elif code[i] == open_c:
            depth -= 1
            if depth == 0:
                return i
        i -= 1
    return 0


CONTROL = {"if", "while", "for", "switch", "catch", "return", "sizeof"}


def enclosing_function(code, pos, lo):
    """For a position inside a class body or an out-of-line member function starting at lo: ('params', open paren)
    when it lies in a declaration's parameter list, ('body', open paren of its parameter list) when it lies in a
    function body (inline or not), else None."""
    i, paren, brace, outer_paren = pos - 1, 0, 0, None
    while i >= lo:
        c = code[i]
        if c == ")":
            paren += 1
        elif c == "(":
            if paren:
                paren -= 1
            else:
                outer_paren = i
        elif c == "}":
            brace += 1
        elif c == "{":
            if brace:
                brace -= 1
            else:
                head = code[max(lo, i - 400):i]
                m = re.search(r"\)\s*(?:const\s*)?(?::[^{};]*)?$", head)
                if m:
                    close = i - len(head) + m.start()
                    o = match_back(code, close, "(", ")")
                    name = re.search(r"(~?\w+)\s*$", code[max(lo, o - 80):o])
                    if name and name.group(1) not in CONTROL:
                        return "body", o
                outer_paren = None   # a plain block: parentheses around it belong to a statement
        i -= 1
    if outer_paren is not None and re.fullmatch(r"\(\s*(?:\w+\s*::\s*)?[*&]\s*", code[outer_paren:pos]):
        return None   # the declarator of a pointer to function or member function: `void ( X::*name )( int )`
    if outer_paren is not None and re.search(r"\w\s*$", code[max(lo, outer_paren - 80):outer_paren]):
        return "params", outer_paren
    return None


def top_level(code):
    """A function telling whether a position lies outside every brace."""
    marks, depth = [], 0
    for m in re.finditer(r"[{}]", code):
        depth += 1 if m.group(0) == "{" else -1
        marks.append((m.start(), depth))
    starts = [p for p, _ in marks]

    def at(pos):
        k = bisect.bisect_left(starts, pos) - 1
        return k < 0 or marks[k][1] <= 0
    return at


# ---------------------------------------------------------------------------
# the rename

class Renamer:
    def __init__(self, tree, cls, old, new, param_of=None):
        self.t, self.cls, self.old, self.new, self.param_of = tree, cls, old, new, param_of
        self.edits = collections.defaultdict(dict)   # path -> {pos: (length, kind)}
        self.ambiguous = []                         # (path, pos, why)
        self.other = collections.Counter()          # class or scope -> sites left alone
        self.notes = []

    # family -----------------------------------------------------------------

    def family(self):
        t, old = self.t, self.old
        if self.cls not in t.bodies:
            raise SystemExit("no class %s in src/" % self.cls)
        chain = [c for c in t.ancestors(self.cls) if t.declares(c, old)]
        if not chain:
            raise SystemExit("%s (and its bases) declares no %s" % (self.cls, old))
        owner = chain[0]
        virtual = any(t.is_virtual(c, old) for c in chain)
        if virtual:
            root = chain[-1]
            fam = {root} | t.subclasses(root)
            kind = "virtual"
        else:
            root = owner
            fam = {root}
            todo = [root]
            subs = collections.defaultdict(set)
            for c, bs in t.bases.items():
                for b in bs:
                    subs[b].add(c)
            while todo:
                for c in subs.get(todo.pop(), ()):
                    if c in fam:
                        continue
                    if t.declares(c, old):
                        self.notes.append("%s redeclares %s (a shadow): left out with its subclasses" % (c, old))
                        continue
                    fam.add(c)
                    todo.append(c)
            function = any(f for c in chain for _, f, _ in t.decls[c][old])
            enum = all(st.startswith("enum ") for c in chain for _, _, st in t.decls[c][old])
            kind = "method" if function else "enum constant" if enum else "data member"
        if root != self.cls:
            self.notes.append("%s is declared by %s: renaming from there" % (old, root))
        clash = sorted(c for c in fam | set(t.ancestors(root)) if t.declares(c, self.new))
        self.root, self.fam, self.kind, self.clash = root, fam, kind, clash
        self.elsewhere = sorted(c for c, d in t.decls.items() if old in d and c not in fam)
        return fam

    # sites ------------------------------------------------------------------

    def context(self, path, pos):
        """(class, def, start) of the innermost scope around pos: a class body or an out-of-line member function."""
        best, best_start = (None, None), -1
        for s, e, name in self.t.spans[path]:
            if s <= pos <= e and s > best_start:
                best, best_start = (name, None), s
        for d in self.t.defs[path]:
            if d[0] <= pos <= d[2] and d[0] > best_start:
                best, best_start = (d[3], d), d[0]
        return best + (best_start,)

    def local_decl(self, code, start, pos, name, params=False):
        """True when a declaration of `name` (a local or a parameter) starts in code[start:pos + 1]: a type word
        (maybe qualified, maybe with a template's `<...>`), maybe `*` or `&`, the name, then `;`, `=`, `,`, `)`, `[`
        or a constructor's `(`. A declaration begins a statement: its type follows `;`, `{`, `}` or the `(` of a
        `for` or `catch`; in a parameter list (params) the list's `(` or a `,`. Anywhere else `a * name` or
        `a & name` is an expression (a product, a mask), which says nothing about the name."""
        pat = re.compile(r"\b(\w+)(?:\s*<[^;{}()]*>)?\s*[*&]*\s*\b(%s)\s*(?:[;=,)\[]|\(\s*\w)" % re.escape(name))
        lead = re.compile(r"(?:%s)\s*(?:(?:const|volatile|unsigned|signed|struct|class|union|enum|static|register)"
                          r"\s+)*(?:\w+\s*::\s*)*$" % (r"[(,]" if params else r"[;{}]|\b(?:for|catch)\s*\("))
        for m in pat.finditer(code, start, min(len(code), pos + len(name) + 80)):
            if m.start(2) > pos:
                break
            w = m.group(1)
            if w in KEYWORDS or re.match(r"\d", w) or code[m.end(2):m.end(2) + 2] == "==":
                continue
            if lead.search(code[max(start, m.start() - 160):m.start()]):
                return True
        return False

    def ident_type(self, path, pos, name, cls, lo):
        """The class an identifier names an object of, at pos: `this`, a local or parameter, a member, a global."""
        t, code = self.t, self.t.code[path]
        if name == "this":
            return cls
        scope = enclosing_function(code, pos, lo)
        if scope is not None:   # a local or a parameter of the function around pos, member or free
            pat = re.compile(r"(?:^|[(,;{}])\s*" + TYPE_WORD + r"\s*[*&\s]\s*[*&\s]*\b%s\s*(?:[;=,)\[])"
                             % re.escape(name), re.M)
            found = None
            for m in pat.finditer(code, scope[1], pos):
                if m.group(1) in KEYWORDS:
                    continue   # `delete name;`, `return name;`: a statement, not a declaration of the name
                found = type_name(m.group(1), m.group(2))
            if found:
                return t.class_of_type(found) or ("?" + found)
        if cls is not None:
            mt = t.member_type(cls, name)
            if mt:
                return t.class_of_type(mt) or ("?" + mt)
        g = t.globals.get(name)
        if g and len(g) == 1:
            only = next(iter(g))
            return t.class_of_type(only) or ("?" + only)
        return None

    def expr_type(self, path, j, cls, lo, depth=0):
        """The class of the object expression ending just before code[j] (`->` or `.` follows it), or None,
        '?type' for a type that isn't a class of the tree, or '~Class' for a guess (a container's element)."""
        code = self.t.code[path]
        k = j - 1
        while k >= 0 and code[k].isspace():
            k -= 1
        if k < 0 or depth > 6:
            return None
        if code[k] == "]":
            return self.expr_type(path, match_back(code, k, "[", "]"), cls, lo, depth + 1)
        if code[k] == ")":
            o = match_back(code, k, "(", ")")
            inner = code[o + 1:k]
            cast = re.match(r"\s*\(\s*" + TYPE_WORD + r"\s*\*\s*\)", inner)
            if cast:
                c = type_name(cast.group(1), cast.group(2))
                return self.t.class_of_type(c) or ("?" + c)
            new = re.fullmatch(r"\s*new\s+(\w+)\s*(?:\(.*\))?\s*", inner, re.S)
            if new:
                return self.t.class_of_type(new.group(1)) or ("?" + new.group(1))
            pre = code[max(0, o - 120):o]
            sc = re.search(r"\w+_cast\s*<\s*" + TYPE_WORD + r"\s*\*\s*>\s*$", pre)
            if sc:
                c = type_name(sc.group(1), sc.group(2))
                return self.t.class_of_type(c) or ("?" + c)
            call = re.search(r"(\w+)\s*$", pre)
            if call and call.group(1) not in KEYWORDS:   # a call: its declared return type
                fn = call.group(1)
                fstart = o - (len(pre) - call.start(1))
                q = re.search(r"(\w+)\s*::\s*$", code[max(0, fstart - 80):fstart])
                if q:
                    owner = q.group(1)
                elif re.search(r"(?:->|\.)\s*$", code[max(0, fstart - 4):fstart]):
                    op = fstart - 1
                    while code[op].isspace():
                        op -= 1
                    op = op - 1 if code[op] == ">" else op
                    owner = self.expr_type(path, op, cls, lo, depth + 1)
                else:
                    owner = cls
                owner = owner.lstrip("~") if owner else owner
                if owner and not owner.startswith("?"):
                    rt = self.t.member_type(owner, fn)
                    if rt:
                        return self.t.class_of_type(rt) or ("?" + rt)
                    if not any(fn in self.t.decls.get(c, {}) for c in self.t.ancestors(owner)):
                        # a method the class doesn't have: a container's element access through its template
                        # argument (`list.GetAt( i )->`, the argument already read as the type): a guess
                        args = split_type(owner)[1]
                        return "~" + (bare(self.t.class_of_type(args[0]) or args[0]) if args else bare(owner))
                return None
            return self.expr_type(path, k, cls, lo, depth + 1) if inner.strip() else None
        m = re.search(r"(\w+)\s*$", code[max(0, k - 80):k + 1])
        if not m:
            return None
        name = m.group(1)
        istart = k + 1 - (len(m.group(0)))
        before = code[max(0, istart - 4):istart]
        if re.search(r"(?:->|\.)\s*$", before):   # a chain: the member's declared type in the object's class
            op = istart - 1
            while code[op].isspace():
                op -= 1
            op = op - 1 if code[op] == ">" else op
            owner = self.expr_type(path, op, cls, lo, depth + 1)
            owner = owner.lstrip("~") if owner else owner
            if owner and not owner.startswith("?"):
                mt = self.t.member_type(owner, name)
                if mt:
                    return self.t.class_of_type(mt) or ("?" + mt)
            return None
        return self.ident_type(path, istart, name, cls, lo)

    def classify(self, path, pos):
        """('rename', kind) | ('other', where) | ('ambiguous', why) for the old name at pos."""
        t, code, old = self.t, self.t.code[path], self.old
        before = code[max(0, pos - 120):pos]
        q = re.search(r"(\w+)\s*::\s*$", before)
        cls, d, lo = self.context(path, pos)
        if q:
            return ("rename", "qualified") if q.group(1) in self.fam else ("other", q.group(1))
        acc = re.search(r"(->|\.)\s*$", before)
        if acc:
            op = pos - (len(before) - acc.start(1))
            typ = self.expr_type(path, op, cls, max(lo, 0))
            if typ and typ.startswith("~"):
                return ("rename", "inferred") if bare(typ) in self.fam else ("other", bare(typ))
            if typ and not typ.startswith("?"):
                return ("rename", "member access") if bare(typ) in self.fam else ("other", bare(typ))
            if typ or path.suffix.lower() == ".c":
                return "other", (typ or "?(C)")[1:]   # a type outside the tree's classes, or a C unit: never ours
            if not self.elsewhere:
                return "rename", "inferred"
            return "ambiguous", ("the object's type (%s) is not a class of the tree; %s is also declared by %s" % (
                typ[1:] if typ else "unresolved", old, ", ".join(self.elsewhere[:6])))
        if cls is None:
            return "other", "(file scope)"
        if cls not in self.fam:
            return "other", cls
        scope = enclosing_function(code, pos, lo)
        if scope is not None:
            where, params = scope
            if where == "params":
                return "other", "(parameter)"
            close = match_paren(code, params)
            if self.local_decl(code, params, close + 1, old, params=True):
                return "other", "(parameter)"
            if self.local_decl(code, close + 1, pos, old):
                return "other", "(local)"   # declared here, or a use the local shadows
        return "rename", "class scope"

    def sites(self):
        word = re.compile(r"\b%s\b" % re.escape(self.old))
        for path, code in self.t.code.items():
            for m in word.finditer(code):
                verdict, why = self.classify(path, m.start())
                if verdict == "rename":
                    self.edits[path][m.start()] = (len(self.old), why)
                elif verdict == "other":
                    self.other[why] += 1
                else:
                    self.ambiguous.append((path, m.start(), why))
        self.comments_and_annotations()

    def param_sites(self):
        """A parameter of Class::Method: its own declarations and definitions."""
        t, cls, meth, old = self.t, self.cls, self.param_of, self.old
        word = re.compile(r"\b%s\b" % re.escape(old))
        found = 0
        for path, code in t.code.items():
            ranges = [(dd[1], dd[2]) for dd in t.defs[path] if dd[3] == cls and dd[4] == meth]
            for s, e, name in t.spans[path]:
                if name != cls:
                    continue
                for m in re.finditer(r"\b%s\s*\(" % re.escape(meth), code[s:e]):
                    o = s + m.end() - 1
                    head = code[s:s + m.start()]
                    if re.search(r"(?:->|\.|::)\s*$", head[-4:]) or head.count("{") != head.count("}"):
                        continue
                    c = match_paren(code, o)
                    tail = re.match(r"\s*(?:const\b\s*)?\{", code[c + 1:c + 200])
                    ranges.append((o, names.match_brace(code, c + 1 + tail.end() - 1) if tail else c))
            for s, e in ranges:
                found += 1
                for m in word.finditer(code, s, e + 1):
                    if not re.search(r"(?:->|\.|::)\s*$", code[max(0, m.start() - 4):m.start()]):
                        self.edits[path][m.start()] = (len(old), "parameter", old, self.new, (s, e))
        if not found:
            raise SystemExit("no declaration or definition of %s::%s in src/" % (cls, meth))

    def captures(self):
        """Sites where the new name would be captured, each (path, pos, why). A member renamed to the name of a
        parameter or local of a function that uses it bare then reads that parameter (`unknown10 = needUpdate`
        becomes `needUpdate = needUpdate`); a parameter renamed to a name its function already uses bare (a member
        it writes, a local, a global) takes those uses over. Neither need change the unit's code (an inline nothing
        calls), so the IL check can't be relied on to see it."""
        out = []
        new = re.compile(r"\b%s\b" % re.escape(self.new))
        for path, edits in self.edits.items():
            code = self.t.code[path]
            if self.param_of:
                ranges = sorted({e[4] for e in edits.values() if len(e) > 4})
                for s, e in ranges:
                    for m in new.finditer(code, s, e + 1):
                        if not re.search(r"(?:->|\.|::)\s*$", code[max(0, m.start() - 4):m.start()]):
                            out.append((path, m.start(), "%s is already used in this function: the renamed "
                                        "parameter would take it over" % self.new))
                            break
                continue
            for pos, e in sorted(edits.items()):
                if e[1] != "class scope":
                    continue
                cls, d, lo = self.context(path, pos)
                scope = enclosing_function(code, pos, max(lo, 0))
                if scope is None or scope[0] != "body":
                    continue
                close = match_paren(code, scope[1])
                if self.local_decl(code, scope[1], close + 1, self.new, params=True):
                    out.append((path, pos, "a parameter of this function is named %s: the renamed member would "
                                "read it instead" % self.new))
                elif self.local_decl(code, close + 1, pos, self.new):
                    out.append((path, pos, "a local of this function is named %s: the renamed member would read "
                                "it instead" % self.new))
        return out

    def comments_and_annotations(self):
        fam = "|".join(sorted(map(re.escape, self.fam), key=len, reverse=True))
        qual = re.compile(r"\b(?:%s)\s*::\s*(%s)\b" % (fam, re.escape(self.old)))
        deco = re.compile(r"(?<=\?)(%s)(?=@(?:\?\$)?(?:%s)@)" % (re.escape(self.old), fam))
        for path, raw in self.t.raw.items():
            for m in COMMENT_OR_LITERAL.finditer(raw):
                if m.group(1) is None:
                    continue   # a literal: evidence, never renamed
                for q in qual.finditer(raw, m.start(), m.end()):
                    self.edits[path][q.start(1)] = (len(self.old), "comment")
            for a in ANNOTATION_LINE.finditer(raw):
                for q in deco.finditer(raw, a.start(), a.end()):
                    self.edits[path][q.start(1)] = (len(self.old), "annotation")

    # output -----------------------------------------------------------------

    @staticmethod
    def write(path, text):
        """Write a source file as it was read (latin-1, its own line ends). Windows refuses the open while another
        process holds the file (a compile reading it, a scanner): retried for a few seconds before giving up."""
        for attempt in range(20):
            try:
                with open(path, "w", encoding="latin-1", newline="") as f:
                    f.write(text)
                return
            except PermissionError:
                if attempt == 19:
                    raise
                time.sleep(0.25)

    def apply(self):
        src = (self.t.root / "src").resolve()
        outside = [p for p, e in self.edits.items() if e and src not in p.resolve().parents]
        if outside:
            raise SystemExit("refusing to write outside src/: %s" % ", ".join(map(str, outside)))
        new_texts = {}
        for path, edits in self.edits.items():
            if not edits:
                continue
            text = self.t.raw[path]
            for pos in sorted(edits, reverse=True):
                n = edits[pos][0]
                old, new = (edits[pos][2], edits[pos][3]) if len(edits[pos]) > 2 else (self.old, self.new)
                assert text[pos:pos + n] == old, (path, pos)
                text = text[:pos] + new + text[pos + n:]
            new_texts[path] = text
        self.written = {}   # path -> its content before the rename, for restore()
        try:
            for path, text in new_texts.items():
                self.written[path] = self.t.raw[path]
                self.write(path, text)
        except BaseException:
            self.restore()   # a write failed: leave no half-renamed tree
            raise

    def restore(self):
        """Write every file apply() changed back to its content before the rename; the paths restored."""
        done = []
        for path, text in getattr(self, "written", {}).items():
            self.write(path, text)
            done.append(path)
        self.written = {}
        return done

    def where(self, path, pos):
        raw = self.t.raw[path]
        line = raw.count("\n", 0, pos) + 1
        ls = raw.rfind("\n", 0, pos) + 1
        le = raw.find("\n", pos)
        text = raw[ls:le if le >= 0 else len(raw)].strip()
        return "%s:%d: %s" % (path.relative_to(self.t.root).as_posix(), line, text[:110])

    def config_mentions(self):
        out = []
        fam = "|".join(sorted(map(re.escape, self.fam), key=len, reverse=True))
        pat = re.compile(r"\?%s@(?:\?\$)?(?:%s)@|\b(?:%s)::%s\b" % (re.escape(self.old), fam, fam,
                                                                     re.escape(self.old)))
        for name in ("symbols.txt", "vtables.txt", "exceptions.md"):
            p = self.t.root / "config" / name
            if p.is_file():
                for i, line in enumerate(p.read_text(encoding="latin-1").splitlines(), 1):
                    if pat.search(line):
                        out.append("config/%s:%d: %s" % (name, i, line.strip()[:110]))
        return out


def parse_target(target):
    """(class, name, method or None) from Class::name or Class::Method(param)."""
    m = re.fullmatch(r"\s*(\w+)\s*::\s*(~?\w+)\s*(?:\(\s*(\w+)\s*\))?\s*", target)
    if not m:
        raise SystemExit("give Class::name or Class::Method(param), not %r" % target)
    if m.group(3):
        return m.group(1), m.group(3), m.group(2)
    return m.group(1), m.group(2), None


class ClassRenamer(Renamer):
    """A class's own name: every whole token of it in code and comments (a class name is the tree's one meaning of
    the word: a use that means something else shows as a clash, refused), the decorated names of annotations
    (`?f@Old@@`, `??0Old@@`, `?$Old@`, `PAVOld@@`) and the header guard of the header defining it
    (`__OLD_H__`, `OLD_H`). File names and #include lines are left to the worker (printed)."""

    def family(self):
        t = self.t
        if self.old not in t.bodies and self.old not in t.typedefs:
            raise SystemExit("no class %s in src/" % self.old)
        self.root, self.fam, self.kind = self.old, {self.old}, "class"
        word = re.compile(r"\b%s\b" % re.escape(self.new))
        self.clash = sorted({p.relative_to(t.root).as_posix() for p, code in t.code.items() if word.search(code)})
        return self.fam

    def sites(self):
        word = re.compile(r"\b%s\b" % re.escape(self.old))
        for path, raw in self.t.raw.items():
            code = self.t.code[path]
            for m in word.finditer(code):
                self.edits[path][m.start()] = (len(self.old), "code")
            for c in COMMENT_OR_LITERAL.finditer(raw):
                if c.group(1) is None or ANNOTATION_LINE.match(raw, raw.rfind("\n", 0, c.start()) + 1):
                    continue   # a literal (evidence) or an annotation (below)
                for q in word.finditer(raw, c.start(), c.end()):
                    self.edits[path][q.start()] = (len(self.old), "comment")
            deco = re.compile(r"(?<=[?@$0-9VU])%s(?=@)" % re.escape(self.old))
            for a in ANNOTATION_LINE.finditer(raw):
                for q in deco.finditer(raw, a.start(), a.end()):
                    self.edits[path][q.start()] = (len(self.old), "annotation")
        self.guards()

    def guards(self):
        """The include guard of each header that defines the class, when it spells the class's name."""
        def spellings(name):
            snake = re.sub(r"(?<=[a-z0-9])(?=[A-Z])", "_", name).upper()
            return {name.upper(): None, snake: None}
        old, new = spellings(self.old), spellings(self.new)
        pairs = dict(zip(old, new))
        for path in {p for p, _, _ in self.t.bodies.get(self.old, [])}:
            raw = self.t.raw[path]
            g = re.search(r"^[ \t]*#[ \t]*ifndef[ \t]+(\w+)[ \t]*\r?\n[ \t]*#[ \t]*define[ \t]+(\1)\b", raw, re.M)
            if not g:
                continue
            guard = g.group(1)
            for o, n in pairs.items():
                k = guard.find(o)
                if k >= 0 and not re.match(r"[A-Z0-9]", guard[k + len(o):k + len(o) + 1] or "_") \
                        and (k == 0 or not re.match(r"[A-Z0-9]", guard[k - 1])):
                    renamed = guard[:k] + n + guard[k + len(o):]
                    for m in re.finditer(r"\b%s\b" % re.escape(guard), raw):
                        self.edits[path][m.start()] = (len(guard), "guard", guard, renamed)
                    break

    def config_mentions(self):
        out = []
        pat = re.compile(r"(?<=[?@$0-9VU])%s@|\b%s::" % (re.escape(self.old), re.escape(self.old)))
        for name in ("symbols.txt", "vtables.txt", "exceptions.md"):
            p = self.t.root / "config" / name
            if p.is_file():
                for i, line in enumerate(p.read_text(encoding="latin-1").splitlines(), 1):
                    if pat.search(line):
                        out.append("config/%s:%d: %s" % (name, i, line.strip()[:110]))
        return out


def run_class(old, new, root, dry_run=False, verbose=False, out=print, force=False):
    """Rename a class; returns the ClassRenamer."""
    if not re.fullmatch(r"[A-Za-z_]\w*", old) or not re.fullmatch(r"[A-Za-z_]\w*", new) or new in KEYWORDS:
        raise SystemExit("not an identifier: %r -> %r" % (old, new))
    r = ClassRenamer(Tree(root), old, old, new)
    r.family()
    out("rename class %s -> %s" % (old, new))
    if r.clash and not force:
        raise SystemExit("refused: %s already appears in %s (--force to rename anyway)" % (
            new, ", ".join(r.clash[:6]) + (" and %d more" % (len(r.clash) - 6) if len(r.clash) > 6 else "")))
    r.sites()
    return report(r, dry_run, verbose, out, extra=[
        "file name, update by hand: " + p.relative_to(r.t.root).as_posix()
        for p in sorted(r.t.raw) if re.search(r"\b%s\b" % re.escape(old), p.stem)])


def report(r, dry_run, verbose, out, extra=()):
    """Print what a rename does (and apply it unless dry_run); returns r."""
    for n in r.notes:
        out("  note: " + n)
    kinds = collections.Counter(e[1] for edits in r.edits.values() for e in edits.values())
    total = sum(kinds.values())
    out("  %s %d sites in %d files (%s)" % ("would rename" if dry_run else "renamed", total,
                                            sum(1 for e in r.edits.values() if e),
                                            ", ".join("%s %d" % kv for kv in sorted(kinds.items()))))
    if verbose:
        for path in sorted(r.edits):
            for pos in sorted(r.edits[path]):
                out("    [%s] %s" % (r.edits[path][pos][1], r.where(path, pos)))
    if r.other:
        out("  left alone: %d sites on other classes or scopes (%s)" % (sum(r.other.values()), ", ".join(
            "%s %d" % kv for kv in r.other.most_common(8))))
    if r.ambiguous:
        out("  ambiguous, settle by hand: %d" % len(r.ambiguous))
        for path, pos, why in r.ambiguous:
            out("    %s\n      (%s)" % (r.where(path, pos), why))
    for c in r.config_mentions():
        out("  config mention, update by hand: " + c)
    for line in extra:
        out("  " + line)
    caught = r.captures() if hasattr(r, "captures") and not isinstance(r, ClassRenamer) else []
    if caught:
        out("  captured, the rename would change what these read: %d" % len(caught))
        for path, pos, why in caught:
            out("    %s\n      (%s)" % (r.where(path, pos), why))
        if not getattr(r, "force", False):
            if dry_run:
                out("  a writing run is refused (rename the parameter or local first, `name_`; --force to rename "
                    "anyway)")
            else:
                raise SystemExit("refused: %s would be captured at %d site%s (rename the parameter or local "
                                 "first, `name_`; --force to rename anyway)"
                                 % (r.new, len(caught), "" if len(caught) == 1 else "s"))
    if not dry_run:
        r.apply()
    return r


def run(target, new, root, dry_run=False, verbose=False, out=print, force=False):
    """Rename; returns the Renamer (its edits, ambiguous sites and notes)."""
    cls, old, method = parse_target(target)
    if not re.fullmatch(r"[A-Za-z_]\w*", new) or new in KEYWORDS:
        raise SystemExit("not an identifier: %r" % new)
    tree = Tree(root)
    r = Renamer(tree, cls, old, new, method)
    r.force = force
    if method:
        r.fam = {cls}
        r.kind = "parameter of %s::%s" % (cls, method)
        r.param_sites()
        out("rename %s -> %s: %s" % (target, new, r.kind))
    else:
        r.family()
        out("rename %s::%s -> %s: %s, family of %d classes from %s" % (cls, old, new, r.kind, len(r.fam), r.root))
        if r.clash and not force:
            raise SystemExit("refused: %s already declare%s %s (--force to rename anyway)" % (
                ", ".join(r.clash), "s" if len(r.clash) == 1 else "", new))
        r.sites()
    return report(r, dry_run, verbose, out)


def main(argv=None, out=print):
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("target", help="Class::name (member, method, virtual slot, enum constant), "
                                   "Class::Method(param), or a class's own name with --class")
    ap.add_argument("new", help="the new name")
    ap.add_argument("--dry-run", action="store_true", help="print what would change; write nothing")
    ap.add_argument("--no-check", action="store_true", help="don't run `c2il changed --rev HEAD` afterwards (the "
                                                            "rename is then unchecked: run c2il and the gate)")
    ap.add_argument("--keep", action="store_true", help="when the check fails, leave the rename in the tree for "
                                                        "inspection instead of undoing it")
    ap.add_argument("-v", "--verbose", action="store_true", help="list every renamed site")
    ap.add_argument("--force", action="store_true", help="rename even when the new name is already declared")
    ap.add_argument("--class", dest="cls", action="store_true", help="rename the class named by target itself")
    ap.add_argument("-j", "--jobs", type=int, default=None, help="parallel compiles for the check")
    ap.add_argument("--root", default=None, help=argparse.SUPPRESS)   # tests: a fixture tree
    a = ap.parse_args(argv)
    root = Path(a.root) if a.root else names.decomp.ROOT
    go = run_class if a.cls else run
    if a.dry_run:
        go(a.target, a.new, root, True, a.verbose, out, a.force)
        return 0
    with Lock(root, "%s -> %s" % (a.target, a.new)):
        r = go(a.target, a.new, root, False, a.verbose, out, a.force)
        if not any(r.edits.values()):
            return 0
        if a.no_check:
            out("NOT CHECKED: byte-neutrality of this rename was not checked (--no-check); run "
                "`python tools/c2il.py changed` and the gate before committing it")
            return 0
        return check(r, a.jobs, a.keep, out)


def pid_alive(pid):
    """True when a process with this id is running (Windows: OpenProcess and its exit code; elsewhere signal 0)."""
    if pid <= 0:
        return False
    if os.name == "nt":
        import ctypes
        k32 = ctypes.windll.kernel32
        handle = k32.OpenProcess(0x1000, False, pid)   # PROCESS_QUERY_LIMITED_INFORMATION
        if not handle:
            return ctypes.GetLastError() == 5   # access denied: it exists
        try:
            code = ctypes.c_ulong()
            return bool(k32.GetExitCodeProcess(handle, ctypes.byref(code))) and code.value == 259   # STILL_ACTIVE
        finally:
            k32.CloseHandle(handle)
    try:
        os.kill(pid, 0)
    except ProcessLookupError:
        return False
    except PermissionError:
        return True
    return True


class Lock:
    """build/rename.lock in the worktree: one writing rename at a time. Two overlapping runs would each restore the
    files they wrote to their content before them, undoing the other's rename. A lock whose process is gone is taken
    over."""

    def __init__(self, root, what):
        self.path = Path(root) / "build" / "rename.lock"
        self.what = what
        self.held = False

    def __enter__(self):
        self.path.parent.mkdir(parents=True, exist_ok=True)
        for _ in range(2):
            try:
                fd = os.open(str(self.path), os.O_CREAT | os.O_EXCL | os.O_WRONLY)
            except FileExistsError:
                try:
                    holder = self.path.read_text(encoding="utf-8")
                except OSError:
                    holder = ""
                m = re.match(r"(\d+)", holder)
                if m and pid_alive(int(m.group(1))):
                    raise SystemExit("refused: another rename.py run is working in this worktree (%s: %s); wait for "
                                     "it to finish (two runs at once undo each other's files)"
                                     % (self.path, holder.strip()))
                try:
                    self.path.unlink()   # its process is gone: a stale lock
                except FileNotFoundError:
                    pass
                continue
            with os.fdopen(fd, "w", encoding="utf-8") as f:
                f.write("%d %s %s\n" % (os.getpid(), time.strftime("%Y-%m-%d %H:%M:%S"), self.what))
            self.held = True
            return self
        raise SystemExit("refused: could not take %s" % self.path)

    def __exit__(self, *exc):
        if self.held:
            try:
                self.path.unlink()
            except FileNotFoundError:
                pass
            self.held = False
        return False


FAILED_UNIT = re.compile(r"^(\S+): (different|error) \((.*)\)$")


def check(r, jobs, keep, out):
    """Run `c2il changed --rev HEAD` over the renamed tree; on a failure (or an interrupted check) restore every file
    the rename wrote, unless `keep`. The exit status: 0 when byte-neutral, else 1."""
    import c2il
    out("checking with c2il changed --rev HEAD (edits already in the tree before this rename are compared too)")
    failed = []

    def collect(line):
        m = failing_unit(line)
        if m:
            failed.append(m)
        out(line)

    try:
        rc = c2il.changed("HEAD", jobs, collect)
    except BaseException:
        if not keep:
            restored = r.restore()
            out("check interrupted: the rename was undone (%d files restored)" % len(restored))
        raise
    if not rc:
        return 0
    out("rename NOT byte-neutral: the IL of %d unit%s changed (c2il compares units; `c2il compare <unit>` and the "
        "build name the functions):" % (len(failed), "" if len(failed) == 1 else "s"))
    for unit, verdict, detail in failed:
        out("  %s: %s (%s)" % (unit, verdict, detail))
    if keep:
        out("--keep: the rename is left in the tree for inspection (%d files); undo it by hand" % len(r.written))
    else:
        restored = r.restore()
        out("the rename was undone: %d files restored to their content before it (other edits untouched)"
            % len(restored))
    return 1


def failing_unit(line):
    """(unit, verdict, detail) of a c2il line reporting a failing unit, else None."""
    m = FAILED_UNIT.match(line)
    return m.groups() if m else None


if __name__ == "__main__":
    sys.exit(main())
