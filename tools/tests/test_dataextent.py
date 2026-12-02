"""Tests of dataextent.py: the three overlap kinds and the decorated-name sizes.

    python -m unittest discover -s tools/tests
"""

import struct
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import dataextent  # noqa: E402
from dataextent import Datum  # noqa: E402


def names(found, kind):
    return [(a.name, b.name) for a, b in found[kind]]


class Overlaps(unittest.TestCase):
    def test_disjoint_and_adjacent_data_give_nothing(self):
        found = dataextent.overlaps([Datum(0x100, 4, "a", "u", "f:1"), Datum(0x104, 4, "b", "u", "f:2"),
                                     Datum(0x200, 1, "c", "v", "g:1")])
        self.assertEqual((found["inside"], found["same"], found["over"]), ([], [], []))

    def test_member_declared_as_a_global_is_inside(self):
        # an input manager of 0x40 bytes, and its cursor fields annotated as globals of their own
        found = dataextent.overlaps([Datum(0x9000, 0x40, "inputManager", "u", "f:1"),
                                     Datum(0x9010, 4, "cursorX", "v", "g:1"),
                                     Datum(0x9014, 4, "cursorY", "v", "g:2")])
        self.assertEqual(names(found, "inside"), [("inputManager", "cursorX"), ("inputManager", "cursorY")])
        self.assertEqual(found["over"], [])

    def test_two_data_at_one_address(self):
        found = dataextent.overlaps([Datum(0x500, 4, "a", "u", "f:1"), Datum(0x500, 4, "b", "v", "g:1")])
        self.assertEqual(names(found, "same"), [("a", "b")])
        self.assertEqual(found["inside"], [])

    def test_a_table_too_long_runs_over_the_next(self):
        # four-entry tables where retail keeps two-entry ones eight bytes apart
        found = dataextent.overlaps([Datum(0xA0, 16, "interp", "u", "f:1"), Datum(0xA8, 16, "copy", "u", "f:2")])
        self.assertEqual(names(found, "over"), [("interp", "copy")])

    def test_unmeasured_datum_is_listed_and_still_seen_at_its_address(self):
        found = dataextent.overlaps([Datum(0x10, None, "x", "u", "f:1"), Datum(0x10, 4, "y", "v", "g:1"),
                                     Datum(0x12, 2, "z", "v", "g:2")])
        self.assertEqual([d.name for d in found["unmeasured"]], ["x"])
        self.assertEqual(sorted(sorted(p) for p in names(found, "same")), [["x", "y"]])
        self.assertEqual(names(found, "inside"), [("y", "z")])


class DecoratedSize(unittest.TestCase):
    def test_globals_and_static_members(self):
        self.assertEqual(dataextent.decorated_size("?consoleCount@PyEmbed@@2HA", {}), 4)
        self.assertEqual(dataextent.decorated_size("?alwaysReload@PyEmbed@@2_NA", {}), 1)
        self.assertEqual(dataextent.decorated_size("?appDict@PyEmbed@@2PAU_object@@A", {}), 4)
        self.assertEqual(dataextent.decorated_size("?g@@3NA", {}), 8)

    def test_arrays_and_classes(self):
        # NiColorKey::interpFunctions: an array of pointers mangles as a pointer (PAP6A...)
        self.assertEqual(dataextent.decorated_size("?interpFunctions@NiColorKey@@2PAP6A?AVNiColorA@@MPAV1@0@ZA", {}), 4)
        self.assertEqual(dataextent.decorated_size("?table@@3PAY0BA@HA", {}), 4)
        self.assertEqual(dataextent.decorated_size("?point@@3VNiPoint3@@A", {"NiPoint3": 12}), 12)
        self.assertEqual(dataextent.decorated_size("?rec@@3ULinkRecord@NiStream@@A", {"NiStream::LinkRecord": 20}), 20)
        self.assertIsNone(dataextent.decorated_size("?list@@3V?$NiTList@H@@A", {}))

    def test_function_local_static(self):
        name = "_?largeTriangles@?BI@??Refresh@MetaSurfacePolygonizer@@QAEX_N@Z@4UDamageBitArray@@A"
        self.assertEqual(dataextent.decorated_size(name, {"DamageBitArray": 0x10}), 0x10)
        name = "_?volumeCapacity@?BA@??Refresh@MetaSurfacePolygonizer@@QAEX_N@Z@4IA"
        self.assertEqual(dataextent.decorated_size(name, {}), 4)

    def test_mangled_numbers(self):
        self.assertEqual(dataextent.mangled_number("0", 0), (1, 1))
        self.assertEqual(dataextent.mangled_number("9", 0), (10, 1))
        self.assertEqual(dataextent.mangled_number("BA@", 0), (16, 3))


class GateErrors(unittest.TestCase):
    def test_typed_overlap_fails_and_object_extent_only_warns(self):
        outer = Datum(0x9000, 0x40, "inputManager", "u", "f:1")
        bound = Datum(0x9100, 0x20, "bssNeighbour", "u", "f:2")
        bound.bound = True
        found = dataextent.overlaps([outer, Datum(0x9010, 4, "cursorX", "v", "g:1"),
                                     bound, Datum(0x9108, 4, "next", "v", "g:2"),
                                     Datum(0x9200, 4, "a", "w", "h:1"), Datum(0x9200, 4, "b", "w", "h:2")])
        errors, warnings = dataextent.gate_errors(found)
        self.assertEqual(len(errors), 2)        # cursorX inside inputManager; a and b at one address
        self.assertEqual(len(warnings), 1)      # next within an upper-bound extent
        self.assertTrue(any("cursorX" in e for e in errors))
        self.assertTrue(all("next" not in e for e in errors))


class TypeSize(unittest.TestCase):
    class Table:
        def __init__(self, records):
            self.records = records

        def get(self, index):
            return self.records.get(index)

    def test_primitives_pointers_arrays_and_forward_references(self):
        array = struct.pack("<HIIH", 0x1003, 0x74, 0x75, 24)                 # int[6]
        modifier = struct.pack("<HIH", 0x1001, 0x1000, 1)                    # const int[6]
        forward = struct.pack("<HHHIIIH", 0x1005, 0, 0x80, 0, 0, 0, 0) + b"\x08NiPoint3"
        table = self.Table({0x1000: array, 0x1001: modifier, 0x1002: forward})
        self.assertEqual(dataextent.type_size(table, 0x74, {}), 4)
        self.assertEqual(dataextent.type_size(table, 0x30, {}), 1)
        self.assertEqual(dataextent.type_size(table, 0x474, {}), 4)       # near32 pointer to int
        self.assertEqual(dataextent.type_size(table, 0x1001, {}), 24)
        self.assertEqual(dataextent.type_size(table, 0x1002, {"NiPoint3": 12}), 12)


if __name__ == "__main__":
    unittest.main()
