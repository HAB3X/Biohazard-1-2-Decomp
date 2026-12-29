#!/usr/bin/env python3
"""Rename functions, data and other names across the tree, each in the game and the program it belongs to.

    .venv/bin/python -I tools/rename.py RENAMES.tsv [--dry] [--apply-rest]

RENAMES.tsv rows (tab-separated; lines starting # are left out):

    old <TAB> new <TAB> game (f1, f2 or empty) <TAB> src line (optional, without "// src: ") <TAB> program (optional)

It refuses the whole file when one row is refused (--apply-rest applies the others), and writes nothing with --dry.
Then write the generated lists again (tools/signs.py, bugs.py --write, todo.py --write, versions.py), run
tools/checks.py and build both games.

How it decides, occurrence by occurrence (docs/CHECKS.md, "Renaming"):
- An address name (func_, D_ or jtbl_ and an address) belongs to one game and one program: the program whose address
  range holds the address (an overlay address in several overlays' ranges needs the program column, unless only one
  of them uses the name). Its short forms (func_1C1D40 for func_001C1D40) are renamed with it.
- Each occurrence has a game: a File 1 file's, File 1's; a File 2 file's, File 2's; a file of both games' uses File 1's
  names, except on lines only File 2 compiles (#ifdef VERSION_F2 and the like), which use File 2's. A File 2 occurrence
  of a name that File 2's shared lists (*.shared.symbol_addrs.txt, main-overlay-refs) carry is File 1's name, and in
  those lists every name is File 1's: a File 2 row never renames them.
- Each occurrence has a program: a source file's (tools/folders.py), a symbol list's (its file name); headers and docs
  have none. Another program's use of an overlay's address name is either that program's own function at the same
  address (left alone) or a call into the overlay by address (main links without the overlay's list): such a function
  keeps its address name, and the row is refused. A header or doc line is renamed only when the name means one thing.
- Never inside string or character literals, never in file names (tick_f2.c), never after "formerly".
- Twins: old + "F2" / "_f2" are renamed to new + the same ending.
- A new name already used is refused, unless it is an old name of the same file (A->B and B->A swap), or the row
  gives one game's copy the name the other game's copy of the same function or data already has (a twin, below).
- Twins (one name for one thing in both games, decided 2026-12-25): a File 2 row may take a name that File 1's
  own lists hold for the same program, when File 2's own lists do not have it and every place that already uses it is
  File 1's or both games' (or is the `#define NEW OLD` line that maps it, which goes). When a file of both games
  defines that function, File 2's skip list (config/<ELF>/<program>.shared_skip.txt) gets a line for it, so File 2
  builds only its own copy. The same holds the other way round for a File 1 row.
- Symbol lists: the src line replaces the `// src:` lines above every renamed entry (and drops `guess` unless the src
  word is COMMUNITY). A function's or data's address name with no entry gets `new = 0xADDR; // type:func` (data:
  `new = 0xADDR;`) in its own program's own list (never main's list for an overlay address, never a File 2 shared list).
  Another program that names an overlay's data gets an entry in its own list too; for main, the list only main reads
  (File 1: main-overlay-refs.symbol_addrs.txt). File 2's main has none of its own, so such a File 2 row is refused.
"""
import argparse
import bisect
import re
import subprocess
import sys
from collections import defaultdict, namedtuple
from pathlib import Path

import yaml

TOOLS = Path(__file__).resolve().parent
sys.path.insert(0, str(TOOLS))
import folders  # noqa: E402

ELF = {"f1": "SLPM_654.28", "f2": "SLPM_656.92"}
GAME_OF_ELF = {e: g for g, e in ELF.items()}
ADDRESS = re.compile(r"(func|D|jtbl)_([0-9A-F]{6,8})")
WORD = re.compile(r"[A-Za-z_]\w*")
# a comment, or a literal: a comment's apostrophes (D_0023BDE8's list) start no character literal
OTHER = {"f1": "f2", "f2": "f1"}
TWIN_SKIP = "link: File 2 builds its own copy (the same function, named as in File 1)"
COMMENT_OR_LITERAL = re.compile(r'/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'', re.S)
FILE_NAME_AFTER = re.compile(r"\.(?:c|h|s|inc|md|txt|tsv|yaml|json|o)\b")
CONDITIONAL = re.compile(r"^[ \t]*#[ \t]*(if|ifdef|ifndef|elif|else|endif)\b(.*)$")
ENTRY = re.compile(r"^(\w+)( = 0x[0-9A-Fa-f]+;)(.*)$")
EDITED = re.compile(r"\.(c|h|s|inc|txt|tsv|md)$")
# written by the tools; never edited here
GENERATED = re.compile(r"^(config/ratchet\.tsv|config/drafts_broken\.txt|config/[^/]+/functions\.tsv|config/progress/.*"
                       r"|config/donors(\.tsv|/.*)|docs/UNFINISHED\.md|docs/unfinished/.*|docs/ORIGINAL_BUGS\.md"
                       r"|docs/VERSIONS\.md|(src|libraries|include)/.+/README\.md)$")
ANY = "*"                                                        # an occurrence with no program (a header, a doc)
# The list only main reads, for an overlay's data that main's C names: main's own list is read by every overlay, so an
# overlay address there would name another overlay's bytes at the same address. File 2's main-overlay-refs holds File
# 1's names (list_kind), so a File 2 name has no such list.
MAIN_OVERLAY_DATA = {"f1": f"config/{ELF['f1']}/main-overlay-refs.symbol_addrs.txt"}

Row = namedtuple("Row", "old new game src program")
Use = namedtuple("Use", "path line game program")               # game None: either; program ANY: none


class Refused(Exception):
    pass


# --- names ---------------------------------------------------------------------------------------------------------

def canonical(word):
    """func_1C1D40 -> func_001C1D40: an address name in its 8-digit form; any other word as it is."""
    m = ADDRESS.fullmatch(word)
    return f"{m[1]}_{int(m[2], 16):08X}" if m else word


def address_of(name):
    m = ADDRESS.fullmatch(name)
    return int(m[2], 16) if m else None


def read_rows(text):
    rows = []
    for line in text.splitlines():
        if not line.strip() or line.startswith("#"):
            continue
        cells = [c.strip() for c in line.split("\t")] + ["", "", "", ""]
        old, new, game, src, program = cells[:5]
        if game not in ("", "f1", "f2"):
            raise Refused(f"{old}: the game must be f1, f2 or empty, not {game!r}")
        if address_of(old) is not None and not game:
            raise Refused(f"{old}: an address name needs its game (f1 or f2)")
        rows.append(Row(canonical(old), new, game or None, src, program or None))
    return rows


# --- the preprocessor's version lines ------------------------------------------------------------------------------

def _condition(expr, game):
    """True, False or None (cannot tell) for an #if expression in `game`: VERSION_F1* and VERSION_F2* are known for
    which game they belong to; any other macro is unknown."""
    tokens = re.findall(r"defined|\w+|&&|\|\||[!()]", expr.split("//")[0].split("/*")[0])
    pos = 0

    def peek():
        return tokens[pos] if pos < len(tokens) else None

    def take():
        nonlocal pos
        pos += 1
        return tokens[pos - 1]

    def macro(name):
        if name in ("VERSION_F1", "VERSION_F2"):
            return name == f"VERSION_{game.upper()}"
        if name.startswith(("VERSION_F1_", "VERSION_F2_")):
            return None if name.startswith(f"VERSION_{game.upper()}_") else False
        return None

    def unary():
        t = take()
        if t == "!":
            v = unary()
            return None if v is None else not v
        if t == "(":
            v = either()
            if take() != ")":
                raise ValueError
            return v
        if t == "defined":
            paren = peek() == "("
            if paren:
                take()
            v = macro(take())
            if paren and take() != ")":
                raise ValueError
            return v
        if t.isdigit():
            return t != "0"
        return macro(t)

    def both():
        v = unary()
        while peek() == "&&":
            take()
            w = unary()
            v = False if v is False or w is False else (True if v and w else None)
        return v

    def either():
        v = both()
        while peek() == "||":
            take()
            w = both()
            v = True if v is True or w is True else (False if v is False and w is False else None)
        return v

    try:
        v = either()
        return v if pos == len(tokens) else None
    except (ValueError, IndexError, TypeError):
        return None


def _and(a, b):
    return False if a is False or b is False else (True if a is True and b is True else None)


def _or(a, b):
    return True if a is True or b is True else (False if a is False and b is False else None)


def _not(a):
    return None if a is None else not a


def line_games(text):
    """For each line of a C file or header: the set of games that may compile it ({"f1", "f2"} outside version lines).
    Each open #if keeps, per game, whether an earlier branch was taken and whether this one is (True, False or None)."""
    frames, out = [], []
    lines = text.split("\n")
    i = 0
    while i < len(lines):
        line, n = lines[i], 1
        while line.endswith("\\") and i + n < len(lines):
            line = line[:-1] + lines[i + n]
            n += 1
        if m := CONDITIONAL.match(line):
            kind, rest = m[1], m[2].strip()
            word = rest.split()[0] if rest.split() else ""
            cond = {"ifdef": f"defined({word})", "ifndef": f"!defined({word})"}.get(kind, rest)
            if kind in ("if", "ifdef", "ifndef"):
                frames.append({g: (False, _condition(cond, g)) for g in ELF})
            elif kind in ("elif", "else") and frames:
                for g, (before, now) in frames[-1].items():
                    taken = _or(before, now)
                    frames[-1][g] = (taken, _not(taken) if kind == "else" else _and(_not(taken), _condition(cond, g)))
            elif kind == "endif" and frames:
                frames.pop()
        games = {g for g in ELF if all(f[g][1] is not False for f in frames)}
        out += [games] * n
        i += n
    return out


# --- the tree ------------------------------------------------------------------------------------------------------

def program_ranges(root):
    """{(game, program): (low, high)}: the addresses each program's code, data and bss take."""
    ranges = {}
    for game, elf in ELF.items():
        for spec in sorted((root / "config" / elf).glob("*.yaml")):
            if spec.name.count(".") != 1:                        # game.en.yaml: the same program's English build
                continue
            cfg = yaml.safe_load(spec.read_text())
            segments = cfg.get("segments", [])
            end = segments[-1][0] if segments and isinstance(segments[-1], list) else None
            for seg in segments:
                if isinstance(seg, dict) and seg.get("type") == "code" and end is not None:
                    low = seg["vram"]
                    ranges[game, spec.stem] = (low, low + (end - seg["start"]) + int(seg.get("bss_size", 0)))
                    break
    return ranges


def list_kind(rel):
    """(game, program, shared) of a list under config/<ELF>/, or None. `shared`: File 2's lists of File 1 names."""
    parts = rel.split("/")
    if len(parts) != 3 or parts[0] != "config" or parts[1] not in GAME_OF_ELF:
        return None
    game, name = GAME_OF_ELF[parts[1]], parts[2]
    program = "main" if name in ("symbol_addrs.txt", "shared.symbol_addrs.txt") or name.startswith("main") \
        else name.split(".")[0]
    shared = game == "f2" and (".shared." in f".{name}" or "overlay-refs" in name or name.endswith("shared_skip.txt"))
    return game, program, shared


class Tree:
    def __init__(self, root):
        self.root = Path(root).resolve()
        listed = subprocess.run(["git", "ls-files", "--cached", "--others", "--exclude-standard"], cwd=self.root,
                                capture_output=True, text=True, check=True).stdout.split("\n")
        self.texts = {}
        for rel in sorted(set(filter(None, listed))):
            if EDITED.search(rel) and not rel.startswith(("tools/", "asm/", "build/")) and not GENERATED.match(rel):
                try:
                    self.texts[rel] = (self.root / rel).read_text(encoding="utf-8")
                except (UnicodeDecodeError, FileNotFoundError, IsADirectoryError):
                    pass
        self.ranges = program_ranges(self.root)
        self.data_users = defaultdict(set)                       # row -> other programs that use its data by name
        # File 1 names in File 2's shared lists, by the program that reads them (an overlay reads main's too)
        self.mapped = defaultdict(set)
        self.listed = defaultdict(set)                           # (game, name) -> programs whose own lists have it
        for rel, text in self.texts.items():
            if kind := list_kind(rel):
                names = {canonical(m[1]) for m in re.finditer(r"(?m)^(\w+) = ", text)}
                if kind[2]:
                    self.mapped[kind[1]] |= names
                else:
                    for name in names:
                        self.listed[kind[0], name].add(kind[1])

    def programs_at(self, game, address):
        return sorted(p for (g, p), (low, high) in self.ranges.items() if g == game and low <= address < high)

    def mapped_for(self, program):
        return self.mapped[program] | (self.mapped["main"] if program not in (ANY, "main") else set())

    def uses(self, wanted):
        """{canonical name: [(Use, start, end)]} of the `wanted` names (canonical forms) outside literals and file
        names, each with its game and program."""
        found = defaultdict(list)
        for rel, text in self.texts.items():
            if not any(w in text for w in self._plain(wanted)):
                continue
            for word, start, end, line, game, program in self._words(rel, text, wanted):
                found[canonical(word)].append((Use(rel, line, game, program), start, end))
        return found

    def _plain(self, wanted):
        """Substrings that any spelling of a wanted name contains (func_001C1D40 is also written func_1C1D40)."""
        out = set()
        for w in wanted:
            m = ADDRESS.fullmatch(w)
            out.add(f"{m[1]}_{int(m[2], 16):X}"[-4:] if m else w)
        return out

    def _words(self, rel, text, wanted):
        masked = COMMENT_OR_LITERAL.sub(lambda m: m[0] if m[0].startswith("/") else " " * len(m[0]), text) \
            if rel.endswith((".c", ".h", ".s", ".inc")) else text
        kind = list_kind(rel)
        if kind:
            game, program, shared = kind
            per_line = None
            fixed = ("f1" if shared else game, program)
        elif rel.startswith(("src/", "libraries/")) and rel.endswith((".c", ".s", ".inc", ".h")):
            try:
                program = folders.program_of(rel)
            except SystemExit:
                program = ANY
            try:
                owner = folders.built_for(rel)
            except SystemExit:
                owner = folders.owner(rel)
            per_line = line_games(text) if owner == folders.BOTH and rel.endswith((".c", ".h")) else None
            fixed = (None if owner == folders.BOTH else owner, program)
        elif rel.startswith("include/") and rel.endswith((".h", ".inc", ".s")):
            owner = folders.owner(rel)
            per_line = line_games(text) if owner == folders.BOTH else None
            fixed = (None if owner == folders.BOTH else owner, ANY)
        else:
            per_line, fixed = None, (None, ANY)
        starts = [0] + [m.end() for m in re.finditer("\n", masked)]
        for m in WORD.finditer(masked):
            word = m[0]
            if (canonical(word) if word.startswith(("func_", "D_", "jtbl_")) else word) not in wanted:
                continue
            line = bisect.bisect_right(starts, m.start()) - 1
            if FILE_NAME_AFTER.match(masked, m.end()) or masked[max(0, m.start() - 9):m.start()] == "formerly ":
                continue
            game, program = fixed
            if per_line is not None:
                games = per_line[line]
                if not games:
                    continue                                     # compiled for no game
                is_f2_only = games == {"f2"}
                shared_file = rel.startswith(("src/", "libraries/"))
                game = "f2" if is_f2_only else ("f1" if games == {"f1"} or shared_file else None)
            if game == "f2" and not kind and canonical(m[0]) in self.mapped_for(program):
                game = "f1"                                      # File 1's name, resolved by File 2's shared lists
            yield m[0], m.start(), m.end(), line + 1, game, program


# --- deciding ------------------------------------------------------------------------------------------------------

def with_twins(rows, uses):
    out = list(rows)
    for r in rows:
        if address_of(r.old) is None:
            out += [Row(r.old + end, r.new + end, r.game, r.src, r.program) for end in ("F2", "_f2")
                    if r.old + end in uses]
    return out


def owner_program(tree, row, uses):
    """The program an address row's name belongs to, or Refused."""
    address = address_of(row.old)
    places = tree.programs_at(row.game, address)
    if not places:
        raise Refused(f"{row.old}: 0x{address:08X} is in no {row.game} program's addresses")
    if "main" in places:
        return "main"
    if row.program:
        if row.program not in places:
            raise Refused(f"{row.old}: 0x{address:08X} is not in {row.game} {row.program}'s addresses "
                          f"({', '.join(places)} have it)")
        return row.program
    if len(places) == 1:
        return places[0]
    using = sorted({u.program for u, *_ in uses.get(row.old, []) if u.game == row.game and u.program in places})
    if len(using) == 1:
        return using[0]
    raise Refused(f"{row.old}: 0x{address:08X} is in {', '.join(places)}, and {', '.join(using) or 'none'} use the "
                  f"name: give the program (5th column)")


def decide(tree, use, row, owner, uses):
    """"rename", "leave" or why the row is refused, for one occurrence of the row's old name."""
    address = address_of(row.old)
    game = use.game
    if row.old[:3] in ("f1_", "f2_"):                            # f2_D_0024B328: that game's, wherever it stands
        game = row.old[:2]
    if game is None and row.game:
        others = {u.game for u, *_ in uses[row.old] if u.game and u.game != row.game}
        if others:
            return f"{use.path}:{use.line} uses {row.old} where either game's could be meant"
        game = row.game
    if row.game and game != row.game:
        return "leave"
    if not owner or owner == "main" or use.program == owner:
        return "rename"
    if address is None:                                          # a name given a program
        return "leave" if use.program != ANY and use.program in tree.listed[row.game, row.old] else "rename"
    if use.program == ANY:
        own = {u.program for u, *_ in uses[row.old] if u.game == row.game and u.program not in (owner, ANY)
               and u.program in tree.programs_at(row.game, address)}
        return (f"{use.path}:{use.line}: {row.old} is also {', '.join(sorted(own))}'s own, so this line could mean "
                f"either") if own else "rename"
    if use.program in tree.programs_at(row.game, address):
        return "leave"                                           # that program's own function at the same address
    if row.old.startswith("D_") and list_kind(use.path):
        return "rename"                                          # another list's entry or note for the same data
    if row.old.startswith("D_") and (use.program != "main" or row.game in MAIN_OVERLAY_DATA):
        tree.data_users[row].add(use.program)                    # apply() gives that program's list an entry
        return "rename"
    if row.old.startswith("D_"):
        return (f"{use.path}:{use.line}: main uses {row.old}, {owner}'s data, and File 2's main has no list of its own "
                f"for overlay data (main-overlay-refs holds File 1's names): it keeps its address name")
    return (f"{use.path}:{use.line}: {use.program} uses {row.old}, {owner}'s function, by its address name: a function "
            f"another program calls by address keeps its address name")


def plan(tree, rows):
    """({path: [(start, end, row)]}, {row: why refused}, [notes], [(row, owner program)])."""
    uses = tree.uses({w for r in rows for w in (r.old, r.new, r.old + "F2", r.old + "_f2", r.new + "F2", r.new + "_f2")})
    rows = with_twins(rows, uses)
    olds = {r.old for r in rows}
    refused, notes, edits, owned = {}, [], defaultdict(list), []
    for r in rows:
        if r.old not in uses:
            refused[r] = f"{r.old} is not found"
        elif not WORD.fullmatch(r.new) or address_of(r.new) is not None:
            refused[r] = f"{r.new!r} is not a name"
        elif r.new in uses and r.new not in olds and (why := twin_refusal(tree, r, uses)):
            refused[r] = why
        else:
            try:
                owned.append((r, owner_program(tree, r, uses) if address_of(r.old) is not None else r.program))
            except Refused as e:
                refused[r] = str(e)
    for old in {r.old for r, _ in owned}:
        for use, start, end in uses[old]:
            fits = []
            for r, owner in owned:
                if r.old != old or r in refused:
                    continue
                said = decide(tree, use, r, owner, uses)
                if said == "rename":
                    fits.append(r)
                elif said == "leave":
                    if use.program not in (ANY, owner) and (not r.game or use.game == r.game):
                        notes.append(f"{use.path}:{use.line}: {old} left as it is ({use.program}'s own)")
                else:
                    refused[r] = said
            if len(fits) > 1:
                for r in fits:
                    refused[r] = f"{use.path}:{use.line}: more than one row renames {old} here"
            elif fits:
                edits[use.path].append((start, end, fits[0]))
    renamed = {r for found in edits.values() for *_, r in found}
    for r, owner in owned:
        if r not in refused and r not in renamed:
            refused[r] = f"nothing of {r.game or 'either game'}{' ' + owner if owner else ''} uses {r.old}"
    kept = {p: [(s, e, r) for s, e, r in found if r not in refused] for p, found in edits.items()}
    return {p: v for p, v in kept.items() if v}, refused, notes, [(r, o) for r, o in owned if r not in refused]


def twin_refusal(tree, row, uses):
    """None when the row gives one game's copy the name the other game's copy already has (a twin), else why the row
    is refused. A use of the new name is fine when it is the other game's or both games' (a file of both games, a
    header), or sits in a file that maps the new name to the old one (`#define NEW OLD`: that line goes)."""
    first = uses[row.new][0][0]
    used = f"{row.new} is already used ({first.path}:{first.line})"
    if not row.game or address_of(row.old) is None:
        return used
    try:
        owner = owner_program(tree, row, uses)
    except Refused as e:
        return str(e)
    other = OTHER[row.game]
    if owner not in tree.listed[other, row.new]:
        return used + f", and {other}'s {owner} lists do not have it"
    if tree.listed[row.game, row.new]:
        return used + f", and {row.game}'s own lists have it too"
    mapping = re.compile(rf"(?m)^[ \t]*#[ \t]*define[ \t]+{re.escape(row.new)}[ \t]+{re.escape(row.old)}[ \t]*$")
    for use, *_ in uses[row.new]:
        if use.game != row.game or use.program not in (owner, ANY) or mapping.search(tree.texts[use.path]):
            continue
        code = COMMENT_OR_LITERAL.sub(lambda m: re.sub(r"[^\n]", " ", m[0]), tree.texts[use.path]).split("\n")[use.line - 1]
        if re.search(rf"\b{re.escape(row.new)}\b", code):            # a comment that names it is no use
            return f"{use.path}:{use.line}: {row.game} already uses {row.new} here"
    return None


def twin_rows(tree, rows_owned):
    """The (row, owner) pairs of twin rows: their new name is in the other game's lists."""
    return [(r, o) for r, o in rows_owned if r.game and o and o in tree.listed[OTHER[r.game], r.new]]


def defined_in_both_games_file(tree, name, program):
    """Whether a C file of both games, built into `program`, defines function `name` (or defines it under another
    name that a `#define OTHER name` line maps to it)."""
    for rel, text in tree.texts.items():
        if not rel.startswith(("src/", "libraries/")) or not rel.endswith(".c") or name not in text:
            continue
        try:
            if folders.owner(rel) != folders.BOTH or folders.program_of(rel) != program:
                continue
        except SystemExit:
            continue
        masked = COMMENT_OR_LITERAL.sub(lambda m: re.sub(r"[^\n]", " ", m[0]), text)
        spellings = [name] + re.findall(rf"(?m)^[ \t]*#[ \t]*define[ \t]+(\w+)[ \t]+{re.escape(name)}[ \t]*$", masked)
        heads = "|".join(re.escape(x) for x in spellings)
        if re.search(rf"(?m)^(?![ \t#/*])[^;\n]*\b(?:{heads})[ \t]*\([^;]*$", masked):
            return True
    return False


def apply_twins(tree, out, rows_owned):
    """For twin rows: drop the `#define NEW NEW` lines the rename left, and give the game's skip list a line for each
    function a file of both games also defines."""
    for r, owner in twin_rows(tree, rows_owned):
        same = re.compile(rf"(?m)^[ \t]*#[ \t]*define[ \t]+{re.escape(r.new)}[ \t]+{re.escape(r.new)}[ \t]*\n")
        for rel in list(out):
            out[rel] = same.sub("", out[rel])
        if not r.old.startswith("func_") or not defined_in_both_games_file(tree, r.new, owner):
            continue
        skip = f"config/{ELF[r.game]}/{owner}.shared_skip.txt"
        text = out.get(skip, tree.texts.get(skip, ""))
        if not re.search(rf"(?m)^{re.escape(r.new)}\b", text):
            out[skip] = text + ("" if not text or text.endswith("\n") else "\n") + f"{r.new}  # {TWIN_SKIP}\n"


def own_list(game, program):
    return f"config/{ELF[game]}/" + ("symbol_addrs.txt" if program == "main" else f"{program}.symbol_addrs.txt")


def apply(tree, edits, rows_owned):
    """The new text of each changed file: the renames, the src lines above renamed list entries, and an entry in its own
    program's own list for each renamed function or data address name that has none."""
    out = {}
    for rel, found in edits.items():
        text = tree.texts[rel]
        parts, at = [], 0
        for start, end, r in sorted(found, key=lambda f: f[0]):
            parts += [text[at:start], r.new]
            at = end
        text = "".join(parts) + text[at:]
        if list_kind(rel):
            text = with_src_lines(text, {r.new: r.src for _, _, r in found if r.src})
        out[rel] = text
    for r, owner in rows_owned:
        address = address_of(r.old)
        renamed = any(r in {x for *_, x in f} for f in edits.values())
        if address is None or not r.old.startswith(("func_", "D_")) or not renamed:
            continue
        lst = own_list(r.game, owner)
        low, high = tree.ranges[r.game, owner]
        assert low <= address < high, f"{r.old} is outside {owner}"   # never an overlay address in main's list
        base = f"config/{ELF[r.game]}/"
        reads = [own_list(r.game, owner), base + f"{owner}.shared.symbol_addrs.txt", base + "shared.symbol_addrs.txt"] \
            + ([own_list(r.game, "main")] if owner != "main" else [])
        if any(re.search(rf"(?m)^{re.escape(r.new)} = ", out.get(x, tree.texts.get(x, ""))) for x in reads):
            continue
        text = out.get(lst, tree.texts.get(lst, ""))
        notes = (["type:func"] if r.old.startswith("func_") else []) + ([] if r.src else ["guess"])
        entry = ((f"// src: {r.src}\n" if r.src else "")
                 + f"{r.new} = 0x{address:08X};{' // ' + ' '.join(notes) if notes else ''}\n")
        out[lst] = text + ("" if not text or text.endswith("\n") else "\n") + entry
    for r, owner in rows_owned:                                  # another overlay's data, used by its name
        for program in sorted(tree.data_users.get(r, ())):
            add_entry(tree, out, r, program)
    apply_twins(tree, out, rows_owned)
    return out


def add_entry(tree, out, r, program):
    """`new = 0xADDR;` in the program's own list (main: MAIN_OVERLAY_DATA, for an overlay's data), unless a list it reads
    (its own, its shared one, main's) has it."""
    base = f"config/{ELF[r.game]}/"
    lst = MAIN_OVERLAY_DATA[r.game] if program == "main" else own_list(r.game, program)
    reads = [lst, own_list(r.game, program), base + f"{program}.shared.symbol_addrs.txt", base + "symbol_addrs.txt",
             base + "shared.symbol_addrs.txt"]
    if any(re.search(rf"(?m)^{re.escape(r.new)} = ", out.get(x, tree.texts.get(x, ""))) for x in reads):
        return
    text = out.get(lst, tree.texts.get(lst, ""))
    entry = ((f"// src: {r.src}\n" if r.src else "")
             + f"{r.new} = 0x{address_of(r.old):08X};{'' if r.src else ' // guess'}\n")
    out[lst] = text + ("" if not text or text.endswith("\n") else "\n") + entry


def with_src_lines(text, src_by_name):
    """Put `// src: <line>` above each entry renamed with a src line, in place of the src lines it had."""
    if not src_by_name:
        return text
    lines, out = text.split("\n"), []
    for line in lines:
        m = ENTRY.match(line)
        if m and m[1] in src_by_name:
            while out and out[-1].startswith("// src:"):
                out.pop()
            src = src_by_name[m[1]]
            beside = m[3] if re.match(r"[\w-]+", src)[0] == "COMMUNITY" else re.sub(r"\s*\bguess\b", "", m[3])
            out += [f"// src: {src}", f"{m[1]}{m[2]}{beside}"]
        else:
            out.append(line)
    return "\n".join(out)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("renames", type=Path)
    ap.add_argument("--dry", action="store_true", help="say what would change; write nothing")
    ap.add_argument("--apply-rest", action="store_true", help="apply the rows that are not refused")
    ap.add_argument("--root", type=Path, default=TOOLS.parent, help=argparse.SUPPRESS)
    a = ap.parse_args()
    try:
        tree = Tree(a.root)
        edits, refused, notes, owned = plan(tree, read_rows(a.renames.read_text()))
    except Refused as e:
        sys.exit(f"rename: {e}")
    for line in notes:
        print(f"rename: {line}")
    for r, why in refused.items():
        print(f"rename: REFUSED {r.old} -> {r.new}: {why}", file=sys.stderr)
    if refused and not a.apply_rest:
        sys.exit(f"rename: {len(refused)} rows refused; nothing written (--apply-rest applies the others)")
    changed = apply(tree, edits, owned)
    counts = defaultdict(int)
    for found in edits.values():
        for *_, r in found:
            counts[r] += 1
    for r, n in counts.items():
        print(f"{r.old} -> {r.new}: {n}")
    if not a.dry:
        for rel, text in changed.items():
            (tree.root / rel).parent.mkdir(parents=True, exist_ok=True)
            (tree.root / rel).write_text(text, encoding="utf-8")
    print(f"{len(changed)} files{' (dry run: nothing written)' if a.dry else ''}")


if __name__ == "__main__":
    main()
