#!/usr/bin/env python3
"""Check tools/enums.py: reading a family file, the header it writes, what the lint finds and leaves alone, what --fix
writes, the allowance --check holds, and the action families made from step tables.

    python3 -I tools/test_enums.py

Small made-up families and C; no disc and no build needed.
"""
import contextlib
import io
import sys
import tempfile
import unittest
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
sys.path.insert(0, str(TOOLS))
import enums  # noqa: E402

ROWS = "value\tname\tgames\tconfidence\tevidence\n"
ENEMY = """#: enum EnemyType
#: header enemy_type.h
#: about The enemy types.
#: about Proven from the type table.
#: self Enemy,Thing kind under enemies/
#: review Enemy,Thing kind
#: field EnemySet type
""" + ROWS + """0\tENEMY_LICKER\tboth\tproven\ttype table row 0
1\tENEMY_ZOMBIE\tboth\tproven\ttype table row 1
41\tENEMY_TYRANT\tf2\tgood\ta File 2 note
7\tENEMY_SPIDER\tboth\tlead\tnot checked
"""
ITEM = """#: enum ItemId
#: radix hex
#: about Item ids.
#: field * itemId
#: arg Char_FindItemSlot 2
#: returns Char_HeldItem
#: var gLastItem
""" + ROWS + """0x12C\tITEM_GREEN_HERB\tboth\tproven\tlabel file
0x13\tITEM_OLD_GUN\tf1\tproven\tFile 1 label
0x13\tITEM_MINE_DETECTOR\tf2\tproven\tFile 2 label
"""
PAD = """#: flags PadButton
#: existing capcom/pad_2.h
#: radix hex
#: about Button bits.
#: field PadState pressed
""" + ROWS + """0x20\tPAD_CIRCLE\tboth\tproven\tpad_2.h
0x40\tPAD_CROSS\tboth\tproven\tpad_2.h
"""

C_FILE = """/* BOTH GAMES | game > enemies > sample.c */
#include "common.h"
#include "enemy.h"

/* t->kind == 1 in a comment is not code. */
void Sample_Update(Thing *t, Thing *target, HitEntry *h, PadState *pad) {
    s32 kind;
    char *text = "t->kind == 1";

    if (t->kind == 1 && h->kind == 1) {
        t->kind = 0;
    }
    if (target->kind == 1 || v - 1 == t->kind) {
        return;
    }
    if (t->kind == 41) {
        return;
    }
#ifdef VERSION_F2
    if (t->kind == 41 && t->itemId == 0x13) {
        return;
    }
#endif
    kind = t->kind;
    switch (kind) {
    case 0:
        switch (h->kind) {
        case 1:
            break;
        }
        break;
    case 7:
        break;
    }
    if (Char_FindItemSlot(t, 0x12C) != 0 && Char_HeldItem(t) == 300) {
        gLastItem = 0x12C;
    }
    if (t->itemId == 0x13) {
        return;
    }
    if ((pad->pressed & 0x60) || (pad->pressed & 0x20) || (pad->pressed & 0x80)) {
        pad->pressed &= ~0x40;
    }
}

void Sample_Set(EnemySet *set, Thing *t) {
    switch (set->type) {
    case 1:
        set->type = 0;
        break;
    }
    if (t->kind == 1) {
        return;
    }
}
"""

FIXED = """/* BOTH GAMES | game > enemies > sample.c */
#include "common.h"
#include "enemy.h"
#include "capcom/pad_2.h"
#include "enums/enemy_type.h"
#include "enums/item_id.h"

/* t->kind == 1 in a comment is not code. */
void Sample_Update(Thing *t, Thing *target, HitEntry *h, PadState *pad) {
    s32 kind;
    char *text = "t->kind == 1";

    if (t->kind == ENEMY_ZOMBIE && h->kind == 1) {
        t->kind = ENEMY_LICKER;
    }
    if (target->kind == 1 || v - 1 == t->kind) {
        return;
    }
    if (t->kind == 41) {
        return;
    }
#ifdef VERSION_F2
    if (t->kind == ENEMY_TYRANT && t->itemId == ITEM_MINE_DETECTOR) {
        return;
    }
#endif
    kind = t->kind;
    switch (kind) {
    case ENEMY_LICKER:
        switch (h->kind) {
        case 1:
            break;
        }
        break;
    case 7:
        break;
    }
    if (Char_FindItemSlot(t, ITEM_GREEN_HERB) != 0 && Char_HeldItem(t) == ITEM_GREEN_HERB) {
        gLastItem = ITEM_GREEN_HERB;
    }
    if (t->itemId == 0x13) {
        return;
    }
    if ((pad->pressed & (PAD_CIRCLE | PAD_CROSS)) || (pad->pressed & PAD_CIRCLE) || (pad->pressed & 0x80)) {
        pad->pressed &= ~PAD_CROSS;
    }
}

void Sample_Set(EnemySet *set, Thing *t) {
    switch (set->type) {
    case ENEMY_ZOMBIE:
        set->type = ENEMY_LICKER;
        break;
    }
    if (t->kind == 1) {
        return;
    }
}
"""

HEADER = """/* BOTH GAMES | include > enums > enemy_type.h */
/* Made by tools/enums.py from config/enums/enemy.tsv:
   change that file and run the tool, not this header. */
#ifndef ENUMS_ENEMY_TYPE_H
#define ENUMS_ENEMY_TYPE_H

/* The enemy types. Proven from the type table. */
enum EnemyType {
    ENEMY_LICKER = 0, /* type table row 0 */
    ENEMY_ZOMBIE = 1, /* type table row 1 */
    ENEMY_TYRANT = 41 /* File 2. a File 2 note */
};

/* Not named yet: leads, to be proven before anyone uses them.
   7 ENEMY_SPIDER? not checked */

#endif
"""

ITEM_HEADER_BODY = """enum ItemId {
    ITEM_GREEN_HERB = 0x12C, /* label file */
#ifdef VERSION_F1
    ITEM_OLD_GUN = 0x13 /* File 1. File 1 label */
#else
    ITEM_MINE_DETECTOR = 0x13 /* File 2. File 2 label */
#endif
};
"""

STEP_F1 = """/* FILE 1 ONLY | game > enemies > dog > step_tables_f1.c */
/* Actions. */
EnemyStep D_00700000[5] = {
    Dog_SetUp,
    Dog_Roam,
    func_00612340,
    (EnemyStep)Enemy_PlayLoop,
    (EnemyStep)Enemy_PlayLoop,
};
/* Roaming. */
EnemyStep D_00700020[1] = { Dog_Walk };
"""
STEP_F2 = """/* FILE 2 ONLY | game > enemies > dog > step_tables_f2.c */
/* Actions. */
EnemyStep D_00740000[3] = {
    /* 0 */ Dog_SetUp,
    /* 1 */ Dog_Bite,
    /* 2 */ Dog_Roam,
};
"""


class Case(unittest.TestCase):
    def setUp(self):
        self.tmp = Path(self.enterContext(tempfile.TemporaryDirectory()))
        self.fam_dir = self.tmp / "families"
        self.fam_dir.mkdir()
        for name, text in (("enemy", ENEMY), ("item_id", ITEM), ("pad", PAD)):
            (self.fam_dir / (name + ".tsv")).write_text(text)
        self.families = enums.load_families(self.fam_dir)
        self.c = self.tmp / "enemies" / "sample.c"
        self.c.parent.mkdir()
        self.c.write_text(C_FILE)

    def lint(self, text=C_FILE, path=None):
        src = enums.Source(path or self.c, text, {})
        return src, enums.lint_source(src, self.families)

    def found(self, text=C_FILE, path=None):
        return [(f.line, f.family, f.value, f.name, f.how, f.sure) for f in self.lint(text, path)[1]]


class FamilyFiles(Case):
    def bad(self, text, said):
        (self.fam_dir / "bad.tsv").write_text(text)
        with self.assertRaises(enums.FamilyError) as e:
            enums.load_family(self.fam_dir / "bad.tsv")
        self.assertIn(said, str(e.exception))

    def test_reads_values_and_rules(self):
        enemy = self.families[0]
        self.assertEqual((enemy.c_name, enemy.header, enemy.flags), ("EnemyType", "enemy_type.h", False))
        self.assertEqual([(r.kind, r.member, r.scope, r.sure) for r in enemy.rules],
                         [("self", "kind", "enemies/", True), ("field", "kind", "", False), ("field", "type", "", True)])
        self.assertEqual(enemy.values[2], enums.Value(41, "ENEMY_TYRANT", "f2", "good", "a File 2 note"))

    def test_a_value_needs_evidence(self):
        self.bad("#: enum A\n#: about x\n1\tA_ONE\tboth\tproven\t \n", "no evidence")

    def test_a_name_is_used_once(self):
        self.bad("#: enum A\n#: about x\n1\tA_ONE\tboth\tproven\te\n2\tA_ONE\tboth\tproven\te\n", "used twice")

    def test_a_number_has_one_name_per_game(self):
        self.bad("#: enum A\n#: about x\n1\tA_ONE\tboth\tproven\te\n1\tA_UNO\tf2\tgood\te\n", "already has the name")

    def test_a_family_says_what_it_is(self):
        self.bad("#: enum A\n1\tA_ONE\tboth\tproven\te\n", "no '#: about'")
        self.bad("#: about x\n1\tA_ONE\tboth\tproven\te\n", "no '#: enum")

    def test_a_name_belongs_to_one_family(self):
        (self.fam_dir / "again.tsv").write_text("#: enum B\n#: about x\n9\tENEMY_ZOMBIE\tboth\tproven\te\n")
        with self.assertRaises(enums.FamilyError):
            enums.load_families(self.fam_dir)

    def test_which_name_a_number_gets_per_game(self):
        enemy, item = self.families[0], self.families[1]
        self.assertEqual(enemy.name_for(1, "both"), "ENEMY_ZOMBIE")
        self.assertIsNone(enemy.name_for(7, "both"), "a lead is not a name")
        self.assertIsNone(enemy.name_for(41, "both"), "File 2's name must not reach code File 1 also builds")
        self.assertIsNone(enemy.name_for(41, "f1"))
        self.assertEqual(enemy.name_for(41, "f2"), "ENEMY_TYRANT")
        self.assertIsNone(item.name_for(0x13, "both"))
        self.assertEqual(item.name_for(0x13, "f1"), "ITEM_OLD_GUN")


class Headers(Case):
    def test_header_text(self):
        self.assertEqual(enums.emit_header(self.families[0]), HEADER)

    def test_a_number_that_differs_between_the_games_sits_in_a_version_block(self):
        self.assertIn(ITEM_HEADER_BODY, enums.emit_header(self.families[1]))

    def test_the_same_name_in_both_games_is_one_line(self):
        (self.fam_dir / "act.tsv").write_text("#: enum Act\n#: about x\n3\tACT_HURT\tf1\tgood\ta\n3\tACT_HURT\tf2\tgood\tb\n")
        fam = enums.load_family(self.fam_dir / "act.tsv")
        text = enums.emit_header(fam)
        self.assertIn("    ACT_HURT = 3 /* a; File 2: b */\n};", text)
        self.assertNotIn("#ifdef", text)
        self.assertEqual(fam.name_for(3, "both"), "ACT_HURT")

    def test_emit_writes_no_header_for_names_that_already_have_one(self):
        out = self.tmp / "enums"
        with contextlib.redirect_stdout(io.StringIO()):
            enums.main(["--families", str(self.fam_dir), "--emit", str(out)])
        self.assertEqual(sorted(p.name for p in out.iterdir()), ["enemy_type.h", "item_id.h"])


class Lint(Case):
    def test_findings(self):
        self.assertEqual(self.found(), [
            (10, "enemy", 1, "ENEMY_ZOMBIE", "compare", True),
            (11, "enemy", 0, "ENEMY_LICKER", "assign", True),
            (13, "enemy", 1, "ENEMY_ZOMBIE", "compare", False),     # not the function's own actor: review
            (16, "enemy", 41, None, "compare", True),               # File 2's name, in code for both games
            (20, "enemy", 41, "ENEMY_TYRANT", "compare", True),     # the same inside #ifdef VERSION_F2
            (20, "item_id", 0x13, "ITEM_MINE_DETECTOR", "compare", True),
            (26, "enemy", 0, "ENEMY_LICKER", "case", True),         # through the local `kind`
            (32, "enemy", 7, None, "case", True),                   # a lead has no name
            (35, "item_id", 0x12C, "ITEM_GREEN_HERB", "argument", True),
            (35, "item_id", 300, "ITEM_GREEN_HERB", "compare", True),
            (36, "item_id", 0x12C, "ITEM_GREEN_HERB", "assign", True),
            (38, "item_id", 0x13, None, "compare", True),           # the games disagree about 0x13
            (41, "pad", 0x60, "(PAD_CIRCLE | PAD_CROSS)", "bits", True),
            (41, "pad", 0x20, "PAD_CIRCLE", "bits", True),
            (41, "pad", 0x80, None, "bits", True),
            (42, "pad", 0x40, "PAD_CROSS", "bits", True),
            (48, "enemy", 1, "ENEMY_ZOMBIE", "case", True),
            (49, "enemy", 0, "ENEMY_LICKER", "assign", True),
            (52, "enemy", 1, "ENEMY_ZOMBIE", "compare", False),     # t is not Sample_Set's first parameter
        ])

    def test_a_folder_rule_stays_in_its_folder(self):
        elsewhere = self.tmp / "player" / "sample.c"
        lines = [f for f in self.found(path=elsewhere) if f[1] == "enemy" and f[0] == 10]
        self.assertEqual(lines, [(10, "enemy", 1, "ENEMY_ZOMBIE", "compare", False)])

    def test_a_file_for_one_game_gets_that_games_names(self):
        f2 = C_FILE.replace("BOTH GAMES", "FILE 2 ONLY")
        self.assertIn((16, "enemy", 41, "ENEMY_TYRANT", "compare", True), self.found(f2))
        self.assertIn((38, "item_id", 0x13, "ITEM_MINE_DETECTOR", "compare", True), self.found(f2))
        f1 = C_FILE.replace("BOTH GAMES", "FILE 1 ONLY")
        self.assertIn((16, "enemy", 41, None, "compare", True), self.found(f1))
        self.assertIn((38, "item_id", 0x13, "ITEM_OLD_GUN", "compare", True), self.found(f1))

    def test_a_local_that_also_holds_other_things_is_left_alone(self):
        text = C_FILE.replace("    kind = t->kind;\n", "    kind = t->kind;\n    kind = Other();\n")
        self.assertNotIn(27, [f[0] for f in self.found(text)])

    def test_a_member_of_an_untyped_variable_is_left_alone(self):
        text = "void F(Other *o) {\n    if (o->kind == 1) {\n    }\n    if (o->type == 1) {\n    }\n}\n"
        self.assertEqual(self.found(text), [])

    def test_a_typed_member_of_a_struct_is_followed(self):
        text = "void F(Work *w) {\n    if (w->set->type == 1) {\n    }\n    if (w->other->type == 1) {\n    }\n}\n"
        src = enums.Source(self.c, text, {("EnemySet",): {"set"}})
        self.assertEqual([(f.line, f.name) for f in enums.lint_source(src, self.families)], [(2, "ENEMY_ZOMBIE")])


class Fix(Case):
    def test_fix_text(self):
        src, findings = self.lint()
        self.assertEqual(enums.fix_text(src, findings, self.families), FIXED)

    def test_fixed_code_has_nothing_left_to_fix(self):
        src, findings = self.lint()
        again = self.lint(enums.fix_text(src, findings, self.families))[1]
        self.assertEqual([f for f in again if f.name and f.sure], [])

    def test_fix_puts_the_include_in_the_first_block(self):
        text = C_FILE.replace("void Sample_Update", "#ifdef NON_MATCHING\n#include \"draft_decls.h\"\n#endif\nvoid Sample_Update")
        src, findings = self.lint(text)
        fixed = enums.fix_text(src, findings, self.families)
        self.assertIn('#include "enemy.h"\n#include "capcom/pad_2.h"\n', fixed)
        self.assertIn('#include "draft_decls.h"\n#endif\n', fixed)

    def test_fix_refuses_a_folder(self):
        with contextlib.redirect_stderr(io.StringIO()):
            self.assertEqual(enums.main(["--families", str(self.fam_dir), "--fix", str(self.c.parent)]), 2)
        self.assertEqual(self.c.read_text(), C_FILE)


class Check(Case):
    def run_main(self, *args):
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            code = enums.main(["--families", str(self.fam_dir), *args, str(self.c)])
        return code, out.getvalue()

    def test_check_fails_until_the_allowance_covers_it_and_the_allowance_only_falls(self):
        code, said = self.run_main("--check")
        self.assertEqual(code, 1)
        self.assertIn("enemy has 6 bare numbers that have a name; 0 allowed", said)
        self.run_main("--write-allowed")
        allowed = self.fam_dir / enums.ALLOWED
        self.assertEqual(allowed.read_text(), "enemy\t6\nitem_id\t4\npad\t3\n")
        self.assertEqual(self.run_main("--check")[0], 0)
        self.c.write_text(C_FILE.replace("t->kind = 0;", "t->kind = 0;\n        t->kind = 1;"))
        self.assertEqual(self.run_main("--check")[0], 1, "one more bare number than allowed")
        self.run_main("--write-allowed")
        self.assertEqual(allowed.read_text(), "enemy\t6\nitem_id\t4\npad\t3\n", "the allowance never rises")
        self.c.write_text(FIXED)
        self.run_main("--write-allowed")
        self.assertEqual(allowed.read_text(), "enemy\t0\nitem_id\t0\npad\t0\n")


class Actions(Case):
    def test_action_families_from_step_tables(self):
        dog = self.tmp / "src_enemies" / "dog"
        dog.mkdir(parents=True)
        (dog / "step_tables_f1.c").write_text(STEP_F1)
        (dog / "step_tables_f2.c").write_text(STEP_F2)
        config = self.tmp / "config" / "SLPM_000.00"
        config.mkdir(parents=True)
        (config / "game.symbol_addrs.txt").write_text("Dog_Bite = 0x00600000; // type:func guess\n")
        made = enums.action_families(dog.parent, config.parent)
        self.assertEqual(list(made), ["act_dog"])
        rows = [line.split("\t")[:4] for line in made["act_dog"].splitlines() if not line.startswith(("#", "value"))]
        self.assertEqual(rows, [
            ["0", "DOG_ACT_SET_UP", "f1", "good"],
            ["0", "DOG_ACT_SET_UP", "f2", "good"],
            ["1", "DOG_ACT_BITE", "f2", "lead"],        # the function's name is a guess
            ["1", "DOG_ACT_ROAM", "f1", "good"],
            ["2", "DOG_ACT_ROAM", "f2", "good"],        # no row for func_ names or a function in two rows
        ])
        (self.fam_dir / "act_dog.tsv").write_text(made["act_dog"])
        fam = enums.load_family(self.fam_dir / "act_dog.tsv")
        self.assertEqual(fam.name_for(0, "both"), "DOG_ACT_SET_UP")
        self.assertIsNone(fam.name_for(1, "both"))
        self.assertEqual(fam.name_for(2, "f2"), "DOG_ACT_ROAM")
        header = enums.emit_header(fam)
        self.assertIn("#ifdef VERSION_F1\n    DOG_ACT_ROAM = 1 ", header)
        self.assertIn("#else\n    DOG_ACT_ROAM = 2 ", header)


if __name__ == "__main__":
    unittest.main()
