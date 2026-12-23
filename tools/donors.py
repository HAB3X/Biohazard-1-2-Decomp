#!/usr/bin/env python3
"""Where an unfinished function's C may already exist: its likely twin in other Capcom decomps and among the
finished functions of every program of both Outbreak games, ranked by evidence.

    python -I tools/donors.py --objects DIR                  # writes config/donors/ (programs but game)
    python -I tools/donors.py --objects DIR --with-game      # game's functions too
    python -I tools/donors.py --objects DIR --function NAME  # one function, both games, printed
    python -I tools/donors.py ... --blind                    # leave out "same name" (to test the other evidence)

Donors, found beside this repo (--repos): Monster Hunter 2's decomp (repos/mh2-decomp, CC0) and Monster Hunter's
(repos/mh1-xbox, MIT; its own C, which covers Monster Hunter G too), written as "MH"; Devil May Cry 3's
(repos/dmc3-decomp, CC0), God Hand's (repos/god-hand-decomp, MIT) and Resident Evil Code: Veronica X's
(repos/recvx-decomp, MIT), written as "Capcom" (each group ranked on its own, so one never pushes the other out); and
Outbreak's own functions:
- "twin": the functions finished in C in ANY program of either game (overlays share code, so a twin is often in
  another program of the same game: File 2 demo's Prim_ScrollSprite is netwk's);
- "other game": the other game's closest function when it is not C yet (the two can be done together).
Code from GPL or unlicensed repos is not indexed.

The evidence, each a number from 0 to 1:
- shape: how alike the two instruction sequences are (opcodes only, so registers, offsets and addresses do not count;
  shared runs of four). A donor's instructions come from its C compiled with Outbreak's compiler: give --objects the
  folder tools/cross-match/compile.py (in the workspace) fills, with obj/<profile>/<flags>/<path>.o.
- strings: the texts the function points at (read from the game's program) that the donor's C also has.
- calls: the named functions it calls that the donor calls too.
- consts: the numbers of 0x100 and up it builds that the donor's C also has.
- name: the function already has the donor's name (from the donors' symbol lists).
The rarer a string, call or number is among all donors, the more it counts. Score = 0.5 shape + 0.15 strings
+ 0.2 calls + 0.1 consts + 0.3 name. A score says where to look first; only tools/try.py and the build say a port works.

Needs the disc's split (configure.py: asm/ and orig/).
"""
import argparse
import collections
import math
import re
import struct
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import csource  # noqa: E402
import functions  # noqa: E402
import todo  # noqa: E402

GAMES = functions.GAMES
# One table per game and program, config/donors/<game>.<program>.tsv (one file for all passes the 2 MB a published file
# may have, and the firewall keeps compressed binaries out); read_table() gives them back as one table.
OUT = ROOT / "config" / "donors"
HEAD_LINES = 2                                               # the note and the column names, atop every table
# repo folder under --repos: (label, licence, C files to read, folders left out, compile.py profiles that built it,
# the group written in the "from" column)
DONORS = {
    "mh2-decomp": ("MH2", "CC0", "src/*/*.c", (), ("mh2",), "MH"),
    "mh1-xbox": ("MH1", "MIT", "src/**/*.c", ("src/pc/", "src/ps2patch/"), ("mh1", "mhg"), "MH"),
    "dmc3-decomp": ("DMC3", "CC0", "src/**/*.c", ("src/poc/",), ("dmc3",), "Capcom"),
    "god-hand-decomp": ("GH", "MIT", "src/**/*.c", (), ("godhand",), "Capcom"),
    "recvx-decomp": ("CVX", "MIT", "src/**/*.c", (), ("recvx",), "Capcom"),
}
WEIGHTS = {"shape": 0.5, "strings": 0.15, "calls": 0.2, "consts": 0.1, "name": 0.3}
GRAM = 4                     # instructions in a run that shape compares
SHORTLIST = 150              # donors per function scored in full, from the shape index
COMMON = 3000                # a run, call or number this many donors have tells nothing
KEEP = 5                     # donors of each group written per function
KEEP_TWINS = 3               # finished Outbreak twins written per function
ADDRESS_NAME = re.compile(r"(?:f[12]_)?(?:func|sub|fn|FUN|D|jtbl|L)_[0-9A-Fa-f]{6,8}\w*$")
LINE = re.compile(r"^\s*/\* ([0-9A-F]+) ([0-9A-F]{8}) ([0-9A-F]{8}) \*/\s+(\S+)[ \t]*(.*)$")
KEYWORDS = {"if", "while", "for", "switch", "return", "sizeof", "do", "else", "case", "defined", "asm", "__asm__"}

Func = collections.namedtuple("Func", "key name words calls strings consts address", defaults=(None,))
# words: the instructions; for a donor, a list of them, one per flag set its C was compiled with. address: where the
# function starts in its program, when known


# ---- instructions ----

def write_table(out, head, rows):
    """Write the rows under `head` (the note and the column names): one file per game and program in folder `out`
    (tables of programs no row has any more are removed), or all in one file when `out` ends in .tsv."""
    out = Path(out)
    if out.suffix == ".tsv":
        out.write_text(head + "".join("\t".join(map(str, r)) + "\n" for r in rows))
        return
    out.mkdir(parents=True, exist_ok=True)
    parts = collections.defaultdict(list)
    for r in rows:
        parts[r[0], r[1]].append(r)
    for old in out.glob("*.tsv"):
        if tuple(old.stem.split(".", 1)) not in parts:
            old.unlink()
    for (game, program), part in parts.items():
        (out / f"{game}.{program}.tsv").write_text(head + "".join("\t".join(map(str, r)) + "\n" for r in part))


def read_table(where=OUT):
    """The whole table as one text: the head once, then every game's rows (File 1 first), program by program, as
    write_table split them. `where` may also be one .tsv file."""
    where = Path(where)
    if where.suffix == ".tsv":
        return where.read_text()
    files = sorted(where.glob("*.tsv"), key=lambda p: (list(GAMES).index(p.stem.split(".")[0]), p.stem))
    texts = [p.read_text() for p in files]
    if not texts:
        return ""
    head = "".join(texts[0].splitlines(keepends=True)[:HEAD_LINES])
    return head + "".join("".join(t.splitlines(keepends=True)[HEAD_LINES:]) for t in texts)


def token(w):
    """An instruction's kind, without its registers and numbers."""
    op, rs = w >> 26, (w >> 21) & 31
    if op in (0, 0x1C):                                   # special and MMI: the function field
        return op << 8 | w & 0x3F
    if op == 1:                                           # regimm: the rt field
        return 0x100 | (w >> 16) & 31
    if op in (0x10, 0x11, 0x12, 0x13):                    # coprocessors: the rs field, and the function for arithmetic
        return op << 16 | rs << 8 | (w & 0x3F if rs >= 16 else 0)
    return op << 8


def grams(words):
    toks = [token(w) for w in words]
    return collections.Counter(tuple(toks[i:i + GRAM]) for i in range(max(0, len(toks) - GRAM + 1)))


def dice(a, b):
    total = sum(a.values()) + sum(b.values())
    return 2 * sum((a & b).values()) / total if total else 0.0


def strip_padding(words):
    while len(words) > 1 and words[-1] == 0 and words[-2] >> 26 not in (1, 2, 3, 4, 5, 6, 7) and \
            not (words[-2] >> 26 == 0 and words[-2] & 0x3F in (8, 9)):
        words = words[:-1]
    return words


# ---- Outbreak's functions, from the split ----

class Image:
    """A program's bytes, read by address, to find the texts its code points at."""

    def __init__(self, path, delta, data=None):
        self.data, self.delta = (data if data is not None else path.read_bytes() if path.exists() else b""), delta

    def text(self, address):
        at = address + self.delta
        if not 0 <= at < len(self.data):
            return None
        end = self.data.find(b"\0", at, at + 256)
        raw = self.data[at:end] if end > at else b""
        if len(raw) < 4 or any(c < 0x20 and c not in (9, 10) or c > 0x7E for c in raw):
            return None
        return raw.decode("ascii")


def program_image(elf, program, first):
    """The Image of a program, placed by the split's first instruction (file offset, address)."""
    config = (ROOT / "config" / elf / f"{program}.yaml").read_text()
    target = re.search(r"target_path:\s*(\S+)", config)[1]
    offset, address = first
    return Image(ROOT / target, offset - address)


def outbreak_functions(game, program, images):
    """{name: Func} of one program of a game, from asm/<ELF>/<program>/text.s."""
    elf = GAMES[game]
    path = ROOT / "asm" / elf / program / "text.s"
    if not path.exists():
        return {}
    pieces, cur = {}, None
    for line in path.read_text(errors="replace").splitlines():
        if line.startswith("glabel "):
            cur = line.split()[1]
            pieces[cur] = []
        elif line.startswith("endlabel "):
            cur = None
        elif cur and (m := LINE.match(line)):
            pieces[cur].append((int(m[1], 16), int(m[2], 16), int.from_bytes(bytes.fromhex(m[3]), "little"), m[4], m[5]))
    first = next((p[0][:2] for p in pieces.values() if p), None)
    if first is None:
        return {}
    images[game, program] = program_image(elf, program, first)
    look = [images[game, program]] + ([images[game, "main"]] if (game, "main") in images and program != "main" else [])
    out = {}
    for name, code in pieces.items():
        words = strip_padding([w for _, _, w, _, _ in code])
        calls = {a.strip() for _, _, _, op, a in code if op == "jal" and not ADDRESS_NAME.match(a.strip())}
        strings, consts = references([w for _, _, w, _, _ in code], look)
        out[name] = Func(f"{game}:{program}:{name}", name, words, calls, strings, consts, code[0][1] if code else None)
    return out


def references(words, look):
    """(texts, numbers) that instructions build: the texts found at the addresses they point at in any of the Images
    `look`, and the numbers of 0x100 and up."""
    strings, consts = set(), set()
    high = {}
    for w in words:
        o, rs, rt, imm = w >> 26, (w >> 21) & 31, (w >> 16) & 31, w & 0xFFFF
        if o == 0x0F:                                          # lui
            high[rt] = imm << 16
        elif o in (0x09, 0x0D) and rs == 0 and imm >= 0x100:   # li
            consts.add(imm)
        elif o == 0x0D and rs in high:                         # lui + ori: a number
            consts.add(high[rs] | imm)
        elif o in (0x09, 0x20, 0x21, 0x23, 0x24, 0x25, 0x37) and rs in high:  # lui + addiu or a load: an address
            address = (high[rs] + (imm - 0x10000 if imm & 0x8000 else imm)) & 0xFFFFFFFF
            text = next((t for image in look if (t := image.text(address))), None)
            if text:
                strings.add(text)
    return strings, consts


# ---- the donors' C ----

def strip_comments(text):
    """C text with comments as spaces, strings and characters kept."""
    out, i, n = [], 0, len(text)
    while i < n:
        c = text[i]
        if c == "/" and text.startswith("//", i):
            j = text.find("\n", i)
            i = n if j < 0 else j
        elif c == "/" and text.startswith("/*", i):
            j = text.find("*/", i + 2)
            i = n if j < 0 else j + 2
            out.append(" ")
        elif c in "\"'":
            j = i + 1
            while j < n and text[j] != c and text[j] != "\n":
                j += 2 if text[j] == "\\" else 1
            out.append(text[i:j + 1])
            i = j + 1
        else:
            out.append(c)
            i += 1
    return "".join(out)


HEAD = re.compile(r"(\w+)\s*\(([^()]|\([^()]*\))*\)\s*$")
K_AND_R = re.compile(r"(\w+)\s*\([\w\s,]+\)\s*(?:[\w\s*\[\],]+;\s*)+$")     # f(a, b) char *a; int b;
STRING = re.compile(r'"((?:[^"\\\n]|\\.)*)"')
NUMBER = re.compile(r"\b(0[xX][0-9A-Fa-f]+|\d+)[uUlL]*\b")
CALL = re.compile(r"\b([A-Za-z_]\w*)\s*\(")
ESCAPES = {"n": "\n", "t": "\t", '"': '"', "\\": "\\", "'": "'", "0": "\0"}


def c_functions(text):
    """[(name, body)] of the function definitions in C text."""
    code = "\n".join("" if line.lstrip().startswith("#") else line for line in strip_comments(text).splitlines())
    out, depth, start, last, outside = [], 0, 0, 0, 0     # outside: where the code after the last body begins
    i, n = 0, len(code)
    while i < n:
        c = code[i]
        if c in "\"'":
            j = i + 1
            while j < n and code[j] != c and code[j] != "\n":
                j += 2 if code[j] == "\\" else 1
            i = j + 1
            continue
        if c == "{":
            if depth == 0:
                head = code[last:i]
                m = HEAD.search(head)
                if not m and (m := K_AND_R.search(code[outside:i])):
                    head = m[0]
                start = i if m and "=" not in head and not re.search(r"\b(struct|union|enum)\s*\w*\s*$", head) else -1
                name = m[1] if m else ""
            depth += 1
        elif c == "}":
            depth -= 1
            if depth == 0:
                if start >= 0 and name not in KEYWORDS:
                    out.append((name, code[start:i + 1]))
                last = outside = i + 1
        elif c == ";" and depth == 0:
            last = i + 1
        i += 1
    return out


def c_strings(body):
    joined = re.sub(r'"\s+"', "", body)                  # "a" "b" is one text
    out = set()
    for m in STRING.finditer(joined):
        s = re.sub(r"\\(.)", lambda e: ESCAPES.get(e[1], e[1]), m[1])
        if len(s) >= 4 and all(0x20 <= ord(c) <= 0x7E or c in "\t\n" for c in s):
            out.add(s)
    return out


def c_numbers(body):
    out = set()
    for m in NUMBER.finditer(STRING.sub('""', body)):
        if re.fullmatch(r"0\d*[89]\d*", m[1]):            # not octal: the digits after a float's point
            continue
        v = int(m[1], 0) if not re.fullmatch(r"0\d+", m[1]) else int(m[1], 8)
        if v >= 0x100:
            out.add(v & 0xFFFFFFFF)
    return out


def object_words(path):
    """{function: instruction words} of a compiled object (an MW ELF object)."""
    d = path.read_bytes()
    shoff, = struct.unpack_from("<I", d, 0x20)
    ent, num, _ = struct.unpack_from("<HHH", d, 0x2E)
    sh = [struct.unpack_from("<10I", d, shoff + i * ent) for i in range(num)]
    out = {}
    for s in sh:
        if s[1] != 2:
            continue
        strtab = sh[s[6]][4]
        for k in range(s[5] // 16):
            name_off, value, size, info, _, shndx = struct.unpack_from("<IIIBBH", d, s[4] + k * 16)
            if info & 0xF != 2 or not 0 < shndx < num:
                continue
            at = strtab + name_off
            name = d[at:d.index(b"\0", at)].decode("latin-1")
            sec = sh[shndx]
            body = d[sec[4] + value:sec[4] + value + (size or sec[5] - value)]
            out[name] = strip_padding(list(struct.unpack(f"<{len(body) // 4}I", body)))
    return out


def donor_functions(repos, objects, group):
    """{key: Func} of every donor function with C of one group ("MH", "Capcom"), keyed `<label> <path>:<name>`."""
    out = {}
    for folder, (label, _, pattern, left_out, profiles, of) in DONORS.items():
        if of != group:
            continue
        root = repos / folder
        if not root.is_dir():
            sys.exit(f"donors: {root} is missing (--repos names the folder with the donor decomps)")
        shapes = collections.defaultdict(lambda: collections.defaultdict(list))   # path -> {name: [words]}, each build
        for profile in profiles:
            for variant in sorted((objects / "obj" / profile).glob("*")) if objects else ():
                for o in variant.rglob("*.o"):
                    rel = o.relative_to(variant).with_suffix(".c").as_posix()
                    for name, words in object_words(o).items():
                        if words not in shapes[rel][name]:
                            shapes[rel][name].append(words)
        for path in sorted(root.glob(pattern)):
            rel = path.relative_to(root).as_posix()
            if rel.startswith(left_out):
                continue
            for name, body in c_functions(path.read_text(encoding="utf-8", errors="replace")):
                key = f"{label} {folder}/{rel}:{name}"
                calls = {c for c in CALL.findall(STRING.sub('""', body)) if c not in KEYWORDS} - {name}
                out[key] = Func(key, name, shapes[rel].get(name, []) if rel in shapes else [], calls, c_strings(body),
                                c_numbers(body))
    return out


# ---- ranking ----

class Index:
    """The donors, with how rare each run, call, text and number is among them."""

    def __init__(self, donors):
        self.donors = donors
        self.grams = {k: [grams(w) for w in (f.words if f.words and isinstance(f.words[0], list) else [f.words])]
                      for k, f in donors.items()}
        self.postings = collections.defaultdict(list)
        for k, forms in self.grams.items():
            for gram in set().union(*forms):
                self.postings[gram].append(k)
        self.by_text = collections.defaultdict(list)
        self.by_call = collections.defaultdict(list)
        self.by_const = collections.defaultdict(list)
        for k, f in donors.items():
            for s in f.strings:
                self.by_text[s].append(k)
            for c in f.calls:
                self.by_call[c].append(k)
            for c in f.consts:
                self.by_const[c].append(k)
        self.by_name = collections.defaultdict(list)
        for k, f in donors.items():
            self.by_name[f.name].append(k)
        n = max(1, len(donors))
        self.idf = lambda df: math.log(1 + n / (1 + df))

    def coverage(self, mine, theirs, table):
        """How much of `mine` (weighted by rarity) the donor also has."""
        weight = {x: self.idf(len(table.get(x, ()))) for x in mine if len(table.get(x, ())) < COMMON}
        total = sum(weight.values())
        return sum(w for x, w in weight.items() if x in theirs) / total if total else 0.0

    def shortlist(self, f, blind):
        votes = collections.Counter()
        for gram in grams(f.words):
            posted = self.postings.get(gram, ())
            if 0 < len(posted) < COMMON:
                w = self.idf(len(posted))
                for k in posted:
                    votes[k] += w
        keys = {k for k, _ in votes.most_common(SHORTLIST)}
        for table, mine in ((self.by_text, f.strings), (self.by_call, f.calls), (self.by_const, f.consts)):
            for x in mine:
                if len(table.get(x, ())) < 50:
                    keys.update(table.get(x, ()))
        if not blind and not ADDRESS_NAME.match(f.name):
            keys.update(self.by_name.get(f.name, ()))
        return keys

    def rank(self, f, blind=False):
        """[(score, key, {evidence: value})], best first."""
        mine = grams(f.words)
        out = []
        for k in self.shortlist(f, blind):
            d = self.donors[k]
            ev = {"shape": max(dice(mine, g) for g in self.grams[k]) if d.words else 0.0,
                  "strings": self.coverage(f.strings, d.strings, self.by_text),
                  "calls": self.coverage(f.calls, d.calls, self.by_call),
                  "consts": self.coverage(f.consts, d.consts, self.by_const),
                  "name": float(not blind and not ADDRESS_NAME.match(f.name) and f.name == d.name)}
            out.append((sum(WEIGHTS[e] * v for e, v in ev.items()), k, ev))
        out.sort(key=lambda r: (-r[0], r[1]))
        return out


def evidence(ev, donor):
    sizes = sorted({len(w) for w in donor.words} if isinstance(donor.words[0], list) else {len(donor.words)}) \
        if donor.words else []
    parts = [f"shape {ev['shape']:.2f} ({'/'.join(map(str, sizes))} instructions)" if sizes else "shape -"]
    parts += [f"{e} {ev[e]:.2f}" for e in ("strings", "calls", "consts") if ev[e]]
    return "; ".join(parts + (["same name"] if ev["name"] else []))


# ---- the games ----

def outbreak():
    """{game: {program: {name: Func}}} of both games, from the split."""
    images, out = {}, {}
    for game in GAMES:
        programs = {r.program for r in functions.rows(game)}
        out[game] = {p: outbreak_functions(game, p, images) for p in ["main", *sorted(programs - {"main"})]}
    return out


def state():
    """([todo.Left] of both games, {game: {program: names finished in C}}), as tools/todo.py counts them."""
    files = csource.project_files()
    finished = {g: {p: set(names) for p, names in todo.Source(g, files).finished.items()} for g in GAMES}
    return todo.left(files), finished


def finished_index(found, finished):
    """An Index of every function finished in C in any program of both games (key `f1:netwk:name`)."""
    return Index({f.key: f for game, programs in found.items() for program, named in programs.items()
                  for name, f in named.items() if name in finished[game].get(program, ())})


def twins_anywhere(index, f, blind=False):
    """finished_index's ranking for f, f itself left out: [(score, key, {evidence: value})], best first."""
    return [r for r in index.rank(f, blind) if r[1] != f.key]


def twin_index(found, finished, game):
    """An Index of the other game's functions (key `f2:netwk:name`), and whether each is finished C there."""
    other = "f2" if game == "f1" else "f1"
    funcs = {f.key: f for program in found[other].values() for f in program.values()}
    done = {k for k, f in funcs.items() if f.name in finished[other].get(k.split(":")[1], ())}
    return Index(funcs), done


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--repos", type=Path, default=ROOT.parent, help="the folder with mh2-decomp and mh1-xbox")
    ap.add_argument("--objects", type=Path, help="tools/cross-match/compile.py's output folder (for shape)")
    ap.add_argument("--function", help="one function, finished or not: print its donors (both games)")
    ap.add_argument("--with-game", action="store_true", help="also game's functions")
    ap.add_argument("--blind", action="store_true", help="leave out the 'same name' evidence")
    ap.add_argument("--out", type=Path, default=OUT)
    a = ap.parse_args()
    if a.objects and not (a.objects / "obj").is_dir():
        ap.error(f"{a.objects}/obj is missing: run tools/cross-match/compile.py into it first")
    found = outbreak()
    left, finished = state()
    if not any(found[g] for g in found):
        sys.exit("donors: asm/ is missing: run configure.py with your disc first")
    groups = {g: Index(donor_functions(a.repos, a.objects, g)) for g in dict.fromkeys(d[5] for d in DONORS.values())}
    anywhere = finished_index(found, finished)
    rows = []
    for game in GAMES:
        twins, done = twin_index(found, finished, game)
        if a.function:          # any function, finished or not (to check the tool on finished ports)
            wanted = sorted((p, a.function) for p, named in found[game].items() if a.function in named)
        else:
            wanted = sorted((x.program, x.name) for x in left if x.game == game and (a.with_game or x.program != "game"))
        for program, name in wanted:
            f = found[game].get(program, {}).get(name)
            if f is None:
                continue
            for group, donors in groups.items():
                for rank, (score, key, ev) in enumerate(donors.rank(f, a.blind)[:KEEP], 1):
                    rows.append((game, program, name, len(f.words), group, rank, key, f"{score:.2f}",
                                 evidence(ev, donors.donors[key])))
            for rank, (score, key, ev) in enumerate(twins_anywhere(anywhere, f, a.blind)[:KEEP_TWINS], 1):
                rows.append((game, program, name, len(f.words), "twin", rank, key, f"{score:.2f}",
                             evidence(ev, anywhere.donors[key])))
            copy = next(iter(twins.rank(f, a.blind)), None)
            if copy and copy[1] not in done:
                score, key, ev = copy
                rows.append((game, program, name, len(f.words), "other game", 1, f"{key} (not C)", f"{score:.2f}",
                             evidence(ev, twins.donors[key])))
    if a.function:
        if not rows:
            sys.exit(f"donors: neither game has a function {a.function}")
        for r in rows:
            print("\t".join(map(str, r)))
        return
    header = ("game", "program", "function", "instructions", "from", "rank", "donor", "score", "evidence")
    made = subprocess.run(["git", "rev-parse", "--short", "HEAD"], cwd=ROOT, capture_output=True, text=True).stdout.strip()
    note = (f"# Made by tools/donors.py at {made or 'an unknown commit'}{' (with game)' if a.with_game else ''}; do not "
            "edit. Again: python -I tools/donors.py --objects DIR (DIR: the workspace's tools/cross-match/compile.py "
            "output for mh2, mh1, mhg, dmc3, godhand and recvx). A score says where to look first, not that a port works.\n")
    write_table(a.out, note + "\t".join(header) + "\n", rows)
    print(f"{a.out.relative_to(ROOT) if a.out.is_relative_to(ROOT) else a.out}: "
          f"{len({r[:3] for r in rows}):,} functions, "
          + "".join(f"{len(d.donors):,} {g} donor functions, " for g, d in groups.items())
          + f"{len(anywhere.donors):,} finished Outbreak functions")


if __name__ == "__main__":
    main()
