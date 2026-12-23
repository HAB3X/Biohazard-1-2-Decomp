#!/usr/bin/env python3
"""Named numbers: the families of numbers the games' code compares and switches on (enemy types, item ids, scenarios,
pad buttons ...), the headers that name them, and the lint that finds a bare number where a name exists.

    python -I tools/enums.py --list                      # the families and how many values each names
    python -I tools/enums.py --emit DIR                  # write every family's header under DIR (include/enums)
    python -I tools/enums.py --lint                      # report bare numbers in src/ (a summary per family)
    python -I tools/enums.py --lint --tsv OUT.tsv        # ... and every finding, one per row
    python -I tools/enums.py --check                     # fail if a family has more bare named numbers than
                                                         # config/enums/allowed.tsv allows (--write-allowed lowers it)
    python -I tools/enums.py --fix FILE.c ...            # write the names into these files (never the whole tree
                                                         # in one go: build all 19 programs after each batch)
    python -I tools/enums.py --actions                   # write each enemy's action family again from its action
                                                         # table (src/game/enemies/<enemy>/step_tables*.c)

A family is one file, config/enums/<family>.tsv. Lines starting `#:` describe it; the rows name its values:

    #: enum EnemyType               the C name (`flags PadButton` for bits that are combined with |)
    #: header enemy_type.h          the header --emit writes
    #: existing capcom/pad_2.h      or: the names already live in this header; --emit writes none
    #: radix dec                    how --emit and --fix write nothing but the header's numbers (dec or hex)
    #: about One line or more saying what the number is and what proves the names.
    #: field Enemy,Thing kind       where the number lives: a member, and the struct types whose member it is
    #: field * floorKind            ... `*` when no other struct has a member of that name
    #: field =gOptions unk1A        ... `=name` for a member of one named variable
    #: field Thing kind under src/game/enemies      ... only in files under that folder
    #: review Thing kind            as field, but a person must look first: counted apart, and --fix leaves it
    #: self Thing act[0] under src/game/enemies/dog     as field, but only on the function's own first parameter
    #: arg Char_FindItemSlot 2      the function's 2nd argument is one of these numbers
    #: returns Char_GetHeldWeaponKind   the function returns one
    #: var gGameDifficulty          a variable (or every element of an array) holds one
    value<TAB>name<TAB>games<TAB>confidence<TAB>evidence

`games` is both, f1 or f2 (the same number may mean different things in File 1 and File 2: one row each).
`confidence` is proven, good or lead. Only proven and good rows get a name in the header and in --fix; a lead is listed
in the header as a comment, so nobody builds on it. A value with no row has no name: the lint counts it as unnamed.

What the lint reads (text, not a compiler): comparisons (`t->kind == 5`), assignments (`t->kind = 5;`), `switch` on
the member with its `case` labels, a local that only ever holds the member (`kind = t->kind; switch (kind)`), the
listed function arguments and return values, and for flags `&`, `|`, `&=`, `|=`, `^=`. A member rule with struct types
only fires when the variable is declared with one of those types in the function, at file level, or is a member of
that type in a header, so `kind` on an Enemy is not confused with `kind` on a HitEntry.
A number two families claim goes to the first family by file name; a `field` or `self` rule beats a `review` rule.
Inside `#if VERSION_F1` / `VERSION_F2` blocks the lint uses that game's names; elsewhere the file's own game.

--fix replaces only numbers whose value has a proven or good name for that file's game, and adds the #include.
A name is the same number, so the build must stay identical; the full build is still the judge.
"""
import argparse
import bisect
import collections
import functools
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
FAMILIES = ROOT / "config" / "enums"
ALLOWED = "allowed.tsv"
COLUMNS = 120
NAMED = ("proven", "good")
CONFIDENCE = NAMED + ("lead",)
GAMES = ("both", "f1", "f2")
NUMBER = r"-?(?:0[xX][0-9A-Fa-f]+|\d+)[uUlL]*"
NUM = re.compile(NUMBER)
IDENT = re.compile(r"[A-Za-z_]\w*")
MARKER = re.compile(r"/\*\s*(BOTH GAMES|FILE [12][^|]*?ONLY)\s*\|")


class FamilyError(Exception):
    """A family file that cannot be used: the message says which line and why."""


Value = collections.namedtuple("Value", "value name games confidence evidence")
Rule = collections.namedtuple("Rule", "kind bases member arg scope sure")   # kind: field, arg, returns or var
Finding = collections.namedtuple("Finding", "path line start end family value name how games sure")


class Family:
    """One family of numbers, as its config/enums file describes it."""

    def __init__(self, key):
        self.key = key
        self.c_name = ""
        self.flags = False
        self.header = key + ".h"
        self.existing = False
        self.radix = "dec"
        self.about = []
        self.rules = []
        self.values = []

    def names_for(self, value, game):
        """The named rows for a number in a file of that game ('both', 'f1' or 'f2')."""
        rows = [v for v in self.values if v.value == value and v.confidence in NAMED]
        return [v for v in rows if v.games in ("both", game)]

    def name_for(self, value, game):
        """The one name a number has in a file of that game, or None. A file for both games gets a name only when
        the name holds in both: a row for both, or a row for each game with the same name."""
        names = {v.name for v in self.names_for(value, game)}
        if game == "both" and not names:
            each = [{v.name for v in self.names_for(value, g)} for g in ("f1", "f2")]
            names = each[0] & each[1]
        if len(names) == 1:
            return names.pop()
        if self.flags and not names and value > 0:
            return self.flag_names(value, game)
        return None

    def flag_names(self, value, game):
        """A mask written as its named bits joined with |, or None when a bit of it has no name."""
        parts = []
        for v in sorted(self.values, key=lambda v: v.value):
            if v.confidence in NAMED and v.value and v.value & (v.value - 1) == 0 and value & v.value \
                    and (game == "both" and v.games == "both" or game != "both" and v.games in ("both", game)):
                parts.append(v.name)
                value &= ~v.value
        if value or len(parts) < 2:
            return None
        return "(" + " | ".join(parts) + ")"

    def number(self, value):
        return "0x%X" % value if self.radix == "hex" and value >= 0 else str(value)


def parse_number(text):
    return int(re.sub(r"[uUlL]+$", "", text), 0)


def load_family(path):
    fam = Family(path.stem)
    for n, line in enumerate(path.read_text().splitlines(), 1):
        where = "%s:%d" % (path.name, n)
        if line.startswith("#:"):
            words = line[2:].split()
            if not words:
                continue
            key, rest = words[0], words[1:]
            if key in ("enum", "flags") and len(rest) == 1:
                fam.c_name, fam.flags = rest[0], key == "flags"
            elif key in ("header", "existing") and len(rest) == 1:
                fam.header, fam.existing = rest[0], key == "existing"
            elif key == "radix" and rest in (["dec"], ["hex"]):
                fam.radix = rest[0]
            elif key == "about":
                fam.about.append(line[2:].split(None, 1)[1].strip() if rest else "")
            elif key in ("field", "review", "self") and (len(rest) == 2 or len(rest) == 4 and rest[2] == "under"):
                fam.rules.append(Rule("self" if key == "self" else "field", tuple(rest[0].split(",")), rest[1], 0,
                                      rest[3] if len(rest) == 4 else "", key != "review"))
            elif key == "arg" and len(rest) == 2 and rest[1].isdigit() and int(rest[1]) >= 1:
                fam.rules.append(Rule("arg", (), rest[0], int(rest[1]), "", True))
            elif key in ("returns", "var") and len(rest) == 1:
                fam.rules.append(Rule(key, (), rest[0], 0, "", True))
            else:
                raise FamilyError("%s: cannot read '%s'" % (where, line))
            continue
        if not line.strip() or line.startswith("#") or line.startswith("value\t"):
            continue
        cells = line.split("\t")
        if len(cells) != 5:
            raise FamilyError("%s: a row has 5 tab-separated cells (value, name, games, confidence, evidence)" % where)
        value, name, games, confidence, evidence = (c.strip() for c in cells)
        if not NUM.fullmatch(value):
            raise FamilyError("%s: '%s' is not a number" % (where, value))
        if not re.fullmatch(r"[A-Z][A-Z0-9_]*", name):
            raise FamilyError("%s: the name '%s' is not CAPITALS_WITH_UNDERSCORES" % (where, name))
        if games not in GAMES or confidence not in CONFIDENCE:
            raise FamilyError("%s: games is one of %s and confidence one of %s" % (where, GAMES, CONFIDENCE))
        if not evidence:
            raise FamilyError("%s: %s has no evidence; a value without evidence stays unnamed" % (where, name))
        row = Value(parse_number(value), name, games, confidence, evidence)
        for other in fam.values:
            if other.name == name and (other.games == games or "both" in (other.games, games)):
                raise FamilyError("%s: the name %s is used twice" % (where, name))
            if other.value == row.value and not fam.flags and other.confidence in NAMED and confidence in NAMED \
                    and (other.games == games or "both" in (other.games, games)):
                raise FamilyError("%s: %d already has the name %s for the same game" % (where, row.value, other.name))
        fam.values.append(row)
    if not fam.c_name:
        raise FamilyError("%s: no '#: enum Name' or '#: flags Name' line" % path.name)
    if not fam.about:
        raise FamilyError("%s: no '#: about' line saying what the number is and what proves the names" % path.name)
    return fam


def load_families(folder=FAMILIES, only=None):
    fams = [load_family(p) for p in sorted(Path(folder).glob("*.tsv")) if p.name != ALLOWED]
    names = {}
    for fam in fams:
        for v in fam.values:
            if names.setdefault(v.name, fam.key) != fam.key:
                raise FamilyError("the name %s is in both %s and %s" % (v.name, names[v.name], fam.key))
    if only:
        missing = set(only) - {f.key for f in fams}
        if missing:
            raise FamilyError("no such family: " + ", ".join(sorted(missing)))
        fams = [f for f in fams if f.key in only]
    return fams


# ---------------------------------------------------------------------------------------------------------- headers

def wrap(text, width, first="", rest=""):
    lines, line = [], first
    for word in text.split():
        if len(line) + len(word) + 1 > width and line.strip():
            lines.append(line.rstrip())
            line = rest
        line += word + " "
    lines.append(line.rstrip())
    return lines


def marker_for(fam):
    games = {v.games for v in fam.values}
    if games == {"f1"}:
        return "FILE 1 ONLY"
    if games == {"f2"}:
        return "FILE 2 ONLY"
    return "BOTH GAMES"


def value_lines(fam, v, last, indent="    "):
    """One value's lines in the header: the evidence trails it when it fits, and sits above it when it does not."""
    note = {"f1": "File 1. ", "f2": "File 2. "}.get(v.games, "") + v.evidence
    if fam.flags:
        code = "#define %s %s" % (v.name, fam.number(v.value))
        indent = ""
    else:
        code = "%s%s = %s%s" % (indent, v.name, fam.number(v.value), "" if last else ",")
    one = "%s /* %s */" % (code, note)
    if len(one) <= COLUMNS:
        return [one]
    out = wrap(note, COLUMNS - 3, indent + "/* ", indent + "   ")
    out[-1] += " */"
    return out + [code]


def emit_header(fam, folder="enums"):
    """The header's text for a family. Leads are listed in a comment: they have no name in the code."""
    guard = "ENUMS_" + re.sub(r"\W", "_", fam.header).upper()
    out = ["/* %s | include > %s > %s */" % (marker_for(fam), folder, fam.header),
           "/* Made by tools/enums.py from config/enums/%s.tsv:" % fam.key,
           "   change that file and run the tool, not this header. */",
           "#ifndef " + guard, "#define " + guard, ""]
    about = wrap(" ".join(fam.about), COLUMNS - 3, "/* ", "   ")
    about[-1] += " */"
    out += about
    named = sorted((v for v in fam.values if v.confidence in NAMED), key=lambda v: (v.value, v.games))
    common, split = [], {"f1": [], "f2": []}
    for v in named:
        others = [o for o in named if o.games not in ("both", v.games) and v.games != "both"
                  and (o.value == v.value or o.name == v.name)]
        if any(o.value == v.value and o.name == v.name for o in others):
            if v.games == "f1":   # the same name for the same number in both games: one line
                common.append(v._replace(games="both", evidence=v.evidence + "; File 2: " + next(
                    o.evidence for o in others if o.value == v.value and o.name == v.name)))
        elif others and not fam.flags:
            split[v.games].append(v)
        else:
            common.append(v)
    clash = split["f1"] or split["f2"]
    if not fam.flags:
        out.append("enum %s {" % fam.c_name)
    for i, v in enumerate(common):
        out += value_lines(fam, v, i == len(common) - 1 and not clash)
    if clash:   # a number or a name that differs between the games: only that game's build sees its line
        for game, test in (("f1", "#ifdef VERSION_F1"), ("f2", "#else")):
            out.append(test)
            for i, v in enumerate(split[game]):
                out += value_lines(fam, v, i == len(split[game]) - 1)
        out.append("#endif")
    if not fam.flags:
        out.append("};")
    leads = sorted((v for v in fam.values if v.confidence == "lead"), key=lambda v: v.value)
    if leads:
        out += ["", "/* Not named yet: leads, to be proven before anyone uses them."]
        for v in leads:
            out += wrap("%s %s? %s" % (fam.number(v.value), v.name, v.evidence), COLUMNS, "   ", "     ")
        out[-1] += " */"
    out += ["", "#endif", ""]
    return "\n".join(out)


# ------------------------------------------------------------------------------------------------------------- lint

def blank(text):
    """The text with comments, strings and character constants turned to spaces (same length, same lines)."""
    out, i, n = list(text), 0, len(text)
    while i < n:
        two = text[i:i + 2]
        if two == "/*":
            j = text.find("*/", i + 2)
            j = n if j < 0 else j + 2
        elif two == "//":
            j = text.find("\n", i)
            j = n if j < 0 else j
        elif text[i] in "\"'":
            j = i + 1
            while j < n and text[j] != text[i] and text[j] != "\n":
                j += 2 if text[j] == "\\" else 1
            j = min(n, j + 1)
        else:
            i += 1
            continue
        for k in range(i, j):
            if out[k] != "\n":
                out[k] = " "
        i = j
    code = "".join(out)
    # preprocessor lines too: an #ifdef between two halves of a condition is not part of the condition
    return re.sub(r"^[ \t]*#(?:[^\n\\]|\\\n|\\.)*", lambda m: re.sub(r"[^\n]", " ", m.group()), code, flags=re.M)


DIRECTIVE = re.compile(r"^[ \t]*#[ \t]*(ifdef|ifndef|if|elif|else|endif)\b([^\n]*)", re.M)


def game_regions(text, game):
    """[(position, game)]: from each position on, the game the code is for ('both', 'f1' or 'f2'), following the
    file's own game and its #if VERSION_F1 / VERSION_F2 blocks."""
    other = {"f1": "f2", "f2": "f1", None: None}
    stack, out = [], [(0, game)]
    for m in DIRECTIVE.finditer(blank_comments(text)):
        word, rest = m.group(1), m.group(2)
        if word in ("ifdef", "ifndef", "if"):
            named = re.fullmatch(r"\s*!?\s*(?:defined\s*\(?\s*)?VERSION_F([12])\s*\)?\s*", rest)
            is_for = "f" + named.group(1) if named else None
            if is_for and (word == "ifndef" or "!" in rest):
                is_for = other[is_for]
            stack.append(is_for)
        elif word == "else" and stack:
            stack[-1] = other[stack[-1]]
        elif word == "elif" and stack:
            stack[-1] = None
        elif word == "endif" and stack:
            stack.pop()
        inner = [g for g in stack if g]
        out.append((m.end(), inner[-1] if inner else game))
    return out


def blank_comments(text):
    return re.sub(r"/\*.*?\*/|//[^\n]*", lambda m: re.sub(r"[^\n]", " ", m.group()), text, flags=re.S)


def match_close(text, i, opener="(", closer=")"):
    """The index of the bracket that closes the one at i, or -1."""
    depth = 0
    for j in range(i, len(text)):
        if text[j] == opener:
            depth += 1
        elif text[j] == closer:
            depth -= 1
            if depth == 0:
                return j
    return -1


def match_open(text, i, opener="(", closer=")"):
    """The index of the bracket that opens the one closed at i, or -1."""
    depth = 0
    for j in range(i, -1, -1):
        if text[j] == closer:
            depth += 1
        elif text[j] == opener:
            depth -= 1
            if depth == 0:
                return j
    return -1


def functions(text):
    """(start of the heading, start of the body, end) of each function in blanked text."""
    out, depth, last_end, i, n = [], 0, 0, 0, len(text)
    while i < n:
        c = text[i]
        if c == "{":
            if depth == 0 and text[:i].rstrip().endswith(")"):
                end = match_close(text, i, "{", "}")
                if end < 0:
                    break
                out.append((last_end, i, end + 1))
                last_end = i = end + 1
                continue
            depth += 1
        elif c == "}":
            depth = max(0, depth - 1)
            if depth == 0:
                last_end = i + 1
        elif c == ";" and depth == 0:
            last_end = i + 1
        i += 1
    return out


MORE_DECLARED = re.compile(r"(?:\[[^\]]*\])?\s*,\s*\*+\s*(\w+)\s*(?=[,;=\[])")   # `Enemy *a, *b;`


@functools.cache
def declaration_pattern(types):
    return re.compile(r"\b(?:%s)\b\s*(?:\*\s*)*(?:const\s+)?(\w+)\s*(?=[,;)=\[])" % "|".join(map(re.escape, types)))


def declared(types, text):
    """The names declared with one of the struct types in this text (parameters, locals, globals, members)."""
    names = set()
    for m in declaration_pattern(types).finditer(text):
        names.add(m.group(1))
        at = m.end()
        while more := MORE_DECLARED.match(text, at):
            names.add(more.group(1))
            at = more.end()
    return names


class Source:
    """One C file, ready for the lint."""

    def __init__(self, path, text, members=None):
        self.path = path
        self.text = text
        self.code = blank(text)
        self.funcs = functions(self.code)
        self.outside = self._outside()
        self._outside_names = {}
        self.members = members or {}
        self.starts = [0] + [m.end() for m in re.finditer("\n", text)]
        m = MARKER.search(text[:300])
        mark = m.group(1) if m else "BOTH GAMES"
        self.game = "both" if "BOTH" in mark or ("FILE 1" in mark and "FILE 2" in mark) \
            else "f1" if "FILE 1" in mark else "f2"
        self.regions = game_regions(text, self.game)
        self.region_starts = [r[0] for r in self.regions]

    def declared_outside(self, types):
        """declared() over the file outside its functions, once per set of types (the same for every function)."""
        if types not in self._outside_names:
            self._outside_names[types] = declared(types, self.outside)
        return self._outside_names[types]

    def game_at(self, pos):
        return self.regions[bisect.bisect_right(self.region_starts, pos) - 1][1]

    def _outside(self):
        parts, at = [], 0
        for _, body, end in self.funcs:
            parts.append(self.code[at:body])
            at = end
        parts.append(self.code[at:])
        return " ".join(parts)

    def line(self, pos):
        return bisect.bisect_right(self.starts, pos)


def header_members(types_by_rule, include):
    """For each set of struct types: the names declared with them in the headers (members of other structs, globals)."""
    texts = [blank(p.read_text(errors="replace")) for p in sorted(Path(include).rglob("*.h"))] \
        if Path(include).is_dir() else []
    return {types: set().union(*(declared(types, t) for t in texts)) if texts else set() for types in types_by_rule}


def carriers(src, fam, func):
    """{(start, end): sure} for every expression in the function that holds one of the family's numbers."""
    head, body, end = func
    code = src.code
    found = {}
    where = Path(src.path).as_posix()
    for rule in fam.rules:
        if rule.kind == "returns":
            for m in re.finditer(r"(?<![\w.>])%s\s*\(" % re.escape(rule.member), code[body:end]):
                close = match_close(code, body + m.end() - 1)
                if 0 <= close < end:
                    found[(body + m.start(), close + 1)] = True
            continue
        if rule.kind == "var":
            for m in re.finditer(r"(?<![\w.>])%s\b(?:\s*\[[^\]]*\])*" % re.escape(rule.member), code[body:end]):
                found[(body + m.start(), body + m.end())] = True
            continue
        if rule.kind not in ("field", "self") or rule.scope and rule.scope not in where:
            continue
        member = r"\s*".join(re.escape(part) for part in re.split(r"(\[|\])", rule.member) if part)
        typed = tuple(b for b in rule.bases if b != "*" and not b.startswith("="))
        local = declared(typed, code[head:end]) | src.declared_outside(typed) if typed else set()
        if rule.kind == "self":
            local &= {first_parameter(code, head, body)}
        for m in re.finditer(r"(->|\.)\s*%s(?![\w\[])" % member, code[body:end]):
            at = body + m.start()
            start = base_start(code, at, body)
            if start is None:
                continue
            base = code[start:at].strip()
            name = IDENT.findall(re.sub(r"\[[^\]]*\]", "", base))
            last = name[-1] if name else ""
            chained = bool(re.search(r"(->|\.)\s*%s\s*(\[[^\]]*\]\s*)*$" % re.escape(last), base)) if last else False
            ok = "*" in rule.bases \
                or any(b[1:] == last and not chained for b in rule.bases if b.startswith("=")) \
                or (typed and rule.kind == "field" and base.endswith(")")
                    and re.search(r"\(\s*(?:struct\s+)?(?:%s)\s*\*\s*\)" % "|".join(map(re.escape, typed)), base)) \
                or (typed and not chained and last in local) \
                or (typed and chained and rule.kind == "field" and last in src.members.get(typed, ()))
            if ok:
                span = (start, body + m.end())
                found[span] = found.get(span, False) or rule.sure
    return found


def first_parameter(code, head, body):
    """The name of a function's first parameter, or "" (the heading is code[head:body])."""
    close = code.rfind(")", head, body)
    opened = match_open(code, close) if close >= 0 else -1
    if opened < head:
        return ""
    first = code[opened + 1:split_args(code, opened + 1, close)[0][1]]
    names = IDENT.findall(re.sub(r"\[[^\]]*\]", "", first))
    return names[-1] if len(names) > 1 else ""


def base_start(code, at, floor):
    """Where the expression before a `->member` or `.member` at `at` starts, or None."""
    i = at - 1
    while True:
        while i >= floor and code[i].isspace():
            i -= 1
        if i < floor:
            return None
        if code[i] == "]":
            i = match_open(code, i, "[", "]") - 1
            continue
        if code[i] == ")":
            opened = match_open(code, i)
            return opened if opened >= floor else None
        j = i
        while j >= floor and (code[j].isalnum() or code[j] == "_"):
            j -= 1
        if j == i:
            return None
        k = j
        while k >= floor and code[k].isspace():
            k -= 1
        if k >= floor and code[k] == "." and not code[k - 1].isdigit():
            i = k - 1
            continue
        if k >= floor + 1 and code[k - 1:k + 1] == "->":
            i = k - 2
            continue
        return j + 1


AFTER_COMPARE = re.compile(r"\s*(==|!=|<=|>=|<|>)\s*(%s)(?![\w.])" % NUMBER)
AFTER_ASSIGN = re.compile(r"\s*=\s*(%s)\s*;" % NUMBER)
AFTER_BITS = re.compile(r"\s*(&=|\|=|\^=|&|\|)\s*(~?)\s*\(?\s*(%s)(?![\w.])" % NUMBER)
BEFORE_COMPARE = re.compile(r"(?<![\w.])(%s)\s*(==|!=)\s*$" % NUMBER)
BEFORE_BITS = re.compile(r"(?<![\w.])(%s)\s*(&|\|)\s*$" % NUMBER)
BEFORE_ALIAS = re.compile(r"(?<![\w.>])([A-Za-z_]\w*)\s*=\s*(?:\(\s*\w+\s*\)\s*)?$")
CASE = re.compile(r"\bcase\s+(%s)\s*:" % NUMBER)


def stands_alone(code, start, end, floor, limit):
    """Whether code[start:end] is a whole operand of a comparison: nothing is added to it, shifted, or taken from it
    first (`a - 1 == t->kind` compares t->kind with a - 1, not with 1)."""
    before = code[floor:start].rstrip()
    before = re.sub(r"\(\s*(?:unsigned\s+)?\w+\s*\)$", "", before).rstrip()   # a cast
    after = code[end:limit].lstrip()
    return (not before or before[-1] in "(,;{}?:!=" or before[-2:] in ("&&", "||") or before.endswith("return")) \
        and (not after or after[0] in "),;?:]}" or after[:2] in ("&&", "||"))


def switch_cases(code, open_brace, end):
    """(start, end, text) of each `case NUMBER:` that belongs to the switch whose body opens at open_brace."""
    close = match_close(code, open_brace, "{", "}")
    if close < 0 or close > end:
        return []
    out, i = [], open_brace + 1
    while i < close:
        inner = re.compile(r"\bswitch\b").search(code, i, close)
        stop = inner.start() if inner else close
        for m in CASE.finditer(code, i, stop):
            out.append((m.start(1), m.end(1), m.group(1)))
        if not inner:
            break
        brace = code.find("{", inner.end(), close)
        inner_close = match_close(code, brace, "{", "}") if brace >= 0 else -1
        i = inner_close + 1 if inner_close > 0 else close
    return out


def lint_source(src, families):
    """Every bare number in the file that sits where one of the families' numbers lives."""
    code, hits = src.code, {}

    def add(fam, start, end, how, sure):
        value = parse_number(code[start:end])
        if fam.flags and value in (0, -1):
            return
        old = hits.get((start, end))
        if old is None or sure and not old.sure:
            game = src.game_at(start)
            hits[(start, end)] = Finding(src.path, src.line(start), start, end, fam.key, value,
                                         fam.name_for(value, game), how, game, sure)

    def contexts(fam, start, end, floor, limit, sure):
        before, after = code[floor:start], code[end:limit]
        m = AFTER_COMPARE.match(after)
        if m and (m.group(1) in ("==", "!=") or not fam.flags) \
                and stands_alone(code, start, end + m.end(2), floor, limit):
            add(fam, end + m.start(2), end + m.end(2), "compare", sure)
        m = AFTER_ASSIGN.match(after)
        if m:
            add(fam, end + m.start(1), end + m.end(1), "assign", sure)
        m = BEFORE_COMPARE.search(before)
        if m and stands_alone(code, floor + m.start(1), end, floor, limit):
            add(fam, floor + m.start(1), floor + m.end(1), "compare", sure)
        if fam.flags:
            m = AFTER_BITS.match(after)
            if m:
                add(fam, end + m.start(3), end + m.end(3), "bits", sure)
            m = BEFORE_BITS.search(before)
            if m:
                add(fam, floor + m.start(1), floor + m.end(1), "bits", sure)
        if re.search(r"\bswitch\s*\(\s*(?:\(\s*\w+\s*\)\s*)?$", before):
            m = re.match(r"\s*\)\s*\{", after)
            if m:
                for s, e, _ in switch_cases(code, end + m.end() - 1, limit):
                    add(fam, s, e, "case", sure)

    for fam in families:
        for func in src.funcs:
            head, body, end = func
            spans = carriers(src, fam, func)
            aliases = collections.Counter()
            unsure = set()
            for (start, stop), sure in spans.items():
                contexts(fam, start, stop, body, end, sure)
                m = BEFORE_ALIAS.search(code[body:start])
                if m and re.match(r"\s*;", code[stop:end]):
                    aliases[m.group(1)] += 1
                    if not sure:
                        unsure.add(m.group(1))
            for name, count in aliases.items():
                # a local is the family's only if every assignment to it is the member or a plain number
                assigns = re.findall(r"(?<![\w.>])%s\s*=(?!=)\s*([^;]*);" % re.escape(name), code[body:end])
                plain = sum(1 for a in assigns if NUM.fullmatch(a.strip()))
                changed = re.search(r"(?<![\w.>])%s\s*(?:[-+*/%%&|^]|<<|>>)=|(?:\+\+|--)\s*%s\b|(?<![\w.>])%s\s*(?:\+\+|--)"
                                    % ((re.escape(name),) * 3), code[body:end])
                if len(assigns) != count + plain or changed or "&" + name in code[body:end].replace(" ", ""):
                    continue
                for m in re.finditer(r"(?<![\w.>])%s\b" % re.escape(name), code[body:end]):
                    contexts(fam, body + m.start(), body + m.end(), body, end, name not in unsure)
            for rule in fam.rules:
                if rule.kind != "arg":
                    continue
                for m in re.finditer(r"(?<![\w.>])%s\s*\(" % re.escape(rule.member), code[body:end]):
                    opened = body + m.end() - 1
                    close = match_close(code, opened)
                    if close < 0 or close > end:
                        continue
                    for index, (s, e) in enumerate(split_args(code, opened + 1, close), 1):
                        arg = re.fullmatch(r"(\s*(?:\(\s*\w+\s*\)\s*)?)(%s)\s*" % NUMBER, code[s:e])
                        if index == rule.arg and arg:
                            add(fam, s + arg.start(2), s + arg.end(2), "argument", True)
    return sorted(hits.values(), key=lambda f: f.start)


def split_args(code, start, close):
    spans, depth, at = [], 0, start
    for i in range(start, close):
        c = code[i]
        if c in "([{":
            depth += 1
        elif c in ")]}":
            depth -= 1
        elif c == "," and depth == 0:
            spans.append((at, i))
            at = i + 1
    spans.append((at, close))
    return spans


def c_files(paths):
    for p in paths:
        p = Path(p)
        if p.is_dir():
            yield from sorted(p.rglob("*.c"))
        elif p.suffix == ".c":
            yield p


def lint_paths(paths, families, include=None):
    include = ROOT / "include" if include is None else include
    typed = {tuple(b for b in r.bases if b != "*" and not b.startswith("="))
             for f in families for r in f.rules if r.kind == "field"} - {()}
    members = header_members(typed, include)
    findings = []
    for path in c_files(paths):
        findings += lint_source(Source(path, path.read_text(errors="replace"), members), families)
    return findings


def fix_text(src, findings, families, folder="enums"):
    """The file's text with each named finding's number replaced by its name, and the headers included."""
    text, need = src.text, []
    by_key = {f.key: f for f in families}
    for f in sorted(findings, key=lambda f: -f.start):
        if f.name and f.sure:
            text = text[:f.start] + f.name + text[f.end:]
            fam = by_key[f.family]
            header = fam.header if fam.existing else folder + "/" + fam.header
            if header not in need:
                need.append(header)
    lines = []
    for header in sorted(need):
        line = '#include "%s"' % header
        if line not in text:
            lines.append(line)
    if lines:
        includes = list(re.finditer(r"^[ \t]*#[ \t]*include[^\n]*\n", text, re.M))
        if includes:   # after the file's first block of includes, not an include further down (a draft's own)
            at = includes[0].end()
            for inc in includes[1:]:
                if inc.start() != at:
                    break
                at = inc.end()
        else:
            first = text.find("\n") + 1 if MARKER.search(text[:300]) else 0
            at = first
        text = text[:at] + "\n".join(lines) + "\n" + text[at:]
    return text


ACTIONS = re.compile(r"/\*\s*Actions[^*]*\*/\s*\w+\s+(\w+)\s*\[\d*\]\s*=\s*\{([^}]*)\}")
ACTION_TYPES = "Thing,Enemy,ActorF2,ActorD"


def guessed_names(config):
    """The function names the symbol lists mark as a guess."""
    out = set()
    for path in Path(config).glob("SLPM_*/*symbol_addrs.txt"):
        out.update(re.findall(r"^(\w+)\s*=[^\n]*//[^\n]*\bguess\b", path.read_text(errors="replace"), re.M))
    return out


def action_families(enemies, config):
    """{family key: file text} for each enemy folder with an action table: action N is the Nth function of the table,
    and takes its name from that function. A function with an address name, a name that is not System_Verb, or one
    that fills two rows gives no name; a name the symbol lists mark as a guess gives a lead."""
    guesses, out = guessed_names(config), {}
    for folder in sorted(p for p in Path(enemies).iterdir() if p.is_dir()):
        rows, taken = [], collections.Counter()
        tables = []
        for path in sorted(folder.glob("step_tables*.c")):
            text = path.read_text()
            m = ACTIONS.search(text)
            mark = MARKER.search(text[:300])
            if not m or not mark:
                continue
            games = ("f1",) if "FILE 1" in mark.group(1) else ("f2",) if "FILE 2" in mark.group(1) else ("f1", "f2")
            entries = [re.sub(r"\([^)]*\)", "", e).strip() for e in blank(m.group(2)).split(",")]
            tables.append((path.name, m.group(1), games, [e for e in entries if e]))
        prefix = re.sub(r"\W", "_", folder.name).upper() + "_ACT_"
        for name, table, games, entries in tables:
            for index, func in enumerate(entries):
                shaped = re.fullmatch(r"[A-Z][A-Za-z0-9]*_([A-Z][A-Za-z0-9]*)", func)
                if not shaped or entries.count(func) > 1:
                    continue
                word = re.sub(r"(?<=[a-z0-9])(?=[A-Z])", "_", shaped.group(1)).upper()
                for game in games:
                    rows.append((index, prefix + word, game, "lead" if func in guesses else "good",
                                 "%s: entry %d of the action table %s is %s%s" % (
                                     name, index, table, func, " (a name marked guess)" if func in guesses else "")))
                    taken[(prefix + word, game)] += 1
        rows = [r for r in rows if taken[(r[1], r[2])] == 1]
        if not rows:
            continue
        key = "act_" + folder.name
        lines = ["#: enum %sAction" % "".join(w.capitalize() for w in folder.name.split("_")),
                 "#: header %s.h" % key,
                 "#: about The actions of the enemy in src/game/enemies/%s: act[0], the row of its action table. Made by"
                 % folder.name,
                 "#: about tools/enums.py --actions from the tables in its step_tables files: an action is named after the",
                 "#: about function in its row, so a better function name gives a better action name. Rows whose function",
                 "#: about has no proper name yet are not listed.",
                 "#: self %s act[0] under src/game/enemies/%s/" % (ACTION_TYPES, folder.name),
                 "#: review %s act[0] under src/game/enemies/%s/" % (ACTION_TYPES, folder.name),
                 "value\tname\tgames\tconfidence\tevidence"]
        lines += ["%d\t%s\t%s\t%s\t%s" % r for r in sorted(rows)]
        out[key] = "\n".join(lines) + "\n"
    return out


def summary(findings, families):
    """Per family: its names, bare numbers found, those with a name (--fix would write it), those with a name that a
    person must look at first, those whose value has no name, and the files they are in."""
    rows = []
    for fam in families:
        mine = [f for f in findings if f.family == fam.key]
        named = sum(1 for f in mine if f.name and f.sure)
        review = sum(1 for f in mine if f.name and not f.sure)
        rows.append((fam.key, sum(1 for v in fam.values if v.confidence in NAMED), len(mine), named, review,
                     len(mine) - named - review, len({f.path for f in mine})))
    return rows


def read_allowed(path):
    allowed = {}
    if path.exists():
        for line in path.read_text().splitlines():
            cells = line.split("\t")
            if len(cells) == 2 and cells[1].isdigit():
                allowed[cells[0]] = int(cells[1])
    return allowed


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--families", type=Path, default=FAMILIES, help="the folder of family files")
    ap.add_argument("--family", action="append", help="only this family (repeatable)")
    ap.add_argument("--list", action="store_true")
    ap.add_argument("--emit", type=Path, metavar="DIR", help="write the headers under DIR")
    ap.add_argument("--lint", action="store_true")
    ap.add_argument("--tsv", type=Path, help="with --lint: every finding, one per row")
    ap.add_argument("--check", action="store_true", help="fail when a family has more bare named numbers than allowed")
    ap.add_argument("--write-allowed", action="store_true", help="lower allowed.tsv to today's counts (never raises)")
    ap.add_argument("--fix", action="store_true", help="write the names into the given files")
    ap.add_argument("--actions", action="store_true", help="write the enemies' action families from their tables")
    ap.add_argument("paths", nargs="*", help="C files or folders (default for --lint and --check: src)")
    args = ap.parse_args(argv)
    if args.actions:
        made = action_families(ROOT / "src" / "game" / "enemies", ROOT / "config")
        args.families.mkdir(parents=True, exist_ok=True)
        for old in args.families.glob("act_*.tsv"):
            old.unlink()
        for key, text in made.items():
            (args.families / (key + ".tsv")).write_text(text)
        print("enums: wrote %d action families under %s" % (len(made), args.families))
    try:
        families = load_families(args.families, args.family)
    except FamilyError as e:
        print("enums: " + str(e), file=sys.stderr)
        return 2
    if args.list:
        for fam in families:
            print("%-22s %-18s %3d named, %3d leads, %d rules" % (
                fam.key, fam.c_name, sum(1 for v in fam.values if v.confidence in NAMED),
                sum(1 for v in fam.values if v.confidence == "lead"), len(fam.rules)))
    if args.emit:
        args.emit.mkdir(parents=True, exist_ok=True)
        made = [fam for fam in families if not fam.existing and any(v.confidence in NAMED for v in fam.values)]
        for fam in made:
            (args.emit / fam.header).write_text(emit_header(fam, args.emit.name))
        print("enums: wrote %d headers under %s" % (len(made), args.emit))
    if args.fix:
        if not args.paths or any(Path(p).is_dir() for p in args.paths):
            print("enums: --fix takes C files by name, a batch at a time (build all 19 programs after each)",
                  file=sys.stderr)
            return 2
        members = header_members({tuple(b for b in r.bases if b != "*" and not b.startswith("="))
                                  for f in families for r in f.rules if r.kind == "field"} - {()}, ROOT / "include")
        total = 0
        for path in c_files(args.paths):
            src = Source(path, path.read_text(), members)
            found = [f for f in lint_source(src, families) if f.name and f.sure]
            if found:
                path.write_text(fix_text(src, found, families))
                total += len(found)
                print("%s: %d numbers named" % (path, len(found)))
        print("enums: %d numbers named; now build all 19 programs" % total)
        return 0
    if not (args.lint or args.check or args.write_allowed):
        return 0
    findings = lint_paths(args.paths or [ROOT / "src"], families)
    rows = summary(findings, families)
    if args.tsv:
        with args.tsv.open("w") as out:
            out.write("file\tline\tfamily\tvalue\tname\thow\tgame\tsure\n")
            for f in findings:
                path = Path(f.path)
                shown = path.relative_to(ROOT) if path.is_absolute() and ROOT in path.parents else path
                out.write("%s\t%d\t%s\t%d\t%s\t%s\t%s\t%s\n" % (shown, f.line, f.family, f.value, f.name or "", f.how,
                                                                  f.games, "yes" if f.sure else "review"))
    if args.lint:
        print("%-22s %6s %6s %8s %8s %8s %6s" % ("family", "names", "bare", "named", "review", "unnamed", "files"))
        for row in rows:
            print("%-22s %6d %6d %8d %8d %8d %6d" % row)
        print("%-22s %6s %6d %8d %8d %8d" % (("total", "") + tuple(sum(r[i] for r in rows) for i in (2, 3, 4, 5))))
    allowed_path = args.families / ALLOWED
    allowed = read_allowed(allowed_path)
    if args.write_allowed:
        new = {r[0]: min(r[3], allowed.get(r[0], r[3])) for r in rows}
        allowed.update(new)
        allowed_path.write_text("".join("%s\t%d\n" % kv for kv in sorted(allowed.items())))
        print("enums: wrote " + str(allowed_path))
    if args.check:
        over = [(r[0], r[3], allowed.get(r[0], 0)) for r in rows if r[3] > allowed.get(r[0], 0)]
        for key, now, limit in over:
            print("enums: %s has %d bare numbers that have a name; %d allowed. Write the names "
                  "(python -I tools/enums.py --lint --family %s --tsv OUT.tsv lists them)" % (key, now, limit, key))
        if not over:
            print("enums: fine (%d bare numbers that have a name, all allowed by %s)"
                  % (sum(r[3] for r in rows), ALLOWED))
        return 1 if over else 0
    return 0


if __name__ == "__main__":
    sys.exit(main())
