"""Tests of rules.own_text: a reviewer's MATCH-PENDING note belongs to the nearest annotation above it. A member defined
inside its class (its text runs to the class's closing brace) and a compiler-generated member annotated above the class
don't take the note of a member annotated after them.

    python -m unittest discover -s tools/tests
"""

import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import rules  # noqa: E402

CLASS_TEXT = ("class Foo : public NiObject {\n"
              "public:\n"
              "\t// FUNCTION: STBC 0x00401000 ?GetRTTI@Foo@@UBEPBVNiRTTI@@XZ\n"
              "\tvirtual const NiRTTI *GetRTTI() const { return &rtti; }\n"
              "\t// FUNCTION: STBC 0x00401010 ?Get@Foo@@QBEMXZ\n"
              "\tfloat Get() const {\n"
              "\t\t// MATCH-PENDING: R17, a carrier\n"
              "\t\treturn value;\n"
              "\t}\n"
              "};\n")

MEMBER_TEXT = ("\tvirtual const NiRTTI *GetRTTI() const { return &rtti; }\n"
               "\t// FUNCTION: STBC 0x00401010 ?Get@Foo@@QBEMXZ\n"
               "\tfloat Get() const {\n"
               "\t\t// MATCH-PENDING: R17, a carrier\n"
               "\t\treturn value;\n"
               "\t}\n"
               "};\n")

OWN_TEXT = ("\tfloat Get() const {\n"
            "\t\t// MATCH-PENDING: R17, a carrier\n"
            "\t\treturn value;\n"
            "\t}\n"
            "};\n")


class NoteScope(unittest.TestCase):
    def test_class_annotation_stops_at_first_member_annotation(self):
        self.assertNotIn("MATCH-PENDING", rules.own_text(CLASS_TEXT))

    def test_in_class_member_stops_at_next_annotation(self):
        self.assertNotIn("MATCH-PENDING", rules.own_text(MEMBER_TEXT))

    def test_own_note_is_kept(self):
        self.assertIn("MATCH-PENDING", rules.own_text(OWN_TEXT))

    def test_leading_own_stack_is_skipped(self):
        text = "// FUNCTION: STBC 0x00401010 ?Get@Foo@@QBEMXZ\n" + OWN_TEXT
        self.assertIn("MATCH-PENDING", rules.own_text(text))


if __name__ == "__main__":
    unittest.main()
