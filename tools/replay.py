"""Record and replay: real inputs of the open functions, captured from the source-linked game, run through
retail's bytes and ours in behave's emulator.

    python tools/replay.py capture [--seconds N] [--esc T ...] [--key T:DIK ...] [--shot T ...] [--matched N]
                                   [--load SAVE [--load-at T]]
                                   [--functions 0x... ...] [--per N] [--schedule 1,3,10,...] [--max-samples N]
                                   [--stall S] [--no-record] [--follow-first] [--stalk-ms MS] [--out FILE]
    python tools/replay.py run [FILE] [--addr 0x... ...] [--seeded] [--json FILE] [-v]

`tools/behave.py` runs a function on random seeded inputs; most of its false alarms come from them (80-bit against
float rounding on garbage floats, random vtables pointing into code, unfilled out-parameters, terminated arrays
overrunning) and it misses what needs real game state. This tool takes the inputs from the game itself.

capture: spawns build/link/game/stbc_source.exe under Frida (as tools/crashprobe.py does: its exception and
OutputDebugString report, keys only through its own windows and DirectInput buffer, screenshots of its own window,
killed by its PID) and hooks the entry of every open function (DIFF, and exact ones a [match] rule holds back:
crashprobe's cover set), plus --matched N exact functions (the false-positive check), or only the --functions given,
placed by the link map. A call is sampled when its ordinal is on the schedule (default the 1st, 2nd, 5th, 20th and
100th call; at most --per per function); the hook detaches once the schedule is past, so a hot function stops
costing anything.

    What is captured, and why it is bounded: the memory the emulated runs actually touch, exactly (design (b) of
    the lane: not a heuristic copy of the pages around `this` and the arguments one or two pointers deep, which
    either misses what the function reads or copies far more than it does). At a sampled entry the game thread
    blocks in the hook; it sends its registers and 16 stack argument dwords, and this process runs the function at
    once, retail's side and ours, in behave's emulator on the live memory: each page the emulation touches outside
    the image (heap, the caller's stack, a DLL's data) is read from the blocked process through the agent when
    Unicorn first faults on it, and retail's .data/.bss pages are built from our live globals (addresses below). The
    pages read are what the capture keeps, deduplicated by content and compressed, so a replay needs nothing else.
    A round trip per page costs well under a millisecond: in a 2-minute session of intro and main menu about 600
    calls stall the game about 10 s in all, mostly during startup; --stall (seconds of stall) and --max-samples cap
    it. A page the process doesn't have committed and readable (a guard page is never touched) is recorded as
    absent and gets behave's seeded content in both runs, as an unmapped page would in behave.

    The live call's callees (Frida's Stalker): after the entry runs the game thread goes on, followed by Stalker
    with callouts only inside the sampled function's own code (its call sites, listed from our exe by capstone):
    each call's target (and the slot it was read from) and eax/edx at its return point are recorded. Every other
    module and our code outside the hooked functions run natively (excluded). When the call returns, the thread
    blocks again and the two sides run once more with the stubs answering what the live callees returned (behave's
    key: the callee and its occurrence; a leaf callee behave would run for real answers with its record too, since
    its object was built by a stubbed constructor); the pages that run reaches beyond the entry's are read now, after
    the call (`late`, the state the call left). A function's first call is not followed unless --follow-first:
    first calls are startup and mode switches (UtopiaApp::Initialize, SwitchOutOfMovieMode), which ran for seconds
    under Stalker, and the two that were abandoned mid-call left the game broken; a follow longer than --stalk-ms
    is abandoned (the sample keeps its entry state). Not recorded: a callee's writes (an out-parameter, the object
    it builds) and a float return in st0; those reads stay behave's (stub-filled or seeded).

    The emulator's own regions (stack, stubs, its random heap, our compiled function, the poison referents) move to
    a 22 MB block the agent reserves in the game (VirtualAlloc MEM_RESERVE) before it runs, so no live pointer can
    point into them: behave.set_regions.

    Addresses: the live memory holds pointers into OUR linked image (vtables, globals, string literals, function
    pointers), and both replayed functions read retail's addresses (ours is relocated to retail's referents, as in
    behave). Every aligned dword of a captured page that falls inside our image is translated: the link map names
    the symbol it points into, and the same decorated name's retail address (a unit's static by its object's unit,
    then the tree's globals, COMDAT copies and votes, annotated functions, config/symbols.txt) plus the offset is the
    retail value; the registers, arguments and recorded returns are translated the same way. A dword inside a
    function (not its entry) is left alone: it is far more often text or an integer ("cfg" and its NUL are
    0x00676663) than a pointer anyone reads (return addresses in a stack page are the exception, and nothing
    compares them). Retail's .data/.bss pages are retail's initial bytes with each datum both sides name replaced
    by our live datum (the smaller of the two extents to the next known symbol), translated; string literals and
    float constants keep retail's own bytes. Left as they are: dwords into a symbol with no retail address (LIBCMT
    internals), integers that happen to lie in the image's data range, retail data the tree doesn't name (retail's
    initial bytes), and live memory between our image's end and retail's (read as retail's image). The capture
    keeps the raw live pages and the map; the translation is redone at every replay.

run: replays each captured call through behave's Checker (the comparison, the stubs, the real callees and the
float tolerance are behave's own), with the recorded returns (--seeded: behave's seeded answers, the entry state
only): per function, how many calls were equal, differ (with the smallest differing call, as behave prints it),
differ? or inconclusive. Each call starts from the setup's state (callees run for real and stack guesses of an
earlier call aren't carried over), so a replay of an unchanged tree repeats the capture's verdicts; a replay
touching a page the capture didn't read (our code changed since, so its path did) is inconclusive ("page not
captured").

Everything it writes is under build/replay/ (ignored; never committed: captures hold memory derived from retail).
Needs frida, unicorn (docs/toolchain.md).
"""
import argparse
import bisect
import gzip
import hashlib
import json
import pickle
import queue
import random
import re
import sys
import threading
import time
import zlib
from collections import Counter, defaultdict
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import behave as B  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
OUT = ROOT / "build" / "replay"
LINK = ROOT / "build" / "link"
PAGE = 0x1000
SCHEDULE = (1, 2, 5, 20, 100, 500, 2000, 10000)


class Uncaptured(Exception):
    pass


# ---------------------------------------------------------------------------
# addresses: our linked image -> retail's

MAP_LINE = re.compile(r"\s*000[1-9]:[0-9a-f]+\s+(\S+)\s+([0-9a-f]{8})\s+(f\s+)?(?:i\s+)?(\S+)")


def parse_map(text):
    """[(address, decorated name, object stem, is function)] of a LINK map (publics and statics)."""
    out = []
    for line in text.splitlines():
        m = MAP_LINE.match(line)
        if m:
            obj = m.group(4).split(":")[-1]
            out.append((int(m.group(2), 16), m.group(1), obj.rsplit(".", 1)[0].lower(), bool(m.group(3))))
    return out


class Translator:
    """Our image's addresses as retail's, from the link map and the tree's resolved names."""

    def __init__(self, prog, map_text, ours_range):
        import numpy as np
        self.np = np
        self.prog = prog
        self.lo, self.hi = ours_range
        res = prog.res
        statics = {}
        for (unit, name), a in res.statics.items():
            statics.setdefault((unit.rsplit("/", 1)[-1].lower(), name), a)
        funcs = {}
        for a, name in prog.names.items():
            if name not in funcs or a < funcs[name]:
                funcs[name] = a

        def retail_of(name, stem):
            a = statics.get((stem, name))
            if a is None:
                a = res.globals.get(name)
            if a is None:
                a = res.canon.get(name)
            if a is None:
                s = prog.addresses.get(name)
                a = min(s) if s else None
            if a is None:
                a = funcs.get(name)
            return a

        syms = parse_map(map_text)
        by_addr, code, const = {}, set(), set()
        for o, name, stem, isf in sorted(syms):
            r = retail_of(name, stem)
            if o not in by_addr or (by_addr[o] is None and r is not None):
                by_addr[o] = r
            if isf:
                code.add(o)
            if name.startswith(("??_C@", "__real@")):
                const.add(o)
        starts = sorted(by_addr)
        img = prog.img
        retail_known = sorted(set(prog.names) | {r for r in by_addr.values() if r is not None})
        sizes, bases = [], []
        for k, o in enumerate(starts):
            nxt = starts[k + 1] if k + 1 < len(starts) else self.hi
            size = nxt - o
            r = by_addr[o]
            if r is not None:
                j = bisect.bisect_right(retail_known, r)
                if j < len(retail_known):
                    size = min(size, retail_known[j] - r)
            sizes.append(max(0, min(size, 0x100000)))
            bases.append(-1 if r is None else r)
        self.starts = np.array(starts, dtype=np.int64)
        self.sizes = np.array(sizes, dtype=np.int64)
        self.bases = np.array(bases, dtype=np.int64)
        # a pointer into code is a function's entry (a vtable slot, a callback); an address inside a function is
        # far more often four bytes of text or an integer ("cfg" and its NUL are 0x00676663) than a pointer
        self.interior = np.array([o not in code for o in starts], dtype=bool)
        self.resolved = sum(1 for b in bases if b >= 0)
        self.symbols = len(starts)
        # retail's .data/.bss: which of our data fills each page
        data = next(s for s in img.sections if s[0] == ".data")
        self.data_lo = data[1]
        self.data_raw_hi = data[1] + data[4]
        self.data_hi = (data[1] + data[2] + PAGE - 1) & ~(PAGE - 1)
        self.data_pairs = defaultdict(list)    # retail page -> [(retail, ours, size)]
        for o, r, size in zip(starts, bases, sizes):
            if r < 0 or not (self.data_lo <= r < self.data_hi) or not size or o in const:
                continue      # a string literal or float constant: retail's own bytes are the datum
            for p in range(r & ~(PAGE - 1), r + size, PAGE):
                self.data_pairs[p].append((r, o, size))
        self.untranslated = Counter()

    def words(self, raw, mask=None):
        """raw (bytes, a multiple of 4) with every dword inside our image translated (where mask is true)."""
        np = self.np
        arr = np.frombuffer(raw, dtype="<u4").astype(np.int64)
        m = (arr >= self.lo) & (arr < self.hi)
        if mask is not None:
            m &= mask
        if not m.any():
            return raw
        v = arr[m]
        i = np.searchsorted(self.starts, v, "right") - 1
        i = np.maximum(i, 0)
        off = v - self.starts[i]
        ok = (off >= 0) & (off < np.maximum(self.sizes[i], 1)) & (self.bases[i] >= 0) & ((off == 0) | self.interior[i])
        self.untranslated["dwords"] += int((~ok).sum())
        self.untranslated["translated"] += int(ok.sum())
        arr[np.nonzero(m)[0]] = np.where(ok, self.bases[i] + off, v)
        return arr.astype("<u4").tobytes()

    def value(self, v):
        return int.from_bytes(self.words(v.to_bytes(4, "little")), "little")

    def ours_pages(self, p):
        """The pages of our image a retail .data/.bss page is built from."""
        need = set()
        for r, o, size in self.data_pairs.get(p, ()):
            lo, hi = max(r, p), min(r + size, p + PAGE)
            a, b = o + (lo - r), o + (hi - r)
            need.update(range(a & ~(PAGE - 1), b, PAGE))
        return need

    def page(self, p, live):
        """Page p of the replay's memory (retail's addresses) from the live pages, or None for seeded content."""
        if self.data_lo <= p < self.data_hi:
            img = self.prog.img
            n = max(0, min(PAGE, self.data_raw_hi - p))
            buf = bytearray(img.read(p, n) if n else b"")
            buf += b"\0" * (PAGE - len(buf))
            live.prefetch(self.ours_pages(p))
            for r, o, size in self.data_pairs.get(p, ()):
                lo, hi = max(r, p), min(r + size, p + PAGE)
                a = o + (lo - r)
                src = bytearray()
                q = a
                while q < a + (hi - lo):
                    pg = q & ~(PAGE - 1)
                    got = live.get(pg)
                    take = min(pg + PAGE, a + (hi - lo)) - q
                    src += got[q - pg:q - pg + take] if got is not None else b"\0" * take
                    q += take
                # translate the dwords that are aligned in our datum (its alignment in retail is the same)
                head = (-a) % 4
                body = (len(src) - head) // 4 * 4
                if body > 0:
                    src[head:head + body] = self.words(bytes(src[head:head + body]))
                buf[lo - p:hi - p] = src
            return bytes(buf)
        got = live.get(p)
        if got is None:
            return None
        return self.words(got)


# ---------------------------------------------------------------------------
# live memory: read from the blocked process (capture) or from the capture file (run)

class LiveStored:
    def __init__(self, pages, store):
        self.pages = pages
        self.store = store

    def prefetch(self, ps):
        pass

    def get(self, p):
        if p not in self.pages:
            raise Uncaptured(p)
        h = self.pages[p]
        return None if h is None else self.store.get(h)


class LiveProcess:
    """Pages of the game read through the agent while its thread is blocked at a sampled entry."""

    def __init__(self, link, image_range):
        self.link = link
        self.pages = {}
        self.image_lo, self.image_hi = image_range

    def prefetch(self, ps):
        missing = sorted(p for p in ps if p not in self.pages)
        if missing:
            for p, b in self.link.read_pages(missing):
                self.pages[p] = b

    def get(self, p):
        if p not in self.pages:
            self.prefetch([p])
        return self.pages[p]


class Store:
    """Pages by content hash, compressed."""

    def __init__(self, blobs=None):
        self.blobs = blobs or {}
        self.cache = {}

    def put(self, b):
        h = hashlib.sha1(b).hexdigest()[:20]
        if h not in self.blobs:
            self.blobs[h] = zlib.compress(b, 6)
        return h

    def get(self, h):
        b = self.cache.get(h)
        if b is None:
            b = self.cache[h] = zlib.decompress(self.blobs[h])
        return b


# ---------------------------------------------------------------------------
# replaying: behave's Checker on captured inputs

class ReplayChecker(B.Checker):
    def __init__(self, prog, translator, budget=10000, fpcw=0x027F):
        super().__init__(prog, trials=0, seed=1, budget=budget, fpcw=fpcw)
        emu = self.emu
        emu.seed_bss = False
        # retail's .data/.bss come from the capture, page by page
        emu.uc.mem_unmap(translator.data_lo, translator.data_hi - translator.data_lo)
        emu.page_source = self._page
        self.tr = translator
        self.samples = []
        self.live = None
        self.setups = {}
        self.bases = {}
        self.current = None

    def _page(self, p):
        try:
            got = self.tr.page(p, self.live)
        except Uncaptured as e:
            run = self.emu.run
            if run.outcome == "ok":
                run.outcome = "unresolved"
                run.detail = "page 0x%X not captured" % e.args[0]
            return None
        if got is not None and self.tr.data_lo <= p < self.tr.data_hi:
            # an import slot on the page keeps its stub (behave writes them into the image at start)
            got = bytearray(got)
            for slot, stub in self.prog.slot_stub.items():
                if p <= slot < p + PAGE:
                    got[slot - p:slot - p + 4] = stub.to_bytes(4, "little")
            got = bytes(got)
        return got

    def setup(self, addr, ours_code=None):
        if ours_code is not None:
            return super().setup(addr, ours_code)
        hit = self.setups.get(addr)
        if hit is None:
            hit = super().setup(addr)
            if hit[0] is not None:
                ctx_r, ctx_o = hit[0][:2]
                base = (list(ctx_r.real_ranges), set(ctx_r.real_entries), list(ctx_r.listings), list(ctx_o.listings))
                self.bases[addr] = (ctx_r, ctx_o, base)
            self.setups[addr] = hit
        self.current = addr
        return hit

    def fresh(self):
        """Each captured call starts from the setup's state: the callees behave decided to run for real on an
        earlier call (an inline body, a leaf) and its stack guesses are not carried over, so a replay of one call
        doesn't depend on which calls ran before it (the capture runs each call twice, the replay once)."""
        hit = self.bases.get(self.current)
        if hit is None:
            return
        ctx_r, ctx_o, (ranges, entries, lr, lo) = hit
        ranges, entries = list(ranges), set(entries)
        for ctx, lst in ((ctx_r, lr), (ctx_o, lo)):
            ctx.real_ranges, ctx.real_entries, ctx.listings, ctx.assign = ranges, entries, list(lst), {}

    def inputs(self, addr, t, consts=()):
        s = self.samples[t]
        self.fresh()
        self.live = s["live"]
        self.emu.answers = s.get("answers")
        return list(s["args"]), list(s["regs"]), B.mix(self.seed, addr, s["n"]), False

    def run_side(self, ctx, t, args, regs, seed, bss_random):
        # trial 0's flags: profile 0 (seeded pages of the structured mix), no readable null page, zero .bss
        # (unused: .data/.bss are captured)
        return super().run_side(ctx, 0, args, regs, seed, bss_random)

    def replay(self, addr, samples, recorded=True):
        """behave's verdict for addr over the captured calls (each sample: n, regs, stack, live, and the live call's
        own calls when recorded: the stubs answer with what they returned)."""
        tr = self.tr
        self.samples = []
        for s in samples:
            regs = [tr.value(v) for v in s["regs"]]
            args = list(struct_words(tr.words(s["stack"])))
            got = answers(self.prog, tr, s["calls"]) if recorded and s.get("calls") is not None else None
            self.samples.append(dict(s, regs=regs, args=args, answers=got))
        self.trials = len(self.samples)
        r = self.check(addr)
        f = r.get("first")
        if f is not None:
            f["call"] = self.samples[f["trial"]]["n"]
        return r


def struct_words(raw):
    import struct
    return struct.unpack("<%dI" % (len(raw) // 4), raw)


# ---------------------------------------------------------------------------
# capture

AGENT = r"""
var base = Process.enumerateModules()[0].base;
var addrs = %(addrs)s;
var schedule = %(schedule)s;
var last = schedule[schedule.length - 1];
var per = %(per)d;
var counts = new Array(addrs.length).fill(0);
var taken = new Array(addrs.length).fill(0);
var listeners = new Array(addrs.length).fill(null);
var busy = false, stopped = false;
var VirtualQuery = new NativeFunction(Module.getGlobalExportByName("VirtualQuery"), "uint", ["pointer", "pointer", "uint"]);
var VirtualAlloc = new NativeFunction(Module.getGlobalExportByName("VirtualAlloc"), "pointer", ["pointer", "uint", "uint", "uint"]);
var mbi = Memory.alloc(28);
function readable(p) {
    if (VirtualQuery(p, mbi, 28) === 0) return false;
    var state = mbi.add(16).readU32(), prot = mbi.add(20).readU32();
    if (state !== 0x1000 || (prot & 0x101) !== 0) return false;   // committed, no PAGE_GUARD, no PAGE_NOACCESS
    return (prot & 0xEE) !== 0;
}
var block = VirtualAlloc(ptr(0), %(block)d, 0x2000, 1);    // MEM_RESERVE, PAGE_NOACCESS: the emulator's regions
recv("stop", function () { stopped = true; });
function serve() {
    // answer page reads until the capture says go; returns the go message
    var go = null;
    while (go === null) {
        recv("req", function (m) {
            if (m.go) { go = m; return; }
            var out = new Uint8Array(4096 * m.pages.length), ok = [];
            m.pages.forEach(function (p, k) {
                var a = ptr(p);
                if (readable(a)) {
                    try { out.set(new Uint8Array(a.readByteArray(4096)), 4096 * k); ok.push(1); return; } catch (e) {}
                }
                ok.push(0);
            });
            send({type: "pages", ok: ok}, out.buffer);
        }).wait();
    }
    return go;
}
function u32(p) { return p.toUInt32(); }
// The live call's own calls, followed by Stalker with callouts inside the function's code only: each call site's
// target (and the address it was read from) before it, eax and edx at its return point after it. Only the hooked
// functions' code is followed: the rest of the game's code and every other module run natively (excluded).
var exclude = %(exclude)s;
exclude.forEach(function (r) { try { Stalker.exclude({base: base.add(r[0] - 0x400000), size: r[1]}); } catch (e) {} });
var excluded = {};
var current = null, seq = 0;
function quit(rec) {
    // in the followed thread: stop following (the callouts and onLeave call it)
    if (!rec.unfollowed) { rec.unfollowed = true; Stalker.unfollow(); }
}
function abandon(rec, why) {
    if (rec.done) return;
    rec.done = true;
    send({type: "leave", id: rec.id, calls: rec.calls, abandoned: true, why: why});
    busy = false;
}
recv("abandon", function onAbandon(m) {
    if (current !== null && current.id === m.id) abandon(current, "the capture stopped waiting");
    recv("abandon", onAbandon);
});
function stalk(st, id) {
    var tid = Process.getCurrentThreadId();
    var rec = current = {calls: [], pending: null, done: false, unfollowed: false, id: id, t0: Date.now()};
    Process.enumerateModules().slice(1).forEach(function (m) {
        if (!excluded[m.name]) { excluded[m.name] = true; try { Stalker.exclude(m); } catch (e) {} }
    });
    function live() {
        if (!rec.done && Date.now() - rec.t0 > %(stalk_ms)d) abandon(rec, "ran longer than %(stalk_ms)d ms");
        if (rec.done) { quit(rec); return false; }
        return true;
    }
    function onCall(d) {
        return function (c) {
            if (!live() || rec.calls.length >= 4096) return;
            var ea = null, t;
            try {
                if (d[1] === 0) t = d[2];
                else if (d[1] === 1) t = u32(c[d[2]]);
                else {
                    ea = ((d[2] ? u32(c[d[2]]) : 0) + (d[3] ? u32(c[d[3]]) * d[4] : 0) + d[5]) >>> 0;
                    t = ptr(ea).readU32();
                }
            } catch (e) { return; }
            rec.pending = [d[0], ea, t, d[6]];
        };
    }
    function onRet(k) {
        return function (c) {
            if (!live()) return;
            var p = rec.pending;
            if (p === null || p[3] !== k) return;
            rec.calls.push([p[0], p[1], p[2], u32(c.eax), u32(c.edx)]);
            rec.pending = null;
        };
    }
    Stalker.follow(tid, {transform: function (it) {
        var i;
        while ((i = it.next()) !== null) {
            var k = i.address.toUInt32();
            var d = st.sites[k];
            if (st.rets[k]) it.putCallout(onRet(k));
            if (d) it.putCallout(onCall(d));
            it.keep();
        }
    }});
    return rec;
}
addrs.forEach(function (a, i) {
    try {
        listeners[i] = Interceptor.attach(base.add(a - 0x400000), {
            onEnter: function () {
                this.rec = null;
                var c = ++counts[i];
                if (c > last || taken[i] >= per || stopped) {
                    if (listeners[i] !== null && !busy) { listeners[i].detach(); listeners[i] = null; }
                    return;
                }
                if (schedule.indexOf(c) < 0 || busy) return;
                busy = true;
                taken[i]++;
                var id = ++seq;
                var x = this.context;
                var regs = [x.eax, x.ebx, x.ecx, x.edx, x.esi, x.edi, x.ebp].map(u32);
                var st = null;
                try { st = x.esp.add(4).readByteArray(64); } catch (e) {}
                send({type: "enter", id: id, i: i, n: c, regs: regs, esp: u32(x.esp)}, st);
                var go = null;
                try { go = serve(); } finally { if (go === null || !go.stalk) busy = false; }
                if (go !== null && go.stalk) {
                    try { this.rec = stalk(go.stalk, id); }
                    catch (e) { busy = false; send({type: "leave", id: id, calls: [], abandoned: true, why: "" + e}); }
                }
            },
            onLeave: function (r) {
                var rec = this.rec;
                if (!rec) return;
                quit(rec);
                if (rec.done) return;
                rec.done = true;
                send({type: "leave", id: rec.id, calls: rec.calls, ret: [u32(r), u32(this.context.edx)], abandoned: false});
                try { serve(); } finally { busy = false; }
            }
        });
    } catch (e) { send({type: "nohook", i: i, error: "" + e}); }
});
send({type: "ready", block: block.toUInt32()});
setInterval(function () { send({type: "counts", counts: counts}); }, 5000);
"""


class CallSites:
    """The call instructions of our linked functions, for the agent's Stalker callouts: {"sites": {site: [site,
    kind, a, b, c, d, return point]}, "rets": {return point: 1}} (kind 0: a direct target a; 1: register a; 2: a
    memory operand, base a, index b, scale c, displacement d)."""

    def __init__(self, exe, map_text):
        import capstone
        import pe
        self.img = pe.Image(Path(exe).read_bytes())
        self.md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
        self.md.detail = True
        text = self.img.text
        self.starts = sorted({o for o, _, _, _ in parse_map(map_text) if text[1] <= o < text[1] + text[2]})
        self.cache = {}

    def end(self, o):
        j = bisect.bisect_right(self.starts, o)
        return min(self.starts[j] if j < len(self.starts) else o + 0x1000, o + 0x10000)

    def exclusions(self, entries):
        """[[lo, size]] of our .text outside the functions at entries: Stalker runs it natively."""
        text = self.img.text
        cur, out = text[1], []
        for lo in sorted(set(entries)):
            if lo > cur:
                out.append([cur, lo - cur])
            cur = max(cur, self.end(lo))
        if cur < text[1] + text[2]:
            out.append([cur, text[1] + text[2] - cur])
        return out

    def of(self, o):
        hit = self.cache.get(o)
        if hit is not None:
            return hit
        from capstone import x86 as cx
        hi = self.end(o)
        code = self.img.read(o, hi - o) or b""
        sites, rets = {}, {}
        for i in self.md.disasm(code, o):
            if i.mnemonic != "call" or not i.operands:
                continue
            op = i.operands[0]
            ret = i.address + i.size
            if op.type == cx.X86_OP_IMM:
                d = [i.address, 0, op.imm & 0xFFFFFFFF]
            elif op.type == cx.X86_OP_REG:
                d = [i.address, 1, i.reg_name(op.reg)]
            elif op.type == cx.X86_OP_MEM:
                m = op.mem
                d = [i.address, 2, i.reg_name(m.base) if m.base else 0, i.reg_name(m.index) if m.index else 0,
                     m.scale, m.disp & 0xFFFFFFFF]
            else:
                continue
            d += [0] * (6 - len(d)) + [ret]
            sites[str(i.address)] = d
            rets[str(ret)] = 1
        hit = self.cache[o] = {"sites": sites, "rets": rets}
        return hit


def call_key(prog, tr, ea, target):
    """behave's key for a recorded live call (Emu._call): an import by its slot's name, a function of the image by
    its retail address, anything else by its address."""
    def imp(slot):
        return "imp:" + prog.names.get(slot, "0x%X" % slot).replace("__imp_", "")
    lo, hi = tr.lo, tr.hi
    if ea is not None and lo <= ea < hi and not (lo <= target < hi):
        slot = tr.value(ea)
        if slot in prog.slot_stub:
            return imp(slot)
    if lo <= target < hi:
        r = tr.value(target)
        text = prog.img.text
        slot = prog.import_thunk(r) if text[1] <= r < text[1] + text[2] else None
        return imp(slot) if slot is not None else "0x%X" % r
    return "ind:0x%X" % target


def answers(prog, tr, calls):
    """{(behave's call key, occurrence): (eax, edx)} of the recorded live calls, translated."""
    out = {}
    seen = Counter()
    for site, ea, target, eax, edx in calls:
        key = call_key(prog, tr, ea, target)
        out[(key, seen[key])] = (tr.value(eax), tr.value(edx))
        seen[key] += 1
    return out


class Link:
    """The agent's page reads, from the capture's worker thread."""

    def __init__(self, script):
        self.script = script
        self.replies = queue.Queue()

    def read_pages(self, pages):
        out = []
        for k in range(0, len(pages), 64):
            chunk = pages[k:k + 64]
            self.script.post({"type": "req", "pages": chunk})
            msg, data = self.replies.get(timeout=30)
            for j, p in enumerate(chunk):
                out.append((p, data[PAGE * j:PAGE * (j + 1)] if msg["ok"][j] else None))
        return out

    def release(self, stalk=None):
        self.script.post({"type": "req", "go": True, "stalk": stalk})


def image_range(path):
    import pe
    img = pe.Image(Path(path).read_bytes())
    hi = max(s[1] + max(s[2], s[4]) for s in img.sections)
    return img.base, (hi + PAGE - 1) & ~(PAGE - 1)


def targets(rows, by_symbol, explicit, matched, seed):
    out = []
    want = {int(a, 16) for a in explicit or ()}
    exact_pool = []
    for f in rows:
        a = int(f["addr"], 16)
        o = by_symbol.get(f.get("symbol"))
        if o is None:
            continue
        pending = f["status"] == "MATCH" and any(r.get("tier") == "match" for r in f.get("rules", []))
        status = "MATCH-PENDING" if pending else f["status"]
        if want:
            if a in want:
                out.append((o, a, status))
            continue
        if f["status"] == "DIFF" or pending:
            out.append((o, a, status))
        elif f["status"] == "MATCH" and (f.get("size") or 0) >= 16:
            exact_pool.append((o, a, "MATCH"))
    if matched:
        rng = random.Random(seed)
        out += rng.sample(exact_pool, min(matched, len(exact_pool)))
    return out


def capture(args):
    import frida
    import crashprobe
    exe = Path(args.exe)
    map_text = (LINK / "stbc.map").read_text(errors="replace")
    rows = json.loads((ROOT / "build" / "report.json").read_text())["functions"]
    by_symbol = {}
    for o, name, _, isf in parse_map(map_text):
        if isf:
            by_symbol.setdefault(name, o)
    tg = targets(rows, by_symbol, args.functions, args.matched, args.seed)
    print("capture: hooking %d functions (%s)" % (len(tg), ", ".join("%s %d" % kv for kv in
                                                                   sorted(Counter(t[2] for t in tg).items()))))
    schedule = sorted(int(x) for x in args.schedule.split(","))
    ours_range = image_range(exe)
    pid = frida.spawn([str(exe)], cwd=str(exe.parent))
    session = frida.attach(pid)
    detached = []
    session.on("detached", lambda reason, crash: detached.append(reason))
    probe = session.create_script(crashprobe.AGENT % {"max": 8})

    def on_probe(msg, data):
        if msg["type"] == "error":
            print("agent error:", msg.get("description"))
            return
        p = msg["payload"]
        if p["type"] == "ods":
            print("ods: " + p["text"].rstrip())
        elif p["type"] not in ("ready",):
            print("== %s at %s %s" % (p["type"], p.get("address"), p.get("memory")))
        sys.stdout.flush()
    probe.on("message", on_probe)
    probe.load()
    if args.load:
        # a save loaded with no input (crashprobe --load): in-mission inputs
        by_name = {name: o for o, name, _, isf in parse_map(map_text) if isf}
        set_load, process = (by_name[n] for n in crashprobe.LOAD_SYMBOLS)
        lscript = session.create_script(crashprobe.LOAD_AGENT % {
            "set": set_load, "process": process, "save": json.dumps(args.load), "at": int(args.load_at * 1000)})
        lscript.on("message", lambda m, d: print("load: " + str(m.get("payload", m.get("description")))))
        lscript.load()
    enters = queue.Queue()
    leaves = queue.Queue()
    ready = queue.Queue()
    state = {"counts": [0] * len(tg), "nohook": 0}
    sites = CallSites(exe, map_text)
    script = session.create_script(AGENT % {"exclude": json.dumps(sites.exclusions([o for o, _, _ in tg])),
                                            "addrs": json.dumps([o for o, _, _ in tg]), "per": args.per,
                                            "schedule": json.dumps(schedule), "block": B.REGIONS_SIZE + 0x10000,
                                            "stalk_ms": args.stalk_ms})
    link = Link(script)

    def on_message(msg, data):
        if msg["type"] == "error":
            print("capture agent error:", msg.get("description"), msg.get("stack", ""))
            return
        p = msg["payload"]
        t = p["type"]
        if t == "enter":
            enters.put((p, data))
        elif t == "leave":
            leaves.put(p)
        elif t == "pages":
            link.replies.put((p, data))
        elif t == "ready":
            ready.put(p)
        elif t == "counts":
            state["counts"] = p["counts"]
        elif t == "nohook":
            state["nohook"] += 1
    script.on("message", on_message)
    script.load()
    info = ready.get(timeout=120)
    block = (info["block"] + 0xFFFF) & ~0xFFFF
    if not info["block"]:
        frida.kill(pid)
        sys.exit("capture: the agent couldn't reserve the emulator's block")
    print("capture: emulator block at 0x%08X; %d hooks failed" % (block, state["nohook"]))
    B.set_regions(block)
    prog = B.Program()
    tr = Translator(prog, map_text, ours_range)
    print("capture: %d of %d map symbols have a retail address" % (tr.resolved, tr.symbols))
    checker = ReplayChecker(prog, tr, args.budget)
    store = Store()
    samples = []
    stall = [0.0]
    stalked = [0.0]
    stop = threading.Event()
    stopped = [False]

    def emulate(addr, s, recorded):
        try:
            r = checker.replay(addr, [s], recorded)
            if r.get("first"):
                s["detail"] = r["first"]["detail"]
            return r["verdict"]
        except Exception as e:   # a tool failure ends the sample, never the game
            s["error"] = repr(e)
            return None

    def wait_leave(sid, seconds):
        """The live call's end (its recorded calls); a stale one of an earlier sample that blocked is let go."""
        deadline = time.time() + seconds
        while time.time() < deadline:
            try:
                m = leaves.get(timeout=0.1)
            except queue.Empty:
                continue
            if m.get("id") == sid:
                return m
            if not m.get("abandoned"):
                link.release()
        return None

    def worker():
        while not stop.is_set():
            try:
                p, data = enters.get(timeout=0.25)
            except queue.Empty:
                continue
            t1 = time.time()
            o, addr, status = tg[p["i"]]
            live = LiveProcess(link, ours_range)
            s = {"addr": addr, "status": status, "n": p["n"], "regs": p["regs"], "esp": p["esp"],
                 "stack": bytes(data or b"\0" * 64), "live": live, "calls": None}
            stalk = None
            try:
                # the entry state: the pages both runs touch with seeded stubs
                s["verdict"] = emulate(addr, s, False)
                if args.record and (p["n"] > 1 or args.follow_first):
                    stalk = sites.of(o)
                    if not stalk["sites"]:
                        stalk = None
            finally:
                try:
                    link.release(stalk)
                except Exception:
                    stalk = None
            stall[0] += time.time() - t1
            if stalk is not None:
                # the live call runs, followed; then the runs again with the stubs answering what the live callees
                # returned, reading the pages they reach now (after the call: `late`)
                leave = wait_leave(p["id"], args.stalk_ms / 1000.0 + 5)
                if leave is None:
                    script.post({"type": "abandon", "id": p["id"]})
                    leave = wait_leave(p["id"], 1.0) or {"calls": [], "abandoned": True, "why": "no answer"}
                s["calls"] = leave.get("calls") or []
                s["abandoned"] = bool(leave.get("abandoned"))
                if s["abandoned"]:
                    s["why"] = leave.get("why")
                s["live_ret"] = leave.get("ret")
                if not s["abandoned"]:
                    t2 = time.time()
                    before = set(live.pages)
                    try:
                        s["verdict_recorded"] = emulate(addr, s, True)
                    finally:
                        link.release()
                    s["late"] = sorted(set(live.pages) - before)
                    stall[0] += time.time() - t2
                stalked[0] += time.time() - t1
            s["seconds"] = round(time.time() - t1, 3)
            s["pages"] = {pg: (None if b is None else store.put(b)) for pg, b in live.pages.items()}
            del s["live"]
            samples.append(s)
            if not stopped[0] and (len(samples) >= args.max_samples or stall[0] >= args.stall):
                stopped[0] = True
                script.post({"type": "stop"})
                print("capture: stopping the sampling (%d samples, %.0f s of stall)" % (len(samples), stall[0]))
    th = threading.Thread(target=worker, daemon=True)
    th.start()
    frida.resume(pid)
    t0 = time.time()
    keys = sorted([(t, 1) for t in args.esc] + [(float(k.split(":")[0]), int(k.split(":")[1], 0))
                                                for k in args.key])
    shots = sorted(args.shot)
    OUT.mkdir(parents=True, exist_ok=True)
    last_print = t0
    try:
        while time.time() - t0 < args.seconds and not detached:
            time.sleep(0.25)
            if shots and time.time() - t0 >= shots[0]:
                shot = OUT / ("shot_%d.png" % shots.pop(0))
                print("screenshot %s: %s" % (shot, "saved" if crashprobe.screenshot(pid, str(shot)) else "no window"))
            if keys and time.time() - t0 >= keys[0][0]:
                _, code = keys.pop(0)
                if code == 1:
                    crashprobe.press_escape(pid)
                probe.post({"type": "key", "ofs": code})  # a DirectInput key code (DIK_ESCAPE 1)
                print("key 0x%02X at %.0f s" % (code, time.time() - t0))
            if time.time() - last_print >= 10:
                last_print = time.time()
                v = Counter(s.get("verdict_recorded", s["verdict"]) for s in samples)
                print("capture: %.0f s, %d samples (%.1f s stall): %s" % (
                    time.time() - t0, len(samples), stall[0], ", ".join("%s %d" % kv for kv in sorted(
                        v.items(), key=lambda kv: str(kv[0])))), flush=True)
    finally:
        stop.set()
        th.join(timeout=60)
        if detached:
            print("process ended after %.1f s: %s" % (time.time() - t0, detached[0]))
        else:
            try:
                frida.kill(pid)  # the process this capture spawned, by its PID only
            except Exception:
                pass
    calls = {tg[i][1]: n for i, n in enumerate(state["counts"])}
    OUT.mkdir(parents=True, exist_ok=True)
    out = Path(args.out)
    data = {"version": 1, "time": time.strftime("%Y-%m-%d %H:%M:%S"), "seconds": round(time.time() - t0),
            "block": block, "ours_range": ours_range, "map": map_text, "schedule": schedule,
            "targets": [(a, s) for _, a, s in tg], "calls": calls, "samples": samples, "pages": store.blobs}
    with gzip.open(out, "wb", compresslevel=3) as f:
        pickle.dump(data, f, protocol=4)
    v = Counter(s.get("verdict_recorded", s["verdict"]) for s in samples)
    print("capture: %d samples of %d functions, %d pages (%d distinct), %.1f s of stall -> %s" % (
        len(samples), len({s["addr"] for s in samples}), sum(len(s["pages"]) for s in samples), len(store.blobs),
        stall[0], out))
    rec = [s for s in samples if s.get("calls") is not None]
    print("  live calls recorded for %d samples (%d abandoned after %d ms), %d late pages, %.1f s followed" % (
        len(rec), sum(1 for s in rec if s.get("abandoned")), args.stalk_ms, sum(len(s.get("late", ())) for s in rec),
        stalked[0]))
    print("  at capture: " + ", ".join("%s %d" % kv for kv in sorted(v.items(), key=lambda kv: str(kv[0]))))
    tu = tr.untranslated
    print("  dwords in our image: %d translated, %d left (inside a function, or no retail address)" % (
        tu["translated"], tu["dwords"]))
    return 0


# ---------------------------------------------------------------------------
# run

def describe(r, row):
    head = "%s  %-40s %5s  %-13s %s" % (r["addr"], (row.get("name") or "?")[:40], "%.1f" % (row.get("score") or 0),
                                       r.get("status", ""), r["verdict"])
    t = r.get("tally", {})
    if t:
        head += "  (%s)" % ", ".join("%s %d" % kv for kv in sorted(t.items()))
    cov = r.get("info", {}).get("coverage")
    if cov:
        head += "  reached %d%%/%d%%" % (100 * cov["retail"], 100 * cov["ours"])
    f = r.get("first")
    if f:
        head += "\n      call %d (this %s, args %s): %s" % (f["call"], f["this"], " ".join(f["args"]), f["detail"])
    elif r["verdict"] == "inconclusive":
        why = r.get("reason") or "; ".join("%s x%d" % kv for kv in r.get("reasons", {}).items())
        head += "\n      " + why
    return head


def run(args):
    path = Path(args.capture)
    with gzip.open(path, "rb") as f:
        cap = pickle.load(f)
    B.set_regions(cap["block"])
    prog = B.Program()
    tr = Translator(prog, cap["map"], tuple(cap["ours_range"]))
    checker = ReplayChecker(prog, tr, args.budget, args.fpcw)
    store = Store(cap["pages"])
    by_fn = defaultdict(list)
    status = dict(cap["targets"])
    for s in cap["samples"]:
        by_fn[s["addr"]].append(s)
    want = {int(a, 16) for a in args.addr or ()}
    results = []
    t0 = time.time()
    for addr in sorted(by_fn):
        if want and addr not in want:
            continue
        samples = [dict(s, live=LiveStored(s["pages"], store)) for s in by_fn[addr]]
        try:
            r = checker.replay(addr, samples, not args.seeded)
        except Exception as e:
            r = {"addr": "0x%X" % addr, "verdict": "inconclusive", "reason": "tool error: %r" % (e,), "trials": 0}
        row = prog.rows.get(addr, {})
        r["name"], r["score"], r["status"] = row.get("name"), row.get("score"), status.get(addr, row.get("status"))
        r["calls"] = cap["calls"].get(addr)
        results.append(r)
        if args.verbose or r["verdict"].startswith("differs"):
            print(describe(r, row), flush=True)
    print()
    for group in ("open", "exact"):
        sel = [r for r in results if (r["status"] == "MATCH") == (group == "exact")]
        if not sel:
            continue
        fv = Counter(r["verdict"] for r in sel)
        cv = Counter()
        for r in sel:
            for k, n in r.get("tally", {}).items():
                cv[k] += n
        print("%s functions: %d replayed: %s" % (group, len(sel), ", ".join("%s %d" % kv for kv in sorted(fv.items()))))
        print("  calls: %s" % ", ".join("%s %d" % kv for kv in sorted(cv.items())))
    tu = tr.untranslated
    print("%d functions in %.0f s; dwords in our image: %d translated, %d left" % (
        len(results), time.time() - t0, tu["translated"], tu["dwords"]))
    if args.json:
        Path(args.json).write_text(json.dumps({"capture": str(path), "results": results}, indent=1, default=str),
                                   encoding="utf-8")
    return 0


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0], formatter_class=argparse.RawTextHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    c = sub.add_parser("capture", help="play the source-linked game and capture sampled calls")
    c.add_argument("--exe", default=str(LINK / "game" / "stbc_source.exe"))
    c.add_argument("--seconds", type=float, default=60)
    c.add_argument("--esc", type=float, nargs="*", default=[], help="seconds after start to press Escape")
    c.add_argument("--load", help="a save to load with no input (as crashprobe --load: a name in the copy's saves)")
    c.add_argument("--load-at", type=float, default=20, help="seconds after start to ask for the load")
    c.add_argument("--key", nargs="*", default=[], metavar="SECONDS:DIK",
                   help="other keys for the game's own DirectInput buffer, e.g. 40:0x1C (Return)")
    c.add_argument("--shot", type=float, nargs="*", default=[],
                   help="seconds after start to save a screenshot of the game's own window (build/replay/shot_N.png)")
    c.add_argument("--functions", nargs="*", help="hook these retail addresses instead of the open set")
    c.add_argument("--matched", type=int, default=0, help="also hook N exact functions (the false-positive check)")
    c.add_argument("--per", type=int, default=5, help="samples per function")
    c.add_argument("--schedule", default=",".join(str(n) for n in SCHEDULE), help="call ordinals that are sampled")
    c.add_argument("--max-samples", type=int, default=2000)
    c.add_argument("--stall", type=float, default=300, help="seconds of game stall after which sampling stops")
    c.add_argument("--budget", type=int, default=10000)
    c.add_argument("--no-record", dest="record", action="store_false",
                   help="don't follow the live call to record its callees' returns")
    c.add_argument("--follow-first", action="store_true",
                   help="follow a function's first call too (startup and mode switches: slow, and twice it ended "
                        "the game)")
    c.add_argument("--stalk-ms", type=int, default=20000, help="give up following a live call after this long")
    c.add_argument("--seed", type=int, default=1)
    c.add_argument("--out", default=str(OUT / "capture.pkl.gz"))
    r = sub.add_parser("run", help="replay a capture through retail's code and ours")
    r.add_argument("capture", nargs="?", default=str(OUT / "capture.pkl.gz"))
    r.add_argument("--addr", nargs="*")
    r.add_argument("--budget", type=int, default=10000)
    r.add_argument("--fpcw", type=lambda s: int(s, 0), default=0x027F)
    r.add_argument("--json", default=str(OUT / "result.json"))
    r.add_argument("--seeded", action="store_true", help="stubs answer seeded values, not the recorded returns")
    r.add_argument("--verbose", "-v", action="store_true")
    args = ap.parse_args(argv)
    return capture(args) if args.cmd == "capture" else run(args)


if __name__ == "__main__":
    sys.exit(main())
