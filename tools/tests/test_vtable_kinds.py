"""Tests of R13's reading of vtable symbols (rules.vtable_class, vtable_findings).

    python -m unittest discover -s tools/tests
"""

import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import rules  # noqa: E402


class VtableClass(unittest.TestCase):
    def test_plain(self):
        self.assertEqual(rules.vtable_class("??_7TGObject@@6B@"), ("TGObject", "plain", "TGObject"))

    def test_nested(self):
        self.assertEqual(rules.vtable_class("??_7LinkRecord@NiStream@@6B@"),
                         ("LinkRecord@NiStream", "nested", "NiStream::LinkRecord"))

    def test_template(self):
        enc, kind, name = rules.vtable_class("??_7?$NiTArray@PAVNiPlane@@@@6B@")
        self.assertEqual((enc, kind, name), ("?$NiTArray@PAVNiPlane@@", "template", None))
        self.assertEqual(rules.vtable_class("??_7?$NiTMap@HH@@6B@")[0], "?$NiTMap@HH")

    def test_a_base_qualified_vtable_pairs_by_address(self):
        self.assertEqual(rules.vtable_class("??_7Torpedo@@6BPhysicsObjectClass@@@"),
                         ("Torpedo", "secondary", "Torpedo"))

    def test_other_symbols_are_not_vtables(self):
        self.assertIsNone(rules.vtable_class("??_GTGObject@@UAEPAXI@Z"))


class Findings(unittest.TestCase):
    class Entry:
        def __init__(self, addr, name, decorated=None):
            self.addr, self.name, self.decorated = addr, name, decorated

    def setUp(self):
        self.saved = (dict(rules._vtable_cache), rules._vtable_objdir, rules._vtable_placed,
                      dict(rules._entry_symbols))
        rules._vtable_cache.clear()
        rules._vtable_objdir, rules._vtable_placed = Path("no-such-objdir"), None
        rules._vtable_cache[(str(Path("no-such-objdir")), id(None))] = {
            "NiStream::LinkRecord": ("vtable has 2 slots, retail 1 (x, y)", "LinkRecord@NiStream"),
            "?$NiTMap@HH": ("vtable has 6 slots, retail 5 (x, y)", "?$NiTMap@HH"),
        }

    def tearDown(self):
        rules._vtable_cache.clear()
        rules._vtable_cache.update(self.saved[0])
        rules._vtable_objdir, rules._vtable_placed = self.saved[1], self.saved[2]
        rules._entry_symbols.clear()
        rules._entry_symbols.update(self.saved[3])

    def test_a_nested_class_goes_by_its_name(self):
        self.assertTrue(rules.vtable_findings(self.Entry(1, "NiStream::LinkRecord::Process")))
        self.assertFalse(rules.vtable_findings(self.Entry(2, "NiStream::Load")))

    def test_a_template_instance_goes_by_its_decorated_name(self):
        rules._entry_symbols[3] = "?SetAt@?$NiTMap@HH@@QAEXHH@Z"
        rules._entry_symbols[4] = "?SetAt@?$NiTMap@HPAVTGHandler@@@@QAEXHPAVTGHandler@@@Z"
        self.assertTrue(rules.vtable_findings(self.Entry(3, "NiTMap::SetAt")))
        self.assertFalse(rules.vtable_findings(self.Entry(4, "NiTMap::SetAt")))   # another instance


if __name__ == "__main__":
    unittest.main()
