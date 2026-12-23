#!/usr/bin/env python3
"""Check tools/capcom_debug.py: reading a pack's types, a program's symbol table and code, the reads through a
parameter, how a layout fits them, and the code matcher's pairs.

    python3 -I tools/test_capcom_debug.py

Small made-up packs, programs and functions; no disc, no build and no pack files needed.
"""
import struct
import sys
import tempfile
import unittest
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
sys.path.insert(0, str(TOOLS))
import capcom_debug as cd  # noqa: E402
import donors  # noqa: E402

TYPES = """/* Types, prototypes and variables as the program's DWARF 1 debug information gives them. */

struct _job { /* size 0x10 */
    /* 0x0 */ signed int r_no;
    /* 0x4 */ char path[8];
    /* 0xC */ unsigned short port;
};

union @anon1 { /* size 0x8 */
    /* 0x0 */ unsigned long long u64;
    /* 0x0 */ float f[2];
};

/* ---- functions, by address ---- */

signed int McJobRun(struct _job *job, unsigned int mode); /* 0x00100000 E:\\jam\\jam\\srcps2\\mcact.c */
static void Idle(void); /* 0x00100040 E:\\jam\\jam\\src\\main.c */
"""
SYMBOLS = "address\tsize\tsection\tkind\tname\n0x00100000\t0x40\tmain\tfunc\tMcJobRun\n" \
          "0x00100040\t0x8\tmain\tfunc\tIdle\n0x00300000\t0x10\tmain\tdata\tgJob\n"

# instructions
LW_V0_0_A0 = 0x8C820000          # lw  $v0, 0x0($a0)
LHU_V1_C_S0 = 0x9603000C         # lhu $v1, 0xC($s0)
MOVE_S0_A0 = 0x00808025          # or  $s0, $a0, $zero
SB_ZERO_6_S0 = 0xA2000006        # sb  $zero, 0x6($s0)
LW_V0_4_A0 = 0x8C820004          # lw  $v0, 0x4($a0) (after a call: $a0 no longer the parameter)
ADDIU_A0 = 0x24040001            # addiu $a0, $zero, 1
JR_RA, NOP = 0x03E00008, 0x00000000


def jal(address):
    return 0x0C000000 | (address >> 2) & 0x3FFFFFF


def elf(functions, text_at=0x100000, extra=b""):
    """A little-endian MIPS ELF: one .text section holding `functions` ([(name, [words])]) one after another, then
    `extra` (data); a symbol table with a sized FUNC symbol per function."""
    code, symbols = b"", []
    for name, words in functions:
        symbols.append((name, text_at + len(code), 4 * len(words)))
        code += struct.pack(f"<{len(words)}I", *words)
    text = code + extra
    strtab = b"\0" + b"".join(n.encode() + b"\0" for n, _, _ in symbols)
    symtab = b"\0" * 16
    at = 1
    for name, value, size in symbols:
        symtab += struct.pack("<IIIBBH", at, value, size, 0x12, 0, 1)       # GLOBAL FUNC in section 1
        at += len(name) + 1
    shstr = b"\0.text\0.symtab\0.strtab\0.shstrtab\0"
    body = [text, symtab, strtab, shstr]
    offsets, place = [], 0x34
    for b in body:
        offsets.append(place)
        place += len(b)
    shoff = place
    sections = [(0,) * 10,
                (1, 1, 6, text_at, offsets[0], len(text), 0, 0, 4, 0),          # .text: PROGBITS, alloc + exec
                (7, 2, 0, 0, offsets[1], len(symtab), 3, 1, 4, 16),            # .symtab, its names in section 3
                (15, 3, 0, 0, offsets[2], len(strtab), 0, 0, 1, 0),
                (23, 3, 0, 0, offsets[3], len(shstr), 0, 0, 1, 0)]
    header = b"\x7fELF\x01\x01\x01" + b"\0" * 9 + struct.pack("<HHIIIIIHHHHHH", 2, 8, 1, text_at, 0, shoff, 0, 0x34,
                                                              0, 0, 40, len(sections), 4)
    return header + b"".join(body) + b"".join(struct.pack("<10I", *s) for s in sections)


class PackTypes(unittest.TestCase):
    def setUp(self):
        self.dir = tempfile.TemporaryDirectory()
        folder = Path(self.dir.name)
        (folder / "types.txt").write_text(TYPES)
        (folder / "symbols.tsv").write_text(SYMBOLS)
        self.pack = cd.Pack("test", folder)

    def tearDown(self):
        self.dir.cleanup()

    def test_prototypes(self):
        p = self.pack.protos["McJobRun"]
        self.assertEqual(p.params, [("struct _job *", "job"), ("unsigned int", "mode")])
        self.assertEqual((p.returns, p.address, p.static), ("signed int", 0x100000, False))
        self.assertEqual(self.pack.protos["Idle"].params, [])
        self.assertTrue(self.pack.protos["Idle"].static)

    def test_sizes_are_instructions(self):
        self.assertEqual(self.pack.sizes, {"McJobRun": 16, "Idle": 2})

    def test_struct_spans(self):
        (job,) = self.pack.layouts["_job"]
        self.assertEqual([(m.offset, m.name, m.span) for m in job.members], [(0, "r_no", 4), (4, "path", 8),
                                                                             (0xC, "port", 4)])
        self.assertEqual(job.members[1].type, "char [8]")

    def test_union_members_span_the_union(self):
        (u,) = self.pack.layouts["@anon1"]
        self.assertEqual([m.span for m in u.members], [8, 8])


class Reads(unittest.TestCase):
    def test_parameter_and_its_copy(self):
        got = cd.reads([LW_V0_0_A0, MOVE_S0_A0, LHU_V1_C_S0, SB_ZERO_6_S0, JR_RA, NOP])
        self.assertEqual(got[0], [(0, 4), (0xC, 2), (6, 1)])

    def test_a_call_ends_the_argument_register(self):
        got = cd.reads([MOVE_S0_A0, jal(0x100040), NOP, LW_V0_4_A0, LHU_V1_C_S0])
        self.assertEqual(got[0], [(0xC, 2)])         # $s0 survives the call, $a0 does not

    def test_a_write_ends_it(self):
        self.assertEqual(cd.reads([ADDIU_A0, LW_V0_0_A0]), {})


class Fits(unittest.TestCase):
    JOB = cd.Layout("struct", "_job", 0x10, [cd.Member(0, "signed int", "r_no", 4), cd.Member(4, "char [8]", "path", 8),
                                             cd.Member(0xC, "unsigned short", "port", 4)])

    def test_first_bytes_and_inside_an_array(self):
        self.assertEqual(cd.fits(self.JOB, [(0, 4), (6, 1), (0xC, 2)]), (3, 2))

    def test_outside_or_across_does_not_fit(self):
        self.assertEqual(cd.fits(self.JOB, [(0x10, 4), (2, 4), (0, 8)]), (0, 0))


class ProgramWithSymbols(unittest.TestCase):
    def test_functions_calls_and_texts(self):
        text_at = 0x100000
        caller = [0x3C040010, 0x24840020, jal(text_at + 0x18), NOP, JR_RA, NOP]    # lui/addiu $a0 -> the text
        callee = [JR_RA, NOP]
        image = elf([("Caller", caller), ("Callee", callee)], text_at, b"Saving...\0\0\0")
        with tempfile.TemporaryDirectory() as d:
            path = Path(d) / "x.elf"
            path.write_bytes(image)
            got = cd.elf_functions(path)
        self.assertEqual(sorted(got), ["Callee", "Caller"])
        self.assertEqual(got["Caller"].calls, {"Callee"})
        self.assertEqual(got["Caller"].strings, {"Saving..."})
        self.assertEqual((got["Caller"].address, got["Callee"].address), (text_at, text_at + 0x18))
        self.assertEqual(got["Callee"].words, [JR_RA, NOP])

    def test_not_an_elf(self):
        with tempfile.TemporaryDirectory() as d:
            path = Path(d) / "x.bin"
            path.write_bytes(b"\0" * 64)
            with self.assertRaises(SystemExit):
                cd.read_elf(path)


def func(name, words, calls=(), strings=(), address=0):
    return donors.Func(f"t:{name}", name, list(words), set(calls), set(strings), set(), address)


BODY = [0x27BDFFF0, 0xAFBF0000, 0x8C820000, 0x8C830004, 0x00431021, 0x8FBF0000, 0x03E00008, 0x27BD0010, 0x24420001,
        0x24420002]
OTHER = [0x3C020010, 0x34420001, 0x00021080, 0x10400003, 0x00000000, 0x03E00008, 0x00000000, 0x24020001, 0x24020002]


class CodeMatcher(unittest.TestCase):
    def test_the_same_code_pairs_and_proves(self):
        theirs = {"mcSave": func("mcSave", BODY, {"sceMcSync"}), "fxInit": func("fxInit", OTHER)}
        mine = {"main": {"func_00100000": func("func_00100000", BODY, {"sceMcSync"}, address=0x100000)}}
        (pair,) = cd.match_code(mine, theirs)
        self.assertEqual((pair.ours, pair.capcom, pair.confidence, pair.address), ("func_00100000", "mcSave", "high",
                                                                                   0x100000))
        self.assertIn("calls", pair.evidence)

    def test_two_of_ours_for_one_of_theirs_keeps_one(self):
        theirs = {"mcSave": func("mcSave", BODY)}
        mine = {"main": {"a": func("a", BODY, address=0x10), "b": func("b", BODY[:-1], address=0x20)}}
        got = cd.match_code(mine, theirs)
        self.assertEqual([p.ours for p in got], ["a"])

    def test_identical_donors_tie_and_prove_nothing(self):
        theirs = {"x": func("x", OTHER), "y": func("y", OTHER)}
        mine = {"main": {"f": func("f", OTHER, address=0x10)}}
        self.assertEqual(cd.match_code(mine, theirs), [])


if __name__ == "__main__":
    unittest.main(verbosity=1)
