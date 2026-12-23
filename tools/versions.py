#!/usr/bin/env python3
"""The releases of the two games, the markers that say which of them a part of the code is for, and the page that says
how the releases differ.

    python3 -I tools/versions.py            # writes include/versions.h and the generated half of docs/VERSIONS.md
    python3 -I tools/versions.py --check    # changes nothing; fails when a file's sign is missing or wrong, a file has a
                                            # second sign, the code asks about a version name no release defines or
                                            # about a name of include/versions.h the wrong way, or include/versions.h
                                            # or docs/VERSIONS.md is out of date

docs/VERSIONS.md says how a marker reads. The releases, and what each one's build defines, are in config/versions.json;
what is on each disc is in config/bytematch.json. tools/signs.py writes the first line of each file and
tools/game_lines.py the last line of the comment above each function and data table, both from what is here.
include/versions.h gives the code the same releases as numbers in order and names for what differs between them.
"""
import collections
import functools
import json
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
ROOT = Path(__file__).resolve().parent.parent
CONFIG = json.loads((ROOT / "config/versions.json").read_text())
DISCS = json.loads((ROOT / "config/bytematch.json").read_text())
PAGE = ROOT / "docs/VERSIONS.md"
HEADER = ROOT / "include/versions.h"
CUT = "<!-- Everything below is written by tools/versions.py. Do not edit it by hand. -->"
REGIONS = ("JP", "US", "PAL")

Release = collections.namedtuple("Release", "name game region revision discs defines")
RELEASES = tuple(Release(name, game, spec["region"], spec.get("revision", ""), tuple(spec["discs"]),
                         tuple(spec["defines"]))
                 for game, version in CONFIG.items() for name, spec in version["releases"].items())
ALL = frozenset(r.name for r in RELEASES)
SYMBOLS = frozenset(symbol for r in RELEASES for symbol in r.defines)
VERSION_WORD = re.compile(r"\b(?:VERSION_F\w*|NETFRONT_\w+)\b")      # a name that says which release is built

# The marker grammar (docs/VERSIONS.md). A sign heads a file; a line ends a comment.
_REGION = r"(?:JP|US|PAL)(?: v\d\.\d\d)?"                                  # a region, or one revision of it
_PART = rf"FILE [12](?: {_REGION}(?:/{_REGION})*)?"
SIGN = rf"(?:BOTH GAMES|{_PART}(?: \+ {_PART})* ONLY)"
LINE = rf"(?:Both games|{_PART.replace('FILE', 'File')}(?: \+ {_PART.replace('FILE', 'File')})* only)\."
LOOSE_SIGN = re.compile(r"(?m)^/\* (?:BOTH GAMES|ALL VERSIONS|FILE [12][^|\n]*) \|")


def of_game(game):
    return [r for r in RELEASES if r.game == game]


def for_disc(disc):
    """The release a disc of config/bytematch.json (SLUS_207.65_v1.01) is: what the region tools build it with."""
    found = [r for r in RELEASES if disc in r.discs]
    if len(found) != 1:
        sys.exit(f"versions: the disc {disc} is in {len(found)} releases of config/versions.json, not one")
    return found[0]


def programs(release):
    """The programs on a release's disc: for the Japanese ones config/versions.json's overlays and main, for the others
    the modules config/bytematch.json measured. Every revision of a release must have the same ones."""
    if release.region == "JP":
        return frozenset({"main", *CONFIG[release.game]["overlays"]})
    found = {frozenset(DISCS[disc]["sizes"]) for disc in release.discs}
    if len(found) != 1:
        sys.exit(f"versions: the discs of {release.name} ({', '.join(release.discs)}) have different programs")
    return found.pop()


def having(games, program=None):
    """The releases of these games whose disc has the program; program None (a header) means every release."""
    return frozenset(r.name for r in RELEASES if r.game in games and (program is None or program in programs(r)))


def sign(releases):
    """What a file's first line says for these releases: BOTH GAMES, FILE 1 ONLY, FILE 1 PAL ONLY,
    FILE 1 JP/US + FILE 2 ONLY, ..."""
    releases = frozenset(releases)
    if not releases or releases - ALL:
        sys.exit(f"versions: no marker for the releases {sorted(releases)}")
    if releases == ALL:
        return "BOTH GAMES"
    parts = []
    for game in CONFIG:
        mine = of_game(game)
        if not any(r.name in releases for r in mine):
            continue
        said = []
        for region in REGIONS:
            of_region = [r for r in mine if r.region == region]
            have = [r for r in of_region if r.name in releases]
            said += [region] if have and have == of_region else [f"{region} {r.revision}" for r in have]
        parts.append(f"FILE {game[1]}" + ("" if all(r.name in releases for r in mine) else " " + "/".join(said)))
    return " + ".join(parts) + " ONLY"


def line(releases):
    """What the last line of a function's or a table's comment says for these releases: `Both games.`,
    `File 1 only.`, `File 2 US/PAL only.`, ..."""
    said = sign(releases)
    return "Both games." if said == "BOTH GAMES" else said.replace("FILE", "File").removesuffix(" ONLY") + " only."


def kept(code, release):
    """[(start, end)] of what a release's build leaves out of a file (comments blanked), drafts counted as built."""
    import csource
    return csource.left_out(answered(code, release), {*release.defines, *csource.DRAFT}, csource.KNOWN | SYMBOLS)


# --- include/versions.h -------------------------------------------------------------------------------------------

def number_name(release):
    """A release's number in include/versions.h: RELEASE_F1_JP, RELEASE_F1_US_V1_01, ..."""
    revision = [release.revision.upper().replace(".", "_")] if release.revision else []
    return "_".join(["RELEASE", release.game.upper(), release.region, *revision])


NUMBERS = {number_name(r): n for n, r in enumerate(RELEASES, 1)}


@functools.cache
def facts():
    """{name: (what it says, the releases it is 1 for)}: what differs between releases, from config/versions.json
    (regions) and config/bytematch.json (the programs on each disc). Only facts the repository's data proves."""
    out = {f"REGION_{region}": (f"A {'Japanese' if region == 'JP' else region} release (every revision).",
                                frozenset(r.name for r in RELEASES if r.region == region)) for region in REGIONS}
    out["HAS_ONLINE"] = ("The disc has the online programs (NETWK and the rest).", having(CONFIG, "netwk"))
    return out


ASKED = re.compile(r"\bRELEASE\s*(==|!=|<=|>=|<|>)\s*(RELEASE_\w+)")      # a comparison the checks can answer


def header_names():
    return {"RELEASE", "REGION_CONST", *NUMBERS, *facts()}


def answer(words, release):
    """An #if's words with every name of include/versions.h they ask about replaced by its value for the release
    (1 or 0), padded to the same length. A comparison other than `RELEASE <op> RELEASE_...` is left as it is."""
    values = {name: int(release.name in holds) for name, (_, holds) in facts().items()}
    mine = NUMBERS[number_name(release)]

    def value(m):
        if m[0] in values:
            return str(values[m[0]]).ljust(len(m[0]))
        if m[2] not in NUMBERS:
            return m[0]
        held = {"==": mine == NUMBERS[m[2]], "!=": mine != NUMBERS[m[2]], "<": mine < NUMBERS[m[2]],
                "<=": mine <= NUMBERS[m[2]], ">": mine > NUMBERS[m[2]], ">=": mine >= NUMBERS[m[2]]}[m[1]]
        return str(int(held)).ljust(len(m[0]))
    return re.sub(ASKED.pattern + r"|\b(?:" + "|".join(sorted(values)) + r")\b", value, words)


def answered(code, release):
    """The code with every #if and #elif that asks about include/versions.h's names answered for the release; every
    offset stays where it was."""
    import csource

    def directive(m):
        return m[0] if m[1] not in ("if", "elif") else m[0][:m.start(2) - m.start()] + answer(m[2], release)
    return csource.DIRECTIVE.sub(directive, code)


def wrapped(start, tests, width=120):
    """An #if line of tests joined by &&, carried on to further lines (ending in a backslash) to stay in the width."""
    lines = [start]
    for test in tests:
        word = f" {test}" if lines[-1] == start else f" && {test}"
        if len(lines[-1]) + len(word) + 2 > width:
            lines[-1] += " \\"
            lines.append("   ")
        lines[-1] += word
    return lines


def header():
    """The text of include/versions.h."""
    known = list(dict.fromkeys(d for r in RELEASES for d in r.defines))      # in config/versions.json's order
    out = [f"/* {sign(ALL)} | include > versions.h */",
           "/* Made by tools/versions.py from config/versions.json (the releases and the names each one's build",
           "   defines) and config/bytematch.json (the programs on each disc): change those and run the tool, not this",
           "   header. docs/VERSIONS.md says how to use it. */",
           "#ifndef VERSIONS_H", "#define VERSIONS_H", "",
           "/* Every release, numbered in order: File 1 before File 2; within a game Japan, the US revisions, then PAL. */"]
    out += [f"#define {name} {n}" for name, n in NUMBERS.items()]
    out += ["", "/* RELEASE: the release this build is for, worked out from the names its build defines. A build that "
            "defines", "   another mix of names stops here. */"]
    # Each test names every version name of its game, so exactly one holds for a release's names.
    for i, r in enumerate(RELEASES):
        tests = [f"defined({d})" if d in r.defines else f"!defined({d})" for d in known
                 if d in r.defines or any(d in o.defines for o in of_game(r.game))]
        out += [*wrapped(f"#{'if' if not i else 'elif'}", tests), f"#define RELEASE {number_name(r)}"]
    out += ["#else", '#error "versions.h: the build defines no release\'s names (config/versions.json)"', "#endif", "",
            "/* What differs between releases, each 1 or 0 for this build. Ask `#if REGION_PAL`, never `#ifdef`. */"]
    for name, (says, holds) in facts().items():
        yes = [f"RELEASE == {number_name(r)}" for r in RELEASES if r.name in holds]
        no = [f"RELEASE != {number_name(r)}" for r in RELEASES if r.name not in holds]
        out += [f"/* {says} */", f"#define {name} ({' || '.join(yes) if len(yes) <= len(no) else ' && '.join(no)})"]
    out += ["", "/* REGION_CONST(jp, us, pal): one number that differs by region, as this build's region's value. */",
            "#define REGION_CONST(jp, us, pal) (REGION_PAL ? (pal) : REGION_US ? (us) : (jp))", "",
            "#endif", ""]
    return "\n".join(out)


# --- the checks ---------------------------------------------------------------------------------------------------

def project_texts():
    import csource
    return {path: text for path, text in csource.project_files().items()
            if not csource.is_library(path) or path.startswith("libraries/")}


def problems(texts):
    """[message] for every file whose sign is wrong or doubled, and every #if asked wrongly (asked())."""
    import csource
    import signs
    out = []
    for path, text in texts.items():
        if signs.signs_it(path):
            new, _ = signs.signed(ROOT / path)
            if new != text:
                out.append(f"{path}:1: its sign should be `{new.split(chr(10), 2)[new.startswith('//')]}`; "
                           "run tools/signs.py")
        first = LOOSE_SIGN.search(text)
        if first and (second := LOOSE_SIGN.search(text, first.end())):
            out.append(f"{path}:{text.count(chr(10), 0, second.start()) + 1}: a second sign; a file has one")
        if not csource.is_library(path):
            out += asked(path, text)
    return out


def asked(path, text):
    """[message] for every #if of a file that asks about a version name no release defines, asks about a name of
    include/versions.h without including it, or asks whether such a name is defined (it always is: ask its value)."""
    import csource
    out = []
    names = header_names()
    code = csource.without_comments(text)
    includes = re.search(r'(?m)^[ \t]*#[ \t]*include[ \t]*"versions\.h"', code)
    for m in csource.DIRECTIVE.finditer(code):
        at = f"{path}:{code.count(chr(10), 0, m.start()) + 1}"
        unknown = sorted(set(VERSION_WORD.findall(m[2])) - SYMBOLS)
        if m[1] != "else" and unknown:
            out.append(f"{at}: {', '.join(unknown)} is not defined by any release in config/versions.json")
        mine = sorted(set(re.findall(r"\w+", m[2])) & names)
        if not mine or path == HEADER.relative_to(ROOT).as_posix():
            continue
        if m[1] in ("ifdef", "ifndef") or set(re.findall(r"\bdefined\s*\(?\s*(\w+)", m[2])) & names:
            out.append(f"{at}: {', '.join(mine)} is always defined by include/versions.h; ask `#if NAME`")
        if not includes:
            out.append(f"{at}: asks about {', '.join(mine)} without `#include \"versions.h\"`")
    return out


# --- the page -----------------------------------------------------------------------------------------------------

def label(release):
    return f"File {release.game[1]} {release.region}" + (f" {release.revision}" if release.revision else "")


def elf(disc):
    """The executable's name among a disc's files (SLUS_207.65)."""
    return next(f for f in DISCS[disc]["files"] if re.fullmatch(r"S[A-Z]{3}_\d{3}\.\d{2}", f))


def sizes(release):
    """{program: (text, data) bytes} of a release's programs where the repository records them, else {}."""
    if release.region != "JP":
        return {program: tuple(pair) for program, pair in DISCS[release.discs[0]]["sizes"].items()}
    survey = json.loads((ROOT / "config" / CONFIG[release.game]["elf"] / "survey.json").read_text())
    return {program: (int(o["text"], 16), int(o["data"], 16)) for program, o in survey["overlays"].items()}


def game_code_start(release):
    """Where the code of the gameplay program starts in memory: its overlay header's load address plus the 64-byte
    header (tools/outbreak_regions.py reads it so), from config/<ELF>/survey.json or config/progress/<region>.json."""
    if release.region == "JP":
        survey = json.loads((ROOT / "config" / CONFIG[release.game]["elf"] / "survey.json").read_text())
        return int(survey["overlays"]["game"]["load"], 16) + 64
    staged = json.loads((ROOT / "config/progress" / f"{release.region.lower()}.json").read_text())
    found = {staged[disc]["address"] for disc in release.discs if disc in staged}
    return found.pop() if len(found) == 1 else None


def holds_for(directive, words, release):
    """Whether an #if holds for a release: True, False, or None when it also depends on a name no release defines (such
    as PAL_ENEMY_VER, a trial switch of tools/us_gameplay.py) and the answer changes with it."""
    import csource
    other = set(re.findall(r"\bdefined\s*\(?\s*(\w+)", words)) - SYMBOLS - csource.KNOWN
    known = csource.KNOWN | SYMBOLS | other
    words = answer(words, release) if directive == "if" else words
    answers = {csource.holds(directive, words, set(release.defines) | extra, known) for extra in (set(), other)}
    return answers.pop() if len(answers) == 1 else None


def version_blocks(texts):
    """[(path, line, directive, {release: holds}, what is in it)] of every #if in the project's own code that asks about
    one release (not only about a game). What is in it: the names it declares, else its first line."""
    import csource
    regional = SYMBOLS - set(csource.GAMES.values()) | header_names()
    out = []
    for path, text in sorted(texts.items()):
        if csource.is_library(path) or path == HEADER.relative_to(ROOT).as_posix():
            continue
        code = csource.without_comments(text)
        lines = code.split("\n")
        for m in csource.DIRECTIVE.finditer(code):
            if m[1] in ("else", "endif") or not set(re.findall(r"\w+", m[2])) & regional:
                continue
            at = code.count("\n", 0, m.start())
            depth, names, first = 0, [], ""
            for body in lines[at + 1:]:
                word = re.match(r"\s*#\s*(\w+)", body)
                if word and word[1].startswith("if"):
                    depth += 1
                elif word and word[1] in ("else", "elif", "endif"):
                    if not depth:
                        break
                    depth -= word[1] == "endif"
                if not depth:
                    first = first or body.strip()
                    if not word:
                        names += re.findall(r"(\w+)\s*(?:\[[^\]]*\]\s*)*(?:=[^;]*)?;", body)
            holds = {r.name: holds_for("if" if m[1] == "elif" else m[1], m[2], r) for r in RELEASES}
            inside = ", ".join(f"`{n}`" for n in names[:8]) + (f" and {len(names) - 8} more" if len(names) > 8 else "")
            out.append((path, at + 1, f"#{m[1]} {m[2].strip()}", holds, inside or f"`{first[:60]}`" if first else "-"))
    return out


def narrowed_lines(texts):
    """{marker line: [(path, line number, what follows)]} of the function and table lines that name a region."""
    found = collections.defaultdict(list)
    pattern = re.compile(rf"({LINE})")
    for path, text in sorted(texts.items()):
        for m in pattern.finditer(text):
            said = m[1]
            if not re.search(r"\b(?:JP|US|PAL)\b", said):
                continue
            after = text[m.end():].split("\n", 3)
            name = next((re.search(r"(\w+)\s*(?:\(|\[|=)", t) for t in after[1:] if re.search(r"\w+\s*(?:\(|\[|=)", t)),
                        None)
            found[said].append((path, text.count("\n", 0, m.start()) + 1, name[1] if name else "?"))
    return found


def signs_count(texts):
    counted = collections.Counter()
    for text in texts.values():
        m = re.match(rf"(?://[^\n]*\n)?/\* ({SIGN}) \|", text)
        if m:
            counted[m[1]] += 1
    return counted


def page(texts):
    """The generated half of docs/VERSIONS.md."""
    out = [CUT, "", "## The releases", "",
           "| Switch | Release | Executable | Serial | Disc measured | The build defines | Number in include/versions.h "
           "| Main code ends at (file offset) |",
           "|---|---|---|---|---|---|---|---|"]
    for r in RELEASES:
        name = elf(r.discs[0])
        ends = sorted({DISCS[d]["main_end"] for d in r.discs})
        out.append(f"| `{r.name}` | {label(r)} | {name} | {name.replace('_', '-').replace('.', '')} | "
                   f"{', '.join(r.discs)} | {', '.join(f'`{s}`' for s in r.defines)} | "
                   f"`{number_name(r)}` ({NUMBERS[number_name(r)]}) | {', '.join(f'{e:#x}' for e in ends)} |")
    out += ["", "The serial is the executable's name written the way the disc's label writes it. A game's disc "
            "revisions are separate releases, because one build cannot match two discs whose programs differ.", "",
            "## What differs, as include/versions.h names it", "",
            "| Name | Says | 1 for |", "|---|---|---|"]
    out += [f"| `{name}` | {says} | {', '.join(label(r) for r in RELEASES if r.name in holds)} |"
            for name, (says, holds) in facts().items()]
    out += ["", "`REGION_CONST(jp, us, pal)` is one of its three values: this build's region's.", "",
            "## Programs on each disc", "",
            "Code bytes + data bytes. `-`: the disc does not have the program. A program no folder of `src/` builds has "
            "no C yet, for any release.", "",
            "| Program | " + " | ".join(label(r) for r in RELEASES) + " |",
            "|---|" + "---|" * len(RELEASES)]
    import folders
    every = sorted({p for r in RELEASES for p in programs(r)}, key=lambda p: (p not in folders.PROGRAMS, p))
    measured = {r.name: sizes(r) for r in RELEASES}
    for program in every:
        cells = []
        for r in RELEASES:
            if program not in programs(r):
                cells.append("-")
            elif program in measured[r.name]:
                cells.append("{:,} + {:,}".format(*measured[r.name][program]))
            else:
                cells.append("on the disc, size not recorded")
        known = "" if program in folders.PROGRAMS else " (no C)"
        out.append(f"| {program}{known} | " + " | ".join(cells) + " |")
    out += ["", "Where the gameplay program's code starts in memory: " + ", ".join(
        f"{label(r)} {start:#x}" if (start := game_code_start(r)) else f"{label(r)} unknown" for r in RELEASES) + ".",
        "", "Languages the repository records: the Japanese releases are in Japanese (config/versions.json names a fan "
        "English patch for each). File 2 PAL has one program per language: " +
        ", ".join(sorted(p for p in programs(next(r for r in RELEASES if r.name == "f2pal")) if p not in folders.PROGRAMS)) +
        ". Any other release's languages are not recorded here: unknown.", ""]
    out += ["## Files by marker", "", "| First line says | Files |", "|---|---|"]
    out += [f"| `{said}` | {n:,} |" for said, n in sorted(signs_count(texts).items())]
    out += ["", "## Code that differs by region", "",
            "Each `#if` in the games' own code that asks about one release (not only about File 1 or File 2), the "
            "releases it holds for, and the names it declares (struct fields, data, prototypes) or else its first line. "
            "For an `#elif`, the releases its own test holds for. A release with `?` depends on a name no release "
            "defines, such as `PAL_ENEMY_VER`.", "",
            "| Where | Asks | Holds for | Inside |", "|---|---|---|---|"]
    for path, at, asked, holds, inside in version_blocks(texts):
        held = ", ".join(label(r) + ("?" if holds[r.name] is None else "") for r in RELEASES
                         if holds[r.name] is not False) or "none"
        cells = [f"{path}:{at}", f"`{asked}`", held, inside]
        out.append("| " + " | ".join(cell.replace("|", "\\|") for cell in cells) + " |")
    narrowed = narrowed_lines(texts)
    out += ["", "## Functions and tables for some regions only", ""]
    if narrowed:
        for said, places in sorted(narrowed.items()):
            out.append(f"- `{said}` ({len(places)}): " + ", ".join(f"`{name}` ({path}:{at})" for path, at, name in places))
    else:
        out.append("None yet.")
    out += ["", "Made by `tools/versions.py`."]
    return "\n".join(out) + "\n"


def main():
    check = sys.argv[1:] == ["--check"]
    if sys.argv[1:] not in ([], ["--check"]):
        sys.exit(__doc__)
    made = header()
    if not check and (not HEADER.exists() or HEADER.read_text() != made):
        HEADER.write_text(made)
    texts = project_texts()
    found = problems(texts)
    if not HEADER.exists() or HEADER.read_text() != made:
        found.append(f"{HEADER.relative_to(ROOT)} is out of date: run tools/versions.py")
    text = PAGE.read_text()
    if CUT not in text:
        sys.exit(f"versions: {PAGE.relative_to(ROOT)} has lost the line `{CUT}`")
    new = text[:text.index(CUT)] + page(texts)
    if check:
        if new != text:
            found.append(f"{PAGE.relative_to(ROOT)} is out of date: run tools/versions.py")
        if found:
            sys.exit("versions:\n" + "\n".join(found[:20]) + (f"\n... and {len(found) - 20} more" if len(found) > 20 else ""))
        print(f"versions: {len(texts):,} files, every sign and version name and include/versions.h agree with "
              "config/versions.json")
        return
    if new != text:
        PAGE.write_text(new)
    print(f"versions: wrote {HEADER.relative_to(ROOT)} and {PAGE.relative_to(ROOT)}; {len(found)} problems" + "".join(f"\n  {p}" for p in found[:20]))


if __name__ == "__main__":
    main()
