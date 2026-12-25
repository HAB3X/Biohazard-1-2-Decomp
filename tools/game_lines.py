#!/usr/bin/env python3
"""End the comment above every function of the games' own C, and above every data table that is not for all the releases
its file is for, with the releases that build it.

    python3 -I tools/game_lines.py            # counts them
    python3 -I tools/game_lines.py --mark     # writes the line where it is missing and corrects a wrong one
    python3 -I tools/game_lines.py --check    # changes nothing; fails when a line is missing or wrong
    python3 -I tools/game_lines.py --mark --split   # also rewrites the older endings as the split pair

The ending is a pair of lines: `Games: Both games.` (or `File 1 only.`, `File 2 only.`), then `Versions: ...`, which
says in plain words which releases build it: `Versions: Japanese.`, or `Versions: Japanese; not in File 1's PAL
release.` where some releases leave it out (docs/VERSIONS.md). Region words never go on the Games line. A person writes
on after `Versions:` to say what differs in the code; it may run over several lines, and the check needs only that the
words name each release that differs (its game and region, and its revision when that matters). The older endings are
still accepted where they are right: the pair with a finer games line (`Games: File 1 JP/US + File 2 only.`) and the
games line alone as the last line (`Both games.`). --mark writes the split pair where the ending is missing or wrong;
`--mark --split` also rewrites the older endings. Neither changes a person's words after `Versions:`, except to replace
the bare `Japanese.` or to add a sentence that names the releases that differ.
It comes from what the build reads, so it needs no disc: what each game compiles of a file (the preprocessor), what each
game's programs contain (config/<ELF>/functions.tsv, under the names of the symbol lists), what a game does not build
from a shared file (config/<ELF>/<program>.shared_skip.txt), and for each release what its build defines and which
programs its disc has (tools/versions.py). A small helper that no program lists belongs to the games whose functions use
it. A table without its own line is for every release its file's sign names. Run --mark after adding a function or
changing a skip list, then tools/bugs.py --write. Only comments change. Library code is left as it was.
"""
import argparse
import collections
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import csource  # noqa: E402
import folders  # noqa: E402
import functions as function_list  # noqa: E402
import signs  # noqa: E402
import todo  # noqa: E402
import versions  # noqa: E402

SHOWN = 10
DEFINE = re.compile(r"(?m)^[ \t]*#[ \t]*define[ \t]+(\w+)[ \t]+(\w+)[ \t]*$")
ASM_LABEL = re.compile(r'\b(\w+)\s*\([^;{}]*\)\s*(?:__asm__|asm)\s*\(\s*"(\w+)"')
DIRECTIVE = re.compile(r"\s*#\s*(\w+)")
FILE_SIGN = re.compile(rf"/\* {versions.SIGN} \|")                     # the first line of a file, not a function's
SAYS = re.compile(versions.LINE)
# a data definition outside any function: `static const s16 table[4] = {`, `Thing things[] = {`
TABLE = re.compile(r"^(?!typedef\b|extern\b|return\b)[A-Za-z_][\w \t*]*?\b(\w+)[ \t]*(?:\[[^\]\n]*\][ \t]*)*=", re.M)
EVIDENCE = re.compile(r"//\s*(?:src|cc|likely):")
TRICK_NOTE = re.compile(r"(?:/\*|//)\s*match:")

# games is empty until it is known; releases None means every release of those games
Defined = collections.namedtuple("Defined", "function compiled games releases", defaults=(None,))
Table = collections.namedtuple("Table", "name start")


def what_games_have():
    """{(game, program): names} of the functions a game's programs contain, and of those it does not build from the
    files of both games."""
    listed, skipped = collections.defaultdict(set), {}
    for game, elf in function_list.GAMES.items():
        for row in function_list.rows(game):
            listed[game, row.program].add(row.name)
        for program in folders.PROGRAMS:
            skipped[game, program] = set(todo.skips(elf, program))
    return listed, skipped


def definitions(path, text, listed, skipped):
    """[Defined] of one file, with the games whose programs list each function."""
    parsed = csource.parse(path, text)
    if not parsed.functions:
        return []
    in_source = path.startswith("src/")
    program = folders.program_of(path) if in_source else None
    owner = folders.owner(path) if in_source else folders.BOTH
    has = folders.games_with(program) if in_source else list(csource.GAMES)
    labels = dict(ASM_LABEL.findall(text))
    renames = {}
    for game, left in zip(parsed.games, parsed.with_drafts):
        seen = "".join(" " if csource.inside(left, i) and c != "\n" else c for i, c in enumerate(parsed.code)) \
            if left else parsed.code
        renames[game] = dict(DEFINE.findall(seen))
    out = []
    for fn in parsed.functions:
        compiled = {game for game, left in zip(parsed.games, parsed.with_drafts)
                    if game in has and owner in (folders.BOTH, game) and not csource.inside(left, fn.start)}
        games = set()
        for game in compiled:
            found = {fn.name, renames[game].get(fn.name, fn.name), labels.get(fn.name, fn.name)} & listed[game, program]
            if owner == folders.BOTH and program:
                found -= skipped[game, program]
            if found:
                games.add(game)
        out.append(Defined(fn, compiled, games))
    return out


def with_helpers(found):
    """{path: [Defined]} with the games of the functions no program lists: those of the functions that use them, in the
    same file (a header's: anywhere), else every game that compiles the file."""
    games = {(path, i): set(d.games) for path, defined in found.items() for i, d in enumerate(defined)}
    words = {(path, i): set(re.findall(r"\w+", d.function.code)) for path, defined in found.items()
             for i, d in enumerate(defined)}
    unlisted = [key for key, known in games.items() if not known]
    users = {}
    for path, i in unlisted:
        name = found[path][i].function.name
        where = words if not path.startswith("src/") else [(path, j) for j in range(len(found[path]))]
        users[path, i] = [key for key in where if key != (path, i) and name in words[key]]
    changed = True
    while changed:
        changed = False
        for path, i in unlisted:
            used_by = set().union(*[games[key] for key in users[path, i]]) & found[path][i].compiled
            if used_by - games[path, i]:
                games[path, i] |= used_by
                changed = True
    return {path: [d._replace(games=games[path, i] or d.compiled) for i, d in enumerate(defined)]
            for path, defined in found.items()}


def with_releases(found, texts):
    """{path: [Defined]} with the releases of each function: those of its games whose build keeps it (the defines of
    config/versions.json) and whose disc has its program."""
    out = {}
    for path, defined in found.items():
        if not defined:
            out[path] = defined
            continue
        code = csource.parse(path, texts[path]).code
        program = folders.program_of(path) if path.startswith("src/") else None
        left = {r.name: versions.kept(code, r) for r in versions.RELEASES}
        out[path] = [d._replace(releases=frozenset(
            r.name for r in versions.RELEASES if r.game in d.games and r.name in versions.having([r.game], program)
            and not csource.inside(left[r.name], d.function.start))) for d in defined]
    return out


def tables(path, text):
    """[Defined] of the data tables of a file that need their own line: those under one comment that together are not
    for every release the file's sign names, and those whose comment already has a line (so that it stays right)."""
    parsed = csource.parse(path, text)
    inside_functions = [(fn.start, fn.end) for fn in parsed.functions]
    found = [Table(m[1], m.start()) for m in TABLE.finditer(parsed.code) if not csource.inside(inside_functions, m.start())]
    if not found:
        return []
    whole = signs.releases(csource.ROOT / path)
    left = {r.name: versions.kept(parsed.code, r) for r in versions.RELEASES}
    lines = text.split("\n")
    groups = collections.defaultdict(list)
    for table in found:
        releases = frozenset(r for r in whole if not csource.inside(left[r], table.start))
        if releases:
            at = text.count("\n", 0, table.start)
            groups[comment_above(lines, at, table.name) or ("new", at)].append(Defined(table, set(), set(), releases))
    out = []
    for block, defined in groups.items():
        union = frozenset().union(*(d.releases for d in defined))
        if union != whole or block[0] != "new" and says_a_game(lines[block[0]:block[1] + 1]):
            out += defined
    return out


def directive(line):
    m = DIRECTIVE.match(line)
    return m[1] if m else ""


def opening(lines, at):
    """The line of the #if that the #else or #elif at `at` belongs to."""
    depth = 0
    for i in range(at - 1, -1, -1):
        if directive(lines[i]) == "endif":
            depth += 1
        elif directive(lines[i]).startswith("if"):
            if not depth:
                return i
            depth -= 1
    return at


def comment_above(lines, at, name):
    """(first, last) line of the comment of the function that starts on line `at`; None when it has none. Tool lines
    (`// src:`, a `match:` note with a description above it), directives and the function's own prototype may sit
    between the two."""
    i, note = at - 1, None
    while i >= 0:
        line = lines[i].strip()
        word = directive(line)
        if word in ("pragma", "if", "ifdef", "ifndef"):
            i -= 1
        elif word in ("else", "elif"):
            i = opening(lines, i)
        elif word:
            break
        elif line.endswith("*/"):
            first = i
            while first >= 0 and "/*" not in lines[first]:
                first -= 1
            start = lines[first].strip()
            if directive(start):                             # a guard's note over more than one line
                i = first - 1
                continue
            if not start.startswith("/*") or FILE_SIGN.match(start):
                break
            if not TRICK_NOTE.match(start):
                return first, i
            note, i = note or (first, i), first - 1
        elif line.startswith("//"):
            if EVIDENCE.match(line):
                i -= 1
                continue
            first = i
            while first and lines[first - 1].strip().startswith("//") and not EVIDENCE.match(lines[first - 1].strip()):
                first -= 1
            if not TRICK_NOTE.match(lines[first].strip()):
                return first, i
            note, i = note or (first, i), first - 1
        elif line.endswith(");"):
            first = i
            while first and lines[first - 1].strip() and not lines[first - 1].rstrip().endswith((";", "{", "}", "*/")) \
                    and not directive(lines[first - 1]):
                first -= 1
            if not re.search(rf"\b{re.escape(name)}\s*\(", " ".join(lines[first:i + 1])):
                break
            i = first - 1
        else:
            break
    return note


def start_of_new_comment(lines, at):
    """The line where the comment of the function that starts on line `at` goes: above its `// src:` notes."""
    while at and EVIDENCE.match(lines[at - 1].strip()):
        at -= 1
    return at


def is_line(words):
    return bool(SAYS.fullmatch(words))


GAMES_WORD, VERSIONS_WORD = "Games: ", "Versions: "
REGION_WORDS = {"JP": "Japanese", "US": "USA", "PAL": "PAL"}
# the words a person may use for a region in the Versions line
REGION_SAID = {"JP": r"Japan(?:ese)?", "US": r"USA?|America(?:n)?", "PAL": r"PAL|Europe(?:an)?"}
SKIP_NOTE = re.compile(r"\s*/\* NOT USED BY FILE [12]\b")     # tools/skipped.py's note: it keeps the line alone


def games_only(releases):
    """The Games line for these releases: `Both games.`, `File 1 only.` or `File 2 only.`. Region words go on the
    Versions line."""
    return versions.line(versions.having({r.game for r in versions.RELEASES if r.name in releases}))


def odd_ones(releases):
    """{game: (left out?, [Release])} of the releases the Versions line has to name: for a game whose Japanese release
    builds it, the releases that leave it out (left out? True); for any other game, the ones that build it. A game
    whose every release builds it, or none does, is not listed."""
    out = {}
    for game in versions.CONFIG:
        mine = versions.of_game(game)
        have = [r for r in mine if r.name in releases]
        if have and len(have) < len(mine):
            japanese = any(r.region == "JP" for r in have)
            out[game] = (japanese, [r for r in mine if (r in have) != japanese])
    return out


def region_names(chosen, game):
    """`USA 1.01 and PAL` for some releases of a game: a region with every revision chosen goes by its name alone."""
    parts = []
    for region in versions.REGIONS:
        of_region = [r for r in versions.of_game(game) if r.region == region]
        have = [r for r in of_region if r in chosen]
        if have and len(have) == len(of_region):
            parts.append(REGION_WORDS[region])
        else:
            parts += [f"{REGION_WORDS[region]} {r.revision.removeprefix('v')}" for r in have]
    return ", ".join(parts[:-1]) + " and " + parts[-1] if len(parts) > 1 else parts[0]


def differences(releases):
    """The plain words on the releases that differ from their games as a whole: `not in File 1's PAL release`."""
    both = len({r.game for r in versions.RELEASES if r.name in releases}) > 1
    out = []
    for game, (left_out, chosen) in odd_ones(releases).items():
        whose = f"File {game[1]}'s " if both else "the "
        noun = "releases" if len(chosen) > 1 else "release"
        said = f"{whose}{region_names(chosen, game)} {noun}"
        out.append(f"not in {said}" if left_out else f"{said} only")
    return out


def versions_now(releases):
    """What --mark writes after `Versions:`: Japanese while the Japanese discs are the ones every match is checked
    against, then which other releases differ. A person adds what differs in the code."""
    japanese = any(r.region == "JP" and r.name in releases for r in versions.RELEASES)
    words = "; ".join([*(["Japanese"] if japanese else []), *differences(releases)])
    return VERSIONS_WORD + words[0].upper() + words[1:] + "."


def names_the_differences(words, releases):
    """Whether a Versions line's words name every release odd_ones() lists: its game (when the Games line says both)
    and its region, with the revision when not every revision of the region is listed. The words are a person's, so
    only the names are checked."""
    both = len({r.game for r in versions.RELEASES if r.name in releases}) > 1
    for game, (_, chosen) in odd_ones(releases).items():
        if both and not re.search(rf"\bFile {game[1]}\b", words):
            return False
        for r in chosen:
            whole_region = all(other in chosen for other in versions.of_game(game) if other.region == r.region)
            if not re.search(rf"\b(?:{REGION_SAID[r.region]})\b", words) or \
                    not whole_region and r.revision.removeprefix("v") not in words:
                return False
    return True


def words_of(row):
    """A comment's row without its comment marks."""
    return row.strip().removesuffix("*/").strip().removeprefix("/*").removeprefix("//").removeprefix("*").strip()


def pair_at(block):
    """The row of a comment's `Games:` line when the `Versions:` line follows it (the rest of the comment is then the
    versions' words); None when the comment does not end with the pair."""
    for i in range(len(block) - 2, -1, -1):
        if words_of(block[i]).startswith(GAMES_WORD) and words_of(block[i + 1]).startswith(VERSIONS_WORD):
            return i
    return None


def versions_words(block, at):
    """The words after `Versions:` of a comment whose pair starts on row `at`."""
    return " ".join(filter(None, map(words_of, block[at + 1:]))).removeprefix(VERSIONS_WORD)


def ends_right(block, releases):
    """Whether a comment already ends right for these releases, in any form the check accepts: the split pair
    (`Games: Both games.`, then a Versions line that names the releases that differ), the pair with a finer games line
    (`Games: File 1 JP/US + File 2 only.`), or the older games line alone as the last line."""
    at = pair_at(block)
    if at is None:
        return ended(block, versions.line(releases)) == block
    said = words_of(block[at]).removeprefix(GAMES_WORD)
    return said == versions.line(releases) or \
        said == games_only(releases) and names_the_differences(versions_words(block, at), releases)


def lead_of(block):
    """(indent, what starts a row inside the comment) of a /* */ comment."""
    indent = block[0][:len(block[0]) - len(block[0].lstrip())]
    star = len(block) > 1 and block[1].lstrip().startswith("*") and not block[1].lstrip().startswith("*/")
    return indent, indent + (" * " if star else "   ")


def with_pair(rows, lead, says, versions_says, close=" */"):
    """Comment rows with the pair after them; `close` ends the last row."""
    return [*rows, f"{lead}{GAMES_WORD}{says}", f"{lead}{versions_says}{close}"]


def with_row(block, words):
    """The lines of a comment with one more row of words at its end."""
    indent, lead = lead_of(block)
    if block[0].lstrip().startswith("//"):
        return [*block, f"{indent}// {words}"]
    inner = block[-1].rstrip().removesuffix("*/").rstrip()
    if not inner.strip():                                    # the closing */ stands on its own line
        return [*block[:-1], lead + words, block[-1]]
    return [*block[:-1], inner, f"{lead}{words} */"]


def releases_of(d):
    """The releases a Defined is for: its own, else every release of its games."""
    if d.releases is not None:
        return d.releases
    return frozenset(r.name for r in versions.RELEASES if r.game in d.games)


def ended(block, says):
    """The lines of a comment that ends with `says` alone as its last line (the older ending, kept by the notes of
    tools/skipped.py): left as they are when they already do, otherwise with `says` in place of a wrong last line."""
    indent, lead = lead_of(block)
    if block[0].lstrip().startswith("//"):
        keep = block[:-1] if is_line(block[-1].strip().removeprefix("//").strip()) else block
        return [*keep, f"{indent}// {says}"]
    inner = block[-1].rstrip().removesuffix("*/").rstrip()
    words = inner.strip().removeprefix("/*").removeprefix("*").strip()
    if is_line(words):
        return [*block[:-1], (f"{indent}/* " if len(block) == 1 else lead) + f"{says} */"]
    if not inner.strip():                                    # the closing */ stands on its own line
        above = block[-2].strip().removeprefix("*").strip()
        return [*block[:-2 if is_line(above) else -1], lead + says, block[-1]]
    return [*block[:-1], inner, f"{lead}{says} */"]


def split_ending(block, releases):
    """The lines of a comment ended with the split pair: `Games:` with the games only, then a Versions line that names
    the releases that differ. A person's words after `Versions:` stay; when they do not name those releases, the
    default `Versions: Japanese.` is replaced, or other words get a sentence after them."""
    at = pair_at(block)
    if at is None:
        return paired(block, games_only(releases), versions_now(releases))
    row = block[at]
    out = [*block[:at], row[:row.index(GAMES_WORD)] + GAMES_WORD + games_only(releases), *block[at + 1:]]
    if names_the_differences(versions_words(out, at), releases):
        return out
    row = out[at + 1]
    if versions_words(out, at) == "Japanese.":
        start = row.index(VERSIONS_WORD)
        out[at + 1] = row[:start] + versions_now(releases) + row[start + len(words_of(row)):]
        return out
    sentence = "; ".join(differences(releases))
    return with_row(out, sentence[0].upper() + sentence[1:] + ".")


def paired(block, says, versions_says):
    """The lines of a comment that has no right ending, ended with the pair; a wrong games line goes."""
    indent, lead = lead_of(block)
    if block[0].lstrip().startswith("//"):
        keep = block[:-1] if is_line(words_of(block[-1])) else block
        return with_pair(keep, f"{indent}// ", says, versions_says, close="")
    inner = block[-1].rstrip().removesuffix("*/").rstrip()
    if not inner.strip():                                    # the closing */ stands on its own line
        rows = block[:-2] if is_line(words_of(block[-2])) else block[:-1]
        return [*with_pair(rows, lead, says, versions_says, close=""), block[-1]]
    if is_line(words_of(block[-1])):
        if len(block) == 1:
            return [f"{indent}/* {GAMES_WORD}{says}", f"{lead}{versions_says} */"]
        return with_pair(block[:-1], lead, says, versions_says)
    return with_pair([*block[:-1], inner], lead, says, versions_says)


def ending(block, releases, split=False):
    """The lines of a comment, ended right for these releases. A form the check accepts is left as it is unless
    `split` asks for the split pair; anything else gets the split pair. A note of tools/skipped.py keeps the line
    alone."""
    if SKIP_NOTE.match(block[0]):
        return ended(block, versions.line(releases))
    if not split and ends_right(block, releases):
        return block
    return split_ending(block, releases)


def marked(text, defined, stats=None, split=False):
    """The file's text with the line at the end of each function's or table's comment. stats counts what had to
    change: `new` comments, lines `added` to a comment, wrong lines `corrected`. split: also rewrite the older forms
    the check accepts as the split pair."""
    lines = text.split("\n")
    stats = collections.Counter() if stats is None else stats
    places = collections.defaultdict(set)                    # (first, end, new comment?) -> releases
    for d in defined:
        at = text.count("\n", 0, d.function.start)
        block = comment_above(lines, at, d.function.name)
        if block:
            places[block[0], block[1] + 1, False] |= releases_of(d)
        else:
            at = start_of_new_comment(lines, at)
            places[at, at, True] |= releases_of(d)
    for (first, end, new), releases in sorted(places.items(), reverse=True):
        if not releases:
            sys.exit(f"game_lines: no release builds what is at line {first + 1}: is it under an #if no release defines, "
                     "or in a program no disc of its game has?")
        if new:
            code = lines[first]
            indent = code[:len(code) - len(code.lstrip())]
            lines[first:first] = [f"{indent}/* {GAMES_WORD}{games_only(releases)}",
                                  f"{indent}   {versions_now(releases)} */"]
            stats["new"] += 1
        else:
            out = ending(lines[first:end], releases, split)
            if out != lines[first:end]:
                stats["corrected" if says_a_game(lines[first:end]) else "added"] += 1
            lines[first:end] = out
    return "\n".join(lines)


def says_a_game(block):
    """Whether the comment already ends with a release line or the pair (which is then the wrong one)."""
    if pair_at(block) is not None:
        return True
    last = block[-1].strip().removesuffix("*/").strip().removeprefix("/*").removeprefix("//").strip(" *")
    previous = block[-2].strip().removeprefix("*").strip() if len(block) > 1 else ""
    return is_line(last) or (not last and is_line(previous))


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    what = ap.add_mutually_exclusive_group()
    what.add_argument("--mark", action="store_true")
    what.add_argument("--check", action="store_true")
    ap.add_argument("--split", action="store_true", help="with --mark: rewrite the older endings as the split pair")
    args = ap.parse_args()
    if args.split and not args.mark:
        ap.error("--split goes with --mark")
    listed, skipped = what_games_have()
    texts, found = {}, {}
    for path in csource.project_files():
        if not csource.is_library(path):
            texts[path] = (csource.ROOT / path).read_text(encoding="utf-8", errors="surrogateescape")
            found[path] = definitions(path, texts[path], listed, skipped)
    found = with_releases(with_helpers(found), texts)
    data = {path: tables(path, texts[path]) for path in texts if signs.signs_it(path)}
    old, stats = [], collections.Counter()
    for path in texts:
        new = marked(texts[path], found[path] + data.get(path, []), stats, args.split)
        if new != texts[path]:
            old.append(path)
            if args.mark:
                (csource.ROOT / path).write_text(new, encoding="utf-8", errors="surrogateescape")
    todo_now = (f"{stats['new']:,} functions or tables have no comment, {stats['added']:,} comments lack the line, "
                f"{stats['corrected']:,} have the wrong one")
    if args.check and old:
        sys.exit(f"game_lines: {todo_now}, in {len(old)} files; run tools/game_lines.py --mark:\n" +
                 "\n".join(old[:SHOWN]))
    counts = collections.Counter(versions.line(releases_of(d)) for defined in found.values() for d in defined)
    marked_tables = sum(map(len, data.values()))
    written = f"; {todo_now}; {len(old)} files written" if args.mark else ""
    print(f"game_lines: {sum(counts.values()):,} functions: " +
          ", ".join(f"{n:,} '{says}'" for says, n in counts.most_common()) +
          f"; {marked_tables:,} tables with their own line" + written)


if __name__ == "__main__":
    main()
