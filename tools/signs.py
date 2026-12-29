#!/usr/bin/env python3
"""Put a sign in every folder and file of src/ and libraries/, and in the games' own headers in include/: which releases
of the games it is for (docs/VERSIONS.md), what it is, and what is in it.

    python -I tools/signs.py            # rewrites the README.md of every folder and the first line of every C file
    python -I tools/signs.py --check    # changes nothing; lists the signs that are out of date

Run it after moving, adding or renaming files. What the folders are comes from tools/folders.py and, for the parts of the
game, config/<ELF>/game.parts.tsv. Don't edit the README files by hand, except src/README.md and libraries/README.md.
"""
import functools
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import folders  # noqa: E402
import versions  # noqa: E402
import where  # noqa: E402

TOPS = (folders.SRC, folders.LIBRARIES)
CC = re.compile(r"\s*// cc:[^\n]*\n")                        # picks the compiler; has to stay the first line
INCLUDE = re.compile(r'(?m)^\s*#\s*include\s+"([^"]+)"')
GAME_INSIDE = re.compile(r"_(f[12])_\w+\.h$")               # door_f1_decls.h: the game inside the name
ACRONYMS = ("access", "adx", "cri", "rcom", "rsa", "sslc")       # folders named after one
SIGN = re.compile(rf"/\* {versions.SIGN} \| [^\n]* \*/\n")


def part_titles():
    """{folder below src/: what it is} for the parts of the game code; File 1's words win."""
    out = {}
    for elf in folders.ONLY:
        for line in (where.ROOT / "config" / elf / "game.parts.tsv").read_text().splitlines():
            if not line.startswith("#"):
                _, folder, name, title = line.split("\t")
                if name != "-":
                    out.setdefault(folders.part_folder(folder, name), title)
    return out


def below(path):
    """A path below src/, or with libraries/ in front: what folders.about() and the page titles use."""
    return path.relative_to(folders.SRC if path.is_relative_to(folders.SRC) else folders.ROOT).as_posix()


def title(folder):
    """A folder's name as a title: Motion events, CRI."""
    said = folders.spoken(folder.name)
    return said.upper() if said in ACRONYMS else said[0].upper() + said[1:]


def readme(here, titles):
    """A folder's page: its name, what is in it, and the folders inside."""
    about = lambda p: titles.get(below(p)) or folders.about(below(p))
    out = [f"# {title(here)}"]
    if about(here):
        out += ["", f"{about(here)}."]
    inside = sorted(p for p in here.iterdir() if p.is_dir())
    if inside:
        out += ["", *(f"- [{title(p)}]({p.name})" + (f": {about(p)}" if about(p) else "") for p in inside)]
    return "\n".join(out) + "\n"


def signs_it(path):
    """Whether a file (its path in the project) gets a sign: the C files of src/ and libraries/, the headers of src/, and
    the games' own headers, at the top of include/."""
    top, *rest = path.split("/")
    return path.endswith(".c") and top in ("src", "libraries") or path.endswith(".h") and (top == "src" or
                                                                                          top == "include" and len(rest) == 1)


@functools.cache
def included_by():
    """{file name: the files that include a header of that name}, from every C file and header of the project."""
    out = {}
    for top in ("src", "libraries", "include", "regional"):
        for file in sorted((folders.ROOT / top).rglob("*.[ch]")):
            for name in INCLUDE.findall(file.read_text(encoding="utf-8", errors="replace")):
                out.setdefault(name.rsplit("/", 1)[-1], set()).add(file)
    return out


def header_owner(path):
    """Which game a header of include/ is for: what the end of its name says (crow_f1.h). A game named inside the name
    (door_f1_decls.h) counts only when every C file that includes the header, through other headers too, is that game's:
    some of these headers serve shared files."""
    owner, inside = folders.owner(path), GAME_INSIDE.search(path.name)
    if owner != folders.BOTH or not inside:
        return owner
    seen, waiting, users = {path.name}, [path.name], set()
    while waiting:
        for file in included_by().get(waiting.pop(), ()):
            if file.suffix == ".c":
                users.add(folders.owner(file))
            elif file.name not in seen:
                seen.add(file.name)
                waiting.append(file.name)
    return inside[1] if users == {inside[1]} else folders.BOTH


def releases(path):
    """The releases a file is for: those of the games its name and program say (folders.built_for) whose disc has its
    program. A header in include/ has no program: the games header_owner gives, every release."""
    if path.relative_to(folders.ROOT).parts[0] == "include":
        owner = header_owner(path)
        return versions.having(["f1", "f2"] if owner == folders.BOTH else [owner])
    whose = folders.built_for(path)
    return versions.having(["f1", "f2"] if whose == folders.BOTH else [whose], folders.program_of(path))


def signed(path):
    """A C file's or header's text with its sign."""
    *above, name = below(path).split("/")
    trail = " > ".join([*map(folders.spoken, above), name])
    text = path.read_text(encoding="utf-8", errors="surrogateescape")
    cc = CC.match(text)
    head = cc[0] if cc else ""
    body = SIGN.sub("", text[len(head):], count=1) if SIGN.match(text[len(head):]) else text[len(head):]
    return f"{head}/* {versions.sign(releases(path))} | {trail} */\n{body}", text


def main():
    check = sys.argv[1:] == ["--check"]
    titles, old = part_titles(), []
    files = [p for top in TOPS for p in sorted(top.rglob("*.c"))]
    headers = sorted({*folders.SRC.rglob("*.h"), *(where.ROOT / "include").glob("*.h")})
    for path in [*files, *headers]:
        new, text = signed(path)
        if new != text:
            old.append(path)
            if not check:
                path.write_text(new, encoding="utf-8", errors="surrogateescape")
    places = [p for top in TOPS for p in sorted(top.rglob("*")) if p.is_dir()]
    for here in places:
        new, path = readme(here, titles), here / "README.md"
        if not path.exists() or path.read_text() != new:
            old.append(path)
            if not check:
                path.write_text(new)
    if check and old:
        sys.exit("out of date, run tools/signs.py:\n" + "\n".join(str(p.relative_to(where.ROOT)) for p in old[:20]))
    print(f"{len(places)} folders and {len(files) + len(headers)} files have their sign" + ("" if check else f"; {len(old)} written"))


if __name__ == "__main__":
    main()
