#!/usr/bin/env python3
"""What Capcom's own debug builds say about our functions: their names, their parameters' names and types, and the
layouts of the structs those parameters point at. It proposes; it changes nothing.

    python -I tools/capcom_debug.py                          # every Capcom pack with debug types (see PACKS)
    python -I tools/capcom_debug.py --pack cfe --elf PROGRAM # also match the prototype's own program by code
    python -I tools/capcom_debug.py --proof [--elf ELF]      # check the matcher: File 1's built game against File 2's

A pack is one prototype's names as HAB3X/ps2-decomp-library's data/symbols/<build>/ keeps them: symbols.tsv (every named
function with its address and size) and types.txt (its DWARF 1 debug information: structs with member offsets, and
each function's prototype). Those files hold no code. Where one of our functions is Capcom's comes from:
- code (--elf, the prototype's program itself): its functions compared with ours as tools/donors.py compares donors,
  by shape (opcodes, registers and addresses left out), the named functions both call, the texts both point at and
  the numbers both build, plus how alike the sizes are. A pair is kept only when each is the other's best;
- map/names-<pack>.csv: the pairs an earlier run of the same kind of matcher found with the program (December
  2026, not in this repository), with the evidence it recorded;
- the name: our function already has the name of one of the pack's prototypes.
For each pair with a prototype, the parameters our code reads through are compared with the struct the prototype says
they point at: each load or store from a parameter register (or a copy of it) must land on a member's first byte, or
inside an array or struct member, and within the struct. A struct fits when every read does.

Writes <out>.md (counts and the strongest proposals) and <out>.tsv (one line per proposal). Needs the disc's split
(configure.py: asm/ and orig/). A proposal is evidence to weigh, not a name to paste: tools/names.py's rules still
apply, and only the build says a changed type still matches.
"""
import argparse
import collections
import csv
import re
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import csource  # noqa: E402
import donors  # noqa: E402
import functions  # noqa: E402
import problems  # noqa: E402

GAMES = functions.GAMES
WORKSPACE = ROOT.parent.parent                             # this checkout is <folder>/repos/<checkout>
SYMBOLS = WORKSPACE.parent / "ps2-lib-matches" / "data" / "symbols"
OUT = WORKSPACE / "api-run" / "rewrite" / "reports" / "phaseA-capcom-proposals"
# key: (folder under SYMBOLS with symbols.tsv and types.txt, the earlier matcher's pairs under <folder>/map)
PACKS = {
    "cfe": ("capcom-fighting-evolution-SLUS_209.50-2004-09-29", "names-cfe.csv"),
    "mmxcm": ("mega-man-x-command-mission-SLUS_209.03-2004-07-23/SLUS_209.03", "names-mmxcm.csv"),
    "mmx7": ("mega-man-x7-SLPS_999.99-2003-02-20", "names-mmx7.csv"),
    "shadowofrome": ("shadow-of-rome-SLUS_209.02-2004-10-05", "names-shadowofrome.csv"),
    "bof5": ("breath-of-fire-v-dragon-quarter-SLPM_651.96-2002-10-24", None),
    "onimusha4": ("onimusha-dawn-of-dreams-SLUS_213.62-2005-12-07", None),
}
PROVEN_SHAPE = 0.95          # code: shape at least this ...
PROVEN_SIZE = 0.9            # ... sizes this alike ...
MARGIN = 0.05                # ... and this far ahead of the next best donor
TINY = 8                     # instructions: so short that shape alone proves nothing; calls or texts must agree too
LIKELY = 0.6                 # code: a mutual best with at least this score is "medium"
FIT = 1.0                    # share of a parameter's reads a struct must explain ...
FIRST = 0.5                  # ... and the share that must land on a member's first byte (a big array explains anything)
ALIKE = 0.8                  # an unnamed (@anon) layout: share of member starts ours and Capcom's must have in common
MIN_READS = 2                # reads through a parameter before its struct is judged

PROTO = re.compile(r"^(?P<static>static )?(?P<returns>.*?)\b(?P<name>\w+)\((?P<params>.*)\); "
                   r"/\* (?P<address>0x[0-9A-F]+) (?P<file>.*) \*/$")
STRUCT_HEAD = re.compile(r"^(struct|union) (\S+) \{ /\* size (0x[0-9A-F]+) \*/$")
MEMBER = re.compile(r"^\s+/\* (0x[0-9A-F]+) \*/ (.*?)\s*(\w+)((?:\[\w*\])*)(?: : \d+)?;$")
POINTER_TO = re.compile(r"^(?:const )?(struct|union) (\S+) \*\w*$")
OUR_POINTER = re.compile(r"^(?:const\s+)?(?:struct\s+|union\s+)?(\w+)\s*\*\s*(\w+)$")
UNK = re.compile(r"^unk_?([0-9A-Fa-f]+)$")

Proto = collections.namedtuple("Proto", "name returns params file address static")      # params: [(type, name)]
Member = collections.namedtuple("Member", "offset type name span")                        # span: bytes to the next
Layout = collections.namedtuple("Layout", "kind tag size members")
Pair = collections.namedtuple("Pair", "game program address ours capcom how confidence evidence")


# ---- a pack ----

class Pack:
    """One prototype's names and debug types."""

    def __init__(self, key, folder):
        self.key, self.folder = key, folder
        self.sizes, self.protos, self.layouts = {}, {}, collections.defaultdict(list)
        for line in (folder / "symbols.tsv").read_text().splitlines()[1:]:
            address, size, _, kind, name = line.split("\t")
            if kind == "func":
                self.sizes[name] = int(size, 16) // 4
        types = folder / "types.txt"
        if types.exists():
            self._read_types(types.read_text(errors="replace").splitlines())

    def _read_types(self, lines):
        head, members = None, []
        for line in lines:
            if head is None and (m := STRUCT_HEAD.match(line)):
                head, members = m, []
            elif head is not None and (m := MEMBER.match(line)):
                members.append((int(m[1], 16), (m[2] + " " + m[4]).strip() if m[4] else m[2], m[3]))
            elif head is not None and line.startswith("};"):
                size = int(head[3], 16)
                starts = sorted({o for o, _, _ in members})
                after = dict(zip(starts, starts[1:] + [size]))
                span = {o: max(0, size - o if head[1] == "union" else after[o] - o) for o in starts}
                self.layouts[head[2]].append(Layout(head[1], head[2], size, [Member(o, t, n, span[o])
                                                                             for o, t, n in members]))
                head = None
            elif (m := PROTO.match(line)) and m["name"] not in self.protos:
                params = [] if m["params"] in ("", "void") else [split_param(p) for p in m["params"].split(", ")]
                self.protos[m["name"]] = Proto(m["name"], m["returns"].strip(), params, m["file"],
                                               int(m["address"], 16), bool(m["static"]))


def split_param(text):
    """(type, name) of one prototype parameter as types.txt writes it: `struct _x *p`, `unsigned int n`."""
    m = re.match(r"^(.*?)(\w+)$", text.strip())
    return (m[1].strip(), m[2]) if m and m[1].strip() else (text.strip(), "")


# ---- a program with a symbol table ----

def read_elf(path):
    """(Image of its loaded bytes, [(name, address, size, is a function)]) of a 32-bit little-endian MIPS ELF."""
    data = path.read_bytes()
    if data[:4] != b"\x7fELF" or data[4] != 1 or data[5] != 1:
        sys.exit(f"capcom_debug: {path} is not a 32-bit little-endian ELF")
    shoff, = struct.unpack_from("<I", data, 0x20)
    shentsize, shnum = struct.unpack_from("<HH", data, 0x2E)
    sections = [struct.unpack_from("<10I", data, shoff + i * shentsize) for i in range(shnum)]
    loaded = [s for s in sections if s[1] == 1 and s[2] & 2 and s[3]]          # PROGBITS, allocated, with an address
    if not loaded:
        sys.exit(f"capcom_debug: {path} has no loaded sections")
    base = min(s[3] for s in loaded)
    image = bytearray(max(s[3] + s[5] for s in loaded) - base)
    for s in loaded:
        image[s[3] - base:s[3] - base + s[5]] = data[s[4]:s[4] + s[5]]
    code = [(s[3], s[3] + s[5]) for s in loaded if s[2] & 4]                    # executable
    symbols = []
    for s in sections:
        if s[1] != 2:                                                            # SYMTAB
            continue
        strtab = sections[s[6]][4]
        for k in range(s[5] // 16):
            name_at, value, size, info = struct.unpack_from("<IIIB", data, s[4] + k * 16)
            name = data[strtab + name_at:data.index(b"\0", strtab + name_at)].decode("ascii", "replace")
            if name and not name.startswith(".") and any(a <= value < b for a, b in code) and info & 0xF in (0, 2):
                symbols.append((name, value, size, info & 0xF == 2))
    return donors.Image(None, -base, bytes(image)), symbols


def elf_functions(path):
    """{name: donors.Func} of a program's functions; a symbol with no size runs to the next symbol."""
    image, symbols = read_elf(path)
    sized = [(n, a, z) for n, a, z, is_func in symbols if is_func and z]
    starts = sorted({a for _, a, _, _ in symbols})
    if not sized:                    # no sizes: every symbol in code is a function to the next one
        ends = dict(zip(starts, starts[1:] + [starts[-1] + 4]))
        sized = [(n, a, ends[a] - a) for n, a, _, _ in symbols]
    by_address = {a: n for n, a, _ in sorted(sized, reverse=True)}
    out = {}
    for name, address, size in sized:
        at = address + image.delta
        words = list(struct.unpack_from(f"<{size // 4}I", image.data, at)) if 0 <= at and at + size <= len(image.data) \
            else []
        calls = {by_address[t] for w in words if w >> 26 == 3
                 if (t := (address & 0xF0000000) | (w & 0x3FFFFFF) << 2) in by_address
                 and not donors.ADDRESS_NAME.match(by_address[t])}
        strings, consts = donors.references(words, [image])
        out[name] = donors.Func(f"elf:{name}", name, donors.strip_padding(words) if words else [], calls, strings,
                                consts, address)
    return out


# ---- our functions ----

def ours(games, programs):
    """{game: {program: {name now: donors.Func}}} from the split, under the names the symbol lists give now (the split's
    labels may be older), calls included."""
    images, out = {}, {}
    for game in games:
        now = {(r.program, int(r.address, 16)): r.name for r in functions.rows(game)}
        found = {p: donors.outbreak_functions(game, p, images)
                 for p in ["main", *sorted({r for r, _ in now} - {"main"})] if p in programs or p == "main"}
        renamed = {p: {f.name: now.get((p, f.address), f.name) for f in fs.values()} for p, fs in found.items()}
        out[game] = {}
        for program, fs in found.items():
            if program not in programs:
                continue
            names = renamed["main"] | renamed[program]
            out[game][program] = {renamed[program][f.name]: f._replace(
                name=renamed[program][f.name], calls={names.get(c, c) for c in f.calls}) for f in fs.values()}
    return out


# ---- matching by code ----

def match_code(mine, theirs):
    """[Pair] of our functions (one game's {program: {name: Func}}) whose best donor in `theirs` ({name: Func}) has
    them as its best too."""
    index = donors.Index(theirs)
    best = {}
    for program, fs in mine.items():
        for f in fs.values():
            if len(f.words) < 2:
                continue
            ranked = index.rank(f, blind=True)
            if not ranked:
                continue
            score, key, ev = ranked[0]
            ev = dict(ev, size=size_alike(f, index.donors[key]))
            best[program, f.name] = (score, key, ev, score - (ranked[1][0] if len(ranked) > 1 else 0.0))
    winner = {}
    for (program, name), (score, key, *_) in best.items():
        if key not in winner or score > winner[key][0]:
            winner[key] = (score, program, name)
    pairs = []
    for (program, name), (score, key, ev, margin) in best.items():
        if winner[key][1:] != (program, name):
            continue
        f, d = mine[program][name], index.donors[key]
        agreed = [e for e, ok in (("shape", ev["shape"] >= PROVEN_SHAPE), ("size", ev["size"] >= PROVEN_SIZE),
                                  ("calls", ev["calls"] > 0), ("strings", ev["strings"] > 0),
                                  ("consts", ev["consts"] > 0)) if ok]
        proven = ev["shape"] >= PROVEN_SHAPE and ev["size"] >= PROVEN_SIZE and margin >= MARGIN and \
            (len(f.words) >= TINY or "calls" in agreed or "strings" in agreed)
        if proven or score >= LIKELY and margin > 0:           # a tie is identical code: no evidence which
            pairs.append(Pair(None, program, f.address, name, d.name, "code", "high" if proven else "medium",
                              f"score {score:.2f}, ahead by {margin:.2f}; agree: {', '.join(agreed) or '-'}; "
                              + donors.evidence(ev, d)))
    return pairs


def size_alike(f, d):
    a, b = len(f.words), len(d.words) if d.words and not isinstance(d.words[0], list) else 0
    return min(a, b) / max(a, b) if a and b else 0.0


# ---- struct fits ----

LOADS = {0x20: 1, 0x24: 1, 0x28: 1, 0x21: 2, 0x25: 2, 0x29: 2, 0x23: 4, 0x27: 4, 0x2B: 4, 0x31: 4, 0x39: 4,
         0x37: 8, 0x3F: 8, 0x1E: 16, 0x1F: 16, 0x36: 16, 0x3E: 16}
CALLER_SAVED = set(range(1, 16)) | {24, 25, 31}


def reads(words):
    """{parameter number: [(offset, bytes)]} of the loads and stores through a parameter register or a copy of it,
    read straight down (branches are not followed; a register written by anything else stops counting)."""
    holds, out = {4: 0, 5: 1, 6: 2, 7: 3}, collections.defaultdict(list)
    for w in words:
        op, rs, rt, rd = w >> 26, (w >> 21) & 31, (w >> 16) & 31, (w >> 11) & 31
        if op in LOADS and rs in holds:
            out[holds[rs]].append((w & 0xFFFF if not w & 0x8000 else (w & 0xFFFF) - 0x10000, LOADS[op]))
        if op == 0 and w & 0x3F in (0x21, 0x25, 0x2D) and rt == 0 and rs in holds:      # move
            holds[rd] = holds[rs]
            continue
        written = rd if op in (0, 0x1C) else rt if op in (0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x18, 0x19) \
            or (op in LOADS and op not in (0x28, 0x29, 0x2B, 0x39, 0x3F, 0x1F, 0x3E, 0x31, 0x36)) \
            or (op == 0x11 and rs in (0, 1, 2)) else None
        if op == 3 or (op == 0 and w & 0x3F == 9):                                     # jal, jalr
            holds = {r: a for r, a in holds.items() if r not in CALLER_SAVED}
        elif written is not None:
            holds.pop(written, None)
    return out


def fits(layout, accesses):
    """(explained, on a first byte): how many of the accesses the layout explains, as a member's first byte with room
    for the access or a place inside an array, struct or union member; and how many of them are a first byte."""
    good = first = 0
    for offset, size in accesses:
        if any(m.offset == offset and size <= m.span for m in layout.members):
            good, first = good + 1, first + 1
        elif any(m.offset < offset and offset + size <= m.offset + m.span and
                 ("[" in m.type or re.match(r"(struct|union) ", m.type)) for m in layout.members):
            good += 1
    return good, first


# ---- our C ----

class Members(collections.defaultdict):
    """{struct name: {offset: member name}}, and .versioned: the structs whose layout differs by game."""
    versioned = None

    def __init__(self, *args):
        super().__init__(*args)
        self.versioned = set()


def our_c():
    """({function name: (params text, body text)}, {struct name: {offset: member name}}) of our C and headers. A
    member's offset is its unkXX name's or its first `/* 0xNN` comment's (the first game's where the layout differs)."""
    bodies, members = {}, Members(dict)
    for path, text in csource.project_files().items():
        parsed = csource.parse(path, text)
        if path.endswith(".c"):
            for f in parsed.functions:
                if not f.draft:
                    bodies.setdefault(f.name, (f.params, f.code))
        # the text with its comments: they hold the offsets
        for m in re.finditer(r"\b(?:typedef\s+)?struct\s+(\w*)\s*\{(.*?)\n\}\s*(\w*)\s*;", text, re.S):
            tag = m[3] or m[1]
            if re.search(r"^\s*#\s*if", m[2], re.M):
                members.versioned.add(tag)
            for line in m[2].splitlines():
                if line.strip().startswith(("union", "struct", "#")):
                    continue
                if u := re.search(r"\b(unk_?([0-9A-Fa-f]+))\b(?:\[[^]]*\])?\s*;", line):
                    members[tag].setdefault(int(u[2], 16), u[1])
                elif n := re.search(r"\b(\w+)(?:\[[^]]*\])*\s*;\s*/\* 0x([0-9A-Fa-f]+)\b", line):
                    members[tag].setdefault(int(n[2], 16), n[1])
    return bodies, members


# ---- putting it together ----

def pairs_from_csv(path, pack):
    """[Pair] from an earlier matcher's map/names-<pack>.csv: its function rows, with the evidence it recorded."""
    out = []
    with path.open(newline="") as f:
        for r in csv.DictReader(f):
            if r["kind"] == "func" and r["confidence"] in ("high", "medium"):
                # only the same code ("exact") proves a pair; neighbours, near copies and callees are leads
                sure = "high" if r["evidence"] == "exact" and r["confidence"] == "high" else "medium"
                out.append(Pair(r["game"], r["target"], int(r["address"], 16), None, r["real_name"], f"{pack} pairs",
                                sure, f"{r['evidence']} ({r['note'] or 'no note'})"))
    return out


def propose(packs, pairs, our_funcs, bodies, members):
    """(rows, counts): one row per function, parameter and struct proposal."""
    now = {(g, r.program, int(r.address, 16)): r.name for g in GAMES for r in functions.rows(g)}
    rows, counts = [], collections.Counter()
    seen = set()
    struct_reads = collections.defaultdict(list)       # (pack, capcom tag, our tag) -> [(function, accesses, params)]
    for pack, p in pairs:
        ours_name = now.get((p.game, p.program, p.address), p.ours)
        if ours_name is None or (p.game, p.program, p.address, p.capcom) in seen:
            continue
        seen.add((p.game, p.program, p.address, p.capcom))
        address_named = bool(functions.ADDRESS_NAME.fullmatch(ours_name))
        proto = pack.protos.get(p.capcom)
        if p.how != "same name" and not address_named:          # a check on the pairs: names we gave already
            counts["already named", p.confidence, ours_name == p.capcom] += 1
        if ours_name != p.capcom:
            kind = "name" if address_named else "other name"
            rows.append((kind, p.game, p.program, f"{p.address:08X}", ours_name, p.capcom, "", p.confidence,
                         f"{pack.key}: {p.how}; {p.evidence}"))
            counts[kind, p.confidence] += 1
        if proto is None:
            continue
        counts["with prototype"] += 1
        params, body = bodies.get(ours_name, ("", ""))
        names = [x.strip() for x in params.split(",")] if params.strip() not in ("", "void") else []
        f = our_funcs.get(p.game, {}).get(p.program, {}).get(ours_name)
        got = reads(f.words) if f else {}
        rows.append(("prototype", p.game, p.program, f"{p.address:08X}", ours_name, p.capcom,
                     f"{proto.returns} {proto.name}({', '.join(f'{t} {n}'.strip() for t, n in proto.params) or 'void'})"
                     f" [{proto.file.rsplit(chr(92), 1)[-1]}]" + ("" if len(names) in (0, len(proto.params))
                                                                  else f"; ours has {len(names)} parameters"),
                     p.confidence, f"{pack.key}: {p.how}"))
        for i, (ctype, cname) in enumerate(proto.params):
            mine = OUR_POINTER.match(names[i]) if i < len(names) else None
            if mine and cname and mine[2] != cname:
                counts["parameter names differ"] += 1
                counts["parameter names placeholder"] += bool(re.fullmatch(r"(?:a|arg|p|param_?)\d+|unk\w*", mine[2]))
            target = POINTER_TO.match(ctype)
            if target and len(got.get(i, ())) >= MIN_READS:
                struct_reads[pack.key, p.game, target[1], target[2], mine[1] if mine else ""].append(
                    (ours_name, got[i], mine[2] if mine else "", body, p.confidence))
    unresolved = []
    fitted = collections.defaultdict(lambda: {"games": set(), "tags": set(), "uses": [], "reads": set()})
    for (key, game, kind, tag, our_tag), uses in sorted(struct_reads.items()):
        pack = next(x for x in packs if x.key == key)
        accesses = sorted({a for _, acc, *_ in uses for a in acc})
        good = []
        for lay in pack.layouts.get(tag, ()):
            explained, first = fits(lay, accesses)
            if lay.kind == kind and explained >= FIT * len(accesses) and first >= FIRST * len(accesses):
                good.append(lay)
        # same-named layouts (anonymous ones repeat per source file) must agree where our code reads
        read = {o for o, _ in accesses}
        differ = lambda lays: len({(x.size, tuple((m.offset, m.name) for m in x.members if m.offset in read))
                                   for x in lays}) != 1
        ours_at = set(members.get(our_tag, {})) if our_tag and our_tag not in members.versioned else set()
        if differ(good) and len(ours_at) >= MIN_READS:       # then the one whose members start where ours do
            good = [x for x in good if ours_at <= {m.offset for m in x.members}] or good
        if differ(good):
            counts["struct unresolved" if good else "struct does not fit"] += 1
            unresolved.append((key, game, f"{kind} {tag}", our_tag, len(good), len(accesses)))
            continue
        lay = good[0]
        one = fitted[key, our_tag, kind, lay.size, tuple(lay.members)]      # one line for both games and same layouts
        one["games"].add(game)
        one["tags"].add(tag)
        one["uses"] += uses
        one["reads"] |= set(accesses)
    for (key, our_tag, kind, size, layout), one in fitted.items():
        tags, uses = sorted(one["tags"]), one["uses"]
        named = collections.defaultdict(list)
        for m in layout:
            named[m.offset].append(m.name)
        mine = {} if our_tag in members.versioned else members.get(our_tag, {})
        # how alike our layout is: the offsets where our members start against Capcom's (a run of words fits anything)
        alike = len(set(mine) & set(named)) / len(set(mine) | set(named)) if mine else None
        anonymous = all(t.startswith("@") for t in tags)
        if anonymous and (alike or 0) < ALIKE:
            counts["struct unresolved"] += 1
            rows.append(("unresolved", ",".join(sorted(one["games"])), "", "", our_tag or "(no C yet)",
                         f"{kind} {'/'.join(tags)}", f"the reads fit, but an unnamed layout needs our members to start "
                         f"where Capcom's do (alike {alike or 0:.2f}, needs {ALIKE})", "-", key))
            continue
        sure = not anonymous and all(c == "high" for *_, c in uses) and (alike is None or alike >= ALIKE)
        confidence = "high" if sure else "medium"
        renames = sorted((o, mine[o], "/".join(named[o])) for o in mine if o in named)
        same = sum(1 for _, old, new in renames if old in new.split("/"))
        unnamed = [(o, old, new) for o, old, new in renames if UNK.match(old)]
        fixed_uses = sum(len(re.findall(rf"\b{re.escape(pname)}\s*->\s*{re.escape(old)}\b", body))
                         for _, _, pname, body, _ in uses if pname for _, old, _ in unnamed)
        raw = sum(len(problems.RAW_OFFSET.findall(body)) for _, _, pname, body, _ in uses if pname and pname in body)
        counts["struct fits", confidence] += 1
        counts["fields fixed"] += fixed_uses
        counts["raw offsets in those functions"] += raw
        counts["members unnamed now"] += len(unnamed)
        agree = ("no C yet" if not our_tag else "its layout differs by game: compare members by hand"
                 if our_tag in members.versioned else
                 f"our member names agree at {same} of {len(renames)} shared offsets")
        rows.append(("struct", ",".join(sorted(one["games"])), "", "", our_tag or "(no C yet)",
                     f"{kind} {'/'.join(tags)}", f"size {size:#x}; {len(one['reads'])} distinct reads in "
                     f"{len({u[0] for u in uses})} functions fit; {agree}"
                     + (f"; member starts alike {alike:.2f}" if alike is not None else "") + "; members: "
                     + ", ".join(f"{m.offset:#x} {m.name}" for m in layout[:40]) + (" ..." if len(layout) > 40 else ""),
                     confidence, f"{key}: " + ", ".join(sorted({u[0] for u in uses})[:8])))
        for offset, old, new in renames if our_tag else ():
            rows.append(("member", ",".join(sorted(one["games"])), "", f"{offset:X}", f"{our_tag}.{old}",
                         f"{tags[0]}.{new}", "same" if old in new.split("/") else "unnamed now" if UNK.match(old)
                         else "ours differs", confidence, f"{key}: offset {offset:#x} in Capcom's layout"))
    for key, game, tag, our_tag, n, reads_ in unresolved:
        rows.append(("unresolved", game, "", "", our_tag or "(no C yet)", tag, f"{n} same-named layouts fit {reads_} "
                     "distinct reads and disagree there" if n else f"no layout named so fits {reads_} distinct reads",
                     "-", key))
    return rows, counts


def proof(elf, program):
    """How often the code matcher agrees with names we know: File 1's built program (names from today's lists, read by
    address) as the debug build, File 2's same program as ours. Prints the counts; returns (agreed, disagreed)."""
    f1 = {(int(r.address, 16)): r.name for r in functions.rows("f1") if r.program == program}
    theirs = {}
    for f in elf_functions(elf).values():
        name = f1.get(f.address, f.name)
        theirs[name] = f._replace(name=name, key=f"elf:{name}")
    mine = ours(["f2"], {program})["f2"]
    known = set(theirs)
    agree, disagree = collections.Counter(), collections.Counter()
    wrong = []
    for p in match_code(mine, theirs):
        truth = re.sub(r"F2$", "", p.ours)
        if functions.ADDRESS_NAME.fullmatch(truth) or truth not in known:
            continue
        (agree if truth == p.capcom else disagree)[p.confidence] += 1
        if truth != p.capcom:
            wrong.append(f"{p.confidence}: {p.ours} -> {p.capcom} ({p.evidence})")
    could = sum(1 for n in mine[program] if re.sub(r"F2$", "", n) in known and not functions.ADDRESS_NAME.fullmatch(n))
    for c in ("high", "medium"):
        n = agree[c] + disagree[c]
        print(f"{c}: {agree[c]} of {n} agree ({100 * agree[c] / n if n else 0:.1f}%)")
    print(f"File 2 {program} functions named as a File 1 function: {could}; found by the matcher: "
          f"{agree['high'] + agree['medium']}")
    for line in wrong[:15]:
        print("  wrong:", line)
    return agree, disagree


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--symbols", type=Path, default=SYMBOLS, help="the folder with the packs")
    ap.add_argument("--pack", action="append", choices=sorted(PACKS), help="only these packs (default: all)")
    ap.add_argument("--elf", type=Path, help="the pack's program (one --pack), or for --proof File 1's built program")
    ap.add_argument("--program", default="game", help="--proof: which program")
    ap.add_argument("--proof", action="store_true", help="check the code matcher on File 1 against File 2")
    ap.add_argument("--out", type=Path, default=OUT, help="writes OUT.md and OUT.tsv")
    a = ap.parse_args()
    if a.proof:
        elf = a.elf or WORKSPACE / "repos" / "Outbreak-decomp" / "build" / GAMES["f1"] / a.program / "linked.elf"
        if not elf.exists():
            ap.error(f"{elf} is missing: build File 1 once, or give --elf")
        proof(elf, a.program)
        return
    keys = a.pack or sorted(PACKS)
    if a.elf and len(keys) != 1:
        ap.error("--elf is one pack's program: give exactly one --pack")
    packs = [Pack(k, a.symbols / PACKS[k][0]) for k in keys if (a.symbols / PACKS[k][0] / "symbols.tsv").exists()]
    if not packs:
        ap.error(f"no packs under {a.symbols}")
    programs = {r.program for g in GAMES for r in functions.rows(g)}
    our_funcs = ours(list(GAMES), programs)
    bodies, members = our_c()
    pairs = []
    for pack in packs:
        if a.elf:
            theirs = elf_functions(a.elf)
            for game in GAMES:
                pairs += [(pack, p._replace(game=game, how=f"{pack.key} code"))
                          for p in match_code(our_funcs[game], theirs)]
        listed = WORKSPACE / "map" / PACKS[pack.key][1] if PACKS[pack.key][1] else None
        if listed and listed.exists():
            pairs += [(pack, p) for p in pairs_from_csv(listed, pack.key)]
        for game, by_program in our_funcs.items():          # the name alone
            for program, fs in by_program.items():
                pairs += [(pack, Pair(game, program, f.address, name, name, "same name", "high", "same name"))
                          for name, f in fs.items() if name in pack.protos]
    rows, counts = propose(packs, pairs, our_funcs, bodies, members)
    write(a.out, packs, rows, counts)


def write(out, packs, rows, counts):
    header = ("kind", "game", "program", "address", "ours", "capcom", "detail", "confidence", "evidence")
    out.with_suffix(".tsv").write_text("".join("\t".join(map(str, r)) + "\n" for r in [header, *rows]))
    by_kind = collections.Counter((r[0], r[7]) for r in rows)
    lines = ["# Capcom debug builds: proposals (made by tools/capcom_debug.py; do not edit)", "",
             "Packs read: " + ", ".join(f"{p.key} ({len(p.protos):,} prototypes, {len(p.layouts):,} struct names)"
                                        for p in packs) + ".", "",
             "| proposal | high | medium |", "|---|---|---|"]
    for kind in ("name", "other name", "prototype", "struct", "member"):
        lines.append(f"| {kind} | {by_kind[kind, 'high']:,} | {by_kind[kind, 'medium']:,} |")
    lines += ["", "What they would fix (estimates):",
              f"- address-named functions given a name: {counts['name', 'high']:,} high, "
              f"{counts['name', 'medium']:,} medium;",
              f"- pointer parameters whose name differs from the prototype's: {counts['parameter names differ']:,} "
              f"(placeholders such as a0 or arg0 among them: {counts['parameter names placeholder']:,});",
              f"- struct members that are unnamed now (unkXX) where a fitting Capcom struct has a name: "
              f"{counts['members unnamed now']:,};",
              f"- unnamed-field uses (`p->unkXX` on a matched parameter) that a fitting struct names: "
              f"{counts['fields fixed']:,};",
              f"- raw offsets in the functions whose parameter struct fits: "
              f"{counts['raw offsets in those functions']:,};",
              f"- pairs to functions we had named already, where our name is Capcom's: "
              + ", ".join(f"{c} {counts['already named', c, True]:,} of "
                          f"{counts['already named', c, True] + counts['already named', c, False]:,}"
                          for c in ("high", "medium")) + ";",
              f"- structs: {counts['struct fits', 'high'] + counts['struct fits', 'medium']:,} fit, "
              f"{counts['struct unresolved']:,} fit more than one same-named layout, "
              f"{counts['struct does not fit']:,} do not fit.", "",
              "Every line is in the .tsv beside this file."]
    out.with_suffix(".md").write_text("\n".join(lines) + "\n")
    print(f"{out.with_suffix('.tsv')}: {len(rows):,} rows; "
          + ", ".join(f"{k} {v}" for k, v in sorted(by_kind.items())))


if __name__ == "__main__":
    main()
