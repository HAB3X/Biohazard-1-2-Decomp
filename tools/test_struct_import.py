#!/usr/bin/env python3
"""Check tools/struct_import.py: layouts, the accesses it reads from C, the links between a ported function and its
donor, the fit, and the shift it reports where a layout differs.

    python3 -I tools/test_struct_import.py

Small made-up C, read with clang; no disc, no build and no donor decomps needed.
"""
import shutil
import sys
import tempfile
import unittest
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
sys.path.insert(0, str(TOOLS))
import struct_import as si  # noqa: E402

OURS = """
typedef unsigned char u8; typedef short s16; typedef int s32;
#define FIELD(p, type, off) (*(type *)((u8 *)(p) + (off)))
typedef struct Inner { s16 a; s16 b; } Inner;
typedef struct Work {
    s32 unk0;
    u8 count;
    u8 unk5;
    s16 unk6;
    Inner inner;
    s32 list[4];
} Work;
void Work_Step(Work *w, u8 *raw)
{
    w->unk0 = 1;
    w->unk5++;
    FIELD(w, s32, 0x1C) = w->inner.b;
    w->list[2] = *(s16 *)(raw + 6);
    *(s32 *)(raw + 0x10) = w->count;
}
"""

THEIRS = """
typedef unsigned char u8; typedef short s16; typedef int s32;
typedef struct Sub { s16 x; s16 y; } Sub;
typedef struct MhWork {
    s32 state;
    u8 count;
    u8 flag;
    s16 timer;
    Sub sub;
    s32 slots[4];
    s32 last;
} MhWork;
typedef struct Other { s32 pad; s16 pad1; s16 six; s32 pad2[2]; s32 sixteen; } Other;
void MhWork_Step(MhWork *mw, Other *o)
{
    mw->state = 1;
    mw->flag++;
    mw->last = mw->sub.y;
    mw->slots[2] = o->pad2[0];
    o->six = o->sixteen;
    o->sixteen = mw->count;
}
"""


def read(code, wanted=None):
    with tempfile.TemporaryDirectory() as d:
        (Path(d) / "t.c").write_text(code)
        return si.read_unit("clang", d, "t.c", ["-std=gnu89"], wanted)


@unittest.skipUnless(shutil.which("clang"), "needs clang")
class Reading(unittest.TestCase):
    def setUp(self):
        self.ours = read(OURS)
        self.acc = self.ours["funcs"]["Work_Step"]["accesses"]

    def test_layout(self):
        lay = self.ours["layouts"]["Work"]
        self.assertEqual(lay["size"], 0x1C)
        self.assertIn([8, 4, "struct Inner", "inner", 1, "inner"], lay["fields"])
        self.assertIn([10, 2, "short", "b", 2, "inner.b"], lay["fields"])

    def test_members_and_roles(self):
        got = {(a[0], a[1], a[2], a[3], a[4], a[5], a[6]) for a in self.acc}
        self.assertIn(("w", "Work", 0, 4, "w", "unk0", False), got)
        self.assertIn(("w", "Work", 5, 1, "rw", "unk5", False), got)
        self.assertIn(("w", "Work", 10, 2, "r", "b", False), got)          # w->inner.b: 8 + 2 in Work
        self.assertIn(("", "Inner", 2, 2, "r", "b", False), got)           # and 2 in Inner
        self.assertIn(("w", "Work", 0x14, 4, "w", "list", False), got)     # list[2]

    def test_raw_offsets(self):
        got = {(a[0], a[1], a[2], a[3], a[4], a[6]) for a in self.acc}
        self.assertIn(("w", "Work", 0x1C, 4, "w", True), got)              # FIELD(w, s32, 0x1C)
        self.assertIn(("raw", None, 6, 2, "r", True), got)                 # *(s16 *)(raw + 6)
        self.assertIn(("raw", None, 0x10, 4, "w", True), got)


@unittest.skipUnless(shutil.which("clang"), "needs clang")
class Evidence(unittest.TestCase):
    def setUp(self):
        self.ours, self.theirs = read(OURS), read(THEIRS)
        self.types = si.Types()
        self.types.merge(self.theirs["typedefs"], self.theirs["layouts"])
        si.fill_sizes(self.types)

    def test_link_pair_finds_both_structs(self):
        got = si.link_pair(self.ours["funcs"]["Work_Step"], self.theirs["funcs"]["MhWork_Step"])
        links = {(r1, rec1, rec2) for r1, rec1, rec2, agree, total in got}
        self.assertIn(("w", "Work", "MhWork"), links)
        self.assertIn(("raw", None, "Other"), links)                       # our untyped pointer is their Other *

    def test_member_at(self):
        self.assertEqual(self.types.member_at("MhWork", 10, 2), ("sub.y", "short", "agree"))
        self.assertEqual(self.types.member_at("MhWork", 0x14, 4), ("slots[2]", "int", "agree"))
        self.assertEqual(self.types.member_at("MhWork", 0x10, 4, idx=True), ("slots[1]", "int", "agree"))
        self.assertEqual(self.types.member_at("MhWork", 1, 1)[2], "inside")
        self.assertEqual(self.types.member_at("MhWork", 0x40, 4)[2], "gap")

    def test_name_in_another_place_is_flagged(self):
        # like KbdLayout: our count is a byte later than theirs, and sizes alone cannot tell
        ours = {"fields": [[5, 1, "unsigned char", "count", 1, "count"], [0, 4, "int", "unk0", 1, "unk0"]]}
        self.assertEqual(si.name_check(self.types, "MhWork", ours, 5, "flag"), ("count", "moved 0x4"))
        self.assertEqual(si.name_check(self.types, "MhWork", ours, 0, "state"), ("unk0", ""))
        self.assertEqual(si.moved_names(self.types, "MhWork", ours), [("count", 5, 4)])
        self.assertEqual(si.moved_names(self.types, "MhWork", ours, base=1), [])         # ours = theirs + 1: no move

    def test_shift_is_reported_not_forced(self):
        # Outbreak keeps MH's count one byte later: the fit says "disagree, theirs 1 byte earlier"
        rows = si.fit(self.types, "MhWork", {(5, 1, False): 1, (0, 4, False): 1})
        by = {r[0][0]: r for r in rows}
        self.assertEqual(by[0][3], "agree")
        self.assertEqual(by[5][3], "agree")                                 # 5 is MH's flag: agrees by size
        rows = si.fit(self.types, "MhWork", {(7, 2, False): 1})          # MH's timer is at 6
        self.assertEqual((rows[0][3], rows[0][4]), ("inside", 1))


@unittest.skipUnless(shutil.which("clang"), "needs clang")
class Proposals(unittest.TestCase):
    def test_analyse_proposes_and_counts(self):
        ours, theirs = read(OURS), read(THEIRS)
        types = si.Types()
        types.merge(theirs["typedefs"], theirs["layouts"])
        si.fill_sizes(types)
        units = [("src/online/lobby/t.c", "f1", ours)]
        donors = {"MH2": (types, theirs["funcs"])}
        pairs = {("src/online/lobby/t.c", "Work_Step"): {("MH2", "MhWork_Step", "src")}}
        props = {si.ours_name(p): p for p in si.analyse(units, donors, pairs)}
        p = props["Work"]
        self.assertEqual((p["label"], p["theirs"], p["functions"]), ("MH2", "MhWork", 1))
        self.assertEqual(p["disagree"], 0)
        self.assertEqual(si.fixes(p), (2, 1))                               # unk0, unk5; FIELD(w, s32, 0x1C)
        raw = props["untyped `raw` in Work_Step (src/online/lobby/t.c)"]
        self.assertEqual(raw["theirs"], "Other")
        self.assertEqual(si.fixes(raw), (0, 2))


if __name__ == "__main__":
    unittest.main()
