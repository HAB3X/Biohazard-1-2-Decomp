#!/usr/bin/env python3
"""Check that tools/dev/difftest.py calls the same behaviour the same and catches a planted mistake.

    python3 -I tools/test_difftest.py

Small functions, written here as instructions, go through the interpreter on their own (this needs only clang). With the
disc's files and the Metrowerks compilers, a finished function of both games is also tested as it is, and again with a
mistake planted in a copy of its file.
"""
import shutil
import struct
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
ROOT = TOOLS.parent
sys.path.insert(0, str(TOOLS / "dev"))
import difftest  # noqa: E402

GAME = 0x00540000                                            # where the game's function is put
HELPER = GAME + 0x1000                                       # the function it calls
V0, A0, A1, T0, SP, RA = 2, 4, 5, 8, 29, 31
RETURN = [0x03E00008, 0]                                     # jr ra, and an empty delay slot
DOOR = ROOT / "src/game/rooms/door_init_slot_program.c"
DOOR_FUNCTION = "start_door_slot_program_from_zone"          # both games have it, finished


def immediate(op, rt, rs, number):
    return op << 26 | rs << 21 | rt << 16 | number & 0xFFFF


def addiu(rt, rs, number):
    return immediate(9, rt, rs, number)


def lw(rt, offset, rs):
    return immediate(35, rt, rs, offset)


def sw(rt, offset, rs):
    return immediate(43, rt, rs, offset)


def jal(address):
    return 3 << 26 | address >> 2


def add_s(fd, fs, ft):
    return 0x46000000 | ft << 16 | fs << 11 | fd << 6


def calling(address, argument):
    """A function that calls `address` with a0 = `argument` and returns what it gives."""
    return [addiu(SP, SP, -16), sw(RA, 0, SP), jal(address), addiu(A0, 0, argument), lw(RA, 0, SP), RETURN[0],
            addiu(SP, SP, 16)]


@unittest.skipUnless(shutil.which("clang"), "no clang here")
class Interpreter(unittest.TestCase):
    def compare(self, game, ours, parameters="s32 *a, s32 b", result=difftest.WORD, start=0, count=20):
        """The verdict, the first difference and the tally for two functions given as instructions."""
        table = (difftest.Prototype * 1)(difftest.Prototype(address=HELPER, result=difftest.WORD, int_args=1))
        code = struct.pack(f"<{len(ours)}I", *ours)
        linked = difftest.Linked({}, [(difftest.LOCAL, code)], [], difftest.LOCAL + len(code), [])
        # the helper reads a0; the space after it is empty
        loads = [(GAME, struct.pack(f"<{len(game)}I", *game)), (HELPER, struct.pack("<3I", *RETURN, 0))]
        setup = difftest.make_setup(loads, linked, table, game, 0, GAME, difftest.LOCAL + 4 * start, result)
        runs, _ = difftest.run_all(setup, difftest.Signature("s32", parameters), range(count))
        return difftest.judge(runs, {HELPER: "Helper"})[:3]

    def test_the_same_work_in_other_registers_agrees(self):
        game = [lw(V0, 4, A0), addiu(V0, V0, 5), sw(V0, 8, A0), *RETURN]
        ours = [lw(T0, 4, A0), addiu(T0, T0, 5), sw(T0, 8, A0), addiu(V0, T0, 0), *RETURN]
        self.assertEqual(self.compare(game, ours)[0], "agrees")

    def test_another_constant_differs(self):
        verdict, first, _ = self.compare([addiu(V0, 0, 5), sw(V0, 8, A0), *RETURN],
                                         [addiu(V0, 0, 6), sw(V0, 8, A0), *RETURN])
        self.assertEqual(verdict, "differs")
        self.assertIn("memory at", first)

    def test_a_pointer_a_little_off_differs(self):
        # read as floats, two addresses are both next to nothing: they must not pass as rounding
        verdict, first, _ = self.compare([addiu(V0, A0, 0), *RETURN], [addiu(V0, A0, 16), *RETURN])
        self.assertEqual(verdict, "differs")
        self.assertIn("result", first)

    def test_another_argument_or_call_differs(self):
        self.assertEqual(self.compare(calling(HELPER, 1), calling(HELPER, 1))[0], "agrees")
        self.assertIn("argument a0", self.compare(calling(HELPER, 1), calling(HELPER, 2))[1])
        self.assertIn("the game Helper, ours", self.compare(calling(HELPER, 1), calling(HELPER + 0x100, 1))[1])

    def test_our_own_helper_is_entered(self):
        helper = [addiu(V0, 0, 7), *RETURN]                  # static, and first in our file: not a call of the game's
        self.assertEqual(self.compare([addiu(V0, 0, 7), *RETURN], helper + calling(difftest.LOCAL, 1),
                                      start=len(helper))[0], "agrees")

    def test_a_sum_in_another_order_is_rounding(self):
        game = [add_s(0, 12, 13), add_s(0, 0, 14), *RETURN]
        ours = [add_s(0, 13, 14), add_s(0, 0, 12), *RETURN]
        # about 1 run in 50 rounds apart
        verdict, _, tally = self.compare(game, ours, "f32 a, f32 b, f32 c", difftest.FLOAT, count=200)
        self.assertEqual(verdict, "agrees")
        self.assertIn("floats rounded", tally)

    def test_an_unknown_instruction_cannot_be_told(self):
        vector = [0x4A0002FF, *RETURN]                       # vnop, for the vector unit
        verdict, why, _ = self.compare(vector, vector)
        self.assertEqual(verdict, "cannot tell")
        self.assertIn("4a0002ff", why)

    def test_a_loop_without_an_end_cannot_be_told(self):
        endless = [0x1000FFFF, 0]
        self.assertEqual(self.compare(endless, endless)[0], "cannot tell")
        self.assertIn("never ends", self.compare([addiu(V0, 0, 0), *RETURN], endless)[1])


def have_games():
    cc, _ = difftest._build.compiler_for(DOOR, "f1")
    return shutil.which("clang") and not difftest.drafts.missing_compiler(cc) and all(
        (ROOT / "asm" / v["elf"] / "game/text.s").exists() for v in difftest._build.VERSIONS.values())


@unittest.skipUnless(have_games(), "no asm/ or no Metrowerks compiler here")
class FinishedFunction(unittest.TestCase):
    def verdicts(self, change=None):
        """The tool's exit code and output for a copy of the door file, in both games."""
        text = DOOR.read_text()
        if change:
            self.assertEqual(text.count(change[0]), 1)       # or the mistake is not planted
            text = text.replace(*change)
        difftest.WORK.mkdir(parents=True, exist_ok=True)
        with tempfile.TemporaryDirectory(prefix="test-", dir=difftest.WORK) as own:
            copy = Path(own) / "door.c"
            copy.write_text(text)
            for game in ("f1", "f2"):
                r = subprocess.run([sys.executable, "-I", str(TOOLS / "dev/difftest.py"), f"{game}.game", "--file",
                                    str(copy), "--function", DOOR_FUNCTION], cwd=ROOT, capture_output=True, text=True)
                yield r.returncode, r.stdout + r.stderr

    def test_as_it_is_it_agrees(self):
        for code, said in self.verdicts():
            self.assertEqual(code, 0, said)
            self.assertIn("1 agree, 0 differ, 0 cannot tell", said)

    def test_a_planted_constant_is_caught(self):
        for code, said in self.verdicts(("s->prog = 0x1C;", "s->prog = 0x1D;")):
            self.assertEqual(code, 1, said)
            self.assertIn("0 agree, 1 differ", said)

    def test_a_missing_call_is_caught(self):
        for code, said in self.verdicts(("        bind_model_slot_to_pose(model, &s->pose);", "")):
            self.assertEqual(code, 1, said)
            self.assertIn("the game bind_model_slot_to_pose, ours no more calls", said)


if __name__ == "__main__":
    unittest.main()
