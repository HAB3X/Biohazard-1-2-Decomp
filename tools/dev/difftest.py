#!/usr/bin/env python3
"""Does a draft do what the game's own function does? Run both on the same made-up memory and compare.

    python3 -I tools/dev/difftest.py                                 # every draft (#ifdef NON_MATCHING) of both games
    python3 -I tools/dev/difftest.py f1.game --file src/.../moth.c   # one program, one file
    python3 -I tools/dev/difftest.py --function Moth_Land -v         # one function, with the code around the difference
    python3 -I tools/dev/difftest.py f1.game --matching --sample 100 # finished functions, which must agree: a test of
                                                                     # this tool

Each function runs many times (-n), every time with other arguments, memory and results of the functions it calls. Those
are not entered: they are written down and answered with a made-up number. What must be the same is the calls and their
arguments, the memory written, and the result. A line for each function says

    agrees       every run that could be compared was the same
    differs      in how many runs, and the first difference
    cannot tell  no run could be compared, and why

THE ANSWER IS A LEAD, NOT A VERDICT, and it never counts as a match (only tools/build.py says what matches):
  - "differs" can be a false alarm. The memory is random, so a run can hold what the game never has: a switch value that
    does not exist, two pointers to one place, a loop with no end. Read the code at the difference (-v).
  - "agrees" speaks only for the code that ran: the share of the original's instructions that did is at the end of the
    line. Not compared: arguments after the eighth, the order of writes, what a function reads, writes to our own data.
  - "floats rounded" says that some numbers were equal only to about five digits, as when a sum is added up in another
    order.

It needs your disc's files (orig/), configure.py's output (asm/), the compilers and clang. What it writes holds game
code and goes to build/difftest/. The interpreter is difftest.c.

After tools/dev/difftest.py of the original Outbreak decomp project (CC0), rewritten for this project.
"""
import argparse
import collections
import contextlib
import ctypes
import fcntl
import importlib
import os
import random
import re
import shutil
import struct
import subprocess
import sys
import tempfile
import threading
from concurrent.futures import ThreadPoolExecutor
from functools import cache
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent))
import build as _build  # noqa: E402
import csource  # noqa: E402
import eegcc  # noqa: E402
import folders  # noqa: E402
import survey  # noqa: E402
import yaml  # noqa: E402

trying = importlib.import_module("try")                      # tools/try.py: its compiler call
ROOT = csource.ROOT
WORK = ROOT / "build" / "difftest"
ONE_AT_A_TIME = threading.Lock()                             # ee-gcc runs in one VM: two at once lose their output
WORKERS = 4                                                  # the machine is shared
LOCAL = 0x0A000000                                           # difftest.c has the same numbers
POINTERS = 0x01000000
ARGS, TRAIL = 8, 12
MAX_STEPS = 60000
# The programs that are in memory together with each one, the first loaded first. Calls between them have addresses.
TOGETHER = {
    "main": ("main", "submain", "game", "single"),
    "submain": ("main", "submain", "game", "single"),
    "game": ("main", "submain", "game", "single"),
    "single": ("main", "submain", "game", "single"),
    "netaq": ("main", "submain", "game", "netaq"),
    "demo": ("main", "submain", "demo", "single"),
    "netwk": ("main", "submain", "netwk", "nethttp"),
    "nethttp": ("main", "submain", "netwk", "nethttp"),
    "netdnas": ("main", "submain", "netwk", "netdnas"),
    "insdnas": ("main", "submain", "netwk", "insdnas"),
}

# ---- what difftest.c takes and gives ----

WORD, SIGNED_BYTE, BYTE, SIGNED_HALF, HALF, LONG, FLOAT, NOTHING = range(8)
SAME, DIFFERS, NOT_COMPARABLE = range(3)
OTHER_CALL, OTHER_ARGUMENT, OTHER_BUFFER, OTHER_MEMORY, OTHER_RESULT, OTHER_END = range(1, 7)
ENDINGS = ("runs", "returns", "stops at a break", "never ends", "meets an unknown instruction")
u32, s32 = ctypes.c_uint32, ctypes.c_int32


class Segment(ctypes.Structure):
    _fields_ = [("address", u32), ("size", u32), ("bytes", ctypes.c_char_p)]


class Prototype(ctypes.Structure):
    _fields_ = [("address", u32), ("variadic", s32), ("result", s32), ("int_args", s32), ("float_args", s32),
                ("kinds", s32 * ARGS), ("sizes", s32 * ARGS)]


class SmallData(ctypes.Structure):
    _fields_ = [("pc", u32), ("address", u32)]


class Setup(ctypes.Structure):
    _fields_ = [("segments", ctypes.POINTER(Segment)), ("segment_count", s32),
                ("prototypes", ctypes.POINTER(Prototype)), ("prototype_count", s32),
                ("small_data", ctypes.POINTER(SmallData)), ("small_data_count", s32),
                ("constants", ctypes.POINTER(u32)), ("constant_count", s32),
                ("gp", u32), ("start", u32), ("end", u32), ("our_start", u32), ("our_end", u32),
                ("result", s32), ("max_steps", s32)]


class Jump(ctypes.Structure):
    _fields_ = [("pc", u32), ("target", u32), ("v0", u32), ("calls", u32)]


class Report(ctypes.Structure):
    _fields_ = [("verdict", s32), ("what", s32), ("rounded", s32), ("index", u32), ("callee", u32), ("our_callee", u32),
                ("argument", s32), ("word", s32), ("value", u32), ("our_value", u32), ("pc", u32), ("our_pc", u32),
                ("ended", s32), ("our_ended", s32), ("unsupported", u32), ("calls", s32), ("our_calls", s32),
                ("jumps", s32), ("our_jumps", s32), ("trail", Jump * TRAIL), ("our_trail", Jump * TRAIL)]


@cache
def interpreter():
    """difftest.c, compiled for this computer when it changed."""
    source, library = Path(__file__).with_suffix(".c"), WORK / "difftest.so"
    WORK.mkdir(parents=True, exist_ok=True)
    with (WORK / "difftest.lock").open("w") as lock:         # several of these tools can start at once
        fcntl.flock(lock, fcntl.LOCK_EX)
        if not library.exists() or library.stat().st_mtime < source.stat().st_mtime:
            made = library.with_suffix(".new")
            _build.run([clang(), "-O2", "-shared", "-fPIC", "-fno-strict-aliasing", "-ffp-contract=off", "-o", made,
                        source, "-lm"])
            os.replace(made, library)
    loaded = ctypes.CDLL(str(library))
    loaded.compare.argtypes = [ctypes.POINTER(Setup), u32, ctypes.POINTER(u32), ctypes.POINTER(ctypes.c_float),
                               ctypes.c_char_p, ctypes.POINTER(Report)]
    loaded.compare.restype = None
    return loaded


def clang():
    return shutil.which("clang") or sys.exit("difftest: clang is missing (it compiles the interpreter and sizes types)")


# ---- the game's side ----

DATA_LABEL = re.compile(r"^[a-z]*label (\w+)\n\s*/\* (?:[0-9A-F]+ )?([0-9A-F]{8})\b", re.M)
AUTO = re.compile(r"^(\w+) = (0x[0-9A-Fa-f]+);", re.M)


def missing_compiler(cc):
    if eegcc.is_eegcc(cc):
        return sys.platform == "darwin" and not shutil.which("limactl")
    return not (ROOT / "tools/compilers" / cc / "mwccps2.exe").exists()


def without_padding(words):
    """A function's instructions less the empty ones that only fill the space up to the next function."""
    while len(words) > 1 and words[-1] == 0 and not trying.is_jump(words[-2]):
        words.pop()
    return words


class Program:
    """One program of one game, as configure.py split it."""

    def __init__(self, label):
        self.label = label
        self.game, _, self.name = label.partition(".")
        self.elf = _build.VERSIONS[self.game]["elf"]
        asm = ROOT / "asm" / self.elf / self.name
        if not asm.exists():
            sys.exit(f"{asm.relative_to(ROOT)} is missing: run configure.py with your disc first")
        config = yaml.safe_load((ROOT / "config" / self.elf / f"{self.name}.yaml").read_text())
        self.functions, self.words = {}, {}
        for listing in _build.text_files(_build.load_segments(config, asm)):
            for address, name, piece in _build.split_text(listing)[1]:
                self.functions[name] = address
                self.words[name] = without_padding([int.from_bytes(bytes.fromhex(word), "little")
                                                    for _, word in trying.LINE.findall(piece)])
        self.data = {name: int(address, 16) for part in sorted((asm / "data").glob("*.s"))
                     for name, address in DATA_LABEL.findall(part.read_text())}
        for auto in ("undefined_syms_auto_path", "undefined_funcs_auto_path"):   # the link reads them too
            listed = ROOT / config["options"][auto]
            for name, address in AUTO.findall(listed.read_text()) if listed.exists() else ():
                self.data.setdefault(name, int(address, 16))
        self.known = _build.symbol_lists(label)
        self.gp = config["options"]["gp_value"]
        self.loads = self._loads((ROOT / config["options"]["target_path"]).read_bytes())

    def _loads(self, data):
        """[(address, bytes)] the program puts in memory."""
        if self.name == "main":
            return [(p["vaddr"], data[p["offset"]:p["offset"] + p["filesz"]]) for p in survey.parse_elf(data)["phdrs"]
                    if p["type"] == survey.PT_LOAD and p["filesz"]]
        return [(survey.parse_mwo3(data)["load"], data)]

    def address(self, name, shared):
        """Where the game has what the C calls `name`; None when no list says."""
        if name in self.functions:
            return self.functions[name]
        found = _build.resolve_data_sym(name, self.known, shared, self.game)
        return self.data.get(name) if found is None else found


@cache
def program(label):
    return Program(label)


@cache
def names_at(label):
    """{address: function} of all the programs in memory with this one."""
    game, _, name = label.partition(".")
    out = {}
    for other in TOGETHER[name]:
        if f"{game}.{other}" in all_programs():
            out |= {address: n for n, address in program(f"{game}.{other}").functions.items()}
    return out


@cache
def all_programs():
    return [f"{game}.{name}" for name in TOGETHER for game in folders.games_with(name)]


@cache
def segments(label):
    game, _, name = label.partition(".")
    return [load for other in TOGETHER[name] for load in program(f"{game}.{other}").loads]


def constants(words):
    """The numbers a function compares or masks with, and a few beside them: made-up memory full of them runs more of
    its branches."""
    out, base = [0, 1], 0
    for w in words:
        op, rs, rt, immediate = w >> 26, w >> 21 & 31, w >> 16 & 31, ((w & 0xFFFF) ^ 0x8000) - 0x8000
        if op in (8, 9, 13) and rs == 0:                     # a number put in a register
            out.append(immediate)
        elif op == 9 and rs != 29 and rt != 29 and immediate < 0:
            base = -immediate                                # a switch takes its first case's number off
        elif op == 12:                                       # andi
            out.append(w & 0xFFFF)
        elif op in (10, 11):                                 # slti, sltiu
            out += [immediate, immediate - 1, immediate + 1]
            if op == 11 and 0 < immediate <= 64:             # the number of cases of a switch
                out += [base + i for i in range(immediate)]
            base = 0
    return [n & 0xFFFFFFFF for n in dict.fromkeys(out)]


# ---- what the C says of a function ----

KINDS = {"void": NOTHING, "s8": SIGNED_BYTE, "char": SIGNED_BYTE, "signed char": SIGNED_BYTE, "u8": BYTE,
         "unsigned char": BYTE, "s16": SIGNED_HALF, "short": SIGNED_HALF, "u16": HALF, "unsigned short": HALF,
         "f32": FLOAT, "float": FLOAT, "s64": LONG, "u64": LONG, "long long": LONG, "unsigned long long": LONG,
         "f64": LONG, "double": LONG, "u128": LONG}
NOT_THE_TYPE = re.compile(r"\b(?:const|volatile|static|inline|extern|register|struct|union|enum|__inline)\b")
PARAMETER = re.compile(r"(?P<type>\w[\w ]*?)\s*(?P<stars>\**)\s*(?P<name>\w+)?\s*(?P<sizes>(?:\[\w*\])*)")
DECLARATION = re.compile(r"(?:^|(?<=[;}]))\s*(?P<returns>[A-Za-z_][\w \t*]*?[ \t*])(?P<name>\w+)\s*"
                         r"\((?P<params>[^;{}]*)\)\s*;", re.M)
Signature = collections.namedtuple("Signature", "returns params")    # as the C spells them


def split_parameters(params):
    out, depth, word = [], 0, ""
    for c in " ".join(params.split()) + ",":
        depth += (c in "([") - (c in ")]")
        if c == "," and depth == 0:
            out.append(word.strip())
            word = ""
        else:
            word += c
    return [p for p in out if p and p != "void"]


def parameter(text):
    """(kind, what sizeof says how many bytes are behind it: a type, a number, or None) of one parameter."""
    m = PARAMETER.fullmatch(" ".join(NOT_THE_TYPE.sub(" ", text).split()))
    if not m:
        return WORD, None                                    # a function pointer
    words, name = m["type"], m["name"] or ""
    if name in ("char", "short", "int", "long"):             # no name given: `unsigned char`
        words, name = f"{words} {name}", ""
    if m["stars"] or m["sizes"]:
        inner = m["sizes"].split("]", 1)[1] if m["sizes"].startswith("[]") else m["sizes"]
        if len(m["stars"]) > 1 or words == "void":
            return WORD, 4
        if words in ("f32", "float") and not inner:          # its length is not said: a matrix by its name, or a vector
            return WORD, 64 if re.fullmatch(r"m\d?|mtx\d?|mat\d?|\w*matrix\w*", name, re.I) else 12
        return WORD, words + inner
    return KINDS.get(words, WORD), None


def result_kind(returns):
    return WORD if "*" in returns else KINDS.get(" ".join(NOT_THE_TYPE.sub(" ", returns).split()), WORD)


@cache
def definitions(game):
    """{function: Signature} of every function the project has in C for a game. A finished one goes before a draft."""
    out, unfinished = {}, {}
    for path, text in csource.project_files().items():
        if path.endswith(".c") and folders.owner(path) in (folders.BOTH, game):
            for f in csource.parse(path, text, game).functions:
                (unfinished if f.draft else out)[f.name] = Signature(f.returns, f.params)
    return unfinished | out


class View:
    """What a C file, with its headers, declares."""

    def __init__(self, text, folder, game):
        self.text = text
        self.command = [clang(), "-target", "mips64el-none-elf", "-mabi=n32", "-w", "-nostdinc", "-Iinclude",
                        f"-I{folder}", f"-DVERSION_{game.upper()}", "-DNON_MATCHING", "-x", "c"]
        whole = self._clang(["-E", "-P"], text).stdout
        self.declared = {m["name"]: Signature(m["returns"], m["params"]) for m in DECLARATION.finditer(whole)}

    def _clang(self, flags, text):
        # its exit status is not asked: it does not know all that the game's compiler takes, and reads on past that
        return subprocess.run([*self.command, *flags, "-"], input=text, cwd=ROOT, capture_output=True, text=True,
                              errors="surrogateescape")

    def sizes(self, types):
        """{type: its size in bytes} of the types the file knows."""
        types = sorted(types)
        asked = "".join(f'_Static_assert(sizeof({t}) == -1, "");\n' for t in types)
        said = self._clang(["-fsyntax-only", "-ferror-limit=0"], f'{self.text}\n#line 1 "sizes"\n{asked}').stderr
        return {types[int(line) - 1]: int(size)
                for line, size in re.findall(r"^sizes:(\d+):\d+: note: expression evaluates to '(\d+) ==", said, re.M)}


def prototypes(callees, view, game):
    """The table of what is known of the functions in {name: address}, for difftest.c."""
    known = {}
    for name, address in callees.items():
        said = definitions(game).get(name) or view.declared.get(name)
        if said and said.params.strip():                     # `f()` says nothing about its arguments
            known[address] = said
    parameters = {a: [parameter(p) for p in split_parameters(s.params) if p != "..."] for a, s in known.items()}
    sizes = view.sizes({size for ps in parameters.values() for _, size in ps if isinstance(size, str)})
    table = (Prototype * len(known))()
    for entry, address in zip(table, sorted(known)):
        ints = [(kind, size) for kind, size in parameters[address] if kind != FLOAT]
        entry.address, entry.result = address, result_kind(known[address].returns)
        entry.variadic = "..." in known[address].params
        entry.int_args, entry.float_args = min(ARGS, len(ints)), min(ARGS, len(parameters[address]) - len(ints))
        for i, (kind, size) in enumerate(ints[:ARGS]):
            entry.kinds[i], entry.sizes[i] = kind, sizes.get(size, 4) if isinstance(size, str) else size or 0
    return table


# ---- our side ----

Linked = collections.namedtuple("Linked", "functions segments small_data end missing")
R_MIPS_32, STT_FUNC, STT_SECTION, SHT_SYMTAB, SHT_NOBITS, SHT_REL, SHF_ALLOC = 2, 2, 3, 2, 8, 9, 2


def link(data, address_of):
    """Load an object file at LOCAL. address_of(name) says where the game has a name; what it does not know and the file
    has itself, such as a static helper or a string, is the file's own. Returns the functions {name: address}, the
    loaded [(address, bytes)], where small data is reached [(pc, address)], the end, and names with no address
    [(where it is used, name)]."""
    sections = survey.parse_elf(data)["shdrs"]
    placed, contents, at = {}, {}, LOCAL
    for i, s in enumerate(sections):
        if s["type"] in (1, SHT_NOBITS) and s["flags"] & SHF_ALLOC:
            at = (at + 63) & ~63
            placed[i] = at
            contents[i] = bytearray(s["size"] if s["type"] == SHT_NOBITS else data[s["offset"]:s["offset"] + s["size"]])
            at += s["size"]
    table = next(s for s in sections if s["type"] == SHT_SYMTAB)
    strings = sections[table["link"]]["offset"]
    symbols = []
    for k in range(table["size"] // 16):
        name, value, _, info, _, section = struct.unpack_from("<IIIBBH", data, table["offset"] + k * 16)
        start = strings + name
        symbols.append((data[start:data.index(b"\0", start)].decode("latin1"), value, info & 15, section))
    functions = {name: placed[section] + value for name, value, kind, section in symbols
                 if kind == STT_FUNC and section in placed}
    within = collections.defaultdict(list)                   # {section: [(offset, name)]}
    for name, value, kind, section in symbols:
        if name and kind != STT_SECTION and section in placed:
            within[section].append((value, name))
    small_data, missing = [], []

    def address(symbol, addend, where):
        """Where a reference to symbol + addend goes: to the game's own copy of the thing, if the game has it."""
        name, value, kind, section = symbol
        is_code = section in placed and sections[section]["flags"] & survey.SHF_EXECINSTR
        if section in placed and (kind == STT_SECTION or is_code):   # ee-gcc names only the section: find the thing
            at = value + addend
            start, name = max((s for s in within[section] if s[0] <= at), default=(0, ""))
            found = address_of(name) if not is_code or at == start else None      # a switch's case is in our code
            return placed[section] + at if found is None else found + at - start
        if (found := address_of(name)) is not None:
            return found + addend
        if section in placed:
            return placed[section] + value + addend
        missing.append((where, name))
        return 0

    for s in sections:
        if s["type"] != SHT_REL or s["info"] not in placed:
            continue
        code, base, waiting, highs = contents[s["info"]], placed[s["info"]], [], {}
        for k in range(s["size"] // 8):
            offset, info = struct.unpack_from("<II", data, s["offset"] + k * 8)
            symbol, kind, where = symbols[info >> 8], info & 0xFF, base + offset
            word, = struct.unpack_from("<I", code, offset)
            low = ((word & 0xFFFF) ^ 0x8000) - 0x8000
            if kind == R_MIPS_32:
                word = address(symbol, word, where) & 0xFFFFFFFF
            elif kind == trying.R_MIPS_26:
                word = word & 0xFC000000 | address(symbol, (word & 0x3FFFFFF) << 2, where) >> 2 & 0x3FFFFFF
            elif kind == trying.R_MIPS_HI16:                 # its low half comes later, and carries into it
                waiting.append((offset, symbol))
                highs[symbol] = (word & 0xFFFF) << 16
                continue
            elif kind == trying.R_MIPS_LO16:
                if symbol not in highs:
                    sys.exit(f"difftest: a %lo of {symbol[0]} with no %hi, at {where:#x}")
                to = address(symbol, highs[symbol] + low, where)
                for high_offset, _ in [w for w in waiting if w[1] == symbol]:
                    high, = struct.unpack_from("<I", code, high_offset)
                    struct.pack_into("<I", code, high_offset, high & 0xFFFF0000 | to + 0x8000 >> 16 & 0xFFFF)
                waiting = [w for w in waiting if w[1] != symbol]
                word = word & 0xFFFF0000 | to & 0xFFFF
            elif kind in (trying.R_MIPS_GPREL16, trying.R_MIPS_LITERAL):
                small_data.append((where, address(symbol, low, where) & 0xFFFFFFFF))   # our own is out of gp's reach
            else:
                sys.exit(f"difftest: relocation type {kind} of {symbol[0]} is not handled")
            struct.pack_into("<I", code, offset, word)
        if waiting:
            sys.exit(f"difftest: a %hi with no %lo, at {base + waiting[0][0]:#x}")
    return Linked(functions, [(placed[i], bytes(c)) for i, c in contents.items() if c], sorted(small_data), at, missing)


def compiled(text, path, game, names):
    """[(object file, {names it is for})] of a C file with its drafts, and {name: what the compiler said}. When the file
    does not compile with all its drafts in, each is compiled alone."""
    cc, flags = _build.compiler_for(path, game)
    flags = f"{flags} -DVERSION_{game.upper()} -I{path.parent}"

    def one(source, more=""):
        with tempfile.TemporaryDirectory(prefix="cc-", dir=WORK) as own:
            alone, out = Path(own) / "draft.c", Path(own) / "draft.o"
            alone.write_text(source, errors="surrogateescape")
            with ONE_AT_A_TIME if eegcc.is_eegcc(cc) else contextlib.nullcontext():
                errors = trying.compile_errors(alone, cc, flags + more, out)
            return (None, errors) if errors else (out.read_bytes(), "")

    drafted = csource.CFile("", text, game).drafts
    whole, errors = one(text, f" {trying.DRAFTS_ON}" if drafted else "")
    if whole:
        return [(whole, set(names))], {}
    out, failed = [], dict.fromkeys(names, errors)
    for start, end in drafted:
        if inside := {n for n in names if re.search(rf"\b{re.escape(n)}\b", text[start:end])}:
            made, errors = one(csource.one_draft(text, start))
            if made:
                out.append((made, inside))
                failed = {n: why for n, why in failed.items() if n not in inside}
            else:
                failed |= dict.fromkeys(inside, errors)
    return out, failed


# ---- comparing ----

Answer = collections.namedtuple("Answer", "game address name file verdict first share runs detail")


def made_up_arguments(signature, seed, start):
    """The eight numbers and eight floats a run passes, by the kinds of the function's parameters."""
    rng = random.Random(seed * 7919 + start)
    ints = [rng.choice([0, 1, 2, 3, rng.randrange(256), rng.randrange(65536)]) for _ in range(ARGS)]
    floats = [rng.choice([0.0, 1.0, 0.5, -1.0, rng.uniform(-300, 300), rng.uniform(0, 30)]) for _ in range(ARGS)]
    at = 0
    for text in split_parameters(signature.params if signature else ""):
        kind, size = parameter(text)
        if kind == FLOAT:
            continue
        if at == ARGS:
            break
        if size is not None:
            ints[at] = POINTERS + rng.randrange(0x40000) * 16
        elif kind == SIGNED_BYTE:
            ints[at] = ((ints[at] & 0xFF) ^ 0x80) - 0x80
        elif kind == BYTE:
            ints[at] &= 0xFF
        elif kind == SIGNED_HALF:
            ints[at] = ((ints[at] & 0xFFFF) ^ 0x8000) - 0x8000
        elif rng.random() < 0.2 and kind != HALF:
            ints[at] = -ints[at]
        at += 1
    return (u32 * ARGS)(*(n & 0xFFFFFFFF for n in ints)), (ctypes.c_float * ARGS)(*floats)


def as_array(kind, items):
    return (kind * max(1, len(items)))(*items)


def make_setup(loads, linked, table, words, gp, start, our_start, result):
    """The Setup for one function: the game's `words` at `start` in `loads`, ours at our_start in `linked`."""
    tested = constants(words)
    return Setup(segments=as_array(Segment, [Segment(a, len(b), b) for a, b in [*loads, *linked.segments]]),
                 segment_count=len(loads) + len(linked.segments), prototypes=table, prototype_count=len(table),
                 small_data=as_array(SmallData, [SmallData(*s) for s in linked.small_data]),
                 small_data_count=len(linked.small_data), constants=as_array(u32, tested), constant_count=len(tested),
                 gp=gp, start=start, end=start + 4 * len(words), our_start=our_start, our_end=linked.end, result=result,
                 max_steps=MAX_STEPS)


def run_all(setup, signature, seeds):
    """[(seed, Report)] of the runs, and the share of the game's instructions they ran."""
    covered = ctypes.create_string_buffer((setup.end - setup.start) // 4)
    out = []
    for seed in seeds:
        report = Report()
        ints, floats = made_up_arguments(signature, seed, setup.start)
        interpreter().compare(ctypes.byref(setup), seed, ints, floats, covered, ctypes.byref(report))
        out.append((seed, report))
    return out, 1 - covered.raw.count(0) / len(covered.raw)


def shown(value):
    """A word as hex, and as a float when it looks like one."""
    number, = struct.unpack("<f", struct.pack("<I", value))
    return f"{value:#x}" + (f" ({number:.6g})" if 1e-6 < abs(number) < 1e9 else "")


def first_difference(seed, r, names):
    def called(address):
        return names.get(address, f"{address:#x}") if address else "no more calls"

    sides = f"the game {shown(r.value)}, ours {shown(r.our_value)}"
    register = f"{'a' if r.argument < 4 else 't'}{r.argument % 4}" if r.argument < ARGS else f"f{r.argument + 4}"
    call = f"call {r.index + 1}, to {called(r.callee)}"
    return f"run {seed}: " + {
        OTHER_CALL: f"call {r.index + 1}: the game {called(r.callee)}, ours {called(r.our_callee)} "
                    f"({r.calls} and {r.our_calls} calls)",
        OTHER_ARGUMENT: f"{call}: argument {register}: {sides}",
        OTHER_BUFFER: f"{call}: what {register} points to, at +{r.word * 4:#x}: {sides}",
        OTHER_MEMORY: f"memory at {r.index:#x}: {sides}",
        OTHER_RESULT: f"result: {sides}",
        OTHER_END: f"the game {ENDINGS[r.ended]}, ours {ENDINGS[r.our_ended]}",
    }[r.what]


def judge(runs, names):
    """(verdict, the first difference or the reason, how many runs agreed of those compared, the run to look at)"""
    agreed = [r for _, r in runs if r.verdict == SAME]
    differing = [(seed, r) for seed, r in runs if r.verdict == DIFFERS]
    tally = f"{len(agreed)} of {len(agreed) + len(differing)} runs agree"
    if len(runs) > len(agreed) + len(differing):
        tally += f", {len(runs) - len(agreed) - len(differing)} could not be compared"
    if any(r.rounded for r in agreed):
        tally += ", floats rounded"
    if differing:
        seed, r = min(differing, key=lambda d: d[1].what == OTHER_END)       # one with no end says the least
        return "differs", first_difference(seed, r, names), tally, (seed, r)
    if agreed:
        return "agrees", "", tally, None
    unknown = {r.unsupported for _, r in runs if r.unsupported}
    why = (f"the interpreter does not know the instruction {', '.join(f'{w:08x}' for w in sorted(unknown))}" if unknown
           else "no run ends: a loop that needs more than made-up memory")
    return "cannot tell", why, tally, None


def disassembled(loads, pc, before=8, after=3):
    """The instructions around pc, with an arrow at it."""
    for start, data in reversed(loads):
        if start <= pc < start + len(data):
            first = max(start, pc - 4 * before)
            with tempfile.NamedTemporaryFile(dir=WORK, suffix=".dis") as f:
                f.write(data[first - start:pc + 4 * after - start])
                f.flush()
                said = _build.run([f"{_build.CROSS}objdump", "-D", "-b", "binary", "-m", "mips:5900", "-EL",
                                   f"--adjust-vma={first:#x}", "--no-show-raw-insn", f.name])
            lines = re.findall(r"^\s*([0-9a-f]+):\t(.*)$", said, re.M)
            return "\n".join(f"      {'>' if int(a, 16) == pc else ' '} {a}  {' '.join(i.split())}" for a, i in lines)
    return f"        {pc:#x} is in no program"


def details(loads, linked, r):
    """Both sides at a difference: the code, and the last jumps with v0 and the number of calls so far."""
    out = []
    for who, pc, trail, count in (("the game", r.pc, r.trail, r.jumps), ("ours", r.our_pc, r.our_trail, r.our_jumps)):
        jumps = "  ".join(f"{j.pc:x}>{j.target:x} v0={j.v0:x} c{j.calls}" for j in trail[:count])
        out.append(f"    {who}:\n{disassembled([*loads, *linked.segments], pc)}\n      last jumps: {jumps}")
    return "\n".join(out)


def names_given(text, game):
    """{name in the C: name in the game's lists} from lines such as `#define Moth_Land func_005B47E0`."""
    other_game = csource.CFile("", text, game).with_drafts[0]
    return {m[1]: m[2] for m in re.finditer(r"(?m)^[ \t]*#[ \t]*define[ \t]+(\w+)[ \t]+(\w+)[ \t]*(?:/\*.*)?$", text)
            if not csource.inside(other_game, m.start())}


def test_file(job):
    """[Answer] for the functions `names` of one C file, for one program."""
    path, label, names, seeds, verbose = job
    here = program(label)
    text = path.read_text(errors="surrogateescape")
    rel = path.relative_to(ROOT).as_posix()
    shared = folders.owner(path.name) == folders.BOTH
    view = View(text, path.parent, here.game)
    own = {f.name: Signature(f.returns, f.params) for f in csource.CFile(rel, text, here.game).functions}
    spelt = names_given(text, here.game)
    out = []

    def answer(name, verdict, first, share="", runs="", detail=""):
        at = here.functions.get(spelt.get(name, name))
        out.append(Answer(here.game, f"{at:08X}" if at else "-", name, rel, verdict, first, share, runs, detail))

    objects, failed = compiled(text, path, here.game, names)
    for name, why in failed.items():
        said = next((line for line in why.splitlines() if "Error" in line and re.search(r"\w", line.split("Error:")[-1])
                     and "Compiler:" not in line), why.splitlines()[-1])
        answer(name, "cannot tell", f"does not compile: {' '.join(said.lstrip('# ').split())}")
    for data, wanted in objects:
        linked = link(data, lambda name: here.address(name, shared))
        at_address = names_at(label)
        present = [n for n in names if n in wanted]
        callees = {n: a for n in linked.functions | view.declared if (a := here.address(n, shared)) is not None}
        for name in present:                                 # and what only the game's function calls
            words = here.words.get(spelt.get(name, name), ())
            targets = [(w & 0x3FFFFFF) << 2 for w in words if w >> 26 in (2, 3)]
            callees |= {at_address[t]: t for t in targets if t in at_address}
        table = prototypes(callees, view, here.game)
        for name in present:
            symbol = spelt.get(name, name)
            if symbol not in here.words:
                answer(name, "cannot tell", f"{label} has no function of this name")
                continue
            if symbol not in linked.functions:
                answer(name, "cannot tell", "the compiler leaves it out (static or inline)")
                continue
            ours = linked.functions[symbol]
            following = min((a for a in linked.functions.values() if a > ours), default=linked.end)
            if lost := {n for where, n in linked.missing if ours <= where < following}:
                answer(name, "cannot tell", f"it uses {', '.join(sorted(lost))}, which neither the game's lists nor "
                                            "the file has (a macro whose header is not included?)")
                continue
            words, start = here.words[symbol], here.functions[symbol]
            setup = make_setup(segments(label), linked, table, words, here.gp, start, ours,
                               result_kind(own[name].returns))
            runs, share = run_all(setup, own[name], seeds)
            verdict, first, tally, shown_run = judge(runs, at_address)
            detail = details(segments(label), linked, shown_run[1]) if verbose and shown_run else ""
            answer(name, verdict, first, f"{share:.0%}", tally, detail)
    return out


# ---- which functions ----

def choose(args):
    """[(file, program label, [functions])] to test."""
    if args.file:
        files = [f.resolve() for f in args.file]
        if lost := [f for f in files if not f.is_file()]:
            sys.exit(f"difftest: there is no file {lost[0]}")
    else:
        files = [ROOT / p for p, text in csource.project_files().items()
                 if p.endswith(".c") and not p.startswith("include/")
                 and (args.matching or args.function or any(d in text for d in csource.DRAFT))]
    out = []
    for path in files:
        if any(path.is_relative_to(folder) for folder in (folders.SRC, folders.LIBRARIES)):
            owner = folders.built_for(path)
            games = csource.GAMES if owner == folders.BOTH else [owner]
            labels = [f"{game}.{folders.program_of(path)}" for game in games]
        elif len(args.targets) == 1:                         # a scratch file says nothing about its program
            labels = args.targets
        else:
            sys.exit(f"difftest: {path.name} is not in src/ or libraries/: name its program, such as f1.game")
        text = path.read_text(errors="surrogateescape")
        for label in labels:
            game, _, name = label.partition(".")
            if args.targets and label not in args.targets:
                continue
            # a static or inline one is tested inside the functions that use it, unless the game has it by itself
            spelt = names_given(text, game)
            found = [f for f in csource.parse(path.relative_to(ROOT).as_posix(), text, game).functions
                     if not re.search(r"\b(?:static|inline)\b", f.returns)
                     or spelt.get(f.name, f.name) in program(label).functions]
            if args.function:
                names = [f.name for f in found if f.name in args.function]
            elif args.matching:
                here = program(label)
                names = [f.name for f in found if not f.draft and f.name in here.words
                         and not trying.not_used(label, here.elf, name, f.name)]
            else:
                names = [f.name for f in found if f.draft and not other_games(f.name, label, labels)]
            if names := list(dict.fromkeys(names)):
                out.append((path, label, names))
    if args.sample:
        out = sampled(out, args.sample)
    return out


def other_games(name, label, labels):
    """Whether a function in a file for both games is only in the other one."""
    return name not in program(label).functions and any(name in program(other).functions for other in labels)


def sampled(chosen, count):
    """`count` functions of each program, the same ones every time."""
    by_label = collections.defaultdict(list)
    for path, label, names in chosen:
        by_label[label] += [(path, name) for name in names]
    out = collections.defaultdict(list)
    for label, all_of_it in by_label.items():
        for path, name in random.Random(label).sample(all_of_it, min(count, len(all_of_it))):
            out[path, label].append(name)
    return [(path, label, names) for (path, label), names in out.items()]


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("targets", nargs="*", metavar="program", help="f1.game, f2.main, ... (default: all)")
    ap.add_argument("--file", action="append", type=Path, help="only this C file (can be given again)")
    ap.add_argument("--function", action="append", help="only this function, finished or not (can be given again)")
    ap.add_argument("--matching", action="store_true", help="the finished functions instead of the drafts")
    ap.add_argument("--sample", type=int, metavar="N", help="only N functions of each program, always the same ones")
    ap.add_argument("-n", "--runs", type=int, default=60, help="runs of each function (default: 60)")
    ap.add_argument("--run", type=int, help="only this run, by the number a difference gave")
    ap.add_argument("-v", "--verbose", action="store_true", help="show both sides' code at the first difference")
    ap.add_argument("--tsv", type=Path, help="write the answers to this file too")
    args = ap.parse_args()
    if unknown := set(args.targets) - set(all_programs()):
        ap.error(f"{', '.join(sorted(unknown))} is not a game and a program, such as f1.game")
    chosen = choose(args)
    if not chosen:
        sys.exit("difftest: nothing to test")
    if missing := sorted({cc for path, label, _ in chosen
                          if missing_compiler(cc := _build.compiler_for(path, label[:2])[0])}):
        sys.exit(f"difftest: no compiler here ({', '.join(missing)}): python3 configure.py --compilers")
    interpreter()
    for label in {label for _, label, _ in chosen}:          # read once, before the threads ask for them
        names_at(label), segments(label), definitions(label[:2])
    seeds = [args.run] if args.run is not None else range(args.runs)
    with ThreadPoolExecutor(WORKERS) as pool:
        answers = [a for found in pool.map(test_file, [(*c, seeds, args.verbose) for c in chosen]) for a in found]
    for a in answers:
        if a.verdict == "agrees" and args.matching:
            continue                                         # only the ones to look at
        print(f"{a.game} {a.address} {a.name} ({a.file}): {a.verdict}"
              + "".join(f"; {part}" for part in (a.runs, a.first, a.share and f"{a.share} of its code ran") if part))
        if a.detail:
            print(a.detail)
    if args.tsv:
        columns = ("game", "address", "name", "file", "answer", "first difference or reason", "share covered", "runs")
        rows = [columns, *(a[:8] for a in answers)]
        args.tsv.write_text("".join("\t".join(row) + "\n" for row in rows))
    count = collections.Counter(a.verdict for a in answers)
    print(f"difftest: {count['agrees']} agree, {count['differs']} differ, {count['cannot tell']} cannot tell. "
          "A lead, not a verdict: made-up memory gives false alarms")
    sys.exit(1 if count["differs"] else 0)


if __name__ == "__main__":
    main()
