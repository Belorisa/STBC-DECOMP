"""Tests of behave.py: the signature reading, the stack estimate, the float tolerance, and on the real tree that an
exact function comes out equivalent and a mutated copy of it comes out different.

    python -m unittest tools.tests.test_behave        (the tree tests need build/report.json and build/obj)
"""

import struct
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import behave  # noqa: E402


class Signatures(unittest.TestCase):
    def test_thiscall_float_return(self):
        s = behave.signature_of("?Length@NiPoint3@@QBEMXZ")
        self.assertEqual((s.conv, s.ret, s.argbytes), ("__thiscall", "float", 0))

    def test_cdecl_pointer_return_and_argument_bytes(self):
        s = behave.signature_of("??2@YAPAXI@Z")
        self.assertEqual((s.conv, s.ret, s.argbytes), ("__cdecl", "int32", 4))

    def test_stdcall_bool_and_double(self):
        s = behave.signature_of("?f@@YG_NPAUx@@N@Z")
        self.assertEqual((s.conv, s.ret, s.argbytes), ("__stdcall", "bool8", 12))

    def test_class_by_value_argument_is_unknown(self):
        self.assertIsNone(behave.param_bytes(["class NiPoint3", "int"]))
        self.assertIsNone(behave.param_bytes(["int", "..."]))
        self.assertEqual(behave.param_bytes(["void"]), 0)

    def test_constructor_and_return_star_this_answer_this(self):
        for name in ("??0TGString@@QAE@PBD@Z", "??4TGString@@QAEAAV0@ABV0@@Z",
                     "?assign@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEAAV12@PBDI@Z"):
            self.assertTrue(behave.returns_this(name, behave.signature_of(name)), name)
        for name in ("?Length@NiPoint3@@QBEMXZ", "??1TGString@@QAE@XZ", None):
            self.assertFalse(behave.returns_this(name, behave.signature_of(name)), name)

    def test_float_copied_through_integer_moves(self):
        self.assertTrue(behave.copied_float_close("C42D2296", "C42D2297"))
        self.assertFalse(behave.copied_float_close("C42D2296", "C42D2396"))    # 256 ULPs
        self.assertFalse(behave.copied_float_close("10082490", "10082491"))    # a pointer
        self.assertFalse(behave.copied_float_close("00000007", "00000008"))    # a counter
        self.assertFalse(behave.copied_float_close("C42D22??", "C42D2297"))

    def test_c_stdcall_decoration(self):
        s = behave.signature_of("_GetTickCount@0")
        self.assertEqual((s.conv, s.argbytes), ("__stdcall", 0))

    def test_c_definition_return_kind(self):
        text = "// FUNCTION: STBC 0x748EE0\nPyObject *\nPyList_GetItem(op, i)\n{\n}"
        self.assertEqual(behave.c_return_kind(text, "PyList_GetItem"), "int32")
        text = "// FUNCTION: STBC 0x748EE0\nstatic void\nlist_dealloc(op)\n{\n}"
        self.assertEqual(behave.c_return_kind(text, "list_dealloc"), "void")


class Estimate(unittest.TestCase):
    def listing(self, hexcode, base=0x1000):
        code = bytes.fromhex(hexcode)
        seen = {i.address: i for i in behave.cs().disasm(code, base)}
        return behave.Listing(seen), seen

    def test_pushes_before_a_virtual_call(self):
        # push esi; mov esi, ecx; push 1; push 2; mov eax, [esi]; call [eax+8]; pop esi; ret
        lst, seen = self.listing("56" "8bf1" "6a01" "6a02" "8b06" "ff5008" "5e" "c3")
        call = next(i for i in seen.values() if i.mnemonic == "call")
        self.assertEqual(lst.estimate(call.address + call.size), 8)   # the saved esi is not an argument

    def test_a_previous_call_ends_the_scan(self):
        # push 5; call 0x2000; push eax; mov ecx, edi; call [edx]
        lst, seen = self.listing("6a05" "e8" + struct.pack("<i", 0x2000 - 0x1007).hex() + "50" "8bcf" "ff12")
        last = max(seen.values(), key=lambda i: i.address)
        self.assertEqual(lst.estimate(last.address + last.size), 4)

    def test_float_used_after_the_call(self):
        # call [eax]; fstp dword ptr [esi]
        lst, seen = self.listing("ff10" "d91e")
        self.assertTrue(lst.float_after(0x1002))
        # call [eax]; fld dword ptr [esi]
        lst, seen = self.listing("ff10" "d906")
        self.assertFalse(lst.float_after(0x1002))


class FollowUps(unittest.TestCase):
    def listing(self, hexcode, base=0x1000):
        code = bytes.fromhex(hexcode)
        seen = {i.address: i for i in behave.cs().disasm(code, base)}
        return behave.Listing(seen)

    def test_switch_chain_offsets(self):
        # sub eax, 0x812E; je +0; sub eax, 0x17; jne +0: the second compare's input is eax + 0x812E
        lst = self.listing("2d2e810000" "7400" "83e817" "7500")
        sites = behave.compare_sites(lst)
        self.assertEqual(sorted(s.offset for s in sites.values()), [0, 0x812E])

    def test_call_ends_a_chain(self):
        # sub eax, 5; je +0; call 0x2000; cmp eax, 3; jne +0: the call's result is not the chain's
        call = "e8" + struct.pack("<i", 0x2000 - 0x100D).hex()
        lst = self.listing("83e805" "7400" + call + "83f803" "7500")
        self.assertEqual([s.offset for _, s in sorted(behave.compare_sites(lst).items())], [0, 0])

    def test_fp_compare_needs_its_status_read(self):
        # fcomp dword ptr [esi]; fnstsw ax; test ah, 0x41; jne +0
        lst = self.listing("d81e" "dfe0" "f6c441" "7500")
        self.assertEqual([s.kind for s in behave.compare_sites(lst).values()], ["fp"])

    def test_flip_values(self):
        origin = ("mem", 0x10000000, 4)
        self.assertEqual(behave.flip_values(("int", 3, origin, 7, None, 4), 1, 0, 0),
                         [(origin, 7), (origin, 8), (origin, 6)])
        self.assertEqual(behave.flip_values(("zero", 5, origin, 5, origin, 4), 1, 0, 0), [(origin, 0)])
        self.assertEqual(behave.flip_values(("test", 0x10, origin, 0x10, None, 4), 1, 0, 0), [(origin, 0)])
        got = behave.flip_values(("fp", 0.25, ("mem", 0x10000000, 4), 1.0, 4), 1, 0, 0)
        self.assertEqual(got[0][1], 1.0)
        self.assertTrue(got[1][1] > 1.0 > got[2][1])

    def test_loop_bound_takes_the_unchanging_input(self):
        count = ("mem", 0x10000010, 4)
        obs = [("int", i, None, 1000, count, 4) for i in range(4)]
        self.assertEqual(behave.loop_bound(obs), (count, [2, 1]))

    def test_weak_is_printed_and_counted_apart(self):
        r = {"addr": "0x1000", "verdict": "equivalent", "weak": True, "reach": 0.14, "tally": {"same": 3}}
        self.assertIn("equivalent (weak, 14%)", behave.describe(r, {}))
        self.assertIn("weak", behave.summarize([r], {}).splitlines()[0])


class Tolerance(unittest.TestCase):
    def test_close(self):
        self.assertTrue(behave.close(1.0, 1.0 + 1e-6, 4))
        self.assertFalse(behave.close(1.0, 1.01, 4))
        self.assertTrue(behave.close(float("nan"), float("nan"), 8))
        self.assertFalse(behave.close(1.0, 1.0 + 1e-6, 8))

    def test_mix_is_stable(self):
        self.assertEqual(behave.mix(1, 2, 3), behave.mix(1, 2, 3))
        self.assertNotEqual(behave.mix(1, 2, 3), behave.mix(1, 3, 2))


def tree_available():
    root = Path(__file__).resolve().parents[2]
    return (root / "build" / "report.json").exists() and (root / "build" / "obj").exists()


@unittest.skipUnless(tree_available(), "needs build/report.json and build/obj (run decomp.py build)")
class Tree(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.prog = behave.Program()
        cls.checker = behave.Checker(cls.prog, trials=12)

    def test_exact_functions_are_equivalent(self):
        pool = sorted(a for a, r in self.prog.rows.items() if r["status"] == "MATCH" and a in self.prog.entries)
        import random
        sample = random.Random(7).sample(pool, 40)
        bad = []
        for a in sample:
            r = self.checker.check(a)
            if r["verdict"] == "differs":
                bad.append((hex(a), r["first"]["detail"]))
        self.assertEqual(bad, [])

    def test_misaligned_referents_have_retail_addresses(self):
        # SetClass::Render reads its function-local static and its guard at sites misaligned against retail's: the
        # DATA annotation and the guard's instruction shape place them, no poison address is left
        a = 0x4107D0
        if self.prog.rows.get(a, {}).get("status") == "MATCH":
            self.skipTest("0x%X is exact: every site agrees" % a)
        (scratch, at_addr, poison), _ = self.prog.ours(a)
        self.assertFalse([n for n in poison.values() if "wholeScreen" in n or "$S" in n], poison)

    def test_self_call_through_memory_is_one_callee(self):
        # TGActionManager::RestartLoadedActions calls itself through a pointer it stored: retail's address on one
        # side, the scratch copy on the other, the same callee
        a = 0x6FF540
        if self.prog.rows.get(a, {}).get("status") != "MATCH":
            self.skipTest("0x%X is no longer exact" % a)
        self.assertNotEqual(behave.Checker(self.prog, trials=24).check(a)["verdict"], "differs")

    def test_mutants_differ(self):
        # BridgeWindow::Cast and _get_lc_lconv: every branch flip and constant change is observable
        for a in (0x4FB720, 0x869B32):
            if self.prog.rows.get(a, {}).get("status") != "MATCH":
                self.skipTest("0x%X is no longer exact" % a)
            (scratch, at_addr, poison), _ = self.prog.ours(a)
            muts = behave.mutations(scratch, at_addr, self.prog.fields[a])
            self.assertTrue(muts)
            for desc, (sc, aa) in muts:
                if "push -1" in desc:
                    continue      # the EH prologue's state lives on the stack, which isn't compared
                r = self.checker.check(a, (sc, aa, poison))
                self.assertEqual(r["verdict"], "differs", "0x%X %s" % (a, desc))


if __name__ == "__main__":
    unittest.main()
