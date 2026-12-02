"""Tests of c2il.py's verdicts on IL captures: line markers left out, symbol-only differences, code differences.

    python -m unittest discover -s tools/tests
"""

import os
import re
import shutil
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import c2il  # noqa: E402


class Verdict(unittest.TestCase):
    def test_line_markers_are_left_out(self):
        self.assertEqual(c2il.strip_lines(b"\x01\x4f\x01\x80\x10\x00\x02"), b"\x01\x02")

    def test_short_line_markers_are_left_out(self):
        # a line below 128 is written in one byte: 4F 01 05
        self.assertEqual(c2il.strip_lines(b"\x01\x4f\x01\x05\x02\x4f\x01\x7f\x03"), b"\x01\x02\x03")

    def test_identical_when_a_line_crosses_128(self):
        a = {"ex": b"\x01\x4f\x01\x7f\x02", "gl": b"g", "sy": b"s", "in": b"i"}
        b = {"ex": b"\x01\x4f\x01\x80\x80\x00\x02", "gl": b"g", "sy": b"s", "in": b"i"}
        self.assertEqual(c2il.verdict(a, b)[0], "identical")

    def test_identical_when_only_lines_move(self):
        a = {"ex": b"\x01\x4f\x01\x80\x10\x00\x02", "gl": b"g", "sy": b"s", "in": b"i"}
        b = {"ex": b"\x01\x4f\x01\x80\x22\x00\x02", "gl": b"g", "sy": b"s", "in": b"i"}
        self.assertEqual(c2il.verdict(a, b)[0], "identical")

    def test_same_code_when_symbols_differ(self):
        a = {"ex": b"\x01", "gl": b"g", "sy": b"_x", "in": b"i"}
        b = {"ex": b"\x01", "gl": b"g", "sy": b"_y", "in": b"i"}
        v, detail = c2il.verdict(a, b)
        self.assertEqual(v, "same code")
        self.assertIn("sy", detail)

    def test_different_names_the_first_byte(self):
        a = {"ex": b"\x01\x02\x03"}
        b = {"ex": b"\x01\x05\x03\x04"}
        v, detail = c2il.verdict(a, b)
        self.assertEqual(v, "different")
        self.assertIn("byte 1", detail)

    def test_batch_copies_every_suffix(self):
        for s in ("ex", "gl", "sy", "in", "db"):
            self.assertIn(s, c2il.BATCH)
        self.assertIn("MSC_CMD_FLAGS", c2il.BATCH)

    def test_digest_verdicts_agree(self):
        a = {"ex": b"\x01\x4f\x01\x80\x10\x00", "gl": b"g", "sy": b"_x", "in": b"i"}
        b = {"ex": b"\x01", "gl": b"g", "sy": b"_y", "in": b"i"}
        self.assertEqual(c2il.verdict_of(c2il.digest(a), c2il.digest(b)), c2il.verdict(a, b))


def coff_object(symbols, sections, stamp=0):
    """A minimal i386 COFF object: symbols [(name, value, section, type, storage)], sections [(name, data,
    [(offset, symbol index, type)])]; every name is 8 characters at most (no string table entries)."""
    import struct
    head = 20 + 40 * len(sections)
    raw, sec_headers, offset = b"", b"", head
    for name, data, relocs in sections:
        rel = b"".join(struct.pack("<IIH", *r) for r in relocs)
        sec_headers += struct.pack("<8sIIIIIIHHI", name.encode(), 0, 0, len(data), offset, offset + len(data), 0,
                                   len(relocs), 0, 0x60000020)
        raw += data + rel
        offset += len(data) + len(rel)
    syms = b"".join(struct.pack("<8sIhHBB", n.encode(), v, sec, t, st, 0) for n, v, sec, t, st in symbols)
    header = struct.pack("<HHIIIHH", 0x14C, len(sections), stamp, offset, len(symbols), 0, 0)
    return header + sec_headers + raw + syms + struct.pack("<I", 4)


class ObjectVerdict(unittest.TestCase):
    TEXT = b"\xe8\x00\x00\x00\x00\xc3"

    def obj(self, callee="_g", target=1, text=None, stamp=0):
        return coff_object([("_f", 0, 1, 0x20, 2), (callee, 0, 0, 0x20, 2), ("_h", 0, 0, 0x20, 2)],
                           [(".text", text or self.TEXT, [(1, target, 0x14)])], stamp)

    def test_timestamp_alone_is_the_same_object(self):
        self.assertTrue(c2il.object_verdict(self.obj(stamp=1), self.obj(stamp=2))[0])

    def test_a_renamed_symbol_is_the_same_object(self):
        same, detail = c2il.object_verdict(self.obj(callee="_g"), self.obj(callee="_renamed"))
        self.assertTrue(same)
        self.assertIn("1 renamed symbol", detail)

    def test_another_existing_target_is_different(self):
        # the call goes to _h, a name both sides have: another program, not a rename
        self.assertFalse(c2il.object_verdict(self.obj(target=1), self.obj(target=2))[0])

    def test_a_name_both_sides_have_is_not_a_rename(self):
        self.assertFalse(c2il.object_verdict(self.obj(callee="_g"), self.obj(callee="_h"))[0])

    def test_renumbered_local_labels_are_the_same_object(self):
        # $L labels are numbered by a counter of the unit: one more label earlier moves every number, onto names
        # the other side has too
        a = coff_object([("$L7", 0, 1, 0, 6), ("$L8", 5, 1, 0, 6)], [(".text", self.TEXT, [])])
        b = coff_object([("$L8", 0, 1, 0, 6), ("$L9", 5, 1, 0, 6)], [(".text", self.TEXT, [])])
        self.assertTrue(c2il.object_verdict(a, b)[0])

    def two_functions(self, order, body_g=b"\x33\xc0\xc3"):
        f = (".text", b"\xe8\x00\x00\x00\x00\xc3", [(1, 2, 0x14)])
        g = (".text", body_g, [])
        sections = [f, g] if order == "fg" else [g, f]
        nf, ng = (1, 2) if order == "fg" else (2, 1)
        return coff_object([("_f", 0, nf, 0x20, 2), ("_h", 0, 0, 0x20, 2), ("_g", 0, ng, 0x20, 2)], sections)

    def test_sections_in_another_order_are_reordered(self):
        a, b = self.two_functions("fg"), self.two_functions("gf")
        self.assertFalse(c2il.object_verdict(a, b)[0])
        self.assertTrue(c2il.object_reordered(a, b)[0])
        self.assertEqual(c2il.judge_objects(a, b, "il")[0], "reordered")

    def test_a_reorder_with_a_change_is_different(self):
        a, b = self.two_functions("fg"), self.two_functions("gf", body_g=b"\x31\xc0\xc3")
        self.assertFalse(c2il.object_reordered(a, b)[0])
        self.assertEqual(c2il.judge_objects(a, b, "il")[0], "different")

    def test_other_bytes_are_different(self):
        self.assertFalse(c2il.object_verdict(self.obj(), self.obj(text=b"\xe8\x00\x00\x00\x00\x90"))[0])


# A header and a unit using a member, a method and a virtual: each rename must read `same code`, a code change
# `different`. Both sides compile from one scratch folder, as the tool's own compares do.
HEADER = """class Shape {
public:
	virtual ~Shape( void );
	virtual int Area( void );
	int Grow( int by );
	int size;
};
"""
UNIT = """#include "shapes.h"
Shape::~Shape( void ) {}
int Shape::Area( void ) { return size * size; }
int Shape::Grow( int by ) { size += by; return Area(); }
int Use( Shape *s ) { return s->Grow( 2 ) + s->size; }
"""
CL = c2il.vc6.COMPILERS[None] / "CL.EXE"


@unittest.skipUnless(CL.exists(), "the VC6 toolchain (tools/vc6) is not installed")
class RealCompiles(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.dir = c2il.WORK / ("test_%d" % os.getpid())
        cls.base = cls.capture(HEADER, UNIT)
        cls.base_object = c2il.run_object(cls.args(HEADER, UNIT), None, cls.dir / "work")

    @classmethod
    def tearDownClass(cls):
        shutil.rmtree(cls.dir, ignore_errors=True)

    @classmethod
    def args(cls, header, unit):
        src = cls.dir / "src"
        src.mkdir(parents=True, exist_ok=True)
        (src / "shapes.h").write_text(header, encoding="latin-1", newline="")
        (src / "shapes.cpp").write_text(unit, encoding="latin-1", newline="")
        return ["/nologo", "/O2", "/W3", "/GX", "/MT", "/I", str(src), "/Tp", str(src / "shapes.cpp")]

    @classmethod
    def capture(cls, header, unit):
        return c2il.run_capture(cls.args(header, unit), None, cls.dir / "work")

    def renamed(self, old, new):
        word = re.compile(r"\b%s\b" % old)
        return c2il.verdict(self.base, self.capture(word.sub(new, HEADER), word.sub(new, UNIT)))[0]

    def test_member_rename_is_not_different(self):
        # a data member's name may not reach the IL at all (only its offset does): identical or same code
        self.assertIn(self.renamed("size", "extent"), ("identical", "same code"))

    def test_method_rename_is_same_code(self):
        self.assertEqual(self.renamed("Grow", "Enlarge"), "same code")

    def test_virtual_rename_is_same_code(self):
        self.assertEqual(self.renamed("Area", "Surface"), "same code")

    def test_comment_is_identical(self):
        self.assertEqual(c2il.verdict(self.base, self.capture("// a comment\n" + HEADER, UNIT))[0], "identical")

    def test_code_change_is_different(self):
        changed = UNIT.replace("size += by;", "size += by + 1;")
        self.assertEqual(c2il.verdict(self.base, self.capture(HEADER, changed))[0], "different")

    def test_lines_added_above_are_identical(self):
        # every marker moves, lines below 128 in one byte: a pure line-count change is no change
        self.assertEqual(c2il.verdict(self.base, self.capture(HEADER, "\n\n\n" + UNIT))[0], "identical")

    def test_dead_code_is_the_same_object(self):
        # the front end hands the back end the dead branch (the code IL differs); the object doesn't change
        dead = UNIT.replace("size += by;", "if ( 0 ) { size++; } size += by;")
        args = self.args(HEADER, dead)
        self.assertEqual(c2il.verdict(self.base, c2il.run_capture(args, None, self.dir / "work"))[0], "different")
        obj = c2il.run_object(args, None, self.dir / "work")
        self.assertTrue(c2il.object_verdict(self.base_object, obj)[0])

    def test_a_class_moved_to_another_header_is_the_same_object(self):
        # the IL's file markers and symbol numbers move with the class; the object doesn't
        work = self.dir / "moved"
        work.mkdir(parents=True, exist_ok=True)
        unit = '#include "a.h"\n#include "b.h"\nint f( A *a ) { return a->Get() + B(); }\n'
        cls = "class A {\npublic:\n\tint x;\n\tint Get( void ) { return x; }\n};\n"
        b = "inline int B( void ) { return 1; }\n"
        sides = []
        for ha, hb in ((cls, b), ("", cls + b)):
            (work / "a.h").write_text(ha)
            (work / "b.h").write_text(hb)
            (work / "u.cpp").write_text(unit)
            args = ["/nologo", "/O2", "/I", str(work), "/Tp", str(work / "u.cpp")]
            sides.append((c2il.run_capture(args, None, work / "w"), c2il.run_object(args, None, work / "w")))
        self.assertEqual(c2il.verdict(sides[0][0], sides[1][0])[0], "different")
        self.assertEqual(c2il.judge_objects(sides[0][1], sides[1][1], "il")[0], "same object")

    def test_code_change_is_a_different_object(self):
        args = self.args(HEADER, UNIT.replace("size += by;", "size += by + 1;"))
        self.assertFalse(c2il.object_verdict(self.base_object, c2il.run_object(args, None, self.dir / "work"))[0])

    def test_compile_error_raises(self):
        with self.assertRaises(c2il.CaptureError):
            self.capture(HEADER, UNIT + "int Broken( void ) { return missing; }\n")


def git(root, *args):
    subprocess.run(["git", "-c", "user.name=test", "-c", "user.email=test@example.invalid", *args], cwd=str(root),
                   check=True, capture_output=True)


class Trees(unittest.TestCase):
    """--rev's sides: src/ at a revision (git archive), then the working tree laid over it."""

    def setUp(self):
        self.root = Path(tempfile.mkdtemp(prefix="c2il_repo_")).resolve()
        (self.root / "src" / "game").mkdir(parents=True)
        for name, text in (("a.h", "int a;\n"), ("b.h", "int b;\n"), ("gone.cpp", "int g;\n")):
            (self.root / "src" / "game" / name).write_text(text)
        (self.root / "notes.txt").write_text("outside src\n")
        git(self.root, "init", "-q")
        git(self.root, "add", ".")
        git(self.root, "commit", "-qm", "base")
        (self.root / "src" / "game" / "a.h").write_text("int renamed;\n")         # edited
        (self.root / "src" / "game" / "gone.cpp").unlink()                       # removed
        (self.root / "src" / "game" / "new.h").write_text("int added;\n")        # untracked
        (self.root / "notes.txt").write_text("changed outside src\n")
        self.tree = self.root / "export"

    def tearDown(self):
        shutil.rmtree(self.root, ignore_errors=True)

    def test_changed_files(self):
        got = {p.relative_to(self.root).as_posix() for p in c2il.changed_files("HEAD", root=self.root)}
        self.assertEqual(got, {"src/game/a.h", "src/game/gone.cpp", "src/game/new.h"})

    def test_export_then_overlay_is_the_working_tree(self):
        c2il.export_rev("HEAD", self.tree, root=self.root)
        game = self.tree / "src" / "game"
        self.assertEqual((game / "a.h").read_text(), "int a;\n")
        self.assertTrue((game / "gone.cpp").exists())
        self.assertFalse((self.tree / "notes.txt").exists())
        c2il.overlay_worktree(self.tree, c2il.changed_files("HEAD", root=self.root), root=self.root)
        self.assertEqual(sorted(p.name for p in game.iterdir()), ["a.h", "b.h", "new.h"])
        self.assertEqual((game / "a.h").read_text(), "int renamed;\n")

    def test_tree_args_move_repository_paths(self):
        unit = "game/TGObject"
        path = c2il.decomp.SRC / "game" / "TGObject.cpp"
        if not path.exists():
            self.skipTest("no game/TGObject in this tree")
        args = c2il.tree_args(unit, path, self.tree, self.tree / "work")
        self.assertFalse([a for a in args if str(c2il.decomp.ROOT) in a])
        self.assertIn(str(self.tree / "src" / "game" / "TGObject.cpp"), args)


if __name__ == "__main__":
    unittest.main()
