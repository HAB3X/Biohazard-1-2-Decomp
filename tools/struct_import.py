#!/usr/bin/env python3
"""Which Monster Hunter struct fits one of ours: proposals for naming our structs' members from the Monster Hunter
decomps. It proposes; it changes no source.

    python -I tools/struct_import.py --md OUT.md --tsv OUT.tsv     # every proposal
    python -I tools/struct_import.py --struct ObYnWork             # one of our structs, printed

How it works:
1. Our side. clang reads every C file under src/ as each game builds it (no drafts) and gives the structs' layouts and
   every access the matched code makes: a member (p->unk54, p->count), or a raw offset (FIELD(p, s32, 0x54),
   *(s32 *)((u8 *)p + 0x54)). For each access: the struct, the offset in it, the size read or written.
2. Their side. clang reads Monster Hunter 2's decomp (repos/mh2-decomp, CC0) and Monster Hunter's
   (repos/mh1-xbox, MIT; the PS2 game's own C): the layouts of their structs, and the accesses of the functions ours
   were ported from. Code from GPL or unlicensed repos is not read.
3. Evidence. A function of ours with a `src: MH1 0x...` or `src: MH2 0x...` line was ported from that function. In the
   pair, a variable of ours and one of theirs that touch the same offsets with the same sizes are the same struct: that
   links our struct (or our untyped pointer) to theirs. A struct with the same name links weakly.
4. Fit. Every offset and size our code uses in a linked struct is looked up in theirs: it agrees when their struct has a
   member there of that size (an element of an array counts), else it disagrees. Where shifting by a few bytes would
   agree, the layouts differ there (Outbreak moved a member): the proposal says so, and never forces their layout.

A proposal says where to look; a member is named only after a person checks the code, and a full build decides.
Needs clang (any recent one: it only reads; the target is mipsel, the EE's data layout). No disc needed.
"""
import argparse
import collections
import concurrent.futures
import hashlib
import json
import math
import os
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))

TARGET = "--target=mipsel-unknown-linux-gnu"
# clang's mipsel predefines these as 1; the games' code uses them as names (a texture's `mips`)
UNDEFINE = ["-Umips", "-U_mips", "-Ulinux", "-Uunix"]
# the one size clang gets wrong: `long` is 8 bytes on the EE and 4 on mipsel, so a struct holding one (zlib's z_stream,
# newlib's) has wrong offsets after it. Such structs are left out
LONG = re.compile(r"\blong\b")
# PLATFORM_PC only swaps u128 for a 16-byte, 16-aligned struct, which clang can lay out for mipsel; layouts stay the PS2's
OURS_FLAGS = ["-std=gnu89", "-nostdinc", "-Iinclude", "-DPLATFORM_PC"]
DONORS = {   # label: (repo folder under --repos, licence, source folders, extra flags)
    "MH2": ("mh2-decomp", "CC0", ("src",), ["-D__builtin_args_info(n)=0", "-D__builtin_next_arg(x)=((char *)0)"]),
    "MH1": ("mh1-xbox", "MIT", ("src/main", "src/game", "src/lobby", "src/select", "src/yn"), []),
}
SRC_LINE = re.compile(r"//\s*src:\s*(MH1-SYM|MH1|MH2)\s+(?:(\w+)\s+)?0x([0-9A-Fa-f]{6,8})")
SYMBOL = re.compile(r"^\s*(\w+)\s*=\s*0x([0-9A-Fa-f]+)\s*;", re.M)
UNNAMED = re.compile(r"^unk_?[0-9A-Fa-f]+$")
SHIFTS = range(1, 17)                                  # how far a member may have moved and still be recognised

SCALARS = {"char": 1, "signed char": 1, "unsigned char": 1, "_Bool": 1, "short": 2, "unsigned short": 2, "int": 4,
           "unsigned int": 4, "long": 4, "unsigned long": 4, "float": 4, "long long": 8, "unsigned long long": 8,
           "double": 8, "long double": 8, "__int128": 16, "unsigned __int128": 16, "void": 0}


# ---- types and layouts ----

class Types:
    """Typedefs and record layouts of one program (ours for one game, or one donor), and the sizes of types."""

    def __init__(self):
        self.typedefs = {}      # name: the type it stands for
        self.layouts = {}       # record key: {"size": n, "fields": [[offset, size, type, name, depth, path]]}

    def merge(self, typedefs, layouts):
        for k, v in typedefs.items():
            self.typedefs.setdefault(k, v)
        for k, v in layouts.items():
            if k not in self.layouts or len(v["fields"]) > len(self.layouts[k]["fields"]):
                self.layouts[k] = v

    def resolve(self, t, depth=0):
        """A type string as (base, stars, array counts): the base is a scalar's name or a record's key."""
        t = re.sub(r"\b(const|volatile|struct|union|enum|__restrict|restrict)\b", "", t).strip()
        dims = [int(n) for n in re.findall(r"\[(\d+)\]", t)]
        t = re.sub(r"\[\d*\]", "", t).strip()
        if "(" in t:                                    # a function pointer
            return "void", 1, dims
        stars = t.count("*")
        base = " ".join(t.replace("*", " ").split())
        if base in self.typedefs and depth < 20 and base not in self.layouts:
            b, s, d = self.resolve(self.typedefs[base], depth + 1)
            return b, s + stars, dims + d
        return base, stars, dims

    def size(self, t):
        base, stars, dims = self.resolve(t)
        n = 4 if stars else SCALARS.get(base, self.layouts[base]["size"] if base in self.layouts else 4)
        for d in dims:
            n *= d
        return n

    def record(self, t):
        """The record key a type is (stars 0) or points at (stars 1), or None."""
        base, stars, dims = self.resolve(t)
        return (base, stars) if base in self.layouts and not dims else (None, stars)

    def member_at(self, key, off, size, idx=False, depth=0):
        """(path, type, verdict) of what record `key` has at `off` for an access of `size` bytes: verdict "agree" when a
        member (or an array's element) starts there with that size (size 0: a whole member, or an address, whatever its
        size), "inside" when the access falls inside a member, "gap" when nothing is there."""
        lay = self.layouts.get(key)
        if lay is None or depth > 8:
            return None, None, "gap"
        best = (None, None, "gap")
        for f_off, f_size, f_type, name, f_depth, _ in lay["fields"]:
            if f_depth != 1 or not f_off <= off < f_off + max(f_size, 1):
                continue
            base, stars, dims = self.resolve(f_type)
            rel = off - f_off
            if dims and not stars:
                elem = f_size // max(1, eval_product(dims))
                i, rel = divmod(rel, max(elem, 1))
                if base in self.layouts:
                    p, t, v = self.member_at(base, rel, size, idx, depth + 1)
                    found = (f"{name}[{i}].{p}" if p else f"{name}[{i}]", t, v)
                elif rel == 0 and size in (0, elem, f_size):
                    found = (name, f_type, "agree") if size in (0, f_size) else \
                        (f"{name}[{i}]", re.sub(r"\[\d+\]$", "", f_type), "agree")
                else:
                    found = (f"{name}[{i}]", f_type, "inside")
            elif base in self.layouts and not stars:
                if rel == 0 and size in (0, f_size):
                    found = (name, f_type, "agree")
                else:
                    p, t, v = self.member_at(base, rel, size, idx, depth + 1)
                    found = (f"{name}.{p}" if p else name, t, v)
            else:
                found = (name, f_type, "agree" if rel == 0 and size in (0, f_size) else "inside")
            rank = {"agree": 2, "inside": 1, "gap": 0}
            if rank[found[2]] > rank[best[2]]:
                best = found
        return best


def eval_product(dims):
    n = 1
    for d in dims:
        n *= d
    return n


LAYOUT_LINE = re.compile(r"^\s*(\d+)(?::(\d+)-(\d+))? \|( *)(.*)$")


def parse_layouts(text):
    """clang's -fdump-record-layouts-complete text as {record name: {"size", "fields"}}. Unnamed records are keyed
    "(unnamed at FILE:LINE:COL)" until a typedef names them."""
    out = {}
    for block in text.split("*** Dumping AST Record Layout")[1:]:
        lines = [line for line in block.splitlines() if line.strip()]
        m = LAYOUT_LINE.match(lines[0]) if lines else None
        size = re.search(r"\[sizeof=(\d+)", block)
        if not m or not size:
            continue
        head = re.sub(r"^(struct|union)\s+", "", m[5].strip())
        fields, stack = [], []
        for line in lines[1:]:
            fm = LAYOUT_LINE.match(line)
            if not fm:
                continue
            depth = (len(fm[4]) - 1) // 2
            decl = fm[5].strip()
            dm = re.match(r"^(.*?)\s*(\w+)$", decl)
            if decl.endswith(")") or not dm:              # an anonymous struct or union: a container with no name
                ftype, name = decl, ""
            else:
                ftype, name = dm[1].strip(), dm[2]
            del stack[depth - 1:]
            stack.append(name)
            path = ".".join(n for n in stack if n)
            fields.append([int(fm[1]), 0, ftype, name, depth, path])
        out[head] = {"size": int(size[1]), "fields": fields}
    return out


def has_long(types, key, depth=0):
    """Whether record `key` holds a `long` (whose size clang gets wrong), itself or in a struct member."""
    for f in types.layouts.get(key, {}).get("fields", ()):
        if LONG.search(f[2].replace("long long", "")):
            return True
        base, stars, _ = types.resolve(f[2])
        if not stars and base in types.layouts and base != key and depth < 6 and has_long(types, base, depth + 1):
            return True
    return False


def fill_sizes(types):
    """Each field's size, from its type (needs every layout read first)."""
    for lay in types.layouts.values():
        for f in lay["fields"]:
            if f[2].startswith(("struct (", "union (")):
                key = re.sub(r"^(struct|union)\s+", "", f[2])
                f[1] = types.layouts[key]["size"] if key in types.layouts else 0
            else:
                f[1] = types.size(f[2])


# ---- clang ----

def clang_json(clang, cwd, path, flags):
    """(AST as JSON, layout text, error count) of one C file."""
    base = [clang, TARGET, "-fsyntax-only", "-w", "-ferror-limit=0", *UNDEFINE, *flags, path]
    ast = subprocess.run(base[:3] + ["-Xclang", "-ast-dump=json"] + base[3:], cwd=cwd, capture_output=True)
    lay = subprocess.run(base[:3] + ["-Xclang", "-fdump-record-layouts-complete",
                                     "-Xclang", "-fdump-record-layouts-canonical"] + base[3:],
                         cwd=cwd, capture_output=True, text=True, errors="replace")
    return ast.stdout, lay.stdout, ast.stderr.decode(errors="replace").count("error:")


def walk_index(node, records, typedefs, fields, parent=None):
    """Collect record declarations, typedefs and fields from the whole AST."""
    kind = node.get("kind")
    if kind == "RecordDecl" and node.get("completeDefinition"):
        names = [c.get("name", "") for c in node.get("inner", ()) if c.get("kind") == "FieldDecl"]
        records[node["id"]] = {"name": node.get("name", ""), "fields": names, "parent": parent}
        for c in node.get("inner", ()):
            if c.get("kind") == "FieldDecl":
                fields[c["id"]] = (node["id"], c.get("name", ""))
            elif c.get("kind") == "RecordDecl":
                walk_index(c, records, typedefs, fields, node["id"])
        return
    if kind == "FunctionDecl":                      # records declared inside functions are left out
        return
    if kind == "TypedefDecl":
        typedefs[node["name"]] = (node["type"]["qualType"], record_decl_in(node))
        return
    for c in node.get("inner", ()):
        if isinstance(c, dict):
            walk_index(c, records, typedefs, fields, parent)


def record_decl_in(node):
    for c in node.get("inner", ()):
        for key in ("ownedTagDecl", "decl"):
            d = c.get(key)
            if isinstance(d, dict) and d.get("kind") == "RecordDecl":
                return d["id"]
        found = record_decl_in(c)
        if found:
            return found
    return None


def name_records(records, typedef_info, layouts):
    """{record id: key}: its own name, or the first typedef that names it; unnamed layouts get their key."""
    keys = {rid: r["name"] for rid, r in records.items() if r["name"]}
    for name, (_, rid) in typedef_info.items():
        if rid in records and rid not in keys:
            keys[rid] = name
    by_fields = collections.defaultdict(list)
    for rid, r in records.items():
        if not r["name"] and rid in keys:
            by_fields[tuple(r["fields"])].append(keys[rid])
    for head in [h for h in layouts if h.startswith("(unnamed") or h.startswith("(anonymous")]:
        top = tuple(f[3] for f in layouts[head]["fields"] if f[4] == 1)
        lay = layouts.pop(head)
        if len(set(by_fields.get(top, ()))) == 1:
            layouts.setdefault(by_fields[top][0], lay)
    return keys


def strip(n):
    while n.get("kind") in ("ParenExpr", "ImplicitCastExpr") and n.get("inner"):
        n = n["inner"][0]
    return n


def strip_casts(n):
    while n.get("kind") in ("ParenExpr", "ImplicitCastExpr", "CStyleCastExpr") and n.get("inner"):
        n = n["inner"][0]
    return n


def constant(n):
    n = strip_casts(n)
    k = n.get("kind")
    if k in ("IntegerLiteral", "ConstantExpr") and "value" in n:
        return int(n["value"])
    if k == "UnaryOperator" and n.get("opcode") == "-":
        v = constant(n["inner"][0])
        return None if v is None else -v
    if k == "BinaryOperator" and n.get("opcode") in ("+", "-", "*", "<<"):
        a, b = constant(n["inner"][0]), constant(n["inner"][1])
        if a is None or b is None:
            return None
        return {"+": a + b, "-": a - b, "*": a * b, "<<": a << b}[n["opcode"]]
    return None


def qtype(n):
    t = n.get("type", {})
    return t.get("desugaredQualType", t.get("qualType", ""))


def position(n):
    b = n.get("range", {}).get("begin", {})
    b = b.get("expansionLoc", b)
    return b.get("offset", -1)


class Reader:
    """The accesses of one function body: [(root, rec, off, size, role, name, raw, idx, pos)], where root is the
    variable the access starts from ("" when it starts from an expression), rec the record key of the struct whose
    offset `off` is (None for an untyped pointer: then off is from the root)."""

    def __init__(self, types, fields, keys):
        self.types, self.fields, self.keys = types, fields, keys
        self.out = []

    def field(self, member):
        rid, name = self.fields.get(member.get("referencedMemberDecl"), (None, member.get("name")))
        key = self.keys.get(rid)
        if key is None or key not in self.types.layouts:
            return None, None
        for f in self.types.layouts[key]["fields"]:
            if f[5] == name:
                return key, f[0]
        return None, None

    def root_of(self, n):
        """(root name, record key, offset) of an lvalue of struct type, or None."""
        n = strip(n)
        k = n.get("kind")
        if k == "DeclRefExpr":
            rec, stars = self.types.record(qtype(n))
            return (n.get("referencedDecl", {}).get("name", ""), rec, 0) if rec and stars == 0 else None
        if k == "MemberExpr":
            key, fo = self.field(n)
            if key is None:
                return None
            base = strip(n["inner"][0])
            if n.get("isArrow"):
                rec, _ = self.types.record(qtype(base))
                name = base.get("referencedDecl", {}).get("name", "") if base.get("kind") == "DeclRefExpr" else ""
                return (name, rec, fo) if rec == key else ("", key, fo)
            r = self.root_of(base)
            return (r[0], r[1], r[2] + fo) if r else ("", key, fo)
        if k == "ArraySubscriptExpr":
            arr, i = strip(n["inner"][0]), constant(n["inner"][1])
            if arr.get("kind") == "MemberExpr" and i is not None:
                r = self.root_of(arr)
                if r:
                    return r[0], r[1], r[2] + i * self.types.size(qtype(n))
        return None

    def raw(self, ptr):
        """(root, rec, off) for a pointer expression `(T *)(p + c)`, `(u8 *)p + c` or `p` (offset 0), or None."""
        e = strip(ptr)
        if e.get("kind") == "CStyleCastExpr":
            e = strip(e["inner"][0])
        if e.get("kind") != "BinaryOperator" or e.get("opcode") not in ("+", "-"):
            return None
        left, right = e["inner"]
        c = constant(right)
        if c is None:
            left, right, c = right, left, constant(left)
        if c is None or e["opcode"] == "-" and constant(e["inner"][1]) is None:
            return None
        base_t = qtype(e)
        pointee = self.types.size(re.sub(r"\*\s*$", "", base_t)) or 1
        off = (c if e["opcode"] == "+" else -c) * pointee
        base = strip_casts(left)
        if base.get("kind") == "UnaryOperator" and base.get("opcode") == "&":
            r = self.root_of(base["inner"][0])
            return (r[0], r[1], r[2] + off) if r else None
        rec, stars = self.types.record(qtype(base))
        name = base.get("referencedDecl", {}).get("name", "") if base.get("kind") == "DeclRefExpr" else ""
        if rec and stars == 1:
            return name, rec, off
        return (name, None, off) if name else None

    def emit(self, root, rec, off, n, role, name, raw, idx=False):
        """One access. A whole struct or array, or a raw address, has size 0: only where it starts is known."""
        t = qtype(n)
        base, stars, dims = self.types.resolve(t)
        size = self.types.size(t)
        if role == "addr" and raw or dims or (base in self.types.layouts and not stars):
            size = 0
            role = "agg" if role == "r" else role
        self.out.append((root, rec, off, size, role, name, raw, idx, position(n)))

    def access(self, n, role):
        """Emit n if it is a member or raw access; True when it was."""
        k = n.get("kind")
        if k == "MemberExpr":
            key, fo = self.field(n)
            if key is None:
                return False
            r = self.root_of(n)
            if r and (r[1] != key or r[2] != fo):
                self.emit(r[0], r[1], r[2], n, role, n.get("name"), False)
                self.emit("", key, fo, n, role, n.get("name"), False)
            else:
                self.emit(r[0] if r else "", key, fo, n, role, n.get("name"), False)
            self.chain(n)
            return True
        if k == "ArraySubscriptExpr":
            arr, i = strip(n["inner"][0]), n["inner"][1]
            if arr.get("kind") == "MemberExpr":
                c = constant(i)
                key, fo = self.field(arr)
                r = self.root_of(arr)
                if key is None or r is None:
                    return False
                step = self.types.size(qtype(n))
                self.emit(r[0], r[1], r[2] + (c or 0) * step, n, role, arr.get("name"), False, c is None)
                self.chain(arr)
                self.visit(i)
                return True
            if arr.get("kind") == "CStyleCastExpr":
                c = constant(i)
                r = self.raw(arr) or self.raw_plain(arr)
                if r and c is not None:
                    self.emit(r[0], r[1], r[2] + c * self.types.size(qtype(n)), n, role, None, True)
                    self.visit(arr["inner"][0])
                    return True
            return False
        if k == "UnaryOperator" and n.get("opcode") == "*":
            inner = strip(n["inner"][0])
            if inner.get("kind") == "CStyleCastExpr":
                r = self.raw(inner) or self.raw_plain(inner)
                if r:
                    self.emit(r[0], r[1], r[2], n, role, None, True)
                    self.visit(inner["inner"][0])
                    return True
        return False

    def raw_plain(self, cast):
        """(root, rec, 0) for `(T *)p` with p a variable."""
        base = strip_casts(cast["inner"][0])
        if base.get("kind") != "DeclRefExpr":
            return None
        rec, stars = self.types.record(qtype(base))
        name = base.get("referencedDecl", {}).get("name", "")
        return (name, rec if stars == 1 else None, 0) if name and (stars == 1 or not rec) else None

    def chain(self, n):
        """Visit what a member access reads besides the member: the pointer it goes through, array indexes."""
        base = strip(n["inner"][0])
        if n.get("isArrow"):
            self.visit(base)
        elif base.get("kind") in ("MemberExpr", "ArraySubscriptExpr"):
            if base.get("kind") == "ArraySubscriptExpr":
                self.visit(base["inner"][1])
                inner = strip(base["inner"][0])
                if inner.get("kind") == "MemberExpr":
                    self.chain(inner)
                else:
                    self.visit(inner)
            else:
                self.chain(base)

    ASSIGN = {"=": "w", "+=": "rw", "-=": "rw", "*=": "rw", "/=": "rw", "%=": "rw", "&=": "rw", "|=": "rw", "^=": "rw",
              "<<=": "rw", ">>=": "rw"}

    def visit(self, n, role="r"):
        if not isinstance(n, dict):
            return
        k = n.get("kind")
        if k in ("MemberExpr", "ArraySubscriptExpr", "UnaryOperator") and self.access(n, role):
            return
        inner = n.get("inner", ())
        if k in ("BinaryOperator", "CompoundAssignOperator") and n.get("opcode") in self.ASSIGN:
            self.visit(inner[0], self.ASSIGN[n["opcode"]])
            self.visit(inner[1])
        elif k == "UnaryOperator" and n.get("opcode") in ("++", "--"):
            self.visit(inner[0], "rw")
        elif k == "UnaryOperator" and n.get("opcode") == "&":
            self.visit(inner[0], "addr")
        elif k == "ParenExpr":
            self.visit(inner[0], role)
        elif k == "CStyleCastExpr" and qtype(n).rstrip().endswith("*") and (r := self.raw(n)):
            self.emit(r[0], r[1], r[2], n, "addr", None, True)
            self.visit(inner[0])
        else:
            for c in inner:
                self.visit(c)


def read_unit(clang, cwd, path, flags, wanted):
    """Summary of one C file: typedefs, layouts, and for each wanted function (None: all with a body) its parameters,
    locals and accesses."""
    sys.setrecursionlimit(20000)
    ast_bytes, layout_text, errors = clang_json(clang, cwd, path, flags)
    if not ast_bytes:
        return {"typedefs": {}, "layouts": {}, "funcs": {}, "errors": errors or 1}
    tree = json.loads(ast_bytes)
    records, typedef_info, fields = {}, {}, {}
    walk_index(tree, records, typedef_info, fields)
    layouts = parse_layouts(layout_text)
    keys = name_records(records, typedef_info, layouts)
    types = Types()
    types.merge({k: v[0] for k, v in typedef_info.items()}, layouts)
    fill_sizes(types)
    longs = sorted(k for k in types.layouts if has_long(types, k))
    for k in longs:
        del types.layouts[k]
    funcs = {}
    for node in tree.get("inner", ()):
        if node.get("kind") != "FunctionDecl" or (wanted is not None and node.get("name") not in wanted):
            continue
        body = [c for c in node.get("inner", ()) if c.get("kind") == "CompoundStmt"]
        if not body:
            continue
        params = [[c.get("name", ""), qtype(c)] for c in node["inner"] if c.get("kind") == "ParmVarDecl"]
        reader = Reader(types, fields, keys)
        reader.visit(body[0])
        roots = {}
        for name, t in params:
            rec, stars = types.record(t)
            roots[name] = rec if stars == 1 else None
        funcs[node["name"]] = {"params": params, "roots": roots, "accesses": reader.out}
    return {"typedefs": dict(types.typedefs), "layouts": types.layouts, "funcs": funcs, "errors": errors,
            "longs": longs}


# ---- the two sides ----

def digest(paths):
    h = hashlib.sha1()
    for p in sorted(paths):
        h.update(str(p).encode())
        h.update(Path(p).read_bytes())
    return h.hexdigest()


def cached(cache, key, make):
    f = cache / (hashlib.sha1(key.encode()).hexdigest() + ".json")
    if f.exists():
        return json.loads(f.read_text())
    out = make()
    f.parent.mkdir(parents=True, exist_ok=True)
    f.write_text(json.dumps(out))
    return out


def _unit_job(args):
    clang, cwd, path, flags, wanted, cache, key = args
    return path, flags, cached(Path(cache), key, lambda: read_unit(clang, cwd, path, flags, wanted))


def our_units(clang, jobs, cache, only=None):
    """[(path, game, summary)] for every C file under src/ and each game that builds it."""
    import csource
    import folders
    headers = digest([p for p in ROOT.glob("include/**/*.h")] + [p for p in ROOT.glob("src/**/*.h")])
    work = []
    for path in sorted(ROOT.glob("src/**/*.c")):
        rel = path.relative_to(ROOT).as_posix()
        if only and rel not in only:
            continue
        text = path.read_text(errors="replace")
        built = folders.built_for(rel)
        for game in (["f1", "f2"] if built == folders.BOTH else [built]):
            wanted = sorted({f.name for f in csource.parse(rel, text, game).functions if not f.draft})
            if not wanted:
                continue
            flags = [*OURS_FLAGS, f"-DVERSION_{game.upper()}"]
            key = f"ours|{rel}|{game}|{hashlib.sha1(path.read_bytes()).hexdigest()}|{headers}|{' '.join(flags)}"
            work.append((clang, str(ROOT), rel, flags, wanted, str(cache), key))
    return run_jobs(work, jobs, lambda path, flags: (path, flags[-1][-2:].lower()))


def run_jobs(work, jobs, label):
    out = []
    with concurrent.futures.ProcessPoolExecutor(max_workers=jobs) as pool:
        for path, flags, summary in pool.map(_unit_job, work, chunksize=4):
            out.append((*label(path, flags), summary))
    return out


def donor_symbols(repo, label):
    """{address: [names]} from a donor's symbol lists."""
    out = collections.defaultdict(set)
    folder = repo / "config" / "symbols"
    for f in sorted(folder.glob("*.txt")) + (sorted((repo / "config" / "functions").glob("*.txt"))
                                            if label == "MH2" else []):
        for name, address in SYMBOL.findall(f.read_text(errors="replace")):
            if not name.startswith(("func_", "D_", "jtbl_")):
                out[int(address, 16)].add(name)
    return out


KEYWORDS = {"if", "while", "for", "switch", "return", "sizeof", "do", "else", "case", "defined", "asm", "__asm__"}
HEAD = re.compile(r"(\w+)\s*\(([^()]|\([^()]*\))*\)\s*$")
K_AND_R = re.compile(r"(\w+)\s*\([\w\s,]+\)\s*(?:[\w\s*\[\],]+;\s*)+$")     # f(a, b) char *a; int b;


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


def donor_definitions(repo, label, cache):
    """{function name: [C file]} for the donor's own C (cached by the files' sizes and times)."""
    files = [p for sub in DONORS[label][2] for p in sorted((repo / sub).rglob("*.c"))]
    stamp = hashlib.sha1("".join(f"{p}{p.stat().st_size}{p.stat().st_mtime_ns}" for p in files).encode()).hexdigest()

    def make():
        out = collections.defaultdict(list)
        for p in files:
            for name, _ in c_functions(p.read_text(errors="replace")):
                out[name].append(p.relative_to(repo).as_posix())
        return out
    return cached(cache, f"defs|{label}|{stamp}", make)


def pair_sources(units, symbols, defs):
    """{(path, function): {(label, donor function, why)}}: the donor functions ours were ported from or share a name
    with. why: "src" (a `src: MH1 0x...` line above ours: the donor at that address), "name" (the same name, which our
    function has from the donor's symbol table)."""
    import csource
    out = collections.defaultdict(set)
    for (path, fname), sources in src_lines(units).items():
        for label, address in sources:
            out[path, fname].update((label, n, "src") for n in symbols[label].get(address, ()) if n in defs[label])
    ours = collections.defaultdict(set)
    for path, game, summary in units:
        for fname in summary["funcs"]:
            ours[fname].add(path)
    for fname, paths in ours.items():
        for label in DONORS:
            if fname in defs[label] and not csource.ADDRESS_NAME.fullmatch(fname):
                out.update({(p, fname): out[p, fname] | {(label, fname, "name")} for p in paths})
    return out


def src_lines(units):
    """{(path, function): {(label, address)}} from the `src:` lines above our functions."""
    out = collections.defaultdict(set)
    for path in sorted({u[0] for u in units}):
        text = (ROOT / path).read_text(errors="replace")
        names = set().union(*(u[2]["funcs"].keys() for u in units if u[0] == path))
        for m in SRC_LINE.finditer(text):
            after = text[m.end():m.end() + 3000]
            head = re.search(r"^[A-Za-z_][\w \t*]*?\b(\w+)\s*\([^;{}]*\)\s*\{", after, re.M)
            if head and head[1] in names and after[:head.start()].count("\n") < 40:
                out[path, head[1]].add(("MH2" if m[1] == "MH2" else "MH1", int(m[3], 16)))
    return out


def donor_units(clang, jobs, cache, repos, wanted_by_label, all_defs):
    """{label: (Types, {function: summary})} for the donor functions asked for, and each donor's headers' layouts."""
    out = {}
    for label, names in wanted_by_label.items():
        folder, _, _, extra = DONORS[label]
        repo = repos / folder
        defs = all_defs[label]
        headers = digest(list(repo.glob("include/**/*.h")))
        by_file = collections.defaultdict(set)
        for name in names:
            for f in defs.get(name, ())[:2]:
                by_file[f].add(name)
        every = repo / "include"
        all_headers = sorted(p.relative_to(repo).as_posix() for p in every.glob("*.h"))
        probe = Path(cache) / f"all_headers_{label}.c"
        probe.parent.mkdir(parents=True, exist_ok=True)
        probe.write_text("".join(f'#include "{h}"\n' for h in all_headers))
        flags = ["-nostdinc", "-Iinclude", "-I.", *extra]
        work = [(clang, str(repo), f, flags, sorted(n), str(cache), f"donor|{label}|{f}|{headers}|{sorted(n)}")
                for f, n in sorted(by_file.items())]
        work.append((clang, str(repo), str(probe), flags, [], str(cache), f"donor|{label}|all|{headers}"))
        types, funcs = Types(), {}
        for _, _, summary in run_jobs(work, jobs, lambda p, f: (p, f)):
            types.merge(summary["typedefs"], summary["layouts"])
            for name, fn in summary["funcs"].items():
                funcs.setdefault(name, fn)
        fill_sizes(types)
        out[label] = (types, funcs)
    return out


# ---- evidence and fit ----

def root_sets(fn):
    """{root name: {(offset, size)}} of one function's accesses that start from a variable."""
    out = collections.defaultdict(set)
    for root, rec, off, size, role, name, raw, idx, pos in fn["accesses"]:
        if root and role != "addr":
            out[root, rec].add((off, size))
    return out


def link_pair(ours, theirs):
    """[(our root, our record or None, their record, agreeing offsets, our offsets)] for the variables of a ported
    function and of its donor that touch the same offsets: the same struct."""
    mine, other = root_sets(ours), root_sets(theirs)
    pairs = []
    for (r1, rec1), s1 in mine.items():
        for (r2, rec2), s2 in other.items():
            if rec2 is None:
                continue
            agree = len(s1 & s2)
            same_param = r1 in ours["roots"] and r2 in theirs["roots"] and \
                list(ours["roots"]).index(r1) == list(theirs["roots"]).index(r2)
            if agree >= 2 or (agree >= 1 and (same_param or r1 == r2)):
                pairs.append((agree / len(s1 | s2) + (0.5 if same_param else 0), r1, rec1, rec2, agree, len(s1)))
    pairs.sort(reverse=True)
    used1, used2, out = set(), set(), []
    for score, r1, rec1, rec2, agree, total in pairs:
        if (r1, rec1) in used1 or rec2 in used2:
            continue
        used1.add((r1, rec1))
        used2.add(rec2)
        out.append((r1, rec1, rec2, agree, total))
    # parameters in the same place, both typed, with no accesses to compare: a weaker link
    for (n1, t1), (n2, t2) in zip(ours["params"], theirs["params"]):
        rec1, rec2 = ours["roots"].get(n1), theirs["roots"].get(n2)
        if rec1 and rec2 and (n1, rec1) not in used1 and rec2 not in used2:
            out.append((n1, rec1, rec2, 0, 0))
    return out


def fit(types, key, groups, base=0):
    """Each (offset, size, idx) group of our accesses looked up in their struct `key`, ours being theirs + base:
    [(group, path, type, verdict, shift)] where shift is how far their member is when the verdict is not agree."""
    out = []
    for off, size, idx in sorted(groups):
        path, t, verdict = types.member_at(key, off - base, size, idx)
        shift = 0
        if verdict != "agree":
            for d in SHIFTS:
                for s in (d, -d):
                    if types.member_at(key, off - base - s, size, idx)[2] == "agree":
                        shift = s
                        break
                if shift:
                    break
        out.append(((off, size, idx), path, t, verdict, shift))
    return out


def leaves(types, key, depth=0):
    """{(offset, size)} of the named members of record `key` that are not records or arrays (the members of the first
    8 elements of an array of records are). Arrays of numbers and unk/pad members are left out: they would fit
    any access and say nothing."""
    out = set()
    lay = types.layouts.get(key)
    if lay is None or depth > 6:
        return out
    for f_off, f_size, f_type, name, f_depth, _ in lay["fields"]:
        if f_depth != 1 or not name or UNNAMED.match(name) or name.lower().startswith("pad"):
            continue
        base, stars, dims = types.resolve(f_type)
        if dims and not stars and base not in types.layouts:
            continue
        elem = f_size // max(1, eval_product(dims)) if dims and not stars else f_size
        count = min(8, f_size // max(1, elem)) if dims and not stars else 1
        for i in range(count):
            at = f_off + i * elem
            if base in types.layouts and not stars:
                out |= {(at + o, z) for o, z in leaves(types, base, depth + 1)}
            elif elem:
                out.add((at, elem))
    return out


LAYOUT_ONLY_MIN = 8          # distinct offsets a layout-only match must explain
LAYOUT_ONLY_MARGIN = 1.5     # how much better than the next struct it must be


def layout_search(donors_found, groups_by_rec, skip):
    """{our record: (label, their record, base, agreeing offsets)} for our structs no function links: the Monster
    Hunter struct whose named members explain our distinct (offset, size) accesses best, allowing our struct to be
    theirs moved by `base` bytes (a header of ours before it). A hit counts more the fewer structs have a member
    there (a byte at 0x13 says more than a word at 0). Only clear winners are kept: structs made of many same-size
    members fit almost anything, so they never win by a margin."""
    index = collections.defaultdict(set)
    for label, (types, _) in donors_found.items():
        for key in types.layouts:
            if not key.startswith("("):
                for leaf in leaves(types, key):
                    index[leaf].add((label, key))
    total = len({c for recs in index.values() for c in recs}) or 1
    weight = {leaf: math.log(total / len(recs)) for leaf, recs in index.items() if len(recs) <= 300}
    out = {}
    for rec, groups in groups_by_rec.items():
        sized = {(o, z) for o, z, _ in groups if z}
        if rec in skip or len(sized) < LAYOUT_ONLY_MIN:
            continue
        best = {}
        for base in range(-16, 17):
            score, hits = collections.Counter(), collections.Counter()
            for o, z in sized:
                leaf = (o - base, z)
                if leaf in weight:
                    for cand in index[leaf]:
                        score[cand] += weight[leaf]
                        hits[cand] += 1
            for cand, n in score.items():
                n -= abs(base) * 0.01                     # the same fit with no move wins
                if hits[cand] >= LAYOUT_ONLY_MIN and n > best.get(cand, (0,))[0]:
                    best[cand] = (n, base, hits[cand])
        ranked = sorted(best.items(), key=lambda kv: kv[1][0], reverse=True)
        if ranked and (len(ranked) == 1 or ranked[0][1][0] >= LAYOUT_ONLY_MARGIN * ranked[1][1][0]):
            (label, key), (_, base, n) = ranked[0]
            out[rec] = (label, key, base, n)
    return out


def link_function(links, path, game, fname, ours, sources, donors_found, ours_key):
    """Add to links what one of our functions shares with the donor function it is paired with (the best one)."""
    best = None
    for label, theirs_name, why in sorted(sources):
        theirs = donors_found.get(label, (None, {}))[1].get(theirs_name)
        if theirs is None:
            continue
        got = link_pair(ours, theirs)
        weight = sum(g[3] for g in got)
        if best is None or weight > best[0]:
            best = (weight, label, theirs_name, got, why)
    if best:
        for r1, rec1, rec2, agree, total in best[3]:
            key = ours_key(rec1, game) if rec1 else ("raw", path, fname, r1)
            links[key, best[1], rec2].append((path, fname, best[2], r1, agree, total, best[4]))


def analyse(units, donors_found, pairs):
    """The proposals: [{ours, donor, theirs, links, rows, ...}] best first."""
    per_game = collections.defaultdict(dict)
    for path, game, summary in units:
        for key, lay in summary["layouts"].items():
            per_game[game].setdefault(key, lay)
    # a struct whose layout differs between the games is two structs here: "Name" (File 1's) and "Name (File 2)"
    split = {k for k, lay in per_game["f2"].items() if k in per_game["f1"] and
             [f[:4] for f in lay["fields"]] != [f[:4] for f in per_game["f1"][k]["fields"]]}

    def ours_key(rec, game):
        return f"{rec} (File 2)" if rec in split and game == "f2" else rec

    our_layouts = {ours_key(k, g): lay for g in ("f2", "f1") for k, lay in per_game[g].items()}
    by_rec = collections.defaultdict(list)          # our accesses per struct, with where they are
    raw_roots = collections.defaultdict(list)
    for path, game, summary in units:
        for fname, fn in summary["funcs"].items():
            for a in fn["accesses"]:
                root, rec, off, size, role, name, raw, idx, pos = a
                if rec:
                    by_rec[ours_key(rec, game)].append((path, game, fname, *a))
                elif root:
                    raw_roots[path, fname, root].append((path, game, fname, *a))
    links = collections.defaultdict(list)          # (our rec or ("raw", path, func, root), label, their rec): [why]
    for path, game, summary in units:
        for fname, ours in summary["funcs"].items():
            link_function(links, path, game, fname, ours, pairs.get((path, fname), ()), donors_found, ours_key)
    proposals = []
    candidates = collections.defaultdict(set)
    for ours, label, theirs in links:
        candidates[ours].add((label, theirs))
    for rec in by_rec:
        for label, (types, _) in donors_found.items():
            if rec.split(" ")[0] in types.layouts:
                candidates[rec].add((label, rec.split(" ")[0]))
    import folders
    program = {path: folders.program_of(path) for path, _, _ in units}
    # the game program's structs are Biohazard's own: only the shared engine and online code may come from MH
    groups_by_rec = {rec: collections.Counter((a[5], a[6], a[10]) for a in acc) for rec, acc in by_rec.items()
                     if sum(program[a[0]] == "game" for a in acc) * 2 < len(acc)}
    by_layout = layout_search(donors_found, groups_by_rec, set(candidates))
    for rec, (label, key, base, n) in by_layout.items():
        candidates[rec].add((label, key))
    for ours, cands in candidates.items():
        accesses = by_rec[ours] if isinstance(ours, str) else raw_roots[ours[1:]]
        groups = collections.Counter((a[5], a[6], a[10]) for a in accesses)
        scored = []
        for label, theirs in cands:
            types = donors_found[label][0]
            base = by_layout[ours][2] if ours in by_layout and isinstance(ours, str) else 0
            rows = fit(types, theirs, groups, base)
            agree = sum(groups[r[0]] for r in rows if r[3] == "agree")
            disagree = sum(groups[r[0]] for r in rows if r[3] != "agree")
            why = links.get((ours, label, theirs), [])
            same_name = isinstance(ours, str) and ours.split(" ")[0] == theirs
            scored.append((len({w[:2] for w in why}), agree / max(1, agree + disagree), agree, label, theirs, rows,
                           why, same_name, disagree, base))
        scored.sort(key=lambda s: (s[0], s[1] * min(1, (s[2] + 1) / 4), s[2]), reverse=True)
        nfunc, ratio, agree, label, theirs, rows, why, same_name, disagree, base = scored[0]
        layout_only = not nfunc and not same_name
        distinct = sum(1 for r in rows if r[3] == "agree")
        if nfunc >= 2 and ratio >= 0.9 and distinct >= 4:
            confidence = "high"
        elif (nfunc >= 1 and ratio >= 0.8 and distinct >= 3) or (same_name and ratio >= 0.9 and distinct >= 3):
            confidence = "medium"
        else:
            confidence = "low"
        our_layout = our_layouts.get(ours) if isinstance(ours, str) else None
        types = donors_found[label][0]
        names = {r[0][0]: name_check(types, theirs, our_layout, r[0][0] - base, r[1], r[0][0]) for r in rows}
        proposals.append({"names": names, "ours": ours, "label": label, "theirs": theirs, "functions": nfunc,
                          "same_name": same_name, "layout_only": layout_only, "base": base,
                          "moved": moved_names(types, theirs, our_layout, base),
                          "ratio": ratio, "agree": agree, "disagree": disagree, "rows": rows, "why": why,
                          "confidence": confidence, "accesses": accesses, "groups": groups, "our_layout": our_layout,
                          "others": [(s[3], s[4], s[0], s[1]) for s in scored[1:4]]})
    order = {"high": 0, "medium": 1, "low": 2}
    proposals.sort(key=lambda p: (order[p["confidence"]], -p["functions"], -p["agree"]))
    return proposals


def name_check(types, theirs, our_layout, off, their_path, our_off=None):
    """(our name at our_off, verdict): "same" when theirs (at off) has the same name, "moved X" when their member of
    that name is at offset X instead (the layouts differ), "other" when the names differ, "" when ours has no real
    name. our_off defaults to off (the two structs start at the same place)."""
    ours = our_member_at(our_layout, off if our_off is None else our_off)
    leaf = ours.rsplit(".", 1)[-1]
    if not leaf or UNNAMED.match(leaf):
        return ours, ""
    if their_path and their_path.rsplit(".", 1)[-1].lower() == leaf.lower():
        return ours, "same"
    for f in types.layouts.get(theirs, {}).get("fields", ()):
        if f[3].lower() == leaf.lower() and f[0] != off:
            return ours, f"moved {hex(f[0])}"
    return ours, "other"


def moved_names(types, theirs, our_layout, base=0):
    """[(name, our offset, their offset)] for members of ours whose name theirs has, once, somewhere else (offsets
    compared with ours = theirs + base): where Outbreak's layout differs, or a name of ours is wrong."""
    if not our_layout:
        return []
    their = collections.defaultdict(set)
    for f in types.layouts.get(theirs, {}).get("fields", ()):
        if f[3]:
            their[f[3].lower()].add(f[0])
    out = []
    for f in our_layout["fields"]:
        name = f[3]
        if len(name) < 3 or UNNAMED.match(name) or len(their.get(name.lower(), ())) != 1:
            continue
        at = next(iter(their[name.lower()]))
        if at + base != f[0]:
            out.append((name, f[0], at))
    return out


def our_member_at(layout, off):
    """The name our struct gives offset `off` (a leaf member starting there), or ""."""
    if not layout:
        return ""
    names = [f[5] for f in layout["fields"] if f[0] == off and f[5]]
    return names[-1] if names else ""


def fixes(p):
    """(unnamed members, raw offsets): the places in our source (file and position, each counted once however many
    games build it) whose access an agreeing member of theirs would name."""
    agree = {r[0] for r in p["rows"] if r[3] == "agree"}
    fields, offsets = set(), set()
    for a in p["accesses"]:
        if (a[5], a[6], a[10]) not in agree:
            continue
        if a[9]:
            offsets.add((a[0], a[11]))
        elif a[8] and UNNAMED.match(a[8]):
            fields.add((a[0], a[11]))
    return len(fields), len(offsets)


def unfixed_totals(units):
    """(unnamed-member places, raw-offset places) in all our matched code, as fixes() counts them."""
    fields, offsets = set(), set()
    for path, game, summary in units:
        for fn in summary["funcs"].values():
            for root, rec, off, size, role, name, raw, idx, pos in fn["accesses"]:
                if raw and (rec or root):
                    offsets.add((path, pos))
                elif name and UNNAMED.match(name):
                    fields.add((path, pos))
    return len(fields), len(offsets)


def shift_runs(p):
    """[(shift, first offset, last offset, count)] of neighbouring disagreeing offsets that the same shift explains."""
    runs = []
    for (off, size, idx), path, t, verdict, shift in p["rows"]:
        if verdict == "agree" or not shift:
            continue
        if runs and runs[-1][0] == shift:
            runs[-1][2], runs[-1][3] = off, runs[-1][3] + 1
        else:
            runs.append([shift, off, off, 1])
    return runs


def ours_name(p):
    o = p["ours"]
    return o if isinstance(o, str) else f"untyped `{o[3]}` in {o[2]} ({o[1]})"


# ---- output ----

def write_tsv(proposals, out):
    lines = ["ours\tdonor\ttheirs\tconfidence\tfunctions\tsame_name\tagree\tdisagree\toffset\tsize\tour_member\t"
             "their_member\ttheir_type\tverdict\tshift\tnames\tuses"]
    for p in proposals:
        for (off, size, idx), path, t, verdict, shift in p["rows"]:
            lines.append("\t".join(str(x) for x in (
                ours_name(p), p["label"], p["theirs"], p["confidence"], p["functions"], int(p["same_name"]),
                p["agree"], p["disagree"], hex(off), f"{size}{'[]' if idx else ''}",
                p["names"][off][0], path or "", t or "", verdict, shift, p["names"][off][1],
                p["groups"][off, size, idx])))
    out.write_text("\n".join(lines) + "\n")


def write_md(proposals, out, header):
    total_f = total_o = 0
    for p in proposals:
        p["fix"] = fixes(p)
    by = collections.Counter(p["confidence"] for p in proposals)
    for p in proposals:
        if p["confidence"] != "low":
            total_f += p["fix"][0]
            total_o += p["fix"][1]
    md = [header, "",
          f"Proposals: {len(proposals)} (high {by['high']}, medium {by['medium']}, low {by['low']}). "
          f"High and medium together would name {total_f} places that use an unnamed member and {total_o} places "
          f"that use a raw offset (places in our source; a place built for both games counts once).", "",
          "How to read it: a struct of ours is linked to a Monster Hunter struct by functions ported from Monster Hunter "
          "(their variables touch the same offsets) or by the same name; layout-only matches are always low. "
          "\"agree\": their struct has a member of that size at that offset. High: 2 or more linked functions, 90% "
          "agree, 4 or more offsets. Medium: 1 function (or the same name) and 80% (90%). \"Layout differs\" lists "
          "offsets that agree only when moved, and members whose name theirs has at another offset: there Outbreak's "
          "layout is not theirs, so never copy their layout over ours. \"(File 2)\": the struct differs between the "
          "games. A proposal says where to look; name a member only after reading the code.", "",
          "| ours | Monster Hunter | confidence | ported functions | accesses agree / disagree | unnamed fixed | "
          "raw fixed | layout differs |", "|---|---|---|---|---|---|---|---|"]
    for p in proposals:
        runs = shift_runs(p)
        moved = "; ".join(([f"whole struct: ours = theirs + {p['base']:#x}"] if p["base"] else []) +
                          [f"{hex(a)}-{hex(b)} by {s:+d}" for s, a, b, n in runs] +
                          [f"{n} {hex(o)} (theirs {hex(t)})" for n, o, t in p["moved"]]) or "-"
        md.append(f"| {ours_name(p)} | {p['label']} {p['theirs']} | {p['confidence']} | {p['functions']}"
                  f"{' (same name)' if p['same_name'] else ''}{' (layout only)' if p['layout_only'] else ''} | {p['agree']} / {p['disagree']} | {p['fix'][0]} | "
                  f"{p['fix'][1]} | {moved} |")
    md += ["", "## Member mappings (high and medium)", ""]
    for p in proposals:
        if p["confidence"] == "low":
            continue
        md += [f"### {ours_name(p)} -> {p['label']} {p['theirs']} ({p['confidence']})", ""]
        if p["why"]:
            seen = sorted({(w[0], w[1], w[2], w[6]) for w in p["why"]})[:6]
            md.append("Paired functions: " + "; ".join(f"{f} ({path}) with {t} ({why})" for path, f, t, why in seen) +
                      (" ..." if len({(w[0], w[1]) for w in p["why"]}) > 6 else ""))
        if p["others"]:
            md.append("Other candidates: " + ", ".join(f"{l} {t}" for l, t, _, _ in p["others"]))
        md += ["", "| offset | size | ours | theirs | their type | verdict | names | uses |",
               "|---|---|---|---|---|---|---|---|"]
        for (off, size, idx), path, t, verdict, shift in p["rows"]:
            v = verdict + (f" (theirs at {shift:+d})" if shift else "")
            md.append(f"| {hex(off)} | {size}{'[]' if idx else ''} | {p['names'][off][0] or '-'} | "
                      f"{path or '-'} | {t or '-'} | {v} | {p['names'][off][1] or '-'} | "
                      f"{p['groups'][off, size, idx]} |")
        md.append("")
    out.write_text("\n".join(md) + "\n")


def header_text(units, pairs):
    errors = sum(1 for u in units if u[2]["errors"])
    longs = sorted({k for u in units for k in u[2].get("longs", ())})
    kinds = {k: sum(1 for v in pairs.values() if any(s[2] == k for s in v)) for k in ("src", "name")}
    fields, offsets = unfixed_totals(units)
    return ("# Struct proposals from Monster Hunter (tools/struct_import.py)\n\n"
            f"Read {len(units)} file builds of ours ({errors} with clang errors, read in part). {len(pairs)} of our "
            f"functions are paired with a donor function: {kinds['src']} by a `src:` line, {kinds['name']} by the same "
            "name. Donors: MH2 (mh2-decomp, CC0) and MH1 (mh1-xbox, MIT). "
            f"Our matched code has {fields} places that use an unnamed member and {offsets} that use a raw offset on a "
            f"known pointer. Left out: {len(longs)} structs of ours that hold a `long` (8 bytes on the EE, 4 for clang), "
            "and functions clang could not read.")


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--repos", type=Path, default=ROOT.parent, help="the folder that holds mh2-decomp and mh1-xbox")
    ap.add_argument("--clang", default=os.environ.get("CLANG", "clang"))
    ap.add_argument("--jobs", type=int, default=3)
    ap.add_argument("--cache", type=Path, default=ROOT / "build" / "struct_import")
    ap.add_argument("--md", type=Path)
    ap.add_argument("--tsv", type=Path)
    ap.add_argument("--struct", help="print the proposal for one of our structs")
    args = ap.parse_args()
    units = our_units(args.clang, args.jobs, args.cache)
    symbols = {label: donor_symbols(args.repos / DONORS[label][0], label) for label in DONORS}
    defs = {label: donor_definitions(args.repos / DONORS[label][0], label, args.cache) for label in DONORS}
    pairs = pair_sources(units, symbols, defs)
    wanted = collections.defaultdict(set)
    for sources in pairs.values():
        for label, name, _ in sources:
            wanted[label].add(name)
    found = donor_units(args.clang, args.jobs, args.cache, args.repos, wanted, defs)
    proposals = analyse(units, found, pairs)
    header = header_text(units, pairs)
    for p in proposals:
        p["fix"] = fixes(p)
    if args.struct:
        for p in proposals:
            if ours_name(p) == args.struct:
                print(f"{ours_name(p)} -> {p['label']} {p['theirs']} {p['confidence']}: functions {p['functions']}, "
                      f"agree {p['agree']}, disagree {p['disagree']}, fixes {p['fix']}")
                for row in p["rows"]:
                    print("  ", hex(row[0][0]), row[0][1], our_member_at(p["our_layout"], row[0][0]), row[1:])
                for name, ours, theirs in p["moved"]:
                    print(f"   layout differs: our {name} is at {hex(ours)}, theirs at {hex(theirs)}")
    if args.md:
        write_md(proposals, args.md, header)
    if args.tsv:
        write_tsv(proposals, args.tsv)
    by = collections.Counter(p["confidence"] for p in proposals)
    print(f"{len(proposals)} proposals: high {by['high']}, medium {by['medium']}, low {by['low']}")


if __name__ == "__main__":
    main()
