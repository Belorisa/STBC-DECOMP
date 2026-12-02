"""Differential behaviour checker: retail's bytes and ours, run side by side in an x86 emulator on the same inputs.

    python tools/behave.py 0x5AD450 [0x...]          # named functions (any status)
    python tools/behave.py --all                     # every open (DIFF) function in build/report.json
    python tools/behave.py --all --wall register     # the open functions of one wall class
    python tools/behave.py --matched 300             # the tool's own check: a sample of exact functions
    options: --trials N (default 24), --seed S, --json FILE, --budget N (instructions per run), --verbose

For each function the verdict is one of

    equivalent     every trial agreed: the memory writes outside the stack, the call sequence (targets, `this`,
                   stack arguments, the memory state at each call), the return value and the preserved registers.
                   "equivalent~" when some float differed within the tolerance below (exact and tolerant counts
                   are reported apart)
    differs        some trial disagreed; the smallest such trial (fewest retail blocks) is shown with what differs
    inconclusive   no trial ran clean on both sides: both faulted, both ran out of budget, an unsupported
                   instruction, a referent of ours with no address that the run reached, or a call whose
                   argument bytes the stack model couldn't settle

How a trial runs. Retail's image (orig/stbc.exe) is mapped at its base with its initial .text/.rdata/.data; ours is
the function's bytes from its object, relocated exactly as `decomp.py` relocates them for the compare (every
relocation target is retail's address) and placed in a scratch region (relative calls and the function's own jump
tables rebased). Both runs start from the same registers, `this` (ecx), 16 stack argument dwords and memory: every
page outside the image is mapped on first touch with content drawn from the trial's seed, so pointer chasing
reads the same bytes in both runs. Retail's .bss is zero in even trials and seeded in odd ones (singletons and
lists present), and the values come in a structured mix: 0, 1, -1, small integers, powers of two, heap pointers
and float bit patterns (0, 1, -1, 0.5, large, small, random).

Calls are the boundary. Each call (direct, through an import slot, or through a register: virtual calls) is
recorded (`this` only for a thiscall; each stack argument at the callee's declared width) and answered by a stub
that returns values drawn from (callee, how often it was called before), identical in both runs, in eax/edx and,
for a callee that returns a float, st0. These callees run for real instead, in both runs, at any depth: an
annotated function a header defines (an inline or template body), the ones whose call counts differ between the
two codes (an inline one side expands: the callset difference, so an inline boundary is not a behaviour
difference) and the CRT's pure helpers (`__ftol`, the `__CI` math, `__allmul` and the
64-bit helpers, the mem/str routines). operator new/malloc return fresh blocks from a bump allocator, delete/free
are recorded. A stub pops what the callee pops: read from retail's callee (its `ret N`), from an import's `@N`, and
for a virtual or unidentified callee estimated from the pushes before the call; a run whose esp or callee-saved
registers come back wrong is rerun with the other candidates until the stack balances (an unsettled site makes the
run inconclusive, never a difference).

Float tolerance. Two compilations of the same source may keep an intermediate in an x87 register on one side and
spill it to a 32-bit slot on the other, which rounds; retail's own order may differ in the same way. A value
written by an x87 store (fst/fstp), passed as such an argument, or returned in st0 is therefore also compared with a
tolerance: relative 1e-4 for a float, 1e-9 for a double (absolute 1e-6 and 1e-12 near zero), and an infinity
or NaN on one side, or both beyond 1e15, counts as an overflow the other precision didn't reach. Integer stores and
everything else compare exactly. The FPU runs with control word 0x027F (53-bit, all exceptions masked) unless
--fpcw says otherwise.

What it does not see: a callee's own behaviour (stubs), reads (only writes, calls and returns are compared), the
order of stores between two calls, and paths the seeded inputs don't reach. "equivalent" means no trial found a
difference, not a proof.

Reads build/report.json and build/obj (run `decomp.py build` first). Needs the `unicorn` package
(docs/toolchain.md).
"""

import argparse
import json
import zlib
import math
import random
import struct
import sys
import time
from collections import Counter, defaultdict
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import coff  # noqa: E402
import decomp  # noqa: E402

try:
    import unicorn as U
    from unicorn import x86_const as X
except ImportError:   # pragma: no cover
    sys.exit("behave.py needs the unicorn package: python -m pip install unicorn (docs/toolchain.md)")
import capstone  # noqa: E402
import numpy as np  # noqa: E402

# ---------------------------------------------------------------------------
# the address space

PAGE = 0x1000
NULL_LIMIT = 0x10000            # an access below it faults, as on Windows
# (none at a power of two or a small multiple of one: a seeded value used as a pointer would land there)
GDT = 0x00033000
TIB = 0x00035000
STUBS = 0x00061000              # stub code (stub_code), the init and return trampolines, their data
STUBS_SIZE = 0x4000
IMPORTS = 0x00069000            # one 16-byte stub address per import slot
IMPORTS_SIZE = 0x2000
STACK_LO = 0x00100000
STACK_HI = 0x00200000
ESP0 = 0x001F0000               # the return address; the arguments above it
SCRATCH = 0x0C351000            # our compiled function (an address no byte pattern of seeded memory makes easily)
SCRATCH_SIZE = 0x100000
POISON = 0x0B000000             # referents of ours with no address: any access is an inconclusive run
POISON_SIZE = 0x01000000
ALLOC = 0x70000000              # operator new / malloc
ALLOC_SIZE = 0x80000
HEAP_LO = 0x10000000            # where random pointers point: mapped once, refilled for every trial
HEAP_SIZE = 0x100000
HEAP_HI = HEAP_LO + HEAP_SIZE

# trampolines inside STUBS
INIT = STUBS + 0x3000           # fninit; fldcw [CW]; jmp [TARGET]
EPI = STUBS + 0x3040            # the function under test returns here
EPI_END = EPI + 0x20            # the run's stop address
DATA = STUBS + 0x3800           # CW, TARGET, stub return values, the epilogue's results
CW, TARGET, RET_EAX, RET_EDX, RET_ST0, RES = DATA, DATA + 4, DATA + 8, DATA + 12, DATA + 16, DATA + 0x40
REGIONS_SIZE = 0x01600000       # what set_regions needs


def set_regions(base):
    """Move the emulator's own regions (descriptor table, TIB, stubs, import stubs, stack, our function, the
    allocator, the random heap, the poison referents) into one block of REGIONS_SIZE bytes at base, before an Emu is
    made. tools/replay.py runs functions on memory captured from a live process, whose pages may lie anywhere
    outside the image: the block is put where that process had nothing mapped."""
    global GDT, TIB, STUBS, IMPORTS, STACK_LO, STACK_HI, ESP0, SCRATCH, POISON, POISON_SIZE, ALLOC, HEAP_LO
    global HEAP_HI, INIT, EPI, EPI_END, DATA, CW, TARGET, RET_EAX, RET_EDX, RET_ST0, RES
    assert base % 0x10000 == 0
    GDT, TIB, STUBS, IMPORTS = base, base + 0x2000, base + 0x10000, base + 0x20000
    STACK_LO, STACK_HI = base + 0x100000, base + 0x200000
    ESP0 = STACK_HI - 0x10000
    SCRATCH = base + 0x200000
    ALLOC = base + 0x300000
    HEAP_LO = base + 0x400000
    HEAP_HI = HEAP_LO + HEAP_SIZE
    POISON, POISON_SIZE = base + 0x600000, 0x01000000
    INIT, EPI = STUBS + 0x3000, STUBS + 0x3040
    EPI_END, DATA = EPI + 0x20, STUBS + 0x3800
    CW, TARGET, RET_EAX, RET_EDX, RET_ST0, RES = DATA, DATA + 4, DATA + 8, DATA + 12, DATA + 16, DATA + 0x40
HUGE = 1e15                     # floats beyond it compare as overflowed (close)
LEAF_MAX = 0x100                # a callee without calls up to this size runs for real (inline_body)
MAX_TRIES = 32                  # reruns of one side of one trial while the stack search looks for a balance
MAX_POP = 256                   # the most a stub pops (AddLOD takes 17 arguments)
MAX_PAGES = 2048                # pages one run may touch outside the image (a `rep stos` of a seeded count)
MAX_WRITES = 1 << 18            # bytes one run may write outside the stack

CALLEE_SAVED = (X.UC_X86_REG_EBX, X.UC_X86_REG_ESI, X.UC_X86_REG_EDI, X.UC_X86_REG_EBP)
SAVED_NAMES = ("ebx", "esi", "edi", "ebp")

# Callees run for real in both runs: pure CRT helpers (decorated names).
REAL_NAMES = {
    "__ftol", "__CIsqrt", "__CIsin", "__CIcos", "__CItan", "__CIatan", "__CIatan2", "__CIacos", "__CIasin",
    "__CIexp", "__CIlog", "__CIlog10", "__CIpow", "__CIfmod", "_sqrt", "_sin", "_cos", "_tan", "_atan", "_atan2",
    "_acos", "_asin", "_exp", "_log", "_log10", "_pow", "_fmod", "_floor", "_ceil", "_fabs", "_ldexp", "_frexp",
    "_modf", "__allmul", "__alldiv", "__allrem", "__aulldiv", "__aullrem", "__allshl", "__allshr", "__aullshr",
    "_memcpy", "_memset", "_memmove", "_memcmp", "_memchr", "_strlen", "_strcmp", "_strcpy", "_strcat",
    "_strncpy", "_strncmp", "_strncat", "_strchr", "_strrchr", "_strstr", "__stricmp", "__strcmpi", "__strnicmp",
    "_toupper", "_tolower", "_abs", "_labs",
}
ALLOC_NAMES = {"??2@YAPAXI@Z": "new", "??_U@YAPAXI@Z": "new", "_malloc": "new", "_calloc": "calloc",
               "_realloc": "realloc"}
FREE_NAMES = {"??3@YAXPAX@Z", "??_V@YAXPAX@Z", "_free"}

FLOATS32 = [0.0, 1.0, -1.0, 0.5, 2.0, -0.5, 100.0, -3.5, 1.0e6, 1.0e-3, 3.14159274, 0.70710677]


def f32(x):
    return struct.unpack("<I", struct.pack("<f", x))[0]


def mix(*parts):
    """A 64-bit seed from integers (stable across runs and processes)."""
    h = 0x9E3779B97F4A7C15
    for p in parts:
        h ^= (p & 0xFFFFFFFFFFFFFFFF) + 0x9E3779B97F4A7C15 + ((h << 6) & 0xFFFFFFFFFFFFFFFF) + (h >> 2)
        h &= 0xFFFFFFFFFFFFFFFF
    return h


def structured(rng):
    """One dword of the structured mix."""
    r = rng.random()
    if r < 0.30:
        return (rng.randrange(HEAP_LO, HEAP_HI) & ~3) & 0xFFFFFFFF
    if r < 0.42:
        return 0
    if r < 0.48:
        return 1
    if r < 0.52:
        return 0xFFFFFFFF
    if r < 0.64:
        return rng.randrange(2, 17)
    if r < 0.68:
        return 1 << rng.randrange(0, 32)
    if r < 0.82:
        return f32(rng.choice(FLOATS32))
    if r < 0.90:
        return f32(rng.uniform(-1000.0, 1000.0))
    return rng.getrandbits(32)


def pointerish(rng):
    """One dword of the pointer-heavy mix: objects whose fields are mostly pointers."""
    r = rng.random()
    if r < 0.70:
        return (rng.randrange(HEAP_LO, HEAP_HI) & ~3) & 0xFFFFFFFF
    if r < 0.80:
        return 0
    if r < 0.90:
        return rng.randrange(1, 17)
    return f32(rng.choice(FLOATS32))


F32_TABLE = np.array(FLOATS32, dtype=np.float32).view(np.uint32)


def content(seed, n, profile=0):
    """n dwords of the structured mix (profile 0) or the pointer-heavy one (1), as bytes: structured() and
    pointerish() vectorised."""
    g = np.random.default_rng(seed & 0xFFFFFFFFFFFFFFFF)
    r = g.random(n)
    ptr = (np.uint32(HEAP_LO) + g.integers(0, HEAP_SIZE // 4, n, dtype=np.uint32) * np.uint32(4)).astype(np.uint32)
    table = F32_TABLE[g.integers(0, len(F32_TABLE), n)]
    if profile:
        small = g.integers(1, 17, n, dtype=np.uint32)
        out = np.select([r < 0.70, r < 0.80, r < 0.90], [ptr, np.uint32(0), small], table)
    else:
        small = g.integers(2, 17, n, dtype=np.uint32)
        power = np.left_shift(np.uint32(1), g.integers(0, 32, n, dtype=np.uint32))
        uniform = g.uniform(-1000.0, 1000.0, n).astype(np.float32).view(np.uint32)
        bits = g.integers(0, 1 << 32, n, dtype=np.uint64).astype(np.uint32)
        out = np.select([r < 0.30, r < 0.42, r < 0.48, r < 0.52, r < 0.64, r < 0.68, r < 0.82, r < 0.90],
                        [ptr, np.uint32(0), np.uint32(1), np.uint32(0xFFFFFFFF), small, power, table, uniform], bits)
    return out.astype("<u4").tobytes()


def page_content(seed, page, profile=0):
    return content(mix(seed, page), PAGE // 4, profile)


# ---------------------------------------------------------------------------
# names, types and calling conventions

_undname_buf = None


def undecorate(name):
    """dbghelp's UnDecorateSymbolName, or None (not Windows, not a C++ name)."""
    global _undname_buf
    if not name or not name.startswith("?"):
        return None
    try:
        import ctypes
        if _undname_buf is None:
            _undname_buf = (ctypes.windll.dbghelp, ctypes.create_string_buffer(2048))
        lib, buf = _undname_buf
        n = lib.UnDecorateSymbolName(name.encode("latin-1"), buf, 2048, 0)
        return buf.value.decode("latin-1") if n else None
    except Exception:
        return None


CONVENTIONS = ("__thiscall", "__cdecl", "__stdcall", "__fastcall")


def split_params(s):
    out, depth, cur = [], 0, ""
    for ch in s:
        if ch in "<(":
            depth += 1
        elif ch in ">)":
            depth -= 1
        if ch == "," and depth == 0:
            out.append(cur.strip())
            cur = ""
        else:
            cur += ch
    if cur.strip():
        out.append(cur.strip())
    return out


def param_bytes(params):
    """The bytes a parameter list takes on the stack, or None when a parameter's size isn't known (a class by
    value, varargs)."""
    if params in ([], ["void"]):
        return 0
    total = 0
    for p in params:
        if p == "...":
            return None
        if "*" in p or "&" in p:
            total += 4
        elif p in ("double", "__int64", "unsigned __int64", "long double"):
            total += 8
        elif p.startswith(("class ", "struct ", "union ")):
            return None
        else:
            total += 4
    return total


def rtype_kind(text):
    """The return kind of a return type's text: void, bool8 (al), int16 (ax), int32 (eax), int64 (edx:eax),
    float (st0), or None when unknown."""
    t = text.replace("const ", "").replace("volatile ", "").strip()
    if not t:
        return None
    if "*" in t or "&" in t:
        return "int32"
    if t == "void":
        return "void"
    if t in ("float", "double", "long double"):
        return "float"
    if t in ("bool", "char", "signed char", "unsigned char"):
        return "bool8"
    if t in ("short", "unsigned short", "wchar_t"):
        return "int16"
    if "__int64" in t:
        return "int64"
    if t.startswith(("class ", "struct ", "union ")):
        return "int32"    # returned through a hidden pointer, which eax holds (or small structs in eax:edx)
    return "int32"


class Signature:
    __slots__ = ("conv", "ret", "argbytes", "params", "ret_text")

    def __init__(self, conv=None, ret=None, argbytes=None, params=None, ret_text=None):
        self.conv, self.ret, self.argbytes = conv, ret, argbytes
        self.params, self.ret_text = params, ret_text   # parameter type texts (C++ names only), return type text


# What a stub writes through a stack pointer it is passed (an out-parameter, a returned class's buffer): the
# sizes of the value types the callers pass most, and the primitives. A pointee whose size isn't known here
# leaves the trial "weak" (behave.py's docstring).
VALUE_SIZES = {"NiPoint3": 12, "NiPoint2": 8, "NiMatrix3": 36, "NiQuaternion": 16, "NiColor": 12, "NiColorA": 16,
               "NiBound": 16, "NiPlane": 16, "NiTransform": 52}
PRIMITIVE_SIZES = {"float": 4, "int": 4, "long": 4, "unsigned int": 4, "unsigned long": 4, "bool": 1, "char": 1,
                   "signed char": 1, "unsigned char": 1, "short": 2, "unsigned short": 2, "double": 8,
                   "__int64": 8, "unsigned __int64": 8, "void": None}


def value_size(text):
    """The size of a value type's text (`class NiPoint3`, `float`), or None."""
    t = text.replace("class ", "").replace("struct ", "").replace("union ", "").strip()
    if t.endswith("*") or t.endswith("&") or t.startswith("NiPointer<"):
        return 4
    return VALUE_SIZES.get(t, PRIMITIVE_SIZES.get(t))


NARROW = {"bool": 0xFF, "char": 0xFF, "signed char": 0xFF, "unsigned char": 0xFF, "short": 0xFFFF,
          "unsigned short": 0xFFFF, "wchar_t": 0xFFFF}


def arg_masks(sig):
    """Per stack dword of a call, the bits the callee's declared parameter uses (a bool's low byte, a short's
    low word; all of a dword otherwise), as far as the parameter list is known; [] when it isn't."""
    if sig is None or sig.params is None:
        return []
    params = list(sig.params)
    ret_text = (sig.ret_text or "").strip()
    if ret_text.startswith(("class ", "struct ", "union ")) and not ret_text.endswith(("*", "&")):
        params.insert(0, "void *")          # the hidden return buffer
    out = []
    for p in params:
        t = p.replace("const ", "").strip()
        if t in ("double", "__int64", "unsigned __int64"):
            out += [0xFFFFFFFF, 0xFFFFFFFF]
        elif t.startswith(("class ", "struct ", "union ")) and not t.endswith(("*", "&")) or t == "...":
            break                            # a class by value or varargs: the rest isn't placed
        else:
            out.append(NARROW.get(t, 0xFFFFFFFF))
    return out


def out_size(param):
    """What a callee may write through a pointer or reference parameter: 0 for a const one, the pointee's size,
    or None when unknown. A parameter that isn't a pointer or reference: 0."""
    t = param.strip()
    if not (t.endswith("*") or t.endswith("&")):
        return 0
    inner = t[:-1].strip()
    if inner.endswith("const") or inner.startswith("const "):
        return 0
    if inner.endswith("*") or inner.endswith("&"):
        return 4
    return value_size(inner)


def signature_of(decorated, source_text=None, name=None):
    """What a decorated name (or, for a C function, its definition's text) says about the calling convention,
    the return kind and the argument bytes."""
    und = undecorate(decorated) if decorated else None
    if und:
        conv = next((c for c in CONVENTIONS if (" " + c + " ") in (" " + und + " ")), None)
        ret = None
        head = ""
        if conv:
            head = und.split(" " + conv + " ")[0] if (" " + conv + " ") in und else ""
            for prefix in ("public:", "private:", "protected:"):
                if head.startswith(prefix):
                    head = head[len(prefix):].lstrip()
            for word in ("virtual ", "static "):
                head = head.replace(word, "")
            if head.strip():
                ret = rtype_kind(head)
            else:   # a constructor returns `this` in eax (its callers use it), a destructor nothing
                ret = "void" if "::~" in und else "int32"
        argbytes = None
        lp, rp = und.find("("), und.rfind(")")
        if lp >= 0 and rp > lp:
            # the outermost parameter list: the last top-level "(...)"
            depth, start = 0, None
            for i in range(len(und) - 1, -1, -1):
                if und[i] == ")":
                    if depth == 0:
                        end = i
                    depth += 1
                elif und[i] == "(":
                    depth -= 1
                    if depth == 0:
                        start = i
                        break
            if start is not None:
                params = split_params(und[start + 1:end])
                argbytes = param_bytes(params)
                return Signature(conv, ret, argbytes, [] if params == ["void"] else params,
                                 head.strip() if conv else None)
        return Signature(conv, ret, argbytes)
    if decorated and decorated.startswith("_") and "@" in decorated[1:]:
        try:
            n = int(decorated.rsplit("@", 1)[1])
            return Signature("__stdcall", None, n)
        except ValueError:
            pass
    if source_text and name:
        params = c_params(source_text, name)
        return Signature("__cdecl", c_return_kind(source_text, name), param_bytes(params) if params is not None
                         else None, params)
    if decorated and decorated.startswith("_"):
        return Signature("__cdecl", None, None)
    return Signature()


def c_params(text, name):
    """The parameter types of an ANSI C definition (`int f(PyObject *obj, void **ptr)`), names dropped; None for
    a K&R definition or one that can't be read."""
    lines = [ln for ln in text.splitlines() if not ln.strip().startswith("//")]
    body = " ".join(lines)
    short = name.split("::")[-1]
    k = body.find(short + "(")
    if k < 0:
        k = body.find(short + " (")
    if k < 0:
        return None
    lp = body.index("(", k)
    depth, rp = 0, None
    for j in range(lp, len(body)):
        if body[j] == "(":
            depth += 1
        elif body[j] == ")":
            depth -= 1
            if depth == 0:
                rp = j
                break
    if rp is None:
        return None
    inner = body[lp + 1:rp].strip()
    if inner in ("", "void"):
        return []
    out = []
    for part in split_params(inner):
        part = part.strip()
        if part == "...":
            out.append(part)
            continue
        if "(" in part:
            return None          # a function pointer parameter
        words = part.replace("*", " * ").split()
        if len(words) < 2:
            return None          # K&R: names only
        if words[-1] not in ("*",) and words[-1] not in PRIMITIVE_SIZES:
            words = words[:-1]   # the parameter's name
        t = " ".join(words).replace(" *", "*").replace("*", " *").strip()
        t = t.replace("const ", "")
        stars = t.count("*")
        base = t.replace("*", "").strip()
        out.append(base + (" " + "*" * stars if stars else "") if stars else base)
    return out


def c_return_kind(text, name):
    """The return kind of a C definition from its text: what precedes the function's name."""
    lines = [ln for ln in text.splitlines() if not ln.strip().startswith("//")]
    body = " ".join(lines)
    short = name.split("::")[-1]
    k = body.find(short + "(")
    if k < 0:
        k = body.find(short + " (")
    if k < 0:
        return None
    head = body[:k].replace("static", "").replace("__cdecl", "").replace("DL_EXPORT", "").strip()
    head = head.split(")")[-1].strip() if ")" in head else head
    return rtype_kind(head) if head else "int32"


# ---------------------------------------------------------------------------
# code reading

_cs = None


def cs():
    global _cs
    if _cs is None:
        _cs = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
        _cs.detail = True
    return _cs


class Code:
    """Instructions of one region of bytes (retail's image or our function), decoded on demand."""

    def __init__(self, read):
        self.read = read      # read(addr, n) -> bytes or None
        self.memo = {}

    def at(self, a):
        hit = self.memo.get(a)
        if hit is None:
            raw = self.read(a, 16)
            if not raw:
                return None
            ins = next(cs().disasm(raw, a, 1), None)
            self.memo[a] = hit = ins if ins is not None else False
        return hit or None


def explore(code, start, cap, limit=20000):
    """Recursive descent from start: ({address: instruction}, [ret pop values], {direct call targets},
    [direct jump targets outside [start, cap)]). Jump tables (`jmp [reg*4 + table]`) are followed."""
    seen, rets, calls, tails = {}, [], set(), []
    work = [start]
    while work and len(seen) < limit:
        a = work.pop()
        while start <= a < cap and a not in seen:
            ins = code.at(a)
            if ins is None:
                break
            seen[a] = ins
            m = ins.mnemonic
            nxt = a + ins.size
            if m in ("ret", "retn"):
                rets.append(ins.operands[0].imm if ins.operands else 0)
                break
            if m in ("int3", "hlt", "ud2"):
                break
            if m == "call":
                op = ins.operands[0]
                if op.type == capstone.x86.X86_OP_IMM:
                    calls.add(op.imm & 0xFFFFFFFF)
            elif m == "jmp" or m.startswith("j") or m in ("loop", "loope", "loopne", "jecxz"):
                op = ins.operands[0]
                if op.type == capstone.x86.X86_OP_IMM:
                    t = op.imm & 0xFFFFFFFF
                    if start <= t < cap:
                        work.append(t)
                    elif m == "jmp":
                        tails.append(t)
                elif op.type == capstone.x86.X86_OP_MEM and op.mem.scale == 4 and op.mem.base == 0:
                    table = op.mem.disp & 0xFFFFFFFF
                    for k in range(512):
                        raw = code.read(table + 4 * k, 4)
                        if not raw:
                            break
                        t = struct.unpack("<I", raw)[0]
                        if not start <= t < cap:
                            break
                        work.append(t)
                if m == "jmp":
                    break
            a = nxt
    return seen, rets, calls, tails


def is_frame_op(ins, written, index, prev_all_frame):
    """Whether a prologue-like instruction allocates the frame or saves a register (not an argument push)."""
    m, ops = ins.mnemonic, ins.op_str
    if m == "push" and ops in ("ebx", "esi", "edi", "ebp") and ops not in written:
        return True
    if prev_all_frame:
        if m == "push" and ops in ("ecx", "eax", "0xffffffff", "-1"):
            return True
        if m == "sub" and ops.startswith("esp, "):
            return True
        if m == "push" and index <= 2 and ins.operands and ins.operands[0].type == capstone.x86.X86_OP_IMM:
            return True     # the EH prologue's handler address
        if m == "push" and ops == "eax" and index <= 4:
            return True
        if m == "mov" and ops.startswith("eax, dword ptr fs:"):
            return True
        if m == "mov" and ops.startswith("dword ptr fs:"):
            return True
        if m == "mov" and ops == "ebp, esp":
            return True
    return False


REG_NAMES = {"eax", "ebx", "ecx", "edx", "esi", "edi", "ebp", "esp"}


def regs_written(ins):
    try:
        _, w = ins.regs_access()
    except capstone.CsError:
        return set()
    out = set()
    for r in w:
        n = ins.reg_name(r)
        if n in ("bl", "bh", "bx"):
            n = "ebx"
        elif n in ("si",):
            n = "esi"
        elif n in ("di",):
            n = "edi"
        elif n in ("bp",):
            n = "ebp"
        out.add(n)
    return out


class Listing:
    """A function's instructions in address order, with its frame operations marked, for the stack estimate."""

    def __init__(self, seen):
        self.ins = [seen[a] for a in sorted(seen)]
        self.index = {i.address + i.size: k for k, i in enumerate(self.ins)}   # by return address
        self.frame = set()
        self.alloc_pushes = set()
        written = set()
        all_frame = True
        for k, i in enumerate(self.ins):
            if is_frame_op(i, written, k, all_frame):
                self.frame.add(i.address)
                if i.mnemonic == "push" and i.op_str in ("eax", "ecx", "edx") and all_frame:
                    self.alloc_pushes.add(i.address)
            else:
                all_frame = False
            written |= regs_written(i)
            if i.mnemonic == "mov" and i.op_str == "ebp, esp":
                written.add("ebp")

    def estimate(self, retaddr):
        """The argument bytes of the call that returns to retaddr, read from the pushes before it, or None."""
        k = self.index.get(retaddr)
        if k is None:
            return None
        est = 0
        for j in range(k - 1, -1, -1):
            i = self.ins[j]
            if i.address in self.frame:
                break
            m, ops = i.mnemonic, i.op_str
            if m in ("call", "ret", "retn", "jmp", "int3"):
                break
            if m == "push":
                est += 4
            elif m == "pop":
                est -= 4
            elif m == "add" and ops.startswith("esp, "):
                break         # an earlier __cdecl call's cleanup: this call's arguments are all pushed after it
            elif m == "sub" and ops.startswith("esp, ") and i.operands[1].type == capstone.x86.X86_OP_IMM:
                est += i.operands[1].imm
            elif ops.startswith("esp,"):
                break
        return max(0, est)

    def caller_pops(self, retaddr):
        """Whether the caller cleans the stack after the call returning to retaddr: an `add esp, N` among the next
        few instructions, before any push, pop, call, jump, return or other use of esp (a __cdecl function pointer
        whose result is stored first: `call [esp+N]; mov [esi], eax; add esp, 4`). Such a callee pops nothing."""
        k = self.index.get(retaddr)
        if k is None:
            return False
        for i in self.ins[k + 1:k + 6]:
            m = i.mnemonic
            if m == "add" and i.op_str.startswith("esp, "):
                return True
            if m in ("push", "pop", "call", "ret", "retn", "jmp") or m.startswith("j") or "esp" in i.op_str:
                return False
        return False

    def sets_ecx_before(self, retaddr):
        """Whether one of the few instructions before the call returning to retaddr writes ecx (and nothing
        in between is another call or a jump)."""
        k = self.index.get(retaddr)
        if k is None:
            return False
        call = self.ins[k]
        if "ecx" in call.op_str or "esp" in call.op_str:
            return False      # `call [ecx+N]`: ecx is a COM vtable; `call [esp+N]`: a function pointer
        if k + 1 < len(self.ins) and self.ins[k + 1].mnemonic == "add" and \
                self.ins[k + 1].op_str.startswith("esp, "):
            return False      # the caller pops the arguments: __cdecl
        for j in range(k - 1, max(-1, k - 10), -1):
            i = self.ins[j]
            if i.mnemonic in ("call", "ret", "retn", "jmp") or i.mnemonic.startswith("j"):
                return False
            if "ecx" in regs_written(i):
                return True
        return False

    def float_after(self, retaddr):
        """Whether the code after the call uses st0 before loading anything: the callee returned a float."""
        k = self.index.get(retaddr)
        if k is None:
            return False
        for i in self.ins[k + 1:k + 9]:
            m = i.mnemonic
            if m in ("call", "ret", "retn", "jmp") or (m.startswith("j")):
                return False
            if m.startswith("f"):
                if m in ("fnstcw", "fstcw", "fldcw", "fwait", "wait", "fninit", "fnclex", "fnstsw", "fstsw"):
                    continue
                return not (m in ("fld", "fild", "fldz", "fld1", "fldpi", "fldl2e", "fldl2t", "fldlg2", "fldln2")
                            and "st(" not in i.op_str)
        return False


def callee_returns_float(code, target, cap, depth=0):
    """Whether retail's callee leaves a value in st0: the last x87 operation before each of its returns."""
    seen, rets, _, tails = explore(code, target, cap, 4000)
    if not seen:
        return False
    ins = [seen[a] for a in sorted(seen)]
    verdict = None
    for k, i in enumerate(ins):
        if i.mnemonic not in ("ret", "retn"):
            continue
        for j in range(k - 1, max(-1, k - 24), -1):
            p = ins[j]
            m = p.mnemonic
            if m == "call":
                break
            if m.startswith("f") and m not in ("fnstcw", "fstcw", "fldcw", "fwait", "fnstsw", "fstsw", "fnclex"):
                popping = m in ("fstp", "fistp", "fcomp", "fcompp", "fucomp", "fucompp", "fbstp") or (
                    m in ("fst", "fist") and "ptr" in p.op_str)
                return not popping
            if m in ("ret", "retn", "jmp"):
                break
    if verdict is None and tails and depth < 2:
        return any(callee_returns_float(code, t, t + 0x4000, depth + 1) for t in tails[:2])
    return False


def thiscall_like(code, target):
    """Whether an unnamed callee reads ecx before writing it."""
    a = target
    for _ in range(10):
        i = code.at(a)
        if i is None:
            return False
        try:
            r, w = i.regs_access()
        except capstone.CsError:
            return False
        rn = {i.reg_name(x) for x in r}
        wn = {i.reg_name(x) for x in w}
        if rn & {"ecx", "cx", "cl", "ch"}:
            return True
        if wn & {"ecx", "cx", "cl", "ch"}:
            return False
        if i.mnemonic in ("call", "ret", "retn", "jmp") or i.mnemonic.startswith("j"):
            return False
        a += i.size
    return False


# ---------------------------------------------------------------------------
# the program: retail's image and our compiled functions

class Program:
    def __init__(self):
        t = time.time()
        self.rep = decomp.load_report()
        self.rows = {int(r["addr"], 16): r for r in self.rep["functions"]}
        all_units = decomp.source_files()
        objdir = decomp.BUILD / "obj"
        objs = {u: objdir / (u + ".obj") for u in all_units if (objdir / (u + ".obj")).exists()}
        self.units = decomp.load_units(objs, all_units)
        self.img = decomp.pe.Image(decomp.target_image())
        self.res = decomp.Resolver(self.img, self.units, decomp.extra_symbols())
        decomp.prepare_copies(self.res, objs)
        self.names = {}      # address -> decorated name
        self.entries = {}    # address -> (unit, entry)
        for u in self.units.values():
            for e in u.entries:
                s = u.symbols.get(e.addr)
                if e.kind == "FUNCTION":
                    self.entries.setdefault(e.addr, (u, e))
                if s is not None:
                    self.names.setdefault(e.addr, s.name)
        self.addresses = defaultdict(set)
        for name, a in self.res.globals.items():
            self.names.setdefault(a, name)
            self.addresses[name].add(a)
        for name, per in self.res.copies.items():
            for a in per.values():
                self.names.setdefault(a, name)
                self.addresses[name].add(a)
        self.slots = sorted(self.img.imports())
        self.slot_stub = {s: IMPORTS + 16 * k for k, s in enumerate(self.slots)}
        self.stub_slot = {v: k for k, v in self.slot_stub.items()}
        self.code = Code(self.img.read)
        self.sigs = {}
        self.pops = {}
        self.floats = {}
        self.fields = {}     # function address -> the byte offsets of its relocation fields (ours)
        self.by_content = {}
        self.inlines = {}    # address -> inline_body
        self.load_time = time.time() - t

    # --- callees ---------------------------------------------------------

    def signature(self, addr):
        hit = self.sigs.get(addr)
        if hit is None:
            name = self.names.get(addr)
            text = None
            if name and not name.startswith("?") and addr in self.entries:
                text = self.entries[addr][1].text
                hit = signature_of(name, text, self.entries[addr][1].name)
            else:
                hit = signature_of(name)
            self.sigs[addr] = hit
        return hit

    def import_signature(self, slot):
        name = self.names.get(slot)
        if name and name.startswith("__imp__") and "@" in name:
            try:
                return Signature("__stdcall", None, int(name.rsplit("@", 1)[1]))
            except ValueError:
                pass
        if name and name.startswith("__imp_?"):
            return signature_of(name[len("__imp_"):])
        return Signature()

    def pop_of(self, addr):
        """What retail's callee at addr pops on return, or None when its returns disagree or none is found."""
        if addr in self.pops:
            return self.pops[addr]
        stop = self.res.next_start(addr)
        cap = stop if stop and stop - addr < 0x20000 else addr + 0x8000
        seen, rets, _, tails = explore(self.code, addr, cap, 6000)
        values = set(rets)
        for t in tails[:3]:
            if self.img.section_of(t) and self.img.section_of(t)[0] == ".text":
                s2, r2, _, _ = explore(self.code, t, t + 0x4000, 3000)
                values.update(r2)
        out = values.pop() if len(values) == 1 else None
        self.pops[addr] = out
        return out

    def returns_float(self, addr):
        if addr not in self.floats:
            sig = self.signature(addr)
            if sig.ret is not None:
                self.floats[addr] = sig.ret == "float"
            else:
                stop = self.res.next_start(addr)
                cap = stop if stop and stop - addr < 0x20000 else addr + 0x8000
                self.floats[addr] = callee_returns_float(self.code, addr, cap)
        return self.floats[addr]

    def inline_body(self, addr):
        """(lo, hi, Listing) of an annotated function at addr that a header defines (an inline or a template
        member: a body one compilation may expand where another calls it), else None. CRT and allocator
        callees keep their own handling."""
        if addr in self.inlines:
            return self.inlines[addr]
        out = None
        hit = self.entries.get(addr)
        name = self.names.get(addr)
        if not (name in REAL_NAMES or ALLOC_NAMES.get(name) or name in FREE_NAMES or self.import_thunk(addr)):
            header = hit is not None and str(hit[1].path).lower().endswith((".h", ".hpp", ".inl"))
            seen, _, calls, tails = explore(self.code, addr, self.extent(addr), 8000)
            if seen:
                hi = max(a + i.size for a, i in seen.items())
                # a leaf (no call, no indirect jump out, small): a constructor, a copy, an operator=, an
                # accessor; a stub wouldn't write its object, and running it costs nothing
                leaf = not calls and not tails and hi - addr <= LEAF_MAX and not any(
                    i.mnemonic == "call" or (i.mnemonic == "jmp" and i.operands and
                                             i.operands[0].type != capstone.x86.X86_OP_IMM)
                    for i in seen.values())
                if header or leaf:
                    out = (addr, hi, Listing(seen))
        self.inlines[addr] = out
        return out

    def header_defined(self, addr):
        """Whether the annotated function at addr is defined in a header (an inline or template member)."""
        hit = self.entries.get(addr)
        return hit is not None and str(hit[1].path).lower().endswith((".h", ".hpp", ".inl"))

    def import_thunk(self, addr):
        """The import slot a `jmp dword ptr [slot]` thunk at addr goes through, or None."""
        raw = self.img.read(addr, 6)
        if raw and raw[:2] == b"\xff\x25":
            slot = struct.unpack("<I", raw[2:])[0]
            if slot in self.slot_stub:
                return slot
        return None

    def extent(self, addr, fallback=0x8000):
        stop = self.res.next_start(addr)
        cap = stop if stop and stop - addr < 0x40000 else addr + fallback
        return cap

    # --- our function ----------------------------------------------------

    def copy_by_content(self, u, sym):
        """Retail's address of a read-only constant of ours (a string literal `??_C@`, a float `__real@`) that has
        no recorded address: the first place retail's .rdata or .data holds the same bytes. Any copy reads the
        same; a writable datum gets no stand-in (None)."""
        if not sym.defined or not (sym.name.startswith("??_C@") or sym.name.startswith("__real@")):
            return None
        key = (u.name, sym.name)
        if key in self.by_content:
            return self.by_content[key]
        sec = u.obj.section(sym.section)
        start, end = u.obj.extent(sym)
        want = bytes(sec.data[start:end])
        if sym.name.startswith("??_C@") and b"\0" in want:
            want = want[:want.index(b"\0") + 1]
        found = None
        if len(want) >= 2:
            for name, va, vsize, rawptr, rawsize in self.img.sections:
                if name not in (".rdata", ".data"):
                    continue
                k = self.img.data.find(want, rawptr, rawptr + rawsize)
                while k >= 0 and sym.name.startswith("__real@") and (k - rawptr) % 4:
                    k = self.img.data.find(want, k + 1, rawptr + rawsize)
                if k >= 0:
                    found = va + k - rawptr
                    break
        self.by_content[key] = found
        return found

    def constant_bytes(self, u, sym):
        """The bytes of a string literal or float constant of ours (a literal up to its NUL), or None."""
        if not sym.defined or not (sym.name.startswith("??_C@") or sym.name.startswith("__real@")):
            return None
        sec = u.obj.section(sym.section)
        start, end = u.obj.extent(sym)
        want = bytes(sec.data[start:end])
        if sym.name.startswith("??_C@") and b"\0" in want:
            want = want[:want.index(b"\0") + 1]
        return want

    def holds_constant(self, u, sym, addr):
        """Whether retail holds the constant's bytes at addr (always true for a datum that isn't one)."""
        want = self.constant_bytes(u, sym)
        return want is None or self.img.read(addr, len(want)) == want

    def ours(self, addr):
        """(bytes at SCRATCH, bytes as relocated at addr, unresolved {site offset: (name, kind)}) or an error."""
        hit = self.entries.get(addr)
        if hit is None:
            return None, "no annotated function at 0x%X" % addr
        u, e = hit
        sym = u.symbols.get(e.addr)
        if sym is None or u.obj is None:
            return None, "no compiled symbol (%s)" % u.errors.get(e.addr, "not compiled")
        sec = u.obj.section(sym.section)
        start, end = u.obj.function_extent(sym)
        relocs = [r for r in sec.relocs if start <= r[0] < end]
        agree = self.res.agree.get((u.name, e.addr))
        if agree is None:
            agree = decomp.agreeing_sites(sec.data[start:end], relocs, start, self.img.read(e.addr, end - start))
        unresolved = {}
        data, _ = self.res.relocate(u, sec, start, end, e.addr, unresolved=unresolved, trusted=agree.__contains__)
        poison = {}
        delta = SCRATCH - addr
        for off, symidx, typ in relocs:
            i = off - start
            site = addr + i
            if off in agree and (typ != coff.IMAGE_REL_I386_DIR32 or self.holds_constant(
                    u, u.obj.symbols[symidx], (struct.unpack_from("<I", data, i)[0] -
                                               struct.unpack_from("<i", sec.data, off)[0]) & 0xFFFFFFFF)):
                # retail's own value at an agreeing site is the referent's; but the same instruction at the same
                # offset can push another referent (block layout), which a constant's bytes there tell
                continue
            name = u.obj.symbols[symidx].name
            canon = self.res.canon.get(name)
            if canon is not None and not self.holds_constant(u, u.obj.symbols[symidx], canon):
                # the tree's vote came from sites that don't align with retail's (one function, misplaced by
                # block layout): the constant goes where retail holds its bytes
                canon = self.copy_by_content(u, u.obj.symbols[symidx])
            if site not in unresolved:
                # resolved; but a compiler constant's address read at a site that isn't retail's own can be
                # retail's dword at ours' offset: the tree's one address for the name (decide_copies) is the datum
                if typ == coff.IMAGE_REL_I386_DIR32:
                    addend = struct.unpack_from("<i", sec.data, off)[0]
                    fix = canon
                    if fix is None and not self.holds_constant(u, u.obj.symbols[symidx], (struct.unpack_from(
                            "<I", data, i)[0] - addend) & 0xFFFFFFFF):
                        fix = self.copy_by_content(u, u.obj.symbols[symidx])
                    if fix is not None:
                        struct.pack_into("<I", data, i, (fix + addend) & 0xFFFFFFFF)
                continue
            where = sorted(self.addresses.get(name, ()))
            target = where[0] if where else canon if canon is not None else \
                self.copy_by_content(u, u.obj.symbols[symidx])
            if target is None:
                k = poison.setdefault(name, len(poison))
                target = POISON + 0x1000 * k
            addend = struct.unpack_from("<i", sec.data, off)[0]
            if typ == coff.IMAGE_REL_I386_REL32:
                value = (target + addend - (site + 4)) & 0xFFFFFFFF
            else:
                value = (target + addend) & 0xFFFFFFFF
            struct.pack_into("<I", data, i, value)
        at_addr = bytes(data)
        scratch = bytearray(data)
        size = len(data)
        for off, symidx, typ in relocs:
            i = off - start
            value = struct.unpack_from("<I", scratch, i)[0]
            if typ == coff.IMAGE_REL_I386_REL32:
                struct.pack_into("<I", scratch, i, (value - delta) & 0xFFFFFFFF)
            elif typ == coff.IMAGE_REL_I386_DIR32 and addr <= value < addr + size:
                struct.pack_into("<I", scratch, i, (value + delta) & 0xFFFFFFFF)
        names = {POISON + 0x1000 * k: n for n, k in poison.items()}
        self.fields[addr] = {off - start + k for off, _, _ in relocs for k in range(4)}
        return (bytes(scratch), bytes(data), names), None


# ---------------------------------------------------------------------------
# one emulator, reset between runs

class Fault(Exception):
    pass


class Run:
    """What one run did."""

    def __init__(self):
        self.calls = []          # [(key, ecx, args, memsnap)]
        self.outcome = "ok"      # ok, fault, budget, unsupported, unresolved, stack
        self.detail = ""
        self.ret = None          # (eax, edx, st0 bits, x87 depth)
        self.saved = None
        self.esp = None
        self.writes = {}         # byte address -> (old, new)
        self.dirty = set()       # bytes written since the last call
        self.at_call = {}        # byte address -> its value at the last call
        self.fp = {}             # byte address -> (base, size) of the x87 store that last wrote it
        self.blocks = 0
        self.unknown_sites = []  # return addresses of the calls whose pop was a guess, in order
        self.occurrence = Counter()  # call key -> calls of it so far (the stub answers' key)
        self.weak = None         # the first call passed a stack pointer to something the stub can't fill
        self.valid = True


class Emu:
    def __init__(self, prog, fpcw=0x027F):
        self.prog = prog
        self.fpcw = fpcw
        uc = self.uc = U.Uc(U.UC_ARCH_X86, U.UC_MODE_32)
        img = prog.img
        lo = img.base
        hi = max(s[1] + max(s[2], s[4]) for s in img.sections)
        hi = (hi + PAGE - 1) & ~(PAGE - 1)
        data = next(s for s in img.sections if s[0] == ".data")
        self.bss_lo = (data[1] + data[4] + PAGE - 1) & ~(PAGE - 1)
        self.bss_hi = (data[1] + data[2] + PAGE - 1) & ~(PAGE - 1)
        self.bss_first = data[1] + data[4]        # the bss tail's first byte (may share a page with .data)
        self.img_lo, self.img_hi = lo, hi
        uc.mem_map(lo, hi - lo)
        uc.mem_write(lo, img.data[:PAGE])
        for name, va, vsize, rawptr, rawsize in img.sections:
            n = min(rawsize, vsize) if vsize else rawsize
            if va + n > self.bss_lo:
                n = self.bss_lo - va
            uc.mem_write(va, img.data[rawptr:rawptr + n])
        self.text_lo = img.text[1]
        self.text_hi = img.text[1] + img.text[2]
        # segments: flat code/data, fs at the TIB
        uc.mem_map(GDT, PAGE)
        gdt = b"\0" * 8 + self._desc(0, 0xFFFFF, 0x9B) + self._desc(0, 0xFFFFF, 0x93) + self._desc(TIB, 0xFFFFF, 0x93)
        uc.mem_write(GDT, gdt)
        uc.reg_write(X.UC_X86_REG_GDTR, (0, GDT, len(gdt) - 1, 0))
        uc.reg_write(X.UC_X86_REG_CS, 0x08)
        for r in (X.UC_X86_REG_DS, X.UC_X86_REG_ES, X.UC_X86_REG_SS, X.UC_X86_REG_GS):
            uc.reg_write(r, 0x10)
        uc.reg_write(X.UC_X86_REG_FS, 0x18)
        uc.mem_map(STUBS, STUBS_SIZE)
        uc.mem_map(IMPORTS, IMPORTS_SIZE)
        uc.mem_write(IMPORTS, b"\xc3" * IMPORTS_SIZE)
        for slot, stub in prog.slot_stub.items():
            uc.mem_write(slot, struct.pack("<I", stub))
        self.stub_at = {}
        code = bytearray()
        for p in range(0, MAX_POP + 4, 4):
            for fl in (False, True):
                self.stub_at[(p, fl)] = STUBS + len(code)
                c = b"\xa1" + struct.pack("<I", RET_EAX) + b"\x8b\x15" + struct.pack("<I", RET_EDX)
                if fl:
                    c += b"\xdd\x05" + struct.pack("<I", RET_ST0)
                c += (b"\xc2" + struct.pack("<H", p)) if p else b"\xc3"
                code += c + b"\x90" * (-len(c) % 4)
        uc.mem_write(STUBS, bytes(code))
        # init: fninit; fldcw [CW]; jmp [TARGET]
        uc.mem_write(INIT, b"\xdb\xe3" + b"\xd9\x2d" + struct.pack("<I", CW) + b"\xff\x25" + struct.pack("<I", TARGET))
        # epilogue: mov [RES+8], eax; mov [RES+12], edx; fnstsw ax; mov [RES+16], ax; fstp qword [RES]
        epi = (b"\xa3" + struct.pack("<I", RES + 8) + b"\x89\x15" + struct.pack("<I", RES + 12) + b"\xdf\xe0" +
               b"\x66\xa3" + struct.pack("<I", RES + 16) + b"\xdd\x1d" + struct.pack("<I", RES))
        assert len(epi) <= EPI_END - EPI
        uc.mem_write(EPI, epi + b"\x90" * (EPI_END - EPI - len(epi)))
        uc.mem_map(STACK_LO, STACK_HI - STACK_LO)
        uc.mem_map(TIB, PAGE)
        uc.mem_map(SCRATCH, SCRATCH_SIZE)
        uc.mem_map(HEAP_LO, HEAP_SIZE)
        uc.mem_map(ALLOC, ALLOC_SIZE)
        # the tool's own code and tables, put back before every run if a run wrote over them
        self.fixed = [(a, bytes(uc.mem_read(a, n))) for a, n in ((GDT, PAGE), (STUBS, DATA - STUBS),
                                                                  (IMPORTS, IMPORTS_SIZE))]
        self.filled = None
        self.memory = {}
        self.page_source = None   # p -> the page's bytes or None (seeded): replay's captured memory
        self.answers = None       # {(call key, occurrence): (eax, edx)}: replay's recorded callee returns
        self.seed_bss = True      # False: .data and .bss come from page_source too (unmapped here, mapped lazily)
        self.lazy = set()
        self.run = None
        uc.hook_add(U.UC_HOOK_MEM_UNMAPPED, self._unmapped)
        uc.hook_add(U.UC_HOOK_MEM_WRITE, self._write)
        uc.hook_add(U.UC_HOOK_BLOCK, self._block)
        uc.hook_add(U.UC_HOOK_INTR, self._intr)
        uc.hook_add(U.UC_HOOK_MEM_READ, self._read_stack, begin=STACK_LO, end=STACK_HI - 1)
        self.installed = None

    @staticmethod
    def _desc(base, limit, access, flags=0xC):
        return struct.pack("<Q", (limit & 0xFFFF) | ((base & 0xFFFFFF) << 16) | (access << 40) |
                           (((limit >> 16) & 0xF) << 48) | (flags << 52) | (((base >> 24) & 0xFF) << 56))

    # --- hooks -------------------------------------------------------------

    last_fetch = False   # the last unmapped access was an instruction fetch (_block: a first arrival, not a resume)

    def _unmapped(self, uc, access, addr, size, value, _):
        run = self.run
        self.last_fetch = access == U.UC_MEM_FETCH_UNMAPPED
        if (addr & ~0xFFF) in self.ctx.poison:
            run.outcome = "unresolved"
            run.detail = "reached referent %s, which has no address" % self.ctx.poison.get(addr & ~0xFFF, "?")
            return False
        if access == U.UC_MEM_FETCH_UNMAPPED and not self._return_address_ok(uc):
            run.outcome = "stack"
            run.detail = "control left through a return to 0x%X (a callee's pop was wrong)" % addr
            return False
        if addr < NULL_LIMIT and not self.ctx.nullmap:
            run.outcome = "fault"
            run.detail = "%s at 0x%X" % ({U.UC_MEM_READ_UNMAPPED: "read", U.UC_MEM_WRITE_UNMAPPED: "write",
                                           U.UC_MEM_FETCH_UNMAPPED: "fetch"}.get(access, "access"), addr)
            return False
        page = addr & ~(PAGE - 1)
        last = (addr + size - 1) & ~(PAGE - 1)
        self.pending = [p for p in range(page, last + PAGE, PAGE) if p not in self.lazy]
        return False

    def _map_lazy(self, p):
        """Map one page on first touch, with the trial's content (zero or seeded for .bss), or what page_source
        gives for it (tools/replay.py: captured memory; None for seeded content)."""
        uc = self.uc
        if len(self.lazy) >= MAX_PAGES:
            self.run.outcome = "budget"
            self.run.detail = "more than %d pages touched" % MAX_PAGES
            return False
        got = None
        if self.page_source is not None:
            got = self.page_source(p)
            if self.run.outcome != "ok":
                return False
        try:
            uc.mem_map(p, PAGE)
        except U.UcError:
            return False
        self.lazy.add(p)
        uc.mem_write(p, got if got is not None else page_content(self.ctx.seed, p, self.ctx.profile))
        return True

    def _write(self, uc, access, addr, size, value, _):
        if STACK_LO <= addr < STACK_HI:
            ctx = self.ctx
            if uc.reg_read(X.UC_X86_REG_EIP) not in ctx.alloc_pushes:
                ctx.stack_def.update(range(addr, addr + size))
            if ctx.fp_store():
                for k in range(size):
                    ctx.stack_fp[addr + k] = (addr, size)
            else:
                for k in range(size):
                    ctx.stack_fp.pop(addr + k, None)
            return
        if TIB <= addr < TIB + PAGE or STUBS <= addr < STUBS + STUBS_SIZE or (addr < NULL_LIMIT and
                                                                              not self.ctx.nullmap):
            return
        run = self.run
        old = None
        new = (value & ((1 << (8 * size)) - 1)).to_bytes(size, "little") if size <= 8 else None
        if new is None:
            # a store wider than the hook's value (fstp tbyte): journaled so the run is undone, not compared
            try:
                old = bytes(uc.mem_read(addr, size))
            except U.UcError:
                return
            for k in range(size):
                run.writes.setdefault(addr + k, (old[k], old[k]))
            return
        if size == 4 and (value & ~0xFFF) in self.ctx.poison and run.outcome == "ok":
            run.outcome = "unresolved"
            run.detail = "stored referent %s, which has no address" % self.ctx.poison.get(value & ~0xFFF, "?")
            uc.emu_stop()
        if len(run.writes) > MAX_WRITES and run.outcome == "ok":
            run.outcome = "budget"
            run.detail = "more than %d bytes written" % MAX_WRITES
            uc.emu_stop()
        fp = self.ctx.fp_store()
        for k in range(size):
            a = addr + k
            w = run.writes.get(a)
            if w is None:
                if old is None:
                    try:
                        old = bytes(uc.mem_read(addr, size))
                    except U.UcError:
                        return    # an unmapped page: the write faults, the page is mapped, and it runs again
                run.writes[a] = (old[k], new[k])
                run.dirty.add(a)
            else:
                run.writes[a] = (w[0], new[k])
                run.dirty.add(a)
            if fp:
                run.fp[a] = (addr, size)
            else:
                run.fp.pop(a, None)

    def _read_stack(self, uc, access, addr, size, value, _):
        """A read of a stack byte nothing wrote this run (an uninitialised local, an out-parameter a stub didn't
        fill) reads 0 on both sides: the two frames lay their slots out differently, and what a slot held before
        (a `push ecx` that only allocates it, an earlier temporary) is not the source's value."""
        defined = self.ctx.stack_def
        if addr in defined and addr + size - 1 in defined:
            return
        fresh = [a for a in range(addr, addr + size) if a not in defined]
        if fresh:
            for a in fresh:
                uc.mem_write(a, b"\0")
            defined.update(fresh)

    def _intr(self, uc, intno, _):
        run = self.run
        run.outcome = "fault"
        run.detail = {0: "divide error", 3: "int3", 6: "invalid opcode"}.get(intno, "interrupt %d" % intno)
        if intno == 6:
            run.outcome = "unsupported"
        uc.emu_stop()

    def _block(self, uc, addr, size, _):
        ctx = self.ctx
        run = self.run
        run.blocks += 1
        if run.blocks > self.block_budget and run.outcome == "ok":
            run.outcome = "budget"
            run.detail = "%d blocks" % self.block_budget
        if run.outcome != "ok":
            # the run is over (budget, a stop from another hook): emu_stop lets blocks run on, unstubbed, so
            # end at the stop address instead
            uc.reg_write(X.UC_X86_REG_EIP, EPI_END)
            return
        crt = ctx.crt_stack
        if crt:
            # inside a CRT helper: everything it calls runs for real too (the math's internal helpers), until
            # it returns to the code that called it; only an import is still a stub
            if addr == crt[-1]:
                crt.pop()
            elif STUBS <= addr < STUBS + STUBS_SIZE or (self.text_lo <= addr < self.text_hi and
                                                        self.prog.import_thunk(addr) is None):
                return
        if addr == self.resume_pc and self.last_fetch:
            # the fault was a fetch: the block never ran, so this is its first arrival (a call through a pointer
            # into a page mapped just now), not a resume. Taken for a resume, the call was never stubbed and the
            # page's seeded bytes ran as code (SendShipUpdates' differing byte; SendMessages never returned)
            self.resume_pc = None
        if addr == self.resume_pc:
            # the emulation restarted here after mapping a page the instruction faulted on (execute): the same
            # block again, not a call to it (a function whose first instruction reads a lazily mapped global)
            self.resume_pc = None
            if ctx.lo <= addr < ctx.hi:
                ctx.cover.add((addr, size))
            return
        self.resume_pc = None
        if ctx.lo <= addr < ctx.hi:
            ctx.cover.add((addr, size))
            if addr not in ctx.boundary:
                return
        if addr == ctx.entry and not ctx.entered:
            ctx.entered = True
            return
        if STUBS <= addr < STUBS + STUBS_SIZE:
            return
        if addr in ctx.crt_entries:
            crt.append(struct.unpack("<I", uc.mem_read(uc.reg_read(X.UC_X86_REG_ESP), 4))[0])
            return
        if self.answers is not None and addr not in ctx.setup_real and self.text_lo <= addr < self.text_hi and \
                ("0x%X" % addr, self.run.occurrence["0x%X" % addr]) in self.answers and \
                not self.prog.header_defined(addr):
            # replay: a callee the live call made answers with its recorded return, also a leaf behave would run
            # for real (it would read an object whose constructor, a stub, never wrote it); a header inline and
            # the callees the two call sets disagree on still run for real
            self._call(uc, addr)
            return
        for lo, hi in ctx.real_ranges:
            if lo <= addr < hi and (addr not in ctx.boundary or addr in ctx.real_entries):
                return
        body = self.prog.inline_body(addr) if self.text_lo <= addr < self.text_hi else None
        if body is not None and self._return_address_ok(uc):
            # an inline the source defines in a header (one side may expand it): its body runs for real on both
            # sides, wherever it is called from, so an inline boundary is not a behaviour difference
            lo, hi, lst = body
            ctx.real_ranges.append((lo, hi))
            ctx.real_entries.add(addr)
            ctx.listings.append((lo, hi, lst))
            return
        self._call(uc, addr)

    # --- a call ----------------------------------------------------------------

    def _return_address_ok(self, uc):
        """Whether [esp] is a return into code a call could have come from: the function, a real callee or the
        trampolines. Anything else means the stack is off and a `ret` went astray (not a call)."""
        ctx = self.ctx
        try:
            v = struct.unpack("<I", uc.mem_read(uc.reg_read(X.UC_X86_REG_ESP), 4))[0]
        except U.UcError:
            return False
        if ctx.lo <= v < ctx.hi or STUBS <= v < STUBS + STUBS_SIZE:
            return True
        if ctx.crt_stack and self.text_lo <= v < self.text_hi:
            return True
        return any(lo <= v < hi for lo, hi in ctx.real_ranges)

    def _call(self, uc, target):
        ctx, run, prog = self.ctx, self.run, self.prog
        esp = uc.reg_read(X.UC_X86_REG_ESP)
        retaddr = struct.unpack("<I", uc.mem_read(esp, 4))[0]
        if not self._return_address_ok(uc):
            run.outcome = "stack"
            run.detail = "control left through a return to 0x%X (a callee's pop was wrong)" % target
            uc.emu_stop()
            return
        slot = prog.stub_slot.get(target)
        if slot is None and prog.img.text[1] <= target < self.text_hi:
            slot = prog.import_thunk(target)
        if slot is not None:
            key = "imp:" + prog.names.get(slot, "0x%X" % slot).replace("__imp_", "")
            sig = prog.import_signature(slot)
            pop = sig.argbytes if sig.conv == "__stdcall" else (0 if sig.conv == "__cdecl" else None)
            fl, thiscall, name = False, False, prog.names.get(slot)
            argbytes = sig.argbytes
        elif self.text_lo <= target < self.text_hi:
            name = prog.names.get(target)
            key = "0x%X" % target
            sig = prog.signature(target)
            pop = prog.pop_of(target)
            if pop is None and sig.conv in ("__cdecl",):
                pop = 0
            fl = prog.returns_float(target)
            thiscall = sig.conv == "__thiscall" if sig.conv else thiscall_like(prog.code, target)
            argbytes = sig.argbytes if sig.argbytes is not None else (pop if pop else None)
        else:
            name = None
            key = "ind:0x%X" % target      # a virtual call through memory the trial seeded
            pop = None
            fl = None
            thiscall = None                # decided from the call site below
            argbytes = None
        listing = ctx.listing_for(retaddr)
        if thiscall is None:
            # an indirect call is a thiscall when the code sets ecx just before it (a virtual call); a COM
            # __stdcall method or a __cdecl function pointer gets its arguments on the stack only
            thiscall = bool(listing and listing.sets_ecx_before(retaddr))
        if pop is None:
            pop = ctx.assign.get(retaddr)
            if pop is None:
                est = listing.estimate(retaddr) if listing else None
                pop = est if est is not None and est <= MAX_POP else 0
                if listing and listing.caller_pops(retaddr):
                    # the caller cleans up: the callee pops nothing, and its arguments are still the pushes
                    if argbytes is None:
                        argbytes = pop
                    pop = 0
                ctx.assign[retaddr] = pop
            if retaddr not in run.unknown_sites:
                run.unknown_sites.append(retaddr)
            if argbytes is None:
                argbytes = pop
        if fl is None:
            fl = listing.float_after(retaddr) if listing else False
        if argbytes is None:
            est = listing.estimate(retaddr) if listing else None
            argbytes = est or 0
        argbytes = min(argbytes, MAX_POP)
        n = argbytes // 4
        raw = bytes(uc.mem_read(esp + 4, 4 * n)) if n else b""
        masks = arg_masks(sig) if slot is None and name else []
        args = []
        for k in range(n):
            v = struct.unpack_from("<I", raw, 4 * k)[0]
            if k < len(masks):
                v &= masks[k]   # a bool, char or short argument: the callee reads its low bits only
            a = esp + 4 + 4 * k
            fpw = ctx.stack_fp.get(a)
            args.append(self.canon(v, fpw[1] if fpw else None))
        ecx = self.canon(uc.reg_read(X.UC_X86_REG_ECX)) if thiscall else None
        # what memory changed since the previous call (the state at each call agrees in two runs exactly when
        # every such change does)
        delta = []
        for a in run.dirty:
            if a < NULL_LIMIT:
                continue      # the low 64 KB (net_changes)
            old, new = run.writes[a]
            if new != run.at_call.get(a, old):
                delta.append((a, new))
                run.at_call[a] = new
        run.dirty = set()
        snap = tuple(sorted(delta))
        k = len(run.calls)
        run.calls.append((key, ecx, tuple(args), snap, name))
        # the answer depends on the callee and how many times it was called before, not on the global order:
        # a call one side makes and the other doesn't shifts no later answer
        nth = run.occurrence[key]
        run.occurrence[key] += 1
        rng = random.Random(mix(ctx.seed, nth, zlib.crc32(key.encode())))
        model = ALLOC_NAMES.get(name) if name else None
        hidden = self._fill_outputs(uc, k, esp, raw, sig if slot is None and name else None)
        if model:
            size = struct.unpack("<I", raw[:4])[0] if raw else 16
            eax = ctx.bump
            ctx.bump += (min(size, 0x100000) + 31) & ~15
            if ctx.bump >= ALLOC + ALLOC_SIZE - 0x100000:
                ctx.bump = ALLOC
            if model == "calloc" and len(raw) >= 8:
                total = min(size * struct.unpack_from("<I", raw, 4)[0], 0x100000)
                if ctx.bump + total >= ALLOC + ALLOC_SIZE:
                    ctx.bump = ALLOC
                eax = ctx.bump
                ctx.bump += (total + 31) & ~15
                uc.mem_write(eax, b"\0" * total)
            edx = 0
        elif self.answers is not None and (key, nth) in self.answers:
            eax, edx = self.answers[(key, nth)]   # tools/replay.py: what the live callee returned
        else:
            eax = rng.choice(ctx.consts) if ctx.consts and rng.random() < 0.2 else structured(rng)
            edx = structured(rng)
        if hidden is not None:
            eax = hidden      # a class returned by value: the callee returns its buffer
        uc.mem_write(RET_EAX, struct.pack("<II", eax, edx))
        if fl:
            r = rng.random()
            val = rng.choice([0.0, 1.0, -1.0, 0.5, 2.0, 10.0]) if r < 0.4 else rng.uniform(-100.0, 100.0)
            uc.mem_write(RET_ST0, struct.pack("<d", val))
        pop = pop if 0 <= pop <= MAX_POP and pop % 4 == 0 else 0
        uc.reg_write(X.UC_X86_REG_EIP, self.stub_at[(pop, bool(fl))])

    def _fill_outputs(self, uc, k, esp, raw, sig):
        """A stub's writes through the stack pointers it is passed: a known pointee gets values drawn from
        (trial, call, argument), the same on both sides, so a caller reading its out-parameter or its returned
        buffer reads the same; an unknown one marks the run weak from this call on. Returns the buffer address
        of a class returned by value, else None."""
        ctx, run = self.ctx, self.run
        words = [struct.unpack_from("<I", raw, 4 * i)[0] for i in range(len(raw) // 4)]
        on_stack = [i for i, v in enumerate(words) if STACK_LO <= v < STACK_HI]
        if not on_stack:
            return None
        if sig is None or sig.params is None:
            if run.weak is None:
                run.weak = k
            return None
        slots = list(sig.params)
        hidden = None
        ret_text = (sig.ret_text or "").strip()
        if ret_text.startswith(("class ", "struct ", "union ")) and not ret_text.endswith(("*", "&")):
            slots.insert(0, ret_text + " &")     # the hidden return buffer comes first (value_size: its size)
            hidden = True
        for i in on_stack:
            if i >= len(slots):
                continue
            size = out_size(slots[i])
            if size is None:
                if run.weak is None:
                    run.weak = k
                continue
            if size:
                rng = random.Random(mix(ctx.seed, k, i, 0x0D7))
                data = b"".join(struct.pack("<I", f32(rng.choice(FLOATS32)) if rng.random() < 0.7 else
                                            structured(rng)) for _ in range((size + 3) // 4))[:size]
                uc.mem_write(words[i], data)
                ctx.stack_def.update(range(words[i], words[i] + size))
        if hidden and on_stack and on_stack[0] == 0:
            return words[0]
        return None

    def _ensure(self, addr, size):
        for p in range(addr & ~(PAGE - 1), addr + size, PAGE):
            if p not in self.lazy:
                self._map_lazy(p)

    def canon(self, v, fp=None):
        """An argument or `this` as compared: a stack address is "stack" (the two frames differ)."""
        if STACK_LO <= v < STACK_HI:
            return "stack"
        if self.ctx.lo <= v < self.ctx.hi:
            return "self"     # an address in the function's own code (a label, itself): the layouts differ
        if (v & ~0xFFF) in self.ctx.poison and self.run.outcome == "ok":
            self.run.outcome = "unresolved"
            self.run.detail = "passed referent %s, which has no address" % self.ctx.poison.get(v & ~0xFFF, "?")
            self.uc.emu_stop()
        if fp:
            return ("fp", v, fp)
        return v

    # --- running -------------------------------------------------------------

    def install(self, code):
        self.uc.mem_write(SCRATCH, code + b"\xcc" * (-len(code) % 16))
        self.uc.ctl_remove_cache(SCRATCH, SCRATCH + len(code) + 16)

    def execute(self, ctx, budget):
        uc = self.uc
        self.ctx = ctx
        run = self.run = Run()
        ctx.entered = False
        ctx.stack_fp = {}
        ctx.crt_stack = []
        ctx.stack_def = set(range(ESP0, ESP0 + 4 + 4 * len(ctx.args)))
        ctx.bump = ALLOC + 0x10000 * (ctx.trial % 7)
        key = (ctx.mem_seed, ctx.profile, ctx.bss_random)
        if key != self.filled:
            # the trial's memory: the heap random pointers point into, the allocator's blocks, and .bss (zero, as
            # at startup, or seeded: singletons and lists present); both runs of a trial start from it, and the
            # write journal puts it back between them
            # (the same for every function: generated once per trial and kept)
            got = self.memory.get(key)
            if got is None:
                n = self.bss_hi - self.bss_first
                got = self.memory[key] = (
                    content(mix(ctx.mem_seed, 1), HEAP_SIZE // 4, ctx.profile),
                    content(mix(ctx.mem_seed, 2), ALLOC_SIZE // 4, 1),
                    content(mix(ctx.mem_seed, 3), (n + 3) // 4, ctx.profile)[:n] if ctx.bss_random else b"\0" * n)
            uc.mem_write(HEAP_LO, got[0])
            uc.mem_write(ALLOC, got[1])
            if self.seed_bss:
                uc.mem_write(self.bss_first, got[2])
            self.filled = key
        # reset memory
        for a, b in self.fixed:
            if bytes(uc.mem_read(a, len(b))) != b:
                uc.mem_write(a, b)
                uc.ctl_remove_cache(a, a + len(b))
        uc.mem_write(STACK_LO, b"\0" * (STACK_HI - STACK_LO))
        tib = bytearray(PAGE)
        struct.pack_into("<IIII", tib, 0, 0xFFFFFFFF, STACK_HI, STACK_LO, 0)
        struct.pack_into("<I", tib, 0x18, TIB)
        uc.mem_write(TIB, bytes(tib))
        uc.mem_write(CW, struct.pack("<HH", self.fpcw, 0) + struct.pack("<I", ctx.entry))
        uc.mem_write(RES, b"\0" * 32)
        uc.mem_write(ESP0, struct.pack("<I", EPI) + b"".join(struct.pack("<I", v) for v in ctx.args))
        regs = ctx.regs
        for r, v in zip((X.UC_X86_REG_EAX, X.UC_X86_REG_EBX, X.UC_X86_REG_ECX, X.UC_X86_REG_EDX,
                         X.UC_X86_REG_ESI, X.UC_X86_REG_EDI, X.UC_X86_REG_EBP), regs):
            uc.reg_write(r, v)
        uc.reg_write(X.UC_X86_REG_ESP, ESP0)
        uc.reg_write(X.UC_X86_REG_EFLAGS, 0x202)
        self.block_budget = budget
        self.resume_pc = None
        pc = INIT
        err = None
        while True:
            # a page touched for the first time stops the emulation (_unmapped), is mapped here and the
            # instruction runs again: mapping inside a hook flushes the translation cache, which costs milliseconds
            self.pending = None
            try:
                uc.emu_start(pc, EPI_END)
            except U.UcError as e:
                if self.pending and run.outcome == "ok":
                    if all(self._map_lazy(p) for p in self.pending):
                        pc = uc.reg_read(X.UC_X86_REG_EIP)
                        # a data fault resumes inside a block already seen; a fetch fault (a jump or call to a
                        # page mapped just now) starts a new one, which _block must see as such
                        self.resume_pc = pc if (pc & ~(PAGE - 1)) not in self.pending else None
                        continue
                    if run.outcome == "ok":
                        run.outcome = "fault"
                        run.detail = "unmappable 0x%X" % self.pending[0]
                else:
                    err = e
                break
            if run.outcome == "ok" and uc.reg_read(X.UC_X86_REG_EIP) != EPI_END:
                run.outcome = "budget"
                run.detail = "%d blocks" % budget
            break
        if err is not None and run.outcome == "ok":
            if err.errno == U.UC_ERR_INSN_INVALID:
                run.outcome = "unsupported"
                pc = uc.reg_read(X.UC_X86_REG_EIP)
                try:
                    raw = bytes(uc.mem_read(pc, 8))
                except U.UcError:
                    raw = b""
                ins = next(cs().disasm(raw, pc, 1), None)
                run.detail = "invalid instruction %s" % (ins.mnemonic + " " + ins.op_str if ins else raw.hex())
            else:
                run.outcome = "fault"
                run.detail = str(err)
        if run.outcome == "ok":
            res = bytes(uc.mem_read(RES, 20))
            st0, eax, edx, sw = struct.unpack("<QIIH", res[:18])
            run.ret = (eax, edx, st0, (sw >> 11) & 7)
            if (eax & ~0xFFF) in ctx.poison:
                run.outcome = "unresolved"
                run.detail = "returned referent %s, which has no address" % ctx.poison.get(eax & ~0xFFF, "?")
            run.saved = tuple(uc.reg_read(r) for r in CALLEE_SAVED)
            run.esp = uc.reg_read(X.UC_X86_REG_ESP) - ESP0
            run.valid = run.saved == tuple(regs[k] for k in (1, 4, 5, 6)) and run.esp == ctx.expect_esp
        # restore memory
        for a, (old, _) in run.writes.items():
            if (a & ~(PAGE - 1)) not in self.lazy:
                try:
                    uc.mem_write(a, bytes([old]))
                except U.UcError:
                    pass
        for p in self.lazy:
            uc.mem_unmap(p, PAGE)
        self.lazy = set()
        return run


class Context:
    """One side of one trial: where the function is, what is real, and the trial's inputs."""

    def __init__(self, side, entry, lo, hi, listings, boundary, real_ranges, real_entries, poison, expect_esp):
        self.side = side
        self.entry = entry
        self.lo, self.hi = lo, hi
        self.listings = listings          # [(lo, hi, Listing)]
        self.boundary = boundary
        self.real_ranges = real_ranges
        self.real_entries = real_entries
        self.setup_real = frozenset(real_entries)   # the callees setup runs for real (before any leaf is added)
        self.poison = poison
        self.expect_esp = expect_esp
        self.assign = {}
        self.emu = None
        self.cover = set()                # (block address, size) of the function's own blocks executed
        self.consts = []                  # the immediates the two codes compare against (Checker.setup)
        self.crt_entries = set()          # the real callees that are CRT helpers (their callees run for real)
        self.stack_def = set()            # the stack bytes written this run (_read_stack)
        self.alloc_pushes = set()         # `push ecx` and the like that only allocate a frame slot
        for _, _, lst in listings:
            self.alloc_pushes |= lst.alloc_pushes
        self.crt_stack = []

    def coverage(self):
        """The fraction of the function's bytes the trials executed."""
        covered = set()
        for a, n in self.cover:
            covered.update(range(a, min(a + n, self.hi)))
        return len(covered) / max(1, self.hi - self.lo)

    def listing_for(self, retaddr):
        for lo, hi, lst in self.listings:
            if lo <= retaddr <= hi:
                return lst
        for a in self.real_entries:      # an inline body the other side found first (Emu._block)
            body = self.emu.prog.inlines.get(a)
            if body and body[0] <= retaddr <= body[1]:
                return body[2]
        return None

    def fp_store(self):
        """Whether the instruction executing now is an x87 store (fst/fstp to memory)."""
        uc = self.emu.uc
        pc = uc.reg_read(X.UC_X86_REG_EIP)
        try:
            b = bytes(uc.mem_read(pc, 2))
        except U.UcError:
            return False
        if b[0] in (0xD9, 0xDD) and (b[1] >> 6) != 3 and ((b[1] >> 3) & 7) in (2, 3):
            return True
        if b[0] == 0xDB and (b[1] >> 6) != 3 and ((b[1] >> 3) & 7) == 7:
            return True
        return False


# ---------------------------------------------------------------------------
# comparing two runs

def as_float(bs):
    if len(bs) == 4:
        return struct.unpack("<f", bs)[0]
    if len(bs) == 8:
        return struct.unpack("<d", bs)[0]
    return None


def close(a, b, size):
    if a is None or b is None:
        return False
    if math.isnan(a) and math.isnan(b):
        return True
    if (math.isinf(a) or abs(a) > HUGE) and (math.isinf(b) or abs(b) > HUGE) and (a > 0) == (b > 0):
        return True       # an overflow one side's float spill reached and the other's 80-bit register didn't
    if math.isinf(a) or math.isinf(b) or math.isnan(a) or math.isnan(b):
        # an infinity or a NaN on one side only: an intermediate overflowed (or made inf - inf) where one side
        # rounded it to a float and the other kept 80 bits; the seeded floats reach such magnitudes
        return True
    rel, eps = (1e-4, 1e-6) if size == 4 else (1e-9, 1e-12)
    return abs(a - b) <= rel * max(abs(a), abs(b)) + eps


def fmt_args(args):
    out = []
    for a in args:
        if isinstance(a, tuple):
            out.append("%g" % as_float(struct.pack("<I", a[1]))) if a[2] == 4 else out.append("fp:0x%X" % a[1])
        elif isinstance(a, int):
            out.append("0x%X" % a)
        else:
            out.append(str(a))
    return "(" + ", ".join(out) + ")"


IMAGE = []   # the retail image, set by Checker (same_literal reads it)


def same_literal(a, b):
    """Whether two addresses are two copies of one string literal in retail's read-only data: each starts a
    NUL-terminated string (the byte before is a NUL or the address is 4-aligned) with the same bytes. The tree
    gives each literal one address, retail sometimes keeps a unit's own copy: the callee reads the same text."""
    if not IMAGE or not isinstance(a, int) or not isinstance(b, int):
        return False
    img = IMAGE[0]
    out = []
    for v in (a, b):
        sec = img.section_of(v)
        if sec is None or sec[0] not in (".rdata", ".data"):
            return False
        raw = img.read(v, 256)
        if raw is None or b"\0" not in raw:
            return False
        before = img.read(v - 1, 1)
        if v % 4 and before != b"\0":
            return False
        out.append(raw[:raw.index(b"\0")])
    return out[0] == out[1] and all(32 <= c < 127 or c in (9, 10, 13) for c in out[0])


def compare_args(x, y):
    """None when two argument tuples agree, "~" when only within float tolerance, else the first difference."""
    tol = False
    for k, (a, b) in enumerate(zip(x, y)):
        if a == b:
            continue
        va = a[1] if isinstance(a, tuple) else a
        vb = b[1] if isinstance(b, tuple) else b
        if va == vb:
            continue
        if isinstance(a, tuple) and isinstance(b, tuple):
            if close(as_float(struct.pack("<I", va)), as_float(struct.pack("<I", vb)), 4):
                tol = True
                continue
        if same_literal(va, vb):
            continue
        return "argument %d: retail %s, ours %s" % (k, fmt_args([a]), fmt_args([b]))
    return "~" if tol else None


def compare_mem(r, o):
    """(None | "~" | first difference) between the net memory changes of two runs (or two snapshots)."""
    rw = dict(r)
    ow = dict(o)
    tol = False
    for a in sorted(set(rw) | set(ow)):
        if rw.get(a) == ow.get(a):
            continue
        return a
    return None


def net_changes(run):
    """The bytes a run changed, outside the low 64 KB (in a trial where it reads as memory, two NULL objects'
    fields alias there, and the order of their stores is no behaviour)."""
    return {a: w[1] for a, w in run.writes.items() if w[0] != w[1] and a >= NULL_LIMIT}


def compare_runs(r, o, kind):
    """(verdict, detail): verdict "same", "same~" or "differs". compare_runs.at is left at the index of the call
    the difference shows at (the number of calls when it shows after the last)."""
    tol = False
    compare_runs.at = 0
    if r.outcome != o.outcome:
        return "differs", "retail %s%s, ours %s%s" % (r.outcome, " (%s)" % r.detail if r.detail else "", o.outcome,
                                                      " (%s)" % o.detail if o.detail else "")
    # calls
    for k, (cr, co) in enumerate(zip(r.calls, o.calls)):
        compare_runs.at = k
        if cr[0] != co[0]:
            return "differs", "call %d: retail calls %s, ours %s" % (k, label(cr), label(co))
        if cr[1] != co[1] and cr[1] is not None and co[1] is not None:
            return "differs", "call %d to %s: this retail %s, ours %s" % (k, label(cr), fmt_args([cr[1]]),
                                                                          fmt_args([co[1]]))
        d = compare_args(cr[2], co[2])
        if d == "~":
            tol = True
        elif d:
            return "differs", "call %d to %s: %s" % (k, label(cr), d)
        if cr[3] != co[3]:
            a = compare_mem(cr[3], co[3])
            if a is not None:
                d = mem_detail(a, dict(cr[3]), dict(co[3]), r, o, "before call %d to %s" % (k, label(cr)))
                if d is not None:
                    if d == "~":
                        tol = True
                    else:
                        return "differs", d
    compare_runs.at = max(len(r.calls), len(o.calls))
    if r.outcome != "ok":
        # both faulted or both ran out of budget: the calls up to there are compared; the stores just before a
        # fault may legitimately differ (a store moved past a load of another address) and so may the point
        return ("same~" if tol else "same"), ""
    if len(r.calls) != len(o.calls):
        k = min(len(r.calls), len(o.calls))
        extra = r.calls[k] if len(r.calls) > k else o.calls[k]
        who = "retail" if len(r.calls) > k else "ours"
        return "differs", "%d calls in retail, %d in ours; first extra (%s): %s%s" % (
            len(r.calls), len(o.calls), who, label(extra), fmt_args(extra[2]))
    # memory
    nr, no = net_changes(r), net_changes(o)
    for a in sorted(set(nr) | set(no)):
        if nr.get(a) == no.get(a):
            continue
        d = mem_detail(a, nr, no, r, o, "final memory")
        if d == "~":
            tol = True
            continue
        if d is not None:
            return "differs", d
    # registers
    if r.esp != o.esp:
        return "differs", "esp after return: retail +%d, ours +%d" % (r.esp, o.esp)
    if r.saved != o.saved:
        k = next(i for i in range(4) if r.saved[i] != o.saved[i])
        return "differs", "%s after return: retail 0x%X, ours 0x%X" % (SAVED_NAMES[k], r.saved[k], o.saved[k])
    (ea, da, sa, ta), (eb, db, sb, tb) = r.ret, o.ret
    if kind in (None, "int32") and ea != eb:
        return "differs", "return eax: retail 0x%X, ours 0x%X" % (ea, eb)
    if kind == "bool8" and (ea & 0xFF) != (eb & 0xFF):
        return "differs", "return al: retail 0x%X, ours 0x%X" % (ea & 0xFF, eb & 0xFF)
    if kind == "int16" and (ea & 0xFFFF) != (eb & 0xFFFF):
        return "differs", "return ax: retail 0x%X, ours 0x%X" % (ea & 0xFFFF, eb & 0xFFFF)
    if kind == "int64" and (ea, da) != (eb, db):
        return "differs", "return edx:eax: retail 0x%X:%08X, ours 0x%X:%08X" % (da, ea, db, eb)
    if ta != tb:
        return "differs", "x87 stack after return: retail top %d, ours %d" % (ta, tb)
    if kind == "float" and sa != sb:
        fa, fb = struct.unpack("<d", struct.pack("<Q", sa))[0], struct.unpack("<d", struct.pack("<Q", sb))[0]
        if close(fa, fb, 8) or close(fa, fb, 4):
            tol = True
        else:
            return "differs", "return st0: retail %r, ours %r" % (fa, fb)
    return ("same~" if tol else "same"), ""


def mem_detail(a, nr, no, r, o, where):
    """The difference at byte a, or "~" when the x87 stores there agree within tolerance."""
    fr, fo = r.fp.get(a), o.fp.get(a)
    if fr and fo and fr == fo:
        base, size = fr
        br = bytes(nr.get(base + k, r.writes.get(base + k, (0, 0))[1]) for k in range(size))
        bo = bytes(no.get(base + k, o.writes.get(base + k, (0, 0))[1]) for k in range(size))
        if close(as_float(br), as_float(bo), size):
            return "~"
        return "%s at 0x%X (x87 store, %d bytes): retail %r, ours %r" % (where, base, size, as_float(br),
                                                                        as_float(bo))
    base = a & ~3
    def show(n, run):
        vals = []
        for k in range(4):
            b = n.get(base + k)
            if b is None:
                w = run.writes.get(base + k)
                b = w[0] if w else None
            vals.append("??" if b is None else "%02X" % b)
        return "".join(reversed(vals))
    wr, wo = a in r.writes, a in o.writes
    what = "written by both" if wr and wo else ("written only by retail" if wr else "written only by ours")
    return "%s at 0x%X (%s): retail %s, ours %s" % (where, a, what, show(nr, r), show(no, o))


def label(c):
    key, name = c[0], c[4]
    from_name = None
    if name:
        und = undecorate(name)
        from_name = und.split("(")[0].split(" ")[-1] if und else name
    return "%s %s" % (key, from_name) if from_name else key


# ---------------------------------------------------------------------------
# one function

class Checker:
    def __init__(self, prog, trials=24, seed=1, budget=10000, fpcw=0x027F):
        self.prog = prog
        self.trials = trials
        self.seed = seed
        self.budget = budget
        self.emu = Emu(prog, fpcw)
        IMAGE[:] = [prog.img]

    def setup(self, addr, ours_code=None):
        """The two contexts for a function; ours_code overrides our compiled bytes (the mutation test)."""
        prog = self.prog
        if ours_code is None:
            got, err = prog.ours(addr)
            if got is None:
                return None, err
            scratch, at_addr, poison = got
        else:
            scratch, at_addr, poison = ours_code
        if len(scratch) > SCRATCH_SIZE:
            return None, "too large"
        cap = prog.extent(addr, max(0x400, 4 * len(at_addr)))
        rseen, rrets, rcalls, rtails = explore(prog.code, addr, cap)
        r_hi = max((a + i.size for a, i in rseen.items()), default=addr + 1)
        ocode = Code(lambda a, n: scratch[a - SCRATCH:a - SCRATCH + n] if SCRATCH <= a < SCRATCH + len(scratch)
                     else None)
        oseen, orets, ocalls_s, otails = explore(ocode, SCRATCH, SCRATCH + len(scratch))
        acode = Code(lambda a, n: at_addr[a - addr:a - addr + n] if addr <= a < addr + len(at_addr) else None)
        aseen, _, ocalls, _ = explore(acode, addr, addr + len(at_addr))
        # call counts per direct target, statically, on both sides
        cr = Counter()
        for i in rseen.values():
            if i.mnemonic == "call" and i.operands[0].type == capstone.x86.X86_OP_IMM:
                cr[i.operands[0].imm & 0xFFFFFFFF] += 1
        co = Counter()
        for i in aseen.values():
            if i.mnemonic == "call" and i.operands[0].type == capstone.x86.X86_OP_IMM:
                co[i.operands[0].imm & 0xFFFFFFFF] += 1
        real = {t for t in set(cr) | set(co) if cr[t] != co[t] and t != addr and
                self.emu.text_lo <= t < self.emu.text_hi and prog.import_thunk(t) is None and
                not (ALLOC_NAMES.get(prog.names.get(t)) or prog.names.get(t) in FREE_NAMES)}
        real |= {t for t in set(cr) | set(co) if prog.names.get(t) in REAL_NAMES}
        real_ranges, listings_extra = [], []
        for t in sorted(real):
            tcap = prog.extent(t)
            seen, _, _, _ = explore(prog.code, t, tcap, 8000)
            hi = max((a + i.size for a, i in seen.items()), default=t + 1)
            real_ranges.append((t, hi))
            listings_extra.append((t, hi, Listing(seen)))
        boundary = (set(cr) | set(co) | rcalls | {addr}) - real
        rpop = set(rrets)
        expect = 4 + (rpop.pop() if len(rpop) == 1 else 0)
        rlist = Listing(rseen)
        olist = Listing(oseen)
        ctx_r = Context("retail", addr, addr, max(r_hi, addr + 1), [(addr, r_hi, rlist)] + listings_extra,
                        boundary - {addr} | ({addr} if addr in cr else set()), real_ranges, real, {}, expect)
        ctx_r.boundary = (boundary - {addr}) | {addr}
        ctx_o = Context("ours", SCRATCH, SCRATCH, SCRATCH + len(scratch),
                        [(SCRATCH, SCRATCH + len(scratch), olist)] + listings_extra,
                        set(boundary) | {addr, SCRATCH}, real_ranges, real, {k & ~0xFFF: v for k, v in poison.items()},
                        expect)
        crt = {t for t in real if prog.names.get(t) in REAL_NAMES}
        for c in (ctx_r, ctx_o):
            c.emu = self.emu
            c.crt_entries = crt
        # the constants the code compares against: drawn into the arguments and the stubs' returns, so a
        # `type == 0x811C` test or a switch case is reached (both codes' constants, the same pool on both sides)
        consts = set()
        for lst in (rlist, olist):
            for i in lst.ins:
                if i.mnemonic in ("cmp", "test", "sub", "and") and len(i.operands) == 2 and \
                        i.operands[1].type == capstone.x86.X86_OP_IMM:
                    v = i.operands[1].imm & 0xFFFFFFFF
                    if v not in (0, 1, 0xFFFFFFFF):
                        consts.add(v)
        exact = sorted(consts)[:128]       # each constant three times, its neighbours once
        consts = exact * 3 + sorted({(v + d) & 0xFFFFFFFF for v in exact for d in (1, -1)})
        for c in (ctx_r, ctx_o):
            c.consts = consts
        info = {"real": sorted("0x%X" % t for t in real), "retail_size": r_hi - addr, "ours_size": len(scratch),
                "pops": sorted(rpop)}
        return (ctx_r, ctx_o, scratch, info), None

    def inputs(self, addr, t, consts=()):
        rng = random.Random(mix(self.seed, addr, t))
        structured_trial = t % 3 != 2

        def value():
            if consts and rng.random() < 0.35:
                return rng.choice(consts)
            return structured(rng) if structured_trial else rng.getrandbits(32)
        args = [value() for _ in range(16)]
        this = (rng.randrange(HEAP_LO, HEAP_HI) & ~7) if (t % 8) else (0 if t % 16 == 8 else
                                                                        (rng.randrange(HEAP_LO, HEAP_HI) & ~7))
        regs = [structured(rng), 0x5EB00000 | rng.getrandbits(16), this, structured(rng),
                0x5E500000 | rng.getrandbits(16), 0x5ED00000 | rng.getrandbits(16), STACK_HI - 0x100]
        return args, regs, mix(self.seed, addr, t, 77), bool(t % 2)

    def run_side(self, ctx, t, args, regs, seed, bss_random):
        ctx.trial, ctx.args, ctx.regs, ctx.seed, ctx.bss_random = t, args, regs, seed, bss_random
        ctx.mem_seed = mix(self.seed, t, 0x3E3)
        ctx.profile = (t // 2) % 2     # trials 2,3, 6,7, ...: memory of mostly pointers
        ctx.nullmap = bool((t // 4) % 2)  # trials 4-7, 12-15, ...: the low 64 KB reads as memory, not a fault
        first = self.emu.execute(ctx, self.budget)
        unbalanced = first.outcome == "stack" or (first.outcome == "ok" and not first.valid)
        if not unbalanced:
            return first
        if not first.unknown_sites:
            if ctx.side == "retail" and first.outcome == "ok":
                first.outcome = "stack"
                first.detail = "retail's stack didn't balance with every pop known (the model is wrong)"
            return first
        # the stack didn't balance: try the other argument sizes at the guessed sites
        base = dict(ctx.assign)
        tries = 0
        sites = list(first.unknown_sites)
        for site in sites:
            lst = ctx.listing_for(site)
            est = base.get(site, 0)
            cands = []
            for d in (0, -4, 4, -8, 8, -12, 12, -16, 16, -20, 20, -24, 24):
                c = est + d
                if 0 <= c <= MAX_POP and c not in cands:
                    cands.append(c)
            cands.append(0)
            for c in cands:
                if c == base.get(site):
                    continue
                ctx.assign = dict(base)
                ctx.assign[site] = c
                tries += 1
                run = self.emu.execute(ctx, max(500, self.budget // 4))
                if run.outcome == "ok" and run.valid:
                    return run
                if tries > MAX_TRIES:
                    break
                for s2 in run.unknown_sites:      # a new site the changed path reached
                    if s2 not in sites:
                        sites.append(s2)
            if tries > MAX_TRIES:
                break
        ctx.assign = base
        first.outcome = "stack"
        first.detail = "the stack didn't balance at %d guessed call site(s)" % len(first.unknown_sites)
        return first

    def check(self, addr, ours_code=None, kind=None):
        prog = self.prog
        got, err = self.setup(addr, ours_code)
        if got is None:
            return {"addr": "0x%X" % addr, "verdict": "inconclusive", "reason": err, "trials": 0}
        ctx_r, ctx_o, scratch, info = got
        self.emu.install(scratch)
        if kind is None:
            sig = prog.signature(addr)
            kind = sig.ret
        tally = Counter()
        first_diff = first_weak = None
        reasons = Counter()
        for t in range(self.trials):
            args, regs, seed, bss = self.inputs(addr, t, ctx_r.consts)
            r = self.run_side(ctx_r, t, args, regs, seed, bss)
            o = self.run_side(ctx_o, t, args, regs, seed, bss)
            if {r.outcome, o.outcome} == {"budget", "ok"}:
                # the budget counts blocks, and an inline body one side expands costs blocks the other side's
                # stub doesn't: the side that ran out runs again with four times the budget
                budget = self.budget
                self.budget = budget * 4
                try:
                    if r.outcome == "budget":
                        r = self.run_side(ctx_r, t, args, regs, seed, bss)
                    else:
                        o = self.run_side(ctx_o, t, args, regs, seed, bss)
                finally:
                    self.budget = budget
                if {r.outcome, o.outcome} == {"budget", "ok"}:
                    # still one-sided: the expanded side's loop costs that much more; compared as both out of
                    # budget (the calls up to where the shorter run stopped)
                    (o if r.outcome == "budget" else r).outcome = "budget"
            if r.outcome in ("unsupported", "unresolved", "stack") or o.outcome in ("unsupported", "unresolved",
                                                                                     "stack"):
                why = r if r.outcome in ("unsupported", "unresolved", "stack") else o
                tally["inconclusive"] += 1
                reasons["%s: %s" % (why.outcome, why.detail)] += 1
                continue
            verdict, detail = compare_runs(r, o, kind)
            if verdict == "differs":
                weak = [w for w in (r.weak, o.weak) if w is not None and w < compare_runs.at]
                if weak:
                    # after a call that was passed a stack pointer the stub couldn't fill: the two frames may hold
                    # different stale bytes there, so this difference may be the tool's
                    tally["differs?"] += 1
                    if first_weak is None:
                        first_weak = {"trial": t, "detail": detail, "this": "0x%X" % regs[2],
                                      "args": ["0x%X" % v for v in args[:6]], "bss": "seeded" if bss else "zero",
                                      "weak_call": min(weak)}
                    continue
                tally["differs"] += 1
                if first_diff is None or r.blocks < first_diff["blocks"]:
                    first_diff = {"trial": t, "detail": detail, "blocks": r.blocks,
                                  "this": "0x%X" % regs[2], "args": ["0x%X" % v for v in args[:6]],
                                  "bss": "seeded" if bss else "zero"}
                continue
            if r.outcome == "fault":
                tally["both-fault"] += 1
                reasons["both fault: retail %s, ours %s" % (r.detail, o.detail)] += 1
            elif r.outcome == "budget":
                tally["both-budget"] += 1
                reasons["both run out of budget"] += 1
            else:
                tally[verdict] += 1
        clean = tally["same"] + tally["same~"]
        if tally["differs"]:
            verdict = "differs"
        elif tally["differs?"]:
            verdict = "differs?"
        elif clean:
            verdict = "equivalent~" if tally["same~"] else "equivalent"
        else:
            verdict = "inconclusive"
        info["coverage"] = {"retail": round(ctx_r.coverage(), 3), "ours": round(ctx_o.coverage(), 3)}
        out = {"addr": "0x%X" % addr, "verdict": verdict, "trials": self.trials, "tally": dict(tally),
               "info": info}
        if first_diff:
            out["first"] = first_diff
        elif first_weak:
            out["first"] = first_weak
        if reasons:
            out["reasons"] = dict(reasons.most_common(3))
        return out


# ---------------------------------------------------------------------------
# mutations: the tool's check that a real difference is seen

def mutations(scratch, at_addr, fields, limit=3):
    """Copies of our code with one change each: the first conditional branches flipped (jcc's condition bit), and
    the first immediates outside a relocation field changed by one. [(description, (scratch, at_addr))]."""
    out = []
    flips = consts = 0
    for i in cs().disasm(scratch, SCRATCH):
        off = i.address - SCRATCH
        b = scratch[off]
        if i.mnemonic in ("ret", "retn", "int3"):
            break
        if flips < limit and i.mnemonic.startswith("j") and i.mnemonic not in ("jmp", "jecxz"):
            k = off if 0x70 <= b <= 0x7F else (off + 1 if b == 0x0F else None)
            if k is not None:
                sc, aa = bytearray(scratch), bytearray(at_addr)
                sc[k] ^= 1
                aa[k] ^= 1
                out.append(("flip %s at +0x%X" % (i.mnemonic, off), (bytes(sc), bytes(aa))))
                flips += 1
            continue
        if consts < limit and i.mnemonic in ("mov", "add", "sub", "cmp", "push", "and", "or", "xor") and                 getattr(i, "imm_offset", 0) and "esp" not in i.op_str:
            k = off + i.imm_offset
            if any(x in fields for x in range(k, k + max(1, i.imm_size))):
                continue
            sc, aa = bytearray(scratch), bytearray(at_addr)
            sc[k] = (sc[k] + 1) & 0xFF
            aa[k] = (aa[k] + 1) & 0xFF
            out.append(("constant +1 in `%s %s` at +0x%X" % (i.mnemonic, i.op_str, off), (bytes(sc), bytes(aa))))
            consts += 1
    return out


def mutation_test(prog, checker, n, seed):
    """Mutate a sample of exact functions; each mutant should come out "differs" (an unreached branch or an
    unused constant can't)."""
    pool = sorted(a for a, r in prog.rows.items() if r["status"] == "MATCH" and a in prog.entries and
                  r.get("size", 0) >= 24 and not r.get("static"))
    rng = random.Random(seed)
    tally = Counter()
    lines = []
    for a in sorted(rng.sample(pool, min(n, len(pool)))):
        got, err = prog.ours(a)
        if got is None:
            continue
        scratch, at_addr, poison = got
        base = checker.check(a)
        if base["verdict"] != "equivalent":
            continue
        for desc, (sc, aa) in mutations(scratch, at_addr, prog.fields.get(a, set())):
            r = checker.check(a, (sc, aa, poison))
            tally[r["verdict"]] += 1
            lines.append("%s %-40s %-34s %s%s" % ("0x%X" % a, (prog.rows[a].get("name") or "?")[:40], desc[:34],
                                                  r["verdict"], "  " + r["first"]["detail"][:90]
                                                  if r.get("first") else ""))
    return tally, lines


# ---------------------------------------------------------------------------
# command line

def score_band(s):
    if s is None:
        return "?"
    if s >= 99.9:
        return "100"
    for lo in (95, 90, 80, 60):
        if s >= lo:
            return ">=%d" % lo
    return "<60"


def summarize(results, rows):
    by_wall = defaultdict(Counter)
    by_band = defaultdict(Counter)
    for r in results:
        row = rows.get(int(r["addr"], 16), {})
        v = r["verdict"].rstrip("~")
        by_wall[row.get("wall", row.get("status", "?"))][v] += 1
        by_band[score_band(row.get("score"))][v] += 1
    cols = ("equivalent", "differs", "differs?", "inconclusive")
    fmt = "%-14s %11s %8s %9s %13s"
    lines = [fmt % (("wall",) + cols)]
    for w in sorted(by_wall):
        lines.append(fmt % ((w,) + tuple(by_wall[w][c] for c in cols)))
    lines.append("")
    lines.append(fmt % (("score",) + cols))
    for b in ("100", ">=95", ">=90", ">=80", ">=60", "<60", "?"):
        if b in by_band:
            lines.append(fmt % ((b,) + tuple(by_band[b][c] for c in cols)))
    return "\n".join(lines)


def describe(r, row):
    head = "%s  %-40s %5s  %-12s %s" % (r["addr"], (row.get("name") or "?")[:40], "%.1f" % row.get("score", 0),
                                       row.get("wall", row.get("status", "")), r["verdict"])
    t = r.get("tally", {})
    if t:
        head += "  (%s)" % ", ".join("%s %d" % kv for kv in sorted(t.items()))
    cov = r.get("info", {}).get("coverage")
    if cov:
        head += "  reached %d%%/%d%%" % (100 * cov["retail"], 100 * cov["ours"])
    if r.get("seconds") is not None:
        head += "  %.1fs" % r["seconds"]
    if r.get("first"):
        f = r["first"]
        head += "\n      trial %d (this %s, args %s, bss %s): %s" % (f["trial"], f["this"], " ".join(f["args"]),
                                                                    f["bss"], f["detail"])
    elif r["verdict"] == "inconclusive":
        why = r.get("reason") or "; ".join("%s x%d" % kv for kv in r.get("reasons", {}).items())
        head += "\n      " + why
    return head


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0], formatter_class=argparse.RawTextHelpFormatter)
    ap.add_argument("addr", nargs="*", help="function addresses (0x...)")
    ap.add_argument("--all", action="store_true", help="every open (DIFF) function")
    ap.add_argument("--wall", help="only open functions of this wall class (with --all)")
    ap.add_argument("--matched", type=int, metavar="N", help="a sample of N exact functions (the tool's check)")
    ap.add_argument("--mutate", type=int, metavar="N", help="mutate N exact functions; each mutant should differ")
    ap.add_argument("--trials", type=int, default=24)
    ap.add_argument("--seed", type=int, default=1)
    ap.add_argument("--budget", type=int, default=10000, help="basic blocks per run")
    ap.add_argument("--fpcw", type=lambda s: int(s, 0), default=0x027F)
    ap.add_argument("--json", metavar="FILE")
    ap.add_argument("--verbose", "-v", action="store_true", help="print every function, not only differences")
    args = ap.parse_args(argv)
    prog = Program()
    rows = prog.rows
    targets = [int(a, 16) for a in args.addr]
    if args.all:
        targets += sorted(a for a, r in rows.items() if r["status"] == "DIFF" and
                          (not args.wall or r.get("wall") == args.wall))
    if args.matched:
        pool = sorted(a for a, r in rows.items() if r["status"] == "MATCH" and a in prog.entries)
        rng = random.Random(args.seed)
        targets += sorted(rng.sample(pool, min(args.matched, len(pool))))
    if args.mutate:
        checker = Checker(prog, args.trials, args.seed, args.budget, args.fpcw)
        tally, lines = mutation_test(prog, checker, args.mutate, args.seed)
        for ln in lines:
            print(ln)
        total = sum(tally.values())
        print("\n%d mutants: %s" % (total, ", ".join("%s %d" % kv for kv in sorted(tally.items()))))
        return 0
    if not targets:
        ap.error("name functions, or give --all or --matched N")
    checker = Checker(prog, args.trials, args.seed, args.budget, args.fpcw)
    results = []
    t0 = time.time()
    for a in targets:
        try:
            t1 = time.time()
            r = checker.check(a)
            r["seconds"] = round(time.time() - t1, 2)
        except Exception as e:   # a tool failure is reported, never a verdict
            r = {"addr": "0x%X" % a, "verdict": "inconclusive", "reason": "tool error: %r" % (e,), "trials": 0}
        row = rows.get(a, {})
        r["name"], r["score"], r["wall"], r["status"] = row.get("name"), row.get("score"), row.get("wall"), \
            row.get("status")
        results.append(r)
        if args.verbose or r["verdict"].startswith("differs") or len(targets) <= 20:
            print(describe(r, row), flush=True)
    elapsed = time.time() - t0
    print()
    print(summarize(results, rows))
    v = Counter(r["verdict"] for r in results)
    print("\n%d functions in %.0f s (load %.0f s): %s" % (len(results), elapsed, prog.load_time,
                                                         ", ".join("%s %d" % kv for kv in sorted(v.items()))))
    if args.json:
        Path(args.json).write_text(json.dumps({"seed": args.seed, "trials": args.trials, "results": results},
                                              indent=1), encoding="utf-8")
    return 0


if __name__ == "__main__":
    sys.exit(main())
