#!/usr/bin/env python3
"""Check tools/donors.py (twins in every program of both games too), tools/port_twin.py's reading of try.py, and the padding kind of tools/functions.py.

    python3 -I tools/test_donors.py

Small made-up functions and C; no build and no donor decomps needed. RealTwins also reads the disc's split (asm/) and
is skipped without it.
"""
import sys
import unittest
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
sys.path.insert(0, str(TOOLS))
import donors  # noqa: E402
import functions  # noqa: E402
import port_twin  # noqa: E402

ADDIU, LW, SW, JAL, JR_RA, NOP = 0x27BDFFF0, 0x8FBF0000, 0xAFBF0000, 0x0C000000, 0x03E00008, 0x00000000
BEQ, LUI, ORI, MULT = 0x10400003, 0x3C020000, 0x34420000, 0x00850018


def func(key, words, calls=(), strings=(), consts=()):
    return donors.Func(key, key.rsplit(":", 1)[-1], list(words), set(calls), set(strings), set(consts))


class Parsing(unittest.TestCase):
    C = '''
#include "x.h"
static struct Box gBox = { 1, 2 };          /* data, not a function */
s32 Box_Open(Box *box, s32 (*cb)(s32)) {
    char *s = "Box open: %d"  " (done)";    // two texts make one
    if (box->size > 0x1A0) { Box_Draw(box, 300); }
    return cb(-1);
}
struct Box *Box_New(void)
{
    return Mem_Alloc(sizeof(struct Box), 0x800);
}
'''

    def test_definitions(self):
        found = dict(donors.c_functions(self.C))
        self.assertEqual(list(found), ["Box_Open", "Box_New"])

    def test_k_and_r_definitions(self):
        found = dict(donors.c_functions("void f(p0, p1) char *p0; int p1[2]; {\n    g(p0);\n}\nint x = h(1);\n"))
        self.assertEqual(list(found), ["f"])

    def test_strings_calls_numbers(self):
        body = dict(donors.c_functions(self.C))["Box_Open"]
        self.assertEqual(donors.c_strings(body), {"Box open: %d (done)"})
        self.assertEqual(donors.c_numbers(body), {0x1A0, 300})
        self.assertEqual({c for c in donors.CALL.findall(body) if c not in donors.KEYWORDS}, {"Box_Draw", "cb"})

    def test_comments_do_not_count(self):
        self.assertNotIn("data", donors.strip_comments('int a; /* data "x" */ // "y"\n'))


class Ranking(unittest.TestCase):
    def setUp(self):
        body = [ADDIU, SW, LUI, ORI, JAL, NOP, BEQ, NOP, LW, MULT, JR_RA, ADDIU] * 4
        self.target = func("f1:netwk:func_00500000", body, calls={"Net_Send"}, strings={"connect failed"},
                           consts={0x81010002})
        near = body[:20] + [SW] + body[21:]                   # one instruction differs
        other = [LW, LW, SW, SW, MULT, MULT, JR_RA, NOP] * 6
        self.donors = {
            "MH2 a.c:Net_Open": func("MH2 a.c:Net_Open", [near, body[:-4]], calls={"Net_Send"},
                                     strings={"connect failed"}, consts={0x81010002}),
            "MH2 b.c:Pad_Read": func("MH2 b.c:Pad_Read", [other], calls={"Pad_Get"}),
            "MH1 c.c:Net_Close": func("MH1 c.c:Net_Close", [], calls={"Net_Send"}),
        }

    def test_real_twin_first(self):
        ranked = donors.Index(self.donors).rank(self.target)
        self.assertEqual(ranked[0][1], "MH2 a.c:Net_Open")
        self.assertGreater(ranked[0][2]["shape"], 0.8)
        self.assertEqual(ranked[0][2]["strings"], 1.0)
        self.assertNotIn("MH2 b.c:Pad_Read", [k for _, k, _ in ranked[:1]])

    def test_calls_alone_find_a_donor_without_shape(self):
        keys = [k for _, k, _ in donors.Index(self.donors).rank(self.target)]
        self.assertIn("MH1 c.c:Net_Close", keys)

    def test_same_name_counts_unless_blind(self):
        named = func("f1:main:Pad_Read", [ADDIU, JR_RA, NOP] * 3)
        index = donors.Index(self.donors)
        self.assertEqual(index.rank(named)[0][2]["name"], 1.0)
        self.assertEqual(max((ev["name"] for _, _, ev in index.rank(named, blind=True)), default=0.0), 0.0)

    def test_shape_ignores_registers(self):
        self.assertEqual(donors.token(0x8FBF0000), donors.token(0x8FA40010))      # lw, other registers and offset
        self.assertNotEqual(donors.token(LW), donors.token(SW))


class TwinsAnywhere(unittest.TestCase):
    """A finished twin in another program of the same game is found; the other-game search alone cannot see it."""

    def setUp(self):
        body = [ADDIU, SW, LUI, ORI, JAL, NOP, BEQ, NOP, LW, MULT, JR_RA, ADDIU] * 4
        other = [LW, LW, SW, SW, MULT, MULT, JR_RA, NOP] * 6
        self.target = func("f2:demo:func_0054E6B0", body)
        self.found = {
            "f1": {"demo": {"Pad_Read": func("f1:demo:Pad_Read", other)}},
            "f2": {"demo": {"func_0054E6B0": self.target},
                   "netwk": {"Prim_ScrollSprite": func("f2:netwk:Prim_ScrollSprite", body),
                             "Prim_Unused": func("f2:netwk:Prim_Unused", body)}},
        }
        self.finished = {"f1": {"demo": {"Pad_Read"}}, "f2": {"netwk": {"Prim_ScrollSprite"}}}

    def test_same_game_other_program_first(self):
        index = donors.finished_index(self.found, self.finished)
        ranked = donors.twins_anywhere(index, self.target)
        self.assertEqual(ranked[0][1], "f2:netwk:Prim_ScrollSprite")
        self.assertEqual(ranked[0][2]["shape"], 1.0)

    def test_only_finished_functions_and_never_itself(self):
        self.finished["f2"]["demo"] = {"func_0054E6B0"}
        index = donors.finished_index(self.found, self.finished)
        keys = [k for _, k, _ in donors.twins_anywhere(index, self.target)]
        self.assertNotIn("f2:netwk:Prim_Unused", keys)
        self.assertNotIn("f2:demo:func_0054E6B0", keys)

    def test_other_game_search_misses_it(self):
        twins, _ = donors.twin_index(self.found, self.finished, "f2")
        self.assertNotIn("f2:netwk:Prim_ScrollSprite", [k for _, k, _ in twins.rank(self.target)])


ASM = TOOLS.parent / "asm"


@unittest.skipUnless((ASM / functions.GAMES["f2"] / "netwk" / "text.s").exists(),
                     "needs the disc's split (configure.py)")
class RealTwins(unittest.TestCase):
    """The two cross-program twins fable-5b matched on 2026-12-22, ranked first with the target (and its copy in the
    other game) counted as unfinished, as they were before."""
    CASES = (("f2", "demo", "func_0054E6B0", "f2:netwk:Prim_ScrollSprite"),
             ("f1", "single", "func_00821950", "f1:netaq:func_00821130"),
             ("f2", "single", "func_00821950", "f2:netaq:func_007D3170"))    # File 2's name for netaq's copy

    @classmethod
    def setUpClass(cls):
        cls.found = donors.outbreak()
        cls.finished = donors.state()[1]

    def test_ranked_first(self):
        for game, program, name, twin in self.CASES:
            with self.subTest(name=name, game=game):
                finished = {g: {p: names - {name} for p, names in programs.items()}
                            for g, programs in self.finished.items()}
                index = donors.finished_index(self.found, finished)
                ranked = donors.twins_anywhere(index, self.found[game][program][name], blind=True)
                self.assertEqual(ranked[0][1], twin)


class Image(unittest.TestCase):
    def test_reads_only_texts(self):
        image = donors.Image(Path("/nonexistent"), 0)
        image.data = b"\0\0\0\0Hello world\0\x01\x02\x03\x04\x05\0"
        self.assertEqual(image.text(4), "Hello world")
        self.assertIsNone(image.text(17))                     # not printable
        self.assertIsNone(image.text(400))                    # outside the program


class TryOutput(unittest.TestCase):
    def test_results(self):
        self.assertEqual(port_twin.read_result("  OK Box_Open: 12 vs 12 instructions\n", "Box_Open"), ("matches", 0))
        self.assertEqual(port_twin.read_result("  XX Box_Open: 12 vs 14 instructions, 3 differ\n", "Box_Open")[1], 3)
        self.assertEqual(port_twin.read_result("  XX Other: 1 vs 1 instructions, 1 differ\n"
                                               "  draft Box_Open: 5 vs 5 instructions, 2 differ\n", "Box_Open")[1], 2)
        result, off = port_twin.read_result("  ?  Box_Open is under an #if that leaves it out of f2.netwk\n", "Box_Open")
        self.assertIsNone(off)
        self.assertTrue(result.startswith("absent"))
        result, off = port_twin.read_result("x.c:3: Error: undefined identifier 'gBox'\n", "Box_Open")
        self.assertEqual((result[:16], off), ("does not compile", None))
        result, _ = port_twin.read_result("#    File: x.c\n#   Error:     ^^^^\n#   undefined identifier 'gBox'\n", "Box_Open")
        self.assertIn("undefined identifier 'gBox'", result)


class Padding(unittest.TestCase):
    def test_padding(self):
        self.assertTrue(functions.padding([("nop", ""), ("nop", "")]))
        self.assertFalse(functions.padding([("jr", "$ra"), ("nop", "")]))         # an empty function is a function


if __name__ == "__main__":
    unittest.main()
