"""Tests of rename.py on a fixture tree (tools/tests/data/rename): which sites a rename takes, leaves alone or lists.

    python -m unittest tools.tests.test_rename
"""

import os
import shutil
import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import rename  # noqa: E402

FIXTURE = Path(__file__).resolve().parent / "data" / "rename"


class Fixture(unittest.TestCase):
    """A copy of the fixture tree per test."""

    def setUp(self):
        self.tmp = Path(tempfile.mkdtemp(prefix="rename_"))
        shutil.copytree(FIXTURE, self.tmp, dirs_exist_ok=True)
        self.lines = []

    def tearDown(self):
        shutil.rmtree(self.tmp, ignore_errors=True)

    def run_rename(self, target, new, **kw):
        return rename.run(target, new, self.tmp, out=self.lines.append, **kw)

    def text(self, name):
        with open(self.tmp / "src" / "game" / name, encoding="latin-1", newline="") as f:
            return f.read()

    def fixture(self, name):
        with open(FIXTURE / "src" / "game" / name, encoding="latin-1", newline="") as f:
            return f.read()


class Rename(Fixture):
    def test_data_member(self):
        r = self.run_rename("Shape::unknown1C", "extent")
        self.assertEqual(r.kind, "data member")
        self.assertEqual(r.fam, {"Shape", "Circle"})   # Square redeclares it: a shadow, left out
        h, cpp = self.text("Shapes.h"), self.text("Shapes.cpp")
        self.assertIn("Shape( void ) : extent( 0 ) {}", h)          # an initialiser list
        self.assertIn("int GetSize( void ) { return extent; }".replace(" ", ""), h.replace(" ", "").replace("\t", ""))
        self.assertIn("int				extent;", h)
        self.assertIn("return this->extent / 2;", h)                # through `this`
        self.assertIn("int				unknown1C;					// a shadow", h)
        self.assertIn("int				Scale( int factor, int unknown1C );", h)   # a parameter
        self.assertIn("return extent + 1;", cpp)
        self.assertIn("extent = size;", cpp)
        self.assertIn("return unknown1C * factor;", cpp)            # the parameter's use
        self.assertIn("int unknown1C = 3;\n\treturn unknown1C +", cpp)   # a local and its use
        self.assertIn("int total = shape->extent + sound->unknown1C + square->unknown1C;", cpp)
        self.assertIn("shape->next->extent;", cpp)                  # a chain through a member's type
        self.assertIn("( (Shape *)circle )->extent + ( new Circle )->extent;", cpp)   # a cast, a new
        self.assertIn('"unknown1C VirtualSlot02"', cpp)              # literals never change
        self.assertIn("MakeOpaque()->unknown1C", cpp)               # unresolved: listed, not renamed
        self.assertEqual(len(r.ambiguous), 1)
        self.assertEqual(sum(len(e) for e in r.edits.values()), 10)

    def test_virtual_slot_takes_overrides_and_annotations(self):
        r = self.run_rename("Circle::VirtualSlot02", "Draw")
        self.assertEqual(r.kind, "virtual")
        self.assertEqual(r.root, "Shape")                           # renamed from the base that declares it
        h, cpp = self.text("Shapes.h"), self.text("Shapes.cpp")
        self.assertIn("virtual int		Draw( void );		// Shape::Draw draws the shape", h)
        self.assertIn("class Sound {\npublic:\n\tvirtual int		VirtualSlot02( void );", h)
        self.assertIn("// FUNCTION: STBC 0x00401000 ?Draw@Shape@@UAEHXZ\nint Shape::Draw( void ) {", cpp)
        self.assertIn("// FUNCTION: STBC 0x00401040 ?Draw@Circle@@UAEHXZ\nint Circle::Draw( void ) {", cpp)
        self.assertIn("return unknown1C + Shape::Draw();", cpp)
        self.assertIn("// FUNCTION: STBC 0x00401050 ?VirtualSlot02@Sound@@UAEHXZ\nint Sound::VirtualSlot02(", cpp)
        self.assertIn("circle->Draw() + shape->next->unknown1C;", cpp)
        self.assertIn("sound->VirtualSlot02() + shape->Draw();", cpp)
        self.assertEqual(sum(len(e) for e in r.edits.values()), 10)
        self.assertEqual(r.ambiguous, [])

    def test_static_method_and_config_mention(self):
        self.run_rename("Shape::CountShapes", "Count")
        h, cpp = self.text("Shapes.h"), self.text("Shapes.cpp")
        self.assertIn("static int		Count( void );", h)
        self.assertIn("?Count@Shape@@SAHXZ\nint Shape::Count( void ) {", cpp)
        self.assertTrue(any("config mention" in l and "symbols.txt:1" in l for l in self.lines), self.lines)
        self.assertIn("?CountShapes@Shape@@", (self.tmp / "config" / "symbols.txt").read_text())   # never edited

    def test_parameter(self):
        self.run_rename("Shape::Scale(unknown1C)", "amount")
        h, cpp = self.text("Shapes.h"), self.text("Shapes.cpp")
        self.assertIn("int				Scale( int factor, int amount );", h)
        self.assertIn("int Shape::Scale( int factor, int amount ) {\n\treturn amount * factor;", cpp)
        self.assertIn("return unknown1C + 1;", cpp)                 # the member is another name

    def test_clash_refused(self):
        with self.assertRaises(SystemExit) as e:
            self.run_rename("Shape::unknown1C", "next")
        self.assertIn("refused", str(e.exception))
        self.assertEqual(self.text("Shapes.h"), self.fixture("Shapes.h"))

    def test_dry_run_writes_nothing(self):
        r = self.run_rename("Shape::unknown1C", "extent", dry_run=True)
        self.assertTrue(r.edits)
        self.assertEqual(self.text("Shapes.cpp"), self.fixture("Shapes.cpp"))

    def test_unknown_member(self):
        with self.assertRaises(SystemExit):
            self.run_rename("Sound::GetSize", "Size")

    def test_parse_target(self):
        self.assertEqual(rename.parse_target("A::b"), ("A", "b", None))
        self.assertEqual(rename.parse_target("A::f(x)"), ("A", "x", "f"))
        with self.assertRaises(SystemExit):
            rename.parse_target("plain")

    def test_only_src_is_written(self):
        r = self.run_rename("Shape::unknown1C", "extent", dry_run=True)
        r.edits[self.tmp / "config" / "symbols.txt"] = {0: (1, "x")}
        r.t.raw[self.tmp / "config" / "symbols.txt"] = "?"
        with self.assertRaises(SystemExit):
            r.apply()


class RenameProbe(Fixture):
    """The sites the 2026-12-01 naming lanes found missed (fixture Probe.h, Probe.cpp)."""

    def probe(self):
        return self.text("Probe.h"), self.text("Probe.cpp")

    def test_a_product_is_not_a_declaration(self):
        # `a * unknown10` and `b & unknown10` read as declarations hid every later site of the function
        r = self.run_rename("Probe::unknown10", "count")
        h, cpp = self.probe()
        self.assertIn("count = count * 2 + count;", cpp)
        self.assertIn("unknown14 += dt & count;\n\tcount++;", cpp)   # the last sites of a long function
        self.assertIn("int b = a * count;\n\tb = b & count;\n\treturn b + count;", cpp)
        self.assertIn("other->unknown10", cpp)                       # another class's member
        self.assertEqual(sum(len(e) for e in r.edits.values()), 13)

    def test_every_use_on_one_line(self):
        self.run_rename("Probe::unknown14", "level")
        cpp = self.probe()[1]
        self.assertIn("level = level + scale * level;", cpp)
        self.assertIn("float twice = scale * level;\n\tlevel = twice;", cpp)

    def test_a_local_still_shadows(self):
        self.run_rename("Probe::unknown10", "count")
        self.assertIn("ProbeHandler h = &Probe::Unknown401000;", self.probe()[1])
        r = self.run_rename("Probe::unknown14", "scale", force=True)   # Step's local `scale`: left alone
        self.assertIn("float scale = dt * 2.0f;", self.probe()[1])

    def test_member_function_pointers(self):
        r = self.run_rename("Probe::unknown20", "trigger")         # declared in place: void ( Probe::*name )( int )
        self.assertEqual(r.kind, "data member")
        h, cpp = self.probe()
        self.assertIn("void			( Probe::*trigger )( int value );", h)
        self.assertIn("trigger = &Probe::Dispatch;", cpp)
        self.assertIn("( this->*trigger )( value );", cpp)
        self.assertIn("( probe->*probe->trigger )( 2 );", cpp)
        self.run_rename("Probe::unknown18", "handler")             # through a typedef
        cpp = self.probe()[1]
        self.assertIn("( this->*handler )( value );", cpp)
        self.assertIn("( probe->*( probe->handler ) )( 1 );", cpp)
        self.assertIn("if ( handler == &Probe::Unknown401000 ) {", cpp)
        self.run_rename("Probe::Unknown401000", "SetCount")         # a method taken by address
        cpp = self.probe()[1]
        self.assertIn("handler = &Probe::SetCount;", cpp)
        self.assertIn("ProbeHandler h = &Probe::SetCount;", cpp)

    def test_template_instance_receivers(self):
        # members and locals typed by a class template's instance, directly or through a typedef
        r = self.run_rename("Bag::Get", "Find")
        cpp = self.probe()[1]
        self.assertIn('bag.Find( "a" )->unknown14 + list->Find( 2 )->unknown14;', cpp)
        self.assertIn("return local->Find( 3 )->count + other->Get( 4 )", cpp)   # Other::Get left alone
        self.assertEqual(r.ambiguous, [])
        self.assertEqual(sum(len(e) for e in r.edits.values()), 4)

    def test_template_parameter_reads_as_its_argument(self):
        # Bag<Probe, ...>::Get returns T *: the chain goes on in Probe
        self.run_rename("Probe::unknown14", "level")
        self.assertIn('bag.Get( "a" )->level + list->Get( 2 )->level;', self.probe()[1])

    def test_class_rename(self):
        r = rename.run_class("Probe", "Sensor", self.tmp, out=self.lines.append)
        self.assertEqual(r.kind, "class")
        h, cpp = self.probe()
        self.assertIn("#ifndef SENSOR_H\n#define SENSOR_H", h)                  # the header guard
        self.assertIn("typedef void ( Sensor::*ProbeHandler )( int value );", h)
        self.assertIn("class Sensor {", h)
        self.assertIn("void			( Sensor::*unknown20 )( int value );", h)
        self.assertIn("typedef Bag<Sensor, long>	ProbeBag;", h)
        self.assertIn("Sensor::Sensor( void ) {", cpp)
        self.assertIn("Sensor::~Sensor( void ) {", cpp)
        self.assertIn("unknown18 = &Sensor::Unknown401000;", cpp)
        self.assertIn("int UseProbe( Sensor *probe, Other *other ) {", cpp)   # other words keep their spelling
        self.assertTrue(any("Probe.h" in line and "file name" in line for line in self.lines), self.lines)

    def test_class_rename_takes_decorated_names(self):
        rename.run_class("Circle", "Disc", self.tmp, out=self.lines.append)
        cpp = self.text("Shapes.cpp")
        self.assertIn("?Draw@Disc@@".replace("Draw", "VirtualSlot02"), cpp)
        self.assertNotIn("Circle", cpp.replace('"', ""))

    def test_class_rename_refuses_a_used_name(self):
        with self.assertRaises(SystemExit) as e:
            rename.run_class("Probe", "Other", self.tmp, out=self.lines.append)
        self.assertIn("refused", str(e.exception))
        self.assertEqual(self.text("Probe.h"), self.fixture("Probe.h"))

    def test_enum_constant(self):
        r = self.run_rename("Probe::unknownMode1", "MODE_BUSY")
        self.assertEqual(r.kind, "enum constant")
        h, cpp = self.probe()
        self.assertIn("MODE_IDLE,\n\t\tMODE_BUSY,\n\t\tMODE_LAST", h)
        self.assertIn("mode = MODE_BUSY;", cpp)
        self.assertIn("if ( mode == MODE_BUSY ) {", cpp)
        self.assertIn("count = Probe::MODE_BUSY;".replace("count", "unknown10"), cpp)
        self.assertIn("probe->mode == Probe::MODE_BUSY", cpp)
        with self.assertRaises(SystemExit) as e:
            self.run_rename("Probe::MODE_BUSY", "MODE_IDLE")       # an enumerator is a declared name
        self.assertIn("refused", str(e.exception))


class FakeC2il:
    """Stands in for c2il in main(): changed() prints a verdict line per unit and returns the given status."""

    def __init__(self, rc, lines=(), raise_=None):
        self.rc, self.lines, self.raise_, self.calls = rc, list(lines), raise_, 0

    def changed(self, rev, jobs, out):
        self.calls += 1
        for line in self.lines:
            out(line)
        if self.raise_:
            raise self.raise_
        return self.rc


class RenameCheck(unittest.TestCase):
    """main()'s byte-neutral check: a failure restores every written file unless --keep; --no-check says so."""

    def setUp(self):
        self.tmp = Path(tempfile.mkdtemp(prefix="rename_"))
        shutil.copytree(FIXTURE, self.tmp, dirs_exist_ok=True)
        self.lines = []
        self.saved = sys.modules.get("c2il")

    def tearDown(self):
        if self.saved is None:
            sys.modules.pop("c2il", None)
        else:
            sys.modules["c2il"] = self.saved
        shutil.rmtree(self.tmp, ignore_errors=True)

    def text(self, name):
        with open(self.tmp / "src" / "game" / name, encoding="latin-1", newline="") as f:
            return f.read()

    def fixture(self, name):
        with open(FIXTURE / "src" / "game" / name, encoding="latin-1", newline="") as f:
            return f.read()

    def main(self, fake, *extra):
        if fake is not None:
            sys.modules["c2il"] = fake
        return rename.main(["Shape::unknown1C", "extent", "--root", str(self.tmp)] + list(extra),
                           out=self.lines.append)

    def test_passing_check_keeps_the_rename(self):
        fake = FakeC2il(0, ["game/Shapes: identical (same IL)"])
        self.assertEqual(self.main(fake), 0)
        self.assertEqual(fake.calls, 1)
        self.assertIn("extent", self.text("Shapes.cpp"))

    def test_failed_check_restores_every_file(self):
        other = self.tmp / "src" / "game" / "Unrelated.txt"   # another uncommitted edit: never touched
        other.write_text("work in progress")
        fake = FakeC2il(1, ["game/Shapes: different (code IL differs from byte 12 (40 against 41 bytes, line "
                            "markers left out))", "summary: 1 units: 1 different (0.1s)"])
        self.assertEqual(self.main(fake), 1)
        self.assertEqual(self.text("Shapes.cpp"), self.fixture("Shapes.cpp"))
        self.assertEqual(self.text("Shapes.h"), self.fixture("Shapes.h"))
        self.assertEqual(other.read_text(), "work in progress")
        out = "\n".join(self.lines)
        self.assertIn("NOT byte-neutral", out)
        self.assertIn("  game/Shapes: different", out)
        self.assertIn("rename was undone", out)

    def test_keep_leaves_a_failed_rename(self):
        fake = FakeC2il(1, ["game/Shapes: error (no IL captured)"])
        self.assertEqual(self.main(fake, "--keep"), 1)
        self.assertNotEqual(self.text("Shapes.cpp"), self.fixture("Shapes.cpp"))
        self.assertIn("extent", self.text("Shapes.cpp"))
        self.assertIn("--keep", "\n".join(self.lines))

    def test_interrupted_check_restores(self):
        fake = FakeC2il(0, raise_=KeyboardInterrupt())
        with self.assertRaises(KeyboardInterrupt):
            self.main(fake)
        self.assertEqual(self.text("Shapes.cpp"), self.fixture("Shapes.cpp"))

    def test_no_check_says_unchecked(self):
        fake = FakeC2il(1)
        self.assertEqual(self.main(fake, "--no-check"), 0)
        self.assertEqual(fake.calls, 0)
        self.assertIn("extent", self.text("Shapes.cpp"))
        self.assertTrue(any("NOT CHECKED" in line and "c2il.py changed" in line for line in self.lines))

    def test_failing_unit_parse(self):
        self.assertEqual(rename.failing_unit("game/A: different (x (y))"), ("game/A", "different", "x (y)"))
        self.assertIsNone(rename.failing_unit("game/A: identical (same)"))
        self.assertIsNone(rename.failing_unit("game/AppWrap: same object (the objects are byte-identical; code IL "
                                              "differs from byte 2922382)"))

    def test_lock_refuses_a_second_run(self):
        lock = self.tmp / "build" / "rename.lock"
        lock.parent.mkdir(parents=True, exist_ok=True)
        lock.write_text("%d 2026-12-02 10:00:00 Shape::x -> y\n" % os.getpid())   # a live process holds it
        with self.assertRaises(SystemExit) as e:
            self.main(FakeC2il(0))
        self.assertIn("another rename.py run", str(e.exception))
        self.assertEqual(self.text("Shapes.cpp"), self.fixture("Shapes.cpp"))
        self.assertTrue(lock.exists())

    def test_stale_lock_is_taken_over_and_released(self):
        lock = self.tmp / "build" / "rename.lock"
        lock.parent.mkdir(parents=True, exist_ok=True)
        lock.write_text("999999999 2026-12-01 10:00:00 gone\n")
        self.assertEqual(self.main(FakeC2il(0)), 0)
        self.assertIn("extent", self.text("Shapes.cpp"))
        self.assertFalse(lock.exists())

    def test_lock_is_held_during_the_check(self):
        seen = []

        class Peek(FakeC2il):
            def changed(inner, rev, jobs, out):
                seen.append((self.tmp / "build" / "rename.lock").read_text())
                return 0
        self.assertEqual(self.main(Peek(0)), 0)
        self.assertTrue(seen and seen[0].startswith("%d " % os.getpid()), seen)
        self.assertFalse((self.tmp / "build" / "rename.lock").exists())
        self.assertIsNone(rename.failing_unit("summary: 2 units: 2 identical (1.0s)"))

CAPTURE_H = """#ifndef __CAPTURE_H__
#define __CAPTURE_H__

class Message {
public:
	int				VirtualSlot00( void );
};

class Other {
public:
	int				x;
};

class Flagged {
public:
	void			SetNeedUpdate( bool needUpdate ) { unknown10 = needUpdate; }
	void			Poll( int arg );
	void			Route( Message *message, bool drop );
	bool			unknown10;
	int				unknown04;
};

template <class T> class Multi {
public:
	// FUNCTION: STBC 0x0083a680 ?Unknown83A680@?$Multi@H@@QAEXI@Z
	void			Unknown83A680( unsigned int count ) {}
};

#endif
"""

CAPTURE_CPP = """#include "Capture.h"

Other *message;

void Flagged::Poll( int arg ) {
	unknown04 = arg;
}

void Flagged::Route( Message *message, bool drop ) {
	if ( message->VirtualSlot00() < 3 ) {
		if ( drop ) {
			delete message;
			return;
		}
	} else {
		if ( message->VirtualSlot00() < 3 ) {
			drop = false;
		}
	}
}
"""


class Captures(Fixture):
    """A rename that would change what a name reads is refused; a statement keyword is no declaration."""

    def setUp(self):
        super().setUp()
        for name, text in (("Capture.h", CAPTURE_H), ("Capture.cpp", CAPTURE_CPP)):
            with open(self.tmp / "src" / "game" / name, "w", encoding="latin-1", newline="") as f:
                f.write(text)

    def test_member_named_like_a_parameter_is_refused(self):
        with self.assertRaises(SystemExit) as e:
            self.run_rename("Flagged::unknown10", "needUpdate")
        self.assertIn("captured", str(e.exception))
        self.assertIn("unknown10 = needUpdate;", self.text("Capture.h"))   # nothing written
        self.assertTrue(any("a parameter of this function is named needUpdate" in x for x in self.lines))

    def test_member_capture_dry_run_lists_it(self):
        self.run_rename("Flagged::unknown10", "needUpdate", dry_run=True)
        self.assertTrue(any("captured" in x for x in self.lines))

    def test_member_capture_forced(self):
        self.run_rename("Flagged::unknown10", "needUpdate", force=True)
        self.assertIn("needUpdate = needUpdate;", self.text("Capture.h"))

    def test_member_without_capture(self):
        self.run_rename("Flagged::unknown10", "dirty")
        self.assertIn("dirty = needUpdate;", self.text("Capture.h"))

    def test_parameter_named_like_a_member_it_writes_is_refused(self):
        with self.assertRaises(SystemExit) as e:
            self.run_rename("Flagged::Poll(arg)", "unknown04")
        self.assertIn("captured", str(e.exception))
        self.assertIn("unknown04 = arg;", self.text("Capture.cpp"))

    def test_parameter_without_capture(self):
        self.run_rename("Flagged::Poll(arg)", "flags")
        cpp = self.text("Capture.cpp")
        self.assertIn("void Flagged::Poll( int flags ) {", cpp)
        self.assertIn("unknown04 = flags;", cpp)

    def test_delete_statement_is_no_declaration(self):
        self.run_rename("Message::VirtualSlot00", "GetType")
        cpp = self.text("Capture.cpp")
        self.assertEqual(cpp.count("message->GetType()"), 2)   # the one after `delete message;` too
        self.assertNotIn("VirtualSlot00", cpp)

    def test_template_member_annotation(self):
        self.run_rename("Multi::Unknown83A680", "Reset")
        h = self.text("Capture.h")
        self.assertIn("?Reset@?$Multi@H@@QAEXI@Z", h)
        self.assertIn("Reset( unsigned int count ) {}", h)



if __name__ == "__main__":
    unittest.main()
