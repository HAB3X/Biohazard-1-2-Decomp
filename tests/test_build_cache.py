"""The shared object cache's key covers everything that shapes an object (tools/build.py, "A compiled-object cache")."""
import os
import shutil
import sys
import unittest
from pathlib import Path
from tempfile import TemporaryDirectory
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import build  # noqa: E402

MWCC = "mwcps2-3.0b52-030722"


class Tree:
    """A throwaway project root for build.py: files written under it, build.ROOT pointed at it."""

    def __init__(self, files):
        self.dir = TemporaryDirectory()
        self.root = Path(self.dir.name).resolve()
        for rel, text in files.items():
            self.write(rel, text)
        self.patch = patch.object(build, "ROOT", self.root)

    def write(self, rel, text):
        path = self.root / rel
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(text)
        build._header_memo.pop(path, None)
        build._tree_digest.cache_clear()
        return path

    def __enter__(self):
        self.patch.start()
        return self

    def __exit__(self, *_):
        self.patch.stop()
        self.dir.cleanup()


def compilers(tree):
    """A Metrowerks compiler folder and wibo under the tree's tools/compilers."""
    tree.write(f"tools/compilers/{MWCC}/mwccps2.exe", "mwcc build 1")
    tree.write("tools/compilers/wibo", "wibo build 1")


class SourceKey(unittest.TestCase):
    def test_header_change_changes_the_key(self):
        with Tree({"src/a.c": '#include "a.h"\nint x;\n', "include/a.h": "int y;\n"}) as t:
            before = build.source_key(t.root / "src/a.c")
            t.write("include/a.h", "int z;\n")
            self.assertNotEqual(before, build.source_key(t.root / "src/a.c"))

    def test_assembly_an_include_asm_names_is_followed(self):
        with Tree({"src/a.c": 'INCLUDE_ASM("asm/f1/game", func_00100000);\n',
                   "asm/f1/game/func_00100000.s": '.include "macro.inc"\nnop\n', "include/macro.inc": "# one\n"}) as t:
            first = build.source_key(t.root / "src/a.c")
            self.assertIsNotNone(first)
            t.write("asm/f1/game/func_00100000.s", '.include "macro.inc"\naddiu $2, $2, 1\n')
            second = build.source_key(t.root / "src/a.c")
            self.assertNotEqual(first, second)
            t.write("include/macro.inc", "# two\n")
            self.assertNotEqual(second, build.source_key(t.root / "src/a.c"))

    def test_include_and_incbin_strings_in_asm_are_followed(self):
        with Tree({"src/a.c": '__asm__(".include \\"asm/x.s\\"\\n.incbin \\"bin/x.bin\\"");\n',
                   "asm/x.s": "nop\n", "bin/x.bin": "1"}) as t:
            first = build.source_key(t.root / "src/a.c")
            self.assertIsNotNone(first)
            t.write("bin/x.bin", "2")
            self.assertNotEqual(first, build.source_key(t.root / "src/a.c"))

    def test_an_assembly_reference_that_cannot_be_followed_is_not_cached(self):
        with Tree({"src/a.c": '#define P "asm/x.s"\n__asm__(".include " P);\n'}) as t:
            self.assertIsNone(build.source_key(t.root / "src/a.c"))

    def test_macro_definitions_and_comments_are_not_references(self):
        header = ('#define INCLUDE_ASM(FOLDER, NAME) \\\n    __asm__(".include \\"" FOLDER "/" #NAME ".s\\"\\n")\n'
                  '/* INCLUDE_ASM(const s32, "unit/path", func) keeps a function as asm; `.include x` */\n')
        with Tree({"src/a.c": '#include "include_asm.h"\nint x; // .incbin here\n',
                   "include/include_asm.h": header}) as t:
            self.assertIsNotNone(build.source_key(t.root / "src/a.c"))


class CompilerKey(unittest.TestCase):
    def test_a_changed_compiler_build_changes_the_key(self):
        with Tree({"src/a.c": "int x;\n"}) as t:
            compilers(t)
            before = build.compiler_key(MWCC, t.root / "src/a.c")
            t.write(f"tools/compilers/{MWCC}/mwccps2.exe", "mwcc build 2")
            self.assertNotEqual(before, build.compiler_key(MWCC, t.root / "src/a.c"))
            before = build.compiler_key(MWCC, t.root / "src/a.c")
            t.write("tools/compilers/wibo", "wibo build 2")
            self.assertNotEqual(before, build.compiler_key(MWCC, t.root / "src/a.c"))

    def test_native_and_wibo_objects_never_share_a_key(self):
        with Tree({"src/a.c": "int x;\n", "native/mwccps2": "native build"}) as t:
            compilers(t)
            src = t.root / "src/a.c"
            with patch.object(build, "NATIVE_B52", t.root / "native/mwccps2"), patch.dict(os.environ):
                os.environ.pop("MWCC_NATIVE", None)
                wibo = build.compiler_key(MWCC, src)
                os.environ["MWCC_NATIVE"] = "1"
                self.assertNotEqual(wibo, build.compiler_key(MWCC, src))
                # a file the native compiler gets wrong still goes to wibo, under wibo's key
                self.assertEqual(wibo, build.compiler_key(MWCC, t.root / build.NATIVE_WIBO_ONLY[0]))

    def test_ee_gcc_with_ee_as_2_10_keys_both_folders(self):
        with Tree({"tools/compilers/ee-gcc2.9-991111/bin/ee-gcc": "1",
                   "tools/compilers/ee-gcc2.96/ee/bin/as": "a"}) as t:
            before = build.compiler_key("ee-gcc2.9-991111+as210", t.root / "x.c")
            t.write("tools/compilers/ee-gcc2.96/ee/bin/as", "b")
            self.assertNotEqual(before, build.compiler_key("ee-gcc2.9-991111+as210", t.root / "x.c"))


class ToolsKey(unittest.TestCase):
    def test_a_changed_object_tool_changes_the_key(self):
        """The stale sound data objects (src/engine/sound/sebank_tables_f1.c, 2026-12-21) came from a cache that was not
        keyed on mwo_sections.py: objects made before a change to mwo_sections.rename were served after it."""
        with TemporaryDirectory() as d:
            for name in build._OBJECT_TOOLS:
                shutil.copyfile(Path(build.__file__).parent / name, Path(d, name))
            before = build.tools_key(d)
            build.tools_key.cache_clear()
            Path(d, "mwo_sections.py").write_text(Path(d, "mwo_sections.py").read_text() + "\n# changed\n")
            self.assertNotEqual(before, build.tools_key(d))
            build.tools_key.cache_clear()


class ObjectKey(unittest.TestCase):
    def test_the_key_takes_path_command_source_compiler_and_tools(self):
        with Tree({"src/a.c": "int x;\n"}) as t, patch.object(build, "OBJ_CACHE", t.root / "cache"):
            compilers(t)
            src, rel = t.root / "src/a.c", Path("src/a.c")
            key = build.object_key(rel, f"{MWCC} -O3", src, MWCC)
            self.assertNotEqual(key, build.object_key(Path("src/b.c"), f"{MWCC} -O3", src, MWCC))
            self.assertNotEqual(key, build.object_key(rel, f"{MWCC} -O2", src, MWCC))
            t.write(f"tools/compilers/{MWCC}/mwccps2.exe", "mwcc build 2")
            self.assertNotEqual(key, build.object_key(rel, f"{MWCC} -O3", src, MWCC))

    def test_ee_gcc_objects_are_keyed_by_the_worktree_they_are_compiled_in(self):
        # ee-gcc's stabs hold the folder it compiles in, so a train's worktree and the builder's differ (December 2026);
        # two worktrees share tools/compilers (a link), and Metrowerks objects stay shared between them
        gcc, rel = "ee-gcc2.9-991111", Path("src/a.c")
        keys = []
        with Tree({"src/a.c": "int x;\n", f"tools/compilers/{gcc}/bin/ee-gcc": "gcc"}) as one:
            compilers(one)
            with patch.object(build, "OBJ_CACHE", one.root / "cache"):
                keys.append((build.object_key(rel, gcc, one.root / rel, gcc),
                             build.object_key(rel, MWCC, one.root / rel, MWCC)))
            with Tree({"src/a.c": "int x;\n"}) as two, patch.object(build, "OBJ_CACHE", one.root / "cache"):
                (two.root / "tools").mkdir()
                (two.root / "tools/compilers").symlink_to(one.root / "tools/compilers")
                build._tree_digest.cache_clear()
                keys.append((build.object_key(rel, gcc, two.root / rel, gcc),
                             build.object_key(rel, MWCC, two.root / rel, MWCC)))
                messages = build.object_key(rel, gcc, two.root / rel, gcc, by_worktree=False)
            with patch.object(build, "OBJ_CACHE", one.root / "cache"):
                self.assertEqual(messages, build.object_key(rel, gcc, one.root / rel, gcc, by_worktree=False))
        self.assertNotEqual(keys[0][0], keys[1][0])
        self.assertEqual(keys[0][1], keys[1][1])

    def test_no_key_with_the_cache_off(self):
        with Tree({"src/a.c": "int x;\n"}) as t, patch.object(build, "OBJ_CACHE", None):
            self.assertIsNone(build.object_key(Path("src/a.c"), "cc", t.root / "src/a.c", MWCC))


class Audit(unittest.TestCase):
    def test_share(self):
        self.assertEqual(build.audit_share(""), 0)
        self.assertEqual(build.audit_share("1"), 1)
        self.assertEqual(build.audit_share("0.02"), 0.02)
        for bad in ("yes", "2", "-0.1"):
            with self.assertRaises(SystemExit):
                build.audit_share(bad)

    def test_a_share_picks_about_that_many_hits(self):
        with patch.object(build, "AUDIT_SHARE", 0.02):
            picked = sum(build.audit_this_hit() for _ in range(20000))
        self.assertTrue(250 < picked < 550, picked)          # 400 expected; outside: far less than 1 in 10^9
        with patch.object(build, "AUDIT_SHARE", 1.0):
            self.assertTrue(all(build.audit_this_hit() for _ in range(100)))
        with patch.object(build, "AUDIT_SHARE", 0.0):
            self.assertFalse(any(build.audit_this_hit() for _ in range(100)))

    def test_a_differing_hit_stops_the_build_and_keeps_the_cached_copy(self):
        with TemporaryDirectory() as d, patch.object(build, "OBJ_CACHE", Path(d)):
            key = "ab" * 20
            build.cache_file(key).parent.mkdir(parents=True)
            build.cache_file(key).write_bytes(b"old")
            with self.assertRaises(SystemExit) as stop:
                build.audit_failed(key, Path("x.o"), "f1.main")
            self.assertIn("differs from the cached object", str(stop.exception))
            self.assertFalse(build.cache_file(key).exists())
            self.assertEqual(Path(f"{build.cache_file(key)}.bad").read_bytes(), b"old")


if __name__ == "__main__":
    unittest.main()
