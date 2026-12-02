"""Start a linked stbc.exe under Frida and report every exception it raises, named against the link map.

    python tools/crashprobe.py [EXE] [--cwd DIR] [--seconds N] [--map MAP] [--max N] [--esc T ...] [--shot T ...]
                               [--load SAVE [--load-at T]] [--lose T ...]

A probe for the source link (tools/sourcelink.py): it spawns EXE (default build/link/game/stbc_source.exe) with DIR
as its working directory (default the exe's folder), installs an exception handler that prints the exception type,
address and registers, the faulting instruction's function from MAP (default build/link/stbc.map) and a fuzzy
backtrace, lets the exception go on to the program's own handlers, and stops the process after N seconds (default
20), pressing Escape at the --esc times and saving a screenshot of its window at the --shot times. Input and
screenshots touch only the spawned process (the machine may be running another game): Escape is posted to its own
windows and appended to its DirectInput keyboard buffer by the agent, never sent through the global input stream;
the screenshot is PrintWindow of its own window; and the process is killed by its PID. `--load SAVE` loads a save
game (a path from the game's folder, `saves/C-E1M3-Gaunt.BCS`) at --load-at seconds (default 20) without any input:
the agent hands the name to UtopiaModule::SetLoadFromFileName from inside UtopiaModule::ProcessLoadFromFile's own
call, on the game's thread, the way the load dialog does. When EXE is retail's own image (its SHA-1 is orig/stbc.exe.sha1's),
the link map names nothing in it: the two load functions are hooked at their annotated retail addresses instead, and
exceptions are named only against an explicit --map. Needs `pip install frida` (as tools/trace.py). A report only.
"""
import argparse
import bisect
import re
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent

AGENT = r"""
var seen = 0;
var ods = Module.getGlobalExportByName("OutputDebugStringA");
Interceptor.attach(ods, {onEnter: function (a) {
    try { send({type: "ods", text: a[0].readCString()}); } catch (e) {}
}});
Process.setExceptionHandler(function (d) {
    if (d.type === "system") return false;  // DBG_PRINTEXCEPTION_C from OutputDebugString, reported above
    seen++;
    if (seen > %(max)d) return false;
    var c = d.context;
    var bt = [];
    try { bt = Thread.backtrace(c, Backtracer.FUZZY).map(function (a) { return a.toString(); }); } catch (e) {}
    var mem = d.memory ? (d.memory.operation + " " + d.memory.address) : "";
    var code = "";
    try { code = hexdump(ptr(c.pc), {length: 16, header: false, ansi: false}); } catch (e) {}
    send({type: d.type, address: d.address.toString(), memory: mem,
          regs: {eax: c.eax.toString(), ebx: c.ebx.toString(), ecx: c.ecx.toString(), edx: c.edx.toString(),
                 esi: c.esi.toString(), edi: c.edi.toString(), ebp: c.ebp.toString(), esp: c.esp.toString()},
          bt: bt.slice(0, 16), code: code});
    return false;
});
// Keys for the spawned process only: the game reads its keyboard through DirectInput's buffered GetDeviceData, so a
// key posted by the probe ("key" messages) is appended to the keyboard's buffer there, a press and then a release.
var keyboardDevice = null, pendingKeys = [];
function onKey(m) { pendingKeys.push([m.ofs, 0x80]); pendingKeys.push([m.ofs, 0]); recv("key", onKey); }
recv("key", onKey);
var GUID_SYSKEYBOARD = "612b1d6fa0d5cf11bfc7444553540000";
function guidHex(p) { var b = new Uint8Array(p.readByteArray(16)); var h = ""; for (var i = 0; i < 16; i++) h += ("0" + b[i].toString(16)).slice(-2); return h; }
var hookedData = false;
function hookDevice(dev) {
    if (hookedData) return;
    hookedData = true;
    var getDeviceData = dev.readPointer().add(10 * 4).readPointer();
    Interceptor.attach(getDeviceData, {
        onEnter: function (a) { this.dev = a[0]; this.cb = a[1].toInt32(); this.buf = a[2]; this.count = a[3]; },
        onLeave: function (r) {
            if (!this.dev.equals(keyboardDevice) || pendingKeys.length === 0 || this.buf.isNull()) return;
            var n = r.toInt32() === 0 || r.toInt32() === 1 ? this.count.readU32() : 0;
            var k = pendingKeys.shift();
            var e = this.buf.add(n * this.cb);
            e.writeU32(k[0]); e.add(4).writeU32(k[1]); e.add(8).writeU32(0); e.add(12).writeU32(0);
            this.count.writeU32(n + 1);
            r.replace(ptr(0));
        }
    });
}
try {
    var dinput = Process.getModuleByName("dinput.dll");
    Interceptor.attach(dinput.getExportByName("DirectInputCreateEx"), {
        onEnter: function (a) { this.out = a[3]; },
        onLeave: function (r) {
            if (r.toInt32() !== 0) return;
            var di = this.out.readPointer();
            Interceptor.attach(di.readPointer().add(9 * 4).readPointer(), {  // IDirectInput7::CreateDeviceEx
                onEnter: function (a) { this.guid = a[1]; this.out = a[3]; },
                onLeave: function (r) {
                    if (r.toInt32() === 0 && guidHex(this.guid) === GUID_SYSKEYBOARD) {
                        keyboardDevice = this.out.readPointer();
                        hookDevice(keyboardDevice);
                    }
                }
            });
        }
    });
} catch (e) { send({type: "ods", text: "crashprobe: no DirectInput hook: " + e}); }
send({type: "ready"});
"""


def load_map(path):
    starts, names = [], []
    if not path.exists():
        return starts, names
    for line in path.read_text(errors="replace").splitlines():
        m = re.match(r"\s*000[1-9]:[0-9a-f]+\s+(\S+)\s+([0-9a-f]{8})\s+(?:f\s+)?(?:i\s+)?(\S+)", line)
        if m:
            starts.append(int(m.group(2), 16))
            names.append("%s (%s)" % (m.group(1), m.group(3)))
    order = sorted(range(len(starts)), key=starts.__getitem__)
    return [starts[i] for i in order], [names[i] for i in order]


def process_windows(pid):
    """The visible top-level windows of process `pid` (never another process's)."""
    import ctypes
    from ctypes import wintypes
    u = ctypes.windll.user32
    found = []
    u.GetWindowThreadProcessId.argtypes = [ctypes.c_void_p, ctypes.c_void_p]
    u.IsWindowVisible.argtypes = [ctypes.c_void_p]
    proc = ctypes.WINFUNCTYPE(wintypes.BOOL, wintypes.HWND, wintypes.LPARAM)

    def each(hwnd, _):
        owner = wintypes.DWORD()
        u.GetWindowThreadProcessId(hwnd, ctypes.byref(owner))
        if owner.value == pid and u.IsWindowVisible(hwnd):
            found.append(hwnd)
        return True
    u.EnumWindows(proc(each), 0)
    return found


def press_escape(pid):
    """Escape posted to the spawned process's own windows only (WM_KEYDOWN/WM_KEYUP), never global input: the
    machine may be running another game. The game's DirectInput keyboard doesn't see posted messages; the agent's
    GetDeviceData hook (`inject`) delivers the same key there."""
    import ctypes
    u = ctypes.windll.user32
    for hwnd in process_windows(pid):
        u.PostMessageW(ctypes.c_void_p(hwnd), 0x0100, 0x1B, 0x00010001)
        u.PostMessageW(ctypes.c_void_p(hwnd), 0x0101, 0x1B, 0xC0010001)


def screenshot(pid, path):
    """The spawned process's main window, drawn by PrintWindow (that window only, whatever overlaps it)."""
    import ctypes
    from ctypes import wintypes
    u, g = ctypes.windll.user32, ctypes.windll.gdi32
    H = ctypes.c_void_p
    u.GetDC.restype, u.GetDC.argtypes = H, [H]
    u.ReleaseDC.argtypes = [H, H]
    u.GetClientRect.argtypes = [H, ctypes.c_void_p]
    u.PrintWindow.argtypes = [H, H, ctypes.c_uint]
    g.CreateCompatibleDC.restype, g.CreateCompatibleDC.argtypes = H, [H]
    g.CreateCompatibleBitmap.restype, g.CreateCompatibleBitmap.argtypes = H, [H, ctypes.c_int, ctypes.c_int]
    g.SelectObject.restype, g.SelectObject.argtypes = H, [H, H]
    g.GetDIBits.argtypes = [H, H, ctypes.c_uint, ctypes.c_uint, ctypes.c_void_p, ctypes.c_void_p, ctypes.c_uint]
    g.DeleteObject.argtypes = [H]
    g.DeleteDC.argtypes = [H]
    wins = process_windows(pid)
    if not wins:
        return False
    hwnd = wins[0]
    r = wintypes.RECT()
    u.GetClientRect(hwnd, ctypes.byref(r))
    w, h = r.right - r.left, r.bottom - r.top
    if w <= 0 or h <= 0:
        return False
    wdc = u.GetDC(hwnd)
    mdc = g.CreateCompatibleDC(wdc)
    bmp = g.CreateCompatibleBitmap(wdc, w, h)
    g.SelectObject(mdc, bmp)
    u.PrintWindow(hwnd, mdc, 3)  # PW_CLIENTONLY | PW_RENDERFULLCONTENT
    import struct
    hdr = ctypes.create_string_buffer(struct.pack("<IiiHHIIiiII", 40, w, -h, 1, 32, 0, 0, 0, 0, 0, 0))
    buf = ctypes.create_string_buffer(w * h * 4)
    g.GetDIBits(mdc, bmp, 0, h, buf, hdr, 0)
    g.DeleteObject(bmp)
    g.DeleteDC(mdc)
    u.ReleaseDC(hwnd, wdc)
    from PIL import Image
    Image.frombuffer("RGBA", (w, h), buf.raw, "raw", "BGRA", 0, 1).convert("RGB").save(path)
    return True


COVER_AGENT = r"""
var base = Process.enumerateModules()[0].base;
var addrs = %(addrs)s;
var counts = new Array(addrs.length).fill(0);
var listeners = [];
addrs.forEach(function (a, i) {
    listeners.push(Interceptor.attach(base.add(a - 0x400000), function () {
        counts[i]++;
        if (counts[i] === %(cap)d) { listeners[i].detach(); }  // a hot function stops being counted at the cap
    }));
});
setInterval(function () { send({type: "cover", counts: counts}); }, 5000);
"""
COVER_CAP = 1000000


def cover_targets(names_by_symbol):
    """The functions not yet matched under the rules (DIFF, and exact ones held back by a [match] rule), with their
    address in the linked exe: [(our address, row of build/report.json)]."""
    import json
    rows = json.loads((ROOT / "build" / "report.json").read_text())["functions"]
    out = []
    for f in rows:
        pending = f["status"] == "MATCH" and any(r.get("tier") == "match" for r in f.get("rules", []))
        if f["status"] != "DIFF" and not pending:
            continue
        a = names_by_symbol.get(f.get("symbol"))
        if a is not None:
            out.append((a, dict(f, status="MATCH-PENDING" if pending else f["status"])))
    return out


def write_coverage(path, targets, counts, seconds):
    import json
    rows = [{"addr": f["addr"], "name": f["name"], "status": f["status"], "score": f.get("score"),
             "calls": n, "capped": n >= COVER_CAP} for (_, f), n in zip(targets, counts)]
    rows.sort(key=lambda r: -r["calls"])
    path.write_text(json.dumps({"seconds": round(seconds), "functions": rows}, indent=1))
    ran = [r for r in rows if r["calls"]]
    print("coverage: %d of %d open functions ran (%s)" % (len(ran), len(rows), path))
    for r in ran[:25]:
        print("  %9d%s  %s %-13s %5s  %s" % (r["calls"], "+" if r["capped"] else " ", r["addr"], r["status"],
                                           r["score"], r["name"]))


LOAD_AGENT = r"""
var base = Process.enumerateModules()[0].base;
var setLoad = new NativeFunction(base.add(%(set)d - 0x400000), 'void', ['pointer', 'pointer'], 'thiscall');
var name = Memory.allocAnsiString(%(save)s), t0 = Date.now(), asked = false;
Interceptor.attach(base.add(%(process)d - 0x400000), {onEnter: function () {
    if (asked || Date.now() - t0 < %(at)d) return;
    asked = true;
    setLoad(this.context.ecx, name);
    send("load asked");
}});
"""
LOAD_SYMBOLS = ("?SetLoadFromFileName@UtopiaModule@@QAEXPAD@Z", "?ProcessLoadFromFile@UtopiaModule@@QAEXXZ")
LOAD_DEFINITIONS = ("void UtopiaModule::SetLoadFromFileName(", "void UtopiaModule::ProcessLoadFromFile(")
LOAD_SOURCE = "src/game/UtopiaModule.cpp"

LOSE_AGENT = r"""
// From each --lose time on, IsLost answers true until NiD3DRender::LostSurfaceRestore (which asks it again) returns.
var base = Process.enumerateModules()[0].base, t0 = Date.now(), times = %(times)s, done = 0, inRestore = false;
function armed() { return done < times.length && Date.now() - t0 >= times[done]; }
Interceptor.attach(base.add(%(islost)d - 0x400000), {onLeave: function (r) { if (armed()) r.replace(1); }});
Interceptor.attach(base.add(%(restore)d - 0x400000), {
    onEnter: function () { this.armed = armed(); },
    onLeave: function (r) {
        if (!this.armed) return;
        done++;
        send("surfaces reported lost; LostSurfaceRestore returned " + (r.toInt32() & 0xff));
    }});
"""
LOSE_SYMBOLS = ("?IsLost@DDFramebuffer@@QAE_NXZ", "?LostSurfaceRestore@NiD3DRender@@QAE_NXZ")
LOSE_DEFINITIONS = (("src/netimmerse/renderer/DDFramebuffer.cpp", "bool DDFramebuffer::IsLost("),
                    ("src/netimmerse/renderer/NiDirect3D.cpp", "bool NiD3DRender::LostSurfaceRestore("))


def is_retail(exe):
    """Whether `exe` is retail's own image: a link map's addresses mean nothing in it."""
    import hashlib
    want = (ROOT / "orig" / "stbc.exe.sha1").read_text().split()[0].lower()
    return hashlib.sha1(Path(exe).read_bytes()).hexdigest() == want


def retail_address(source, definition):
    """The retail address of the function whose definition line in `source` starts with `definition`, from the
    FUNCTION annotation directly above it."""
    lines = (ROOT / source).read_text(errors="replace").splitlines()
    i = next(k for k, line in enumerate(lines) if line.startswith(definition))
    return int(re.match(r"// FUNCTION: STBC (0x[0-9a-fA-F]+)", lines[i - 1]).group(1), 16)


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("exe", nargs="?", default=str(ROOT / "build" / "link" / "game" / "stbc_source.exe"))
    ap.add_argument("--cwd")
    ap.add_argument("--seconds", type=float, default=20)
    ap.add_argument("--map", help="the link map exceptions are named against (default build/link/stbc.map; "
                                   "none for retail's own image)")
    ap.add_argument("--max", type=int, default=8)
    ap.add_argument("--esc", type=float, nargs="*", default=[],
                    help="seconds after start at which to press Escape (skips the intro movies to the main menu)")
    ap.add_argument("--shot", type=float, nargs="*", default=[],
                    help="seconds after start at which to save a screenshot of the process's own window")
    ap.add_argument("--shot-dir", default=str(ROOT / "build" / "link"),
                    help="where the screenshots go (shot_<seconds>.png)")
    ap.add_argument("--cover", nargs="?", const=str(ROOT / "build" / "link" / "coverage.json"),
                    help="count the calls of every function not yet matched under the rules (build/report.json) "
                         "and write them to this file (default build/link/coverage.json)")
    ap.add_argument("--load", help="a save game to load, relative to the game's folder (saves/NAME.BCS)")
    ap.add_argument("--load-at", type=float, default=20, help="seconds after start at which to ask for the load")
    ap.add_argument("--lose", type=float, nargs="*", default=[],
                    help="seconds after start from which DDFramebuffer::IsLost answers true, as after Alt-Tab, until "
                         "NiD3DRender::LostSurfaceRestore has run once: "
                         "the renderer's lost-surface restore runs (vertex buffers dropped, surfaces restored, every "
                         "texture uploaded again) while the surfaces are in fact intact")
    args = ap.parse_args(argv)
    import frida
    retail = is_retail(args.exe)
    if args.map is None and not retail:
        args.map = str(ROOT / "build" / "link" / "stbc.map")
    if retail and args.cover:
        ap.error("--cover counts the link map's functions: it means nothing in retail's image")
    starts, names = load_map(Path(args.map)) if args.map else ([], [])

    def sym(a):
        a = int(a, 16) if isinstance(a, str) else a
        i = bisect.bisect_right(starts, a) - 1
        return "%08x %s+0x%x" % (a, names[i], a - starts[i]) if i >= 0 and a - starts[i] < 0x10000 else "%08x" % a

    exe = Path(args.exe)
    cwd = args.cwd or str(exe.parent)
    pid = frida.spawn([str(exe)], cwd=cwd)
    session = frida.attach(pid)
    events = []

    def on_message(msg, data):
        if msg["type"] == "error":
            print("agent error:", msg.get("description"))
            return
        p = msg["payload"]
        if p["type"] == "ready":
            return
        if p["type"] == "ods":
            print("ods: " + p["text"].rstrip())
            return
        events.append(p)
        print("== %s at %s %s" % (p["type"], sym(p["address"]), p["memory"]))
        print("   " + " ".join("%s=%s" % kv for kv in p["regs"].items()))
        print("   code: " + p["code"].splitlines()[0] if p["code"] else "")
        for a in p["bt"]:
            print("   <- " + sym(a))
        sys.stdout.flush()

    script = session.create_script(AGENT % {"max": args.max})
    script.on("message", on_message)
    detached = []
    session.on("detached", lambda reason, crash: detached.append((reason, crash)))
    script.load()
    if args.load:
        import json
        if retail:
            set_load, process = (retail_address(LOAD_SOURCE, d) for d in LOAD_DEFINITIONS)
        else:
            by_symbol = {n.split(" (")[0]: a for a, n in zip(starts, names)}
            set_load, process = (by_symbol[n] for n in LOAD_SYMBOLS)
        lscript = session.create_script(LOAD_AGENT % {"set": set_load, "process": process, "save": json.dumps(args.load),
                                                      "at": int(args.load_at * 1000)})
        lscript.on("message", lambda m, d: print("load: " + str(m.get("payload", m.get("description")))))
        lscript.load()
    if args.lose:
        if retail:
            islost, restore = (retail_address(*d) for d in LOSE_DEFINITIONS)
        else:
            by_symbol = {n.split(" (")[0]: a for a, n in zip(starts, names)}
            islost, restore = (by_symbol[n] for n in LOSE_SYMBOLS)
        xscript = session.create_script(LOSE_AGENT % {"islost": islost, "restore": restore,
                                                      "times": sorted(int(t * 1000) for t in args.lose)})
        xscript.on("message", lambda m, d: print("lose: " + str(m.get("payload", m.get("description")))))
        xscript.load()
    targets, cover = [], []
    if args.cover:
        by_symbol = {n.split(" (")[0]: a for a, n in zip(starts, names)}
        targets = cover_targets(by_symbol)
        cover = [[0] * len(targets)]
        cscript = session.create_script(COVER_AGENT % {"addrs": [a for a, _ in targets], "cap": COVER_CAP})
        cscript.on("message", lambda m, d: cover.__setitem__(0, m["payload"]["counts"])
                   if m["type"] == "send" else print("cover agent:", m.get("description")))
        cscript.load()
        print("coverage: counting %d open functions" % len(targets))
    frida.resume(pid)
    t0 = time.time()
    Path(args.shot_dir).mkdir(parents=True, exist_ok=True)
    keys = sorted(args.esc)
    shots = sorted(args.shot)
    try:
        while time.time() - t0 < args.seconds and not detached:
            time.sleep(0.25)
            if shots and time.time() - t0 >= shots[0]:
                out = Path(args.shot_dir) / ("shot_%d.png" % shots.pop(0))
                print("screenshot %s: %s" % (out, "saved" if screenshot(pid, str(out)) else "no window"))
                sys.stdout.flush()
            if keys and time.time() - t0 >= keys[0]:
                keys.pop(0)
                press_escape(pid)
                script.post({"type": "key", "ofs": 1})  # DIK_ESCAPE
                print("escape at %.0f s" % (time.time() - t0))
    finally:
        if detached:
            print("process ended after %.1f s: %s" % (time.time() - t0, detached[0][0]))
        else:
            print("still running after %.0f s; killing" % (time.time() - t0))
            try:
                frida.kill(pid)  # the process this probe spawned, by its PID only
            except Exception:
                pass
        if args.cover:
            write_coverage(Path(args.cover), targets, cover[0], time.time() - t0)
    return 0


if __name__ == "__main__":
    sys.exit(main())
