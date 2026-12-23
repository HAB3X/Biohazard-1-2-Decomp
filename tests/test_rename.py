"""tools/rename.py renames each name in its own game and program only (docs/CHECKS.md, "Renaming")."""
import subprocess
import sys
import unittest
from pathlib import Path
from tempfile import TemporaryDirectory

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import rename  # noqa: E402

F1, F2 = "config/SLPM_654.28", "config/SLPM_656.92"


def spec(vram, size):
    return (f"options:\n  symbol_addrs_path: []\nsegments:\n  - {{name: header, type: databin, start: 0}}\n"
            f"  - {{name: load0, type: code, start: 0x40, vram: {vram:#x}, subsegments: []}}\n  - [{size + 0x40:#x}]\n")


BASE = {
    f"{F1}/main.yaml": spec(0x100000, 0x50000), f"{F1}/game.yaml": spec(0x540040, 0x100000),
    f"{F1}/demo.yaml": spec(0x540040, 0x40000), f"{F2}/main.yaml": spec(0x100000, 0x50000),
    f"{F2}/game.yaml": spec(0x540040, 0x100000),
    f"{F1}/symbol_addrs.txt": "Boot_Run = 0x00100100; // type:func\n",
    f"{F1}/game.symbol_addrs.txt": "Game_Start = 0x00540100; // type:func\n",
    f"{F1}/demo.symbol_addrs.txt": "Demo_Start = 0x00540100; // type:func\n",
    f"{F2}/symbol_addrs.txt": "Boot_Run = 0x00100200; // type:func\n",
    f"{F2}/game.symbol_addrs.txt": "Game_Start = 0x00540200; // type:func\n",
    # File 1's names for File 2's twins: func_00570000 is File 1's name, File 2's copy sits at 0x00571000
    f"{F2}/game.shared.symbol_addrs.txt": "func_00570000 = 0x00571000; // type:func\n",
}


class Renaming(unittest.TestCase):
    def tree(self, files):
        d = TemporaryDirectory()
        self.addCleanup(d.cleanup)
        root = Path(d.name)
        for rel, text in {**BASE, **files}.items():
            (root / rel).parent.mkdir(parents=True, exist_ok=True)
            (root / rel).write_text(text)
        subprocess.run(["git", "init", "-q"], cwd=root, check=True)
        subprocess.run(["git", "add", "-A"], cwd=root, check=True)
        return root

    def run_rows(self, root, rows, *flags):
        table = root.parent / f"{root.name}-rows.tsv"            # outside the tree: rename.py reads every file in it
        self.addCleanup(table.unlink, missing_ok=True)
        table.write_text("".join("\t".join(r) + "\n" for r in rows))
        r = subprocess.run([sys.executable, "-I", str(Path(rename.__file__)), str(table), "--root", str(root), *flags],
                           capture_output=True, text=True)
        return r.returncode, r.stdout + r.stderr

    def read(self, root, rel):
        return (root / rel).read_text()

    def test_file2_address_names_in_version_f2_blocks_of_shared_files(self):
        shared = ("void func_00550000(void);\n#ifdef VERSION_F2\nvoid func_00560000(void);\n#else\n"
                  "void func_00560000(void);\n#endif\n")
        root = self.tree({"src/game/crow/crow.c": shared})
        code, said = self.run_rows(root, [("func_00560000", "Crow_Land", "f2")])
        self.assertEqual(code, 0, said)
        self.assertEqual(self.read(root, "src/game/crow/crow.c"),
                         "void func_00550000(void);\n#ifdef VERSION_F2\nvoid Crow_Land(void);\n#else\n"
                         "void func_00560000(void);\n#endif\n")
        self.assertIn("Crow_Land = 0x00560000; // type:func guess", self.read(root, f"{F2}/game.symbol_addrs.txt"))
        self.assertNotIn("Crow_Land", self.read(root, f"{F1}/game.symbol_addrs.txt"))

    def test_file1_names_outside_the_blocks_and_in_file2_shared_lists(self):
        root = self.tree({"src/game/crow/crow.c": "void func_00570000(void);\n",
                          "src/game/crow/crow_f1.c": "void f(void) { func_00570000(); }\n"})
        code, said = self.run_rows(root, [("func_00570000", "Crow_Fly", "f1")])
        self.assertEqual(code, 0, said)
        self.assertEqual(self.read(root, "src/game/crow/crow.c"), "void Crow_Fly(void);\n")
        self.assertEqual(self.read(root, f"{F2}/game.shared.symbol_addrs.txt"), "Crow_Fly = 0x00571000; // type:func\n")

    def test_a_file2_row_never_renames_file2_shared_lists(self):
        root = self.tree({"src/game/crow/crow_f2.c": "void f(void) { func_00570000(); }\n"})
        code, said = self.run_rows(root, [("func_00570000", "Moth_Fly", "f2")])
        self.assertNotEqual(code, 0)
        self.assertIn("nothing of f2", said)                     # its only File 2 use is File 1's name for the twin
        shared = f"{F2}/game.shared.symbol_addrs.txt"
        self.assertEqual(self.read(root, shared), BASE[shared])

    def test_never_by_address_across_overlays(self):
        root = self.tree({"src/game/crow/crow_f1.c": "void func_00550000(void) {}\n",
                          "src/menus/title_screen/menu_f1.c": "void func_00550000(void) {}\n"})
        code, said = self.run_rows(root, [("func_00550000", "Crow_Step", "f1")])
        self.assertNotEqual(code, 0)
        self.assertIn("give the program", said)
        code, said = self.run_rows(root, [("func_00550000", "Crow_Step", "f1", "", "game")])
        self.assertEqual(code, 0, said)
        self.assertEqual(self.read(root, "src/game/crow/crow_f1.c"), "void Crow_Step(void) {}\n")
        self.assertEqual(self.read(root, "src/menus/title_screen/menu_f1.c"), "void func_00550000(void) {}\n")
        self.assertIn("Crow_Step = 0x00550000", self.read(root, f"{F1}/game.symbol_addrs.txt"))
        self.assertNotIn("Crow_Step", self.read(root, f"{F1}/demo.symbol_addrs.txt"))

    def test_another_overlays_data_by_name(self):
        # game's variable at 0x600000 (outside demo), read by demo too: both rename, and demo's list gets the address
        use = "extern int D_00600000;\nint f(void) { return D_00600000; }\n"
        root = self.tree({"src/game/crow/crow_f1.c": use, "src/menus/title_screen/menu_f1.c": use})
        code, said = self.run_rows(root, [("D_00600000", "gCrowCount", "f1", "BEHAVIOUR test")])
        self.assertEqual(code, 0, said)
        self.assertIn("gCrowCount", self.read(root, "src/menus/title_screen/menu_f1.c"))
        for program in ("game", "demo"):
            self.assertIn("// src: BEHAVIOUR test\ngCrowCount = 0x00600000;\n",
                          self.read(root, f"{F1}/{program}.symbol_addrs.txt"))

    def test_apostrophes_in_comments(self):
        root = self.tree({"src/game/crow/crow_f1.c": "/* the task's list, func_00550000's */\nchar c = 'x';\n"})
        code, said = self.run_rows(root, [("func_00550000", "Crow_Step", "f1")])
        self.assertEqual(code, 0, said)
        self.assertIn("list, Crow_Step's", self.read(root, "src/game/crow/crow_f1.c"))

    def test_short_forms(self):
        root = self.tree({"src/game/crow/crow_f1.c": "void f(void) { func_550000(); func_00550000(); }\n"})
        code, said = self.run_rows(root, [("func_00550000", "Crow_Step", "f1")])
        self.assertEqual(code, 0, said)
        self.assertEqual(self.read(root, "src/game/crow/crow_f1.c"), "void f(void) { Crow_Step(); Crow_Step(); }\n")

    def test_never_inside_string_literals_file_names_or_after_formerly(self):
        text = ('/* tick_f2.c: Tick_Run, formerly Tick_Run */\nconst char *s = "Tick_Run";\nchar c = \'x\';\n'
                "void Tick_Run(void);\n")
        root = self.tree({"src/game/crow/crow.c": text, "src/game/crow/tick_f2.c": "int x;\n"})
        code, said = self.run_rows(root, [("Tick_Run", "Tick_Step", ""), ("tick", "Tick", "")], "--apply-rest")
        self.assertEqual(code, 0, said)
        self.assertEqual(self.read(root, "src/game/crow/crow.c"),
                         '/* tick_f2.c: Tick_Step, formerly Tick_Run */\nconst char *s = "Tick_Run";\nchar c = \'x\';\n'
                         "void Tick_Step(void);\n")
        self.assertIn("tick is not found", said)                 # the word in the file name is no use of the name

    def test_overlay_address_never_goes_into_main_s_list(self):
        root = self.tree({"src/engine/boot/boot.c": "void f(void) { func_00570000(); }\n",
                          "src/game/crow/crow_f1.c": "void func_00570000(void) {}\n"})
        code, said = self.run_rows(root, [("func_00570000", "Crow_Fly", "f1")])
        self.assertNotEqual(code, 0)
        self.assertIn("by its address name", said)               # main calls the game function by address: it keeps it
        self.assertEqual(self.read(root, "src/engine/boot/boot.c"), "void f(void) { func_00570000(); }\n")
        self.assertEqual(self.read(root, f"{F1}/symbol_addrs.txt"), BASE[f"{F1}/symbol_addrs.txt"])

    def test_overlay_data_main_reads_gets_an_entry_in_main_s_overlay_list(self):
        # game's variable at 0x600000, read by main's C too: renamed everywhere; the address goes into the list main
        # alone reads (main-overlay-refs), never into main's own list, which every overlay reads
        use = "extern int D_00600000;\nint f(void) { return D_00600000; }\n"
        root = self.tree({"src/game/crow/crow_f1.c": use, "src/engine/boot/boot_f1.c": use})
        code, said = self.run_rows(root, [("D_00600000", "gCrowCount", "f1", "BEHAVIOUR test")])
        self.assertEqual(code, 0, said)
        self.assertIn("return gCrowCount;", self.read(root, "src/engine/boot/boot_f1.c"))
        for rel in (f"{F1}/game.symbol_addrs.txt", f"{F1}/main-overlay-refs.symbol_addrs.txt"):
            self.assertIn("// src: BEHAVIOUR test\ngCrowCount = 0x00600000;\n", self.read(root, rel))
        self.assertEqual(self.read(root, f"{F1}/symbol_addrs.txt"), BASE[f"{F1}/symbol_addrs.txt"])

    def test_file2_overlay_data_main_reads_keeps_its_address_name(self):
        # File 2's main-overlay-refs holds File 1's names: a File 2 name has no list main alone reads, so it is refused
        use = "extern int D_00600000;\nint f(void) { return D_00600000; }\n"
        root = self.tree({"src/game/crow/crow_f2.c": use, "src/engine/boot/boot_f2.c": use})
        code, said = self.run_rows(root, [("D_00600000", "gCrowCount", "f2")])
        self.assertNotEqual(code, 0)
        self.assertIn("no list of its own", said)
        self.assertEqual(self.read(root, "src/engine/boot/boot_f2.c"), use)

    def test_main_functions_are_renamed_in_every_program_of_their_game(self):
        root = self.tree({"src/engine/boot/boot_f1.c": "void func_00100400(void) {}\n",
                          "src/game/crow/crow_f1.c": "void f(void) { func_00100400(); }\n"})
        code, said = self.run_rows(root, [("func_00100400", "Boot_Wait", "f1")])
        self.assertEqual(code, 0, said)
        self.assertEqual(self.read(root, "src/game/crow/crow_f1.c"), "void f(void) { Boot_Wait(); }\n")
        self.assertIn("Boot_Wait = 0x00100400", self.read(root, f"{F1}/symbol_addrs.txt"))

    def test_a_header_line_that_could_mean_either_overlay_is_refused(self):
        root = self.tree({"src/game/crow/crow_f1.c": "void func_00550000(void) {}\n",
                          "src/menus/title_screen/menu_f1.c": "void func_00550000(void) {}\n",
                          "include/crow.h": "void func_00550000(void);\n"})
        code, said = self.run_rows(root, [("func_00550000", "Crow_Step", "f1", "", "game")])
        self.assertNotEqual(code, 0)
        self.assertIn("could mean either", said)

    def test_swap_twins_and_src_lines(self):
        root = self.tree({"src/game/crow/crow.c": "void Crow_A(void);\nvoid Crow_B(void);\nvoid Crow_AF2(void);\n",
                          f"{F1}/game.symbol_addrs.txt": "// src: guess\nCrow_A = 0x00540300; // type:func guess\n"})
        code, said = self.run_rows(root, [("Crow_A", "Crow_B", "", "BEHAVIOUR it swaps"), ("Crow_B", "Crow_A", "")])
        self.assertEqual(code, 0, said)
        self.assertEqual(self.read(root, "src/game/crow/crow.c"),
                         "void Crow_B(void);\nvoid Crow_A(void);\nvoid Crow_BF2(void);\n")
        self.assertEqual(self.read(root, f"{F1}/game.symbol_addrs.txt"),
                         "// src: BEHAVIOUR it swaps\nCrow_B = 0x00540300; // type:func\n")

    def test_a_used_new_name_refuses_everything(self):
        root = self.tree({"src/game/crow/crow.c": "void Crow_A(void);\nvoid Crow_B(void);\n"})
        code, said = self.run_rows(root, [("Crow_A", "Crow_B", "")])
        self.assertNotEqual(code, 0)
        self.assertIn("already used", said)
        self.assertEqual(self.read(root, "src/game/crow/crow.c"), "void Crow_A(void);\nvoid Crow_B(void);\n")

    def test_version_lines(self):
        games = rename.line_games("a\n#ifdef VERSION_F2\nb\n#elif defined(VERSION_F1_PAL)\nc\n#else\nd\n#endif\n"
                                  "#if !defined(VERSION_F2) && defined(X)\ne\n#endif\n")
        self.assertEqual(games[0], {"f1", "f2"})
        self.assertEqual(games[2], {"f2"})
        self.assertEqual(games[4], {"f1"})                       # PAL is File 1's, and maybe defined
        self.assertEqual(games[6], {"f1"})                       # not F2, and maybe not PAL
        self.assertEqual(games[9], {"f1"})


if __name__ == "__main__":
    unittest.main()
