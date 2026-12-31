"""Mutation tests of the verifier: a matched function, broken on purpose, must stop being MATCH.

Each test takes the built object of a small unit whose functions all match (game/TGGameSpyEvent; TGStreamLength and AILog
for config/symbols.txt claims), changes one thing, and runs decomp.py's own comparison (run_compare) over the whole tree's
objects with the mutated one in its unit's place. A mutation the comparison still calls MATCH is a hole in the
verifier. The gate's image hash can't see such a hole: it splices only bytes the comparison already found equal to
retail's, so it checks the splice, not the comparison.

Needs a built tree (build/obj from `python tools/decomp.py build`); skipped otherwise.

    python -m unittest tools.tests.test_verifier_mutations
"""

import shutil
import struct
import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import decomp  # noqa: E402

UNIT = "game/TGGameSpyEvent"
CTOR = 0x6C1760         # TGGameSpyEvent::TGGameSpyEvent: a vtable store (DIR32) and calls
DTOR = 0x6C1790         # TGGameSpyEvent::~TGGameSpyEvent: calls (REL32) to other annotated functions
# config/symbols.txt claims read by matched functions: a function (the CRT's _ftol) and a .bss datum (a local
# static's guard byte)
CLAIMS = [("game/TGStreamLength", 0x6D3A90, "__ftol"),
          ("game/AILog", 0x475A80, "??_B?1???id@?$ctype@G@std@@$D@@9@51")]
REL32, DIR32 = 0x14, 0x06


def section_header(data, number):
    """(header offset, raw data offset, relocations offset, relocation count) of a 1-based section."""
    opthdr = struct.unpack_from("<H", data, 16)[0]
    off = 20 + opthdr + 40 * (number - 1)
    _, rawptr, relptr, _, nrel = struct.unpack_from("<IIIIH", data, off + 16)
    return off, rawptr, relptr, nrel


class DataPointers(unittest.TestCase):
    """verify_data on a datum whose bytes equal retail's: the pointers in it decide."""

    class Sym:
        defined, section = True, 1

    class Sec:
        is_bss = False

    class Obj:
        def section(self, n):
            return DataPointers.Sec()

        def extent(self, sym):
            return 0, 8

    class Unit:
        name, errors = "game/Fake", {}

    class Img:
        def read(self, addr, n):
            return b"\x10\x20\x30\x00\x00\x00\x00\x00"[:n]

    class Entry:
        addr, name = 0x900000, "table"

    def verify(self, problems):
        u = self.Unit()
        u.obj, u.symbols = self.Obj(), {0x900000: self.Sym()}

        class Res:
            img = self.Img()

            def relocate(res, unit, sec, start, end, addr):
                return bytearray(self.Img().read(addr, 8)), list(problems)
        return decomp.verify_data(Res(), u, self.Entry())

    def test_resolved_datum_holds(self):
        self.assertIsNone(self.verify([]))

    def test_unrecorded_referent_does_not_hold(self):
        """The site of an unknown referent carries retail's own value, so the bytes are equal whatever the datum
        points at: it must not verify."""
        problem = self.verify(["table+0x0: unknown referent _Mystery (retail 0x8A0000)"])
        self.assertIsNotNone(problem, "a datum with an unverified pointer verifies: a verifier hole")
        self.assertIn("unknown referent", problem)

    def test_wrong_referent_is_named_first(self):
        problem = self.verify(["table+0x0: unknown referent _Mystery (retail 0x8A0000)",
                               "table+0x4: referent _Known resolves to 0x1, retail has 0x2"])
        self.assertIn("_Known", problem)


class Mutations(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.all_units = decomp.source_files()
        units = decomp.units_to_compile(cls.all_units)
        cls.objs = {u: decomp.BUILD / "obj" / (u + ".obj") for u in units}
        missing = [u for u in [UNIT] + [c[0] for c in CLAIMS] if not cls.objs[u].exists()]
        if missing:
            # never a skip: a suite that skips its mutations reports the verifier as guarded when nothing ran
            raise AssertionError("the verifier's mutation tests need a built tree (python tools/decomp.py build); "
                                 "no object for " + ", ".join(missing))
        cls.tmp = Path(tempfile.mkdtemp(prefix="mutate"))
        cls.coff = decomp.load_coff(cls.objs[UNIT])

    @classmethod
    def tearDownClass(cls):
        shutil.rmtree(cls.tmp, ignore_errors=True)

    # helpers ------------------------------------------------------------------------------------------------
    def statuses(self, unit, obj=None, **patch):
        """{address: status} of unit's functions, compared with obj (a path) in the unit's place."""
        objs = dict(self.objs)
        if obj is not None:
            objs[unit] = obj
        saved = {}
        for name, value in patch.items():
            saved[name] = getattr(decomp, name)
            setattr(decomp, name, value)
        try:
            _, _, _, rows, _ = decomp.run_compare(objs, self.all_units, only={unit}, cache=False)
        finally:
            for name, value in saved.items():
                setattr(decomp, name, value)
        return {int(r["addr"], 16): r["status"] for r in rows}

    def function(self, addr):
        """(symbol, section, start, end, relocations) of the unit's function at retail address addr."""
        _, units, _, _, _ = decomp.run_compare(self.objs, self.all_units, only={UNIT}, cache=True)
        sym = units[UNIT].symbols[addr]
        sec = self.coff.section(sym.section)
        start, end = self.coff.function_extent(sym)
        return sym, sec, start, end, [r for r in sec.relocs if start <= r[0] < end]

    def mutated(self, name, edit):
        """A copy of the unit's object with edit(bytearray) applied, written to the scratch folder."""
        data = bytearray(self.objs[UNIT].read_bytes())
        edit(data)
        path = self.tmp / (name + ".obj")
        path.write_bytes(bytes(data))
        return path

    def assertNotMatch(self, statuses, addr):
        self.assertIn(addr, statuses)
        self.assertNotEqual(statuses[addr], "MATCH", "the mutation still compares as MATCH: a verifier hole")

    # the control --------------------------------------------------------------------------------------------
    def test_control_unmutated_matches(self):
        got = self.statuses(UNIT)
        self.assertEqual(got[CTOR], "MATCH")
        self.assertEqual(got[DTOR], "MATCH")

    # mutations ----------------------------------------------------------------------------------------------
    def test_code_byte(self):
        """One instruction byte outside every relocation field changed."""
        sym, sec, start, end, relocs = self.function(DTOR)
        fields = {r[0] + k for r in relocs for k in range(4)}
        at = next(i for i in range(start, end) if i not in fields and sec.data[i] not in (0x90, 0xCC))
        _, rawptr, _, _ = section_header(self.objs[UNIT].read_bytes(), sym.section)

        def edit(d):
            d[rawptr + at] ^= 0x01
        self.assertNotMatch(self.statuses(UNIT, self.mutated("code_byte", edit)), DTOR)

    def test_call_redirected(self):
        """A call's relocation pointed at another external function of the object."""
        sym, sec, start, end, relocs = self.function(DTOR)
        call = next(r for r in relocs if r[2] == REL32 and self.coff.symbols[r[1]].section == 0)
        other = next(s.index for s in self.coff.symbols.values()
                     if s.section == 0 and s.name.startswith("?") and s.index != call[1] and s.is_function)
        _, _, relptr, nrel = section_header(self.objs[UNIT].read_bytes(), sym.section)
        k = sec.relocs.index(call)

        def edit(d):
            struct.pack_into("<I", d, relptr + 10 * k + 4, other)
        self.assertNotMatch(self.statuses(UNIT, self.mutated("call_redirected", edit)), DTOR)

    def test_data_reference_redirected(self):
        """A DIR32 reference (the vtable store) pointed at another defined datum of the object."""
        sym, sec, start, end, relocs = self.function(CTOR)
        ref = next(r for r in relocs if r[2] == DIR32)
        other = next(s.index for s in self.coff.symbols.values()
                     if s.index != ref[1] and s.section > 0 and not self.coff.section(s.section).is_code
                     and s.storage in (2, 3) and s.name != self.coff.section(s.section).name)
        _, _, relptr, _ = section_header(self.objs[UNIT].read_bytes(), sym.section)
        k = sec.relocs.index(ref)

        def edit(d):
            struct.pack_into("<I", d, relptr + 10 * k + 4, other)
        self.assertNotMatch(self.statuses(UNIT, self.mutated("data_redirected", edit)), CTOR)

    def test_relocation_addend(self):
        """The addend stored in a DIR32 field changed by 4 (the next member of the same datum)."""
        sym, sec, start, end, relocs = self.function(CTOR)
        ref = next(r for r in relocs if r[2] == DIR32)
        _, rawptr, _, _ = section_header(self.objs[UNIT].read_bytes(), sym.section)

        def edit(d):
            value = struct.unpack_from("<I", d, rawptr + ref[0])[0]
            struct.pack_into("<I", d, rawptr + ref[0], (value + 4) & 0xFFFFFFFF)
        self.assertNotMatch(self.statuses(UNIT, self.mutated("addend", edit)), CTOR)

    def test_hard_coded_address(self):
        """A DIR32 relocation dropped and retail's address written in its field, as an address typed into the source
        as a number compiles: the bytes are retail's, and only the missing base relocation shows it."""
        sym, sec, start, end, relocs = self.function(CTOR)
        ref = next(r for r in relocs if r[2] == DIR32)
        value = decomp.pe.Image(decomp.target_image()).dword(CTOR + ref[0] - start)
        _, rawptr, relptr, _ = section_header(self.objs[UNIT].read_bytes(), sym.section)
        k = sec.relocs.index(ref)

        def edit(d):
            struct.pack_into("<I", d, rawptr + ref[0], value)
            # the relocation becomes an absolute one (type 0), which the linker ignores
            struct.pack_into("<H", d, relptr + 10 * k + 8, 0)
        real = decomp.Resolver._relocate_site

        def site(res, u, off, symidx, typ, *rest):
            return None if typ == 0 else real(res, u, off, symidx, typ, *rest)
        decomp.Resolver._relocate_site = site     # as the linker: a type 0 relocation does nothing
        try:
            got = self.statuses(UNIT, self.mutated("hard_coded", edit))
        finally:
            decomp.Resolver._relocate_site = real
        self.assertEqual(got.get(CTOR), "WRONG-REFERENT")

    def test_constant_redirected(self):
        """A read of a unit-local float constant (`__real@...`, placed at retail's address and verified by content)
        pointed at another constant of the object with a different value."""
        unit, addr = "game/ImageUtils", 0x459160
        coff = decomp.load_coff(self.objs[unit])
        _, units, _, _, _ = decomp.run_compare(self.objs, self.all_units, only={unit}, cache=True)
        sym = units[unit].symbols[addr]
        sec = coff.section(sym.section)
        start, end = coff.function_extent(sym)
        ref = next(r for r in sec.relocs if start <= r[0] < end and coff.symbols[r[1]].name.startswith("__real@"))
        name = coff.symbols[ref[1]].name
        other = next(s.index for s in coff.symbols.values()
                     if s.name.startswith("__real@4@") and s.section > 0 and s.name != name)
        data = bytearray(self.objs[unit].read_bytes())
        _, _, relptr, _ = section_header(bytes(data), sym.section)
        struct.pack_into("<I", data, relptr + 10 * sec.relocs.index(ref) + 4, other)
        path = self.tmp / "constant.obj"
        path.write_bytes(bytes(data))
        self.assertEqual(self.statuses(unit)[addr], "MATCH")
        self.assertNotMatch(self.statuses(unit, path), addr)

    def test_referent_depth_limit_is_not_a_pass(self):
        """A referent whose own referents nest deeper than the verifier follows is a problem, never silently equal:
        with the limit below zero, every function that reads a content-verified referent must stop being MATCH."""
        before = self.statuses(UNIT)
        after = self.statuses(UNIT, MAX_REFERENT_DEPTH=-1)
        lost = [a for a in before if before[a] == "MATCH" and after[a] != "MATCH"]
        self.assertTrue(lost, "no function lost its match: the depth limit passes what it didn't verify")

    def test_retail_padding(self):
        """Retail's fill after a function's last instruction made non-fill. Under /O2 a function's extent in the object
        runs to the next 16-byte boundary, so its fill is compared byte for byte (padding_ok covers what lies past the
        extent)."""
        _, units, _, _, _ = decomp.run_compare(self.objs, self.all_units, only={UNIT}, cache=True)
        target = None
        for e in units[UNIT].entries:
            sym = units[UNIT].symbols.get(e.addr)
            if e.kind == "FUNCTION" and sym is not None:
                start, end = self.coff.function_extent(sym)
                body = self.coff.section(sym.section).data[start:end]
                if body and body[-1] in (0x90, 0xCC):
                    target, fill = e.addr, (e.addr + end - start - 1, e.addr + end - start)
                    break
        self.assertIsNotNone(target, "no function of the unit ends in fill")
        img_class = decomp.pe.Image
        real_read = img_class.read

        def read(img, addr, n):
            data = real_read(img, addr, n)
            if data is None:    # past the file's data: an uninitialised datum's address
                return None
            data = bytearray(data)
            for i in range(n):
                if fill[0] <= addr + i < fill[1]:
                    data[i] = 0x55          # push ebp: code, not fill
            return bytes(data)
        img_class.read = read
        try:
            got = self.statuses(UNIT)
        finally:
            img_class.read = real_read
        self.assertNotMatch(got, target)

    def test_data_zero_tail(self):
        """Retail made to hold a non-zero byte where an annotated datum of ours ends in zeros (TGObject's indent
        string and its terminator). The datum is compared over its whole extent: a zero tail of ours is not padding."""
        unit, addr = "game/TGObject", 0x95B090
        if not self.objs[unit].exists():
            self.skipTest("needs game/TGObject built")
        _, units, res, _, _ = decomp.run_compare(self.objs, self.all_units, only={unit}, cache=False)
        self.assertFalse([e for e in res.data_errors if "0x%X" % addr in e], "the control datum doesn't verify")
        u = units[unit]
        sym = u.symbols[addr]
        start, end = u.obj.extent(sym)
        self.assertEqual(u.obj.section(sym.section).data[end - 1], 0, "the datum no longer ends in a zero byte")
        last = addr + end - start - 1
        img_class = decomp.pe.Image
        real_read = img_class.read

        def read(img, at, n):
            data = real_read(img, at, n)
            if data is None or not at <= last < at + n:
                return data
            data = bytearray(data)
            data[last - at] = 0x20
            return bytes(data)
        img_class.read = read
        try:
            _, _, res, _, _ = decomp.run_compare(self.objs, self.all_units, only={unit}, cache=False)
        finally:
            img_class.read = real_read
        self.assertTrue([e for e in res.data_errors if "0x%X" % addr in e],
                        "a datum whose zero tail differs from retail still verifies: a verifier hole")

    def test_uninitialised_datum_with_a_value_in_retail(self):
        """Retail made to hold a value where a datum of ours is uninitialised: TGObject's annotated .bss data. Ours
        starts as zeros, so the datum doesn't hold; before this was compared, TGProfilingInfo::ticksPerSecond stood
        as 0 where retail has 1.0."""
        unit = "game/TGObject"
        if not self.objs[unit].exists():
            self.skipTest("needs game/TGObject built")
        _, units, res, _, _ = decomp.run_compare(self.objs, self.all_units, only={unit}, cache=False)
        u = units[unit]
        addr = next((e.addr for e in u.entries if e.kind == "DATA" and e.addr in u.symbols
                     and u.symbols[e.addr].defined and u.obj.section(u.symbols[e.addr].section).is_bss), None)
        self.assertIsNotNone(addr, "the control unit has no annotated uninitialised datum any more")
        self.assertFalse([e for e in res.data_errors if "0x%X" % addr in e], "the control datum doesn't verify")
        img_class = decomp.pe.Image
        real_read = img_class.read

        def read(img, at, n):
            data = real_read(img, at, n)
            if not at <= addr < at + n:
                return data
            data = bytearray(data if data is not None else bytes(n))
            data[addr - at] = 0x3F
            return bytes(data)
        img_class.read = read
        try:
            _, _, res, _, _ = decomp.run_compare(self.objs, self.all_units, only={unit}, cache=False)
        finally:
            img_class.read = real_read
        self.assertTrue([e for e in res.data_errors if "0x%X" % addr in e],
                        "an uninitialised datum still verifies where retail holds a value: a verifier hole")

    def test_false_symbol_claim(self):
        """A config/symbols.txt identity claim moved: the matched function that reads it must stop matching."""
        claims = decomp.extra_symbols()
        for unit, addr, name in CLAIMS:
            with self.subTest(claim=name):
                self.assertEqual(self.statuses(unit)[addr], "MATCH")
                for delta in (4, 0x100):
                    wrong = dict(claims)
                    wrong[name] = claims[name] + delta
                    self.assertNotMatch(self.statuses(unit, extra_symbols=lambda w=wrong: w), addr)


if __name__ == "__main__":
    unittest.main()
