#!/usr/bin/env python3
"""Check tools/game_lines.py and tools/name_lines.py, and that the other tools leave their lines out of descriptions.

    python3 -I tools/test_labels.py

Each test writes the line into a small piece of C and reads it back. It needs no disc and no build.
"""
import re
import sys
import unittest
from unittest.mock import patch
from tempfile import TemporaryDirectory
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
sys.path.insert(0, str(TOOLS))
import csource  # noqa: E402
import game_lines  # noqa: E402
import name_lines  # noqa: E402
import signs  # noqa: E402
import skipped  # noqa: E402
import versions  # noqa: E402

BOTH, ONE, TWO = {"f1", "f2"}, {"f1"}, {"f2"}


def games_of(text, wanted):
    """Game_lines' marked() with `wanted` ({function name: set of games}) in place of what the build says."""
    parsed = csource.parse("src/x/test.c", text)
    defined = [game_lines.Defined(fn, set(wanted[fn.name]), set(wanted[fn.name])) for fn in parsed.functions]
    return game_lines.marked(text, defined)


def spelt(text):
    return name_lines.marked(text, csource.parse("src/x/test.c", text).functions)


class GameLines(unittest.TestCase):
    def test_a_function_with_no_comment_gets_one_above_its_notes(self):
        text = "void a(void) {\n    f();\n}\n\n// src: MH1 0x0\nvoid b(void) {\n    g();\n}\n"
        out = games_of(text, {"a": BOTH, "b": ONE})
        self.assertIn("/* Games: Both games.\n   Versions: Japanese. */\nvoid a(", out)
        self.assertIn("/* Games: File 1 only.\n   Versions: Japanese. */\n// src: MH1 0x0\nvoid b(", out)

    def test_the_line_ends_every_kind_of_comment(self):
        text = ("/* One line. */\nvoid a(void) {\n}\n\n/* Two\n   lines. */\nvoid b(void) {\n}\n\n"
                "/*\n * Starred.\n */\nvoid c(void) {\n}\n\n// Slashes.\nvoid d(void) {\n}\n")
        out = games_of(text, {"a": TWO, "b": TWO, "c": TWO, "d": TWO})
        self.assertIn("/* One line.\n   Games: File 2 only.\n   Versions: Japanese. */\nvoid a", out)
        self.assertIn("   lines.\n   Games: File 2 only.\n   Versions: Japanese. */\nvoid b", out)
        self.assertIn(" * Starred.\n * Games: File 2 only.\n * Versions: Japanese.\n */\nvoid c", out)
        self.assertIn("// Slashes.\n// Games: File 2 only.\n// Versions: Japanese.\nvoid d", out)
        self.assertEqual(games_of(out, {"a": TWO, "b": TWO, "c": TWO, "d": TWO}), out)

    def test_a_wrong_line_is_corrected_and_a_right_one_is_left(self):
        text = "/* Does it.\n   Both games. */\nvoid a(void) {\n}\n"
        out = games_of(text, {"a": ONE})
        self.assertEqual(out, "/* Does it.\n   Games: File 1 only.\n   Versions: Japanese. */\nvoid a(void) {\n}\n")
        self.assertEqual(games_of(out, {"a": ONE}), out)

    def test_the_older_line_alone_is_left_where_it_is_right(self):
        for text in ("/* Does it.\n   Both games. */\nvoid a(void) {\n}\n", "/* Both games. */\nvoid a(void) {\n}\n",
                     "/*\n * Does it.\n * Both games.\n */\nvoid a(void) {\n}\n",
                     "// Does it.\n// Both games.\nvoid a(void) {\n}\n"):
            self.assertEqual(games_of(text, {"a": BOTH}), text)

    def test_the_pair_is_left_with_the_words_a_person_wrote_after_versions(self):
        text = ("/* Does it.\n\n   Games: Both games.\n   Versions: Japanese. File 2 waits a frame longer\n"
                "   before it starts. */\nvoid a(void) {\n}\n")
        self.assertEqual(games_of(text, {"a": BOTH}), text)
        self.assertEqual(csource.parse("src/x/test.c", text).functions[0].description, "Does it.")

    def test_a_wrong_games_line_of_the_pair_is_corrected_and_the_versions_words_stay(self):
        text = "/* Does it.\n   Games: Both games.\n   Versions: Japanese. Slower in File 2. */\nvoid a(void) {\n}\n"
        out = games_of(text, {"a": TWO})
        self.assertEqual(out, "/* Does it.\n   Games: File 2 only.\n   Versions: Japanese. Slower in File 2. */\n"
                              "void a(void) {\n}\n")

    def test_an_only_comment_with_a_wrong_line_becomes_the_pair(self):
        out = games_of("/* Both games. */\nvoid a(void) {\n}\n", {"a": ONE})
        self.assertEqual(out, "/* Games: File 1 only.\n   Versions: Japanese. */\nvoid a(void) {\n}\n")

    def test_a_note_about_the_other_game_holds_the_line(self):
        text = "/* NOT USED BY FILE 2: its own is in x_f2.c. */\nvoid a(void) {\n}\n"
        out = games_of(text, {"a": ONE})
        self.assertEqual(out, "/* NOT USED BY FILE 2: its own is in x_f2.c.\n   File 1 only. */\nvoid a(void) {\n}\n")

    def test_skip_note_and_game_line_can_be_regenerated_together(self):
        note = "/* NOT USED BY FILE 2: its own is in x_f2.c. */\n"
        tagged = "/* NOT USED BY FILE 2: its own is in x_f2.c.\n   File 1 only. */\n"
        code = "void a(void) {\n}\n"
        description = "/* Does it.\n   File 1 only. */\n"
        match = "/* match: keep this loop. */\n"

        def mark(text):
            return skipped.marked("src/game/test.c", text, [("a", note)])

        for before, expected in ((note + tagged + code, tagged + code),
                                 (description + note + match + code, note + description + match + code)):
            self.assertEqual(mark(before), expected)
            self.assertEqual(games_of(expected, {"a": ONE}), expected)
            self.assertEqual(mark(expected), expected)

    def test_a_skip_note_ending_in_a_finer_line_is_not_written_twice(self):
        note = "/* NOT USED BY FILE 2: its own is in x_f2.c. */\n"
        tagged = "/* NOT USED BY FILE 2: its own is in x_f2.c.\n   File 1 JP/US only. */\nvoid a(void) {\n}\n"
        self.assertEqual(skipped.marked("src/online/lobby/test.c", tagged, [("a", note)]), tagged)

    def test_the_line_is_not_a_description(self):
        text = "void a(void) {\n}\n\n/* Does it. */\nvoid b(void) {\n}\n"
        out = games_of(text, {"a": BOTH, "b": BOTH})
        functions = csource.parse("src/x/test.c", out).functions
        self.assertEqual([fn.description for fn in functions], ["", "Does it."])

    def test_the_games_come_from_what_the_build_lists(self):
        listed = {("f1", "game"): {"a", "b"}, ("f2", "game"): {"a"}}
        skipped = {("f1", "game"): set(), ("f2", "game"): set()}
        text = "/* A. */\nvoid a(void) {\n}\n\n/* B. */\nvoid b(void) {\n}\n"
        found = {d.function.name: d.games for d in game_lines.definitions("src/game/test.c", text, listed, skipped)}
        self.assertEqual(found, {"a": BOTH, "b": ONE})


class Versions(unittest.TestCase):
    def test_each_set_of_releases_has_one_spelling(self):
        self.assertEqual(versions.sign(versions.ALL), "BOTH GAMES")
        self.assertEqual(versions.sign({"f1", "f1us101", "f1us200", "f1pal"}), "FILE 1 ONLY")
        self.assertEqual(versions.sign({"f1pal"}), "FILE 1 PAL ONLY")
        self.assertEqual(versions.sign({"f2pal", "f2us"}), "FILE 2 US/PAL ONLY")
        self.assertEqual(versions.line({"f1", "f1us101", "f1us200", "f2", "f2us", "f2pal"}),
                         "File 1 JP/US + File 2 only.")
        self.assertEqual(versions.sign({"f1", "f1us200"}), "FILE 1 JP/US v2.00 ONLY")

    def test_a_game_inside_a_header_name_counts_only_when_its_users_agree(self):
        """door_f1_decls.h is File 1's when only File 1's C files include it, also through another header."""
        def owner(name, files):
            with TemporaryDirectory() as tmp, patch.object(signs.folders, "ROOT", Path(tmp)):
                for path, text in files.items():
                    (Path(tmp) / path).parent.mkdir(parents=True, exist_ok=True)
                    (Path(tmp) / path).write_text(text)
                signs.included_by.cache_clear()
                try:
                    return signs.header_owner(Path(tmp) / "include" / name)
                finally:
                    signs.included_by.cache_clear()
        door = '#include "door_f1_decls.h"\n'
        self.assertEqual(owner("door_f1_decls.h", {"src/game/door_f1.c": door}), "f1")
        self.assertEqual(owner("door_f1_decls.h", {"src/game/door_f1.c": door, "src/game/door.c": door}), signs.folders.BOTH)
        self.assertEqual(owner("door_f1_decls.h", {"src/game/door_f2.c": door}), signs.folders.BOTH)
        self.assertEqual(owner("door_f1_decls.h", {"src/game/other.c": "int a;\n"}), signs.folders.BOTH)
        through = {"include/more.h": door, "src/game/door_f1.c": '#include "more.h"\n'}
        self.assertEqual(owner("door_f1_decls.h", through), "f1")
        self.assertEqual(owner("door_f1_decls.h", {**through, "src/game/door_f2.c": '#include "more.h"\n'}), signs.folders.BOTH)
        self.assertEqual(owner("door_f1.h", {"src/game/door.c": '#include "door_f1.h"\n'}), "f1")

    def test_every_spelling_is_one_the_grammar_reads(self):
        every = range(1, 1 << len(versions.RELEASES))
        sets = [{r.name for i, r in enumerate(versions.RELEASES) if 1 << i & n} for n in every]
        for releases in sets:
            self.assertRegex(versions.sign(releases), rf"^{versions.SIGN}$")
            self.assertRegex(versions.line(releases), rf"^{versions.LINE}$")
        self.assertEqual(len({versions.sign(r) for r in sets}), len(every))

    def test_the_old_values_still_read(self):
        for said in ("Both games.", "File 1 only.", "File 2 only."):
            self.assertRegex(said, rf"^{versions.LINE}$")

    def test_a_function_under_a_release_if_is_for_that_release(self):
        text = ("/* A. */\nvoid a(void) {\n}\n\n#ifdef VERSION_F1_PAL\n/* B. */\nvoid b(void) {\n}\n#endif\n\n"
                "#if defined(VERSION_F1_US) || defined(NETFRONT_REGIONAL)\n/* C. */\nvoid c(void) {\n}\n#endif\n")
        listed = {("f1", "game"): {"a", "b", "c"}, ("f2", "game"): {"a", "c"}}
        skips = {("f1", "game"): set(), ("f2", "game"): set()}
        found = {"src/game/test.c": game_lines.definitions("src/game/test.c", text, listed, skips)}
        out = game_lines.marked(text, game_lines.with_releases(found, {"src/game/test.c": text})["src/game/test.c"])
        self.assertIn("/* A.\n   Games: Both games.\n   Versions: Japanese. */", out)
        self.assertIn("/* B.\n   Games: File 1 only.\n   Versions: The PAL release only. */", out)
        self.assertIn("/* C.\n   Games: Both games.\n"
            "   Versions: File 1's USA releases only; File 2's USA and PAL releases only. */", out)

    def test_a_function_is_not_for_a_release_whose_disc_lacks_its_program(self):
        text = "/* A. */\nvoid a(void) {\n}\n"
        listed = {("f1", "netwk"): {"a"}, ("f2", "netwk"): {"a"}}
        skips = {("f1", "netwk"): set(), ("f2", "netwk"): set()}
        path = "src/online/lobby/test.c"
        found = {path: game_lines.definitions(path, text, listed, skips)}
        out = game_lines.marked(text, game_lines.with_releases(found, {path: text})[path])
        self.assertIn("Games: Both games.\n   Versions: Japanese; not in File 1's PAL release.", out)

    def online(self):
        """The releases of a function of the online programs: all but File 1's PAL release,
        whose disc has none."""
        return versions.ALL - {"f1pal"}

    def marked_for(self, text, releases, split=False):
        fn = csource.parse("src/x/test.c", text).functions[0]
        return game_lines.marked(text, [game_lines.Defined(fn, set(), set(), frozenset(releases))], split=split)

    def test_the_split_pair_and_the_finer_games_line_are_both_accepted(self):
        split = ("/* Does it.\n   Games: Both games.\n"
            "   Versions: Japanese; not in File 1's PAL release. */\nvoid a(void) {\n}\n")
        finer = "/* Does it.\n   Games: File 1 JP/US + File 2 only.\n   Versions: Japanese. */\nvoid a(void) {\n}\n"
        alone = "/* Does it.\n   File 1 JP/US + File 2 only. */\nvoid a(void) {\n}\n"
        for text in (split, finer, alone):
            self.assertEqual(self.marked_for(text, self.online()), text)

    def test_a_persons_words_that_name_the_release_are_accepted(self):
        text = ("/* Does it.\n   Games: Both games.\n"
            "   Versions: Japanese. File 1's European disc has no online play. */\n"
                "void a(void) {\n}\n")
        self.assertEqual(self.marked_for(text, self.online()), text)

    def test_the_split_pair_that_names_no_release_is_given_the_words(self):
        bare = "/* Does it.\n   Games: Both games.\n   Versions: Japanese. */\nvoid a(void) {\n}\n"
        self.assertEqual(self.marked_for(bare, self.online()), "/* Does it.\n   Games: Both games.\n"
                         "   Versions: Japanese; not in File 1's PAL release. */\nvoid a(void) {\n}\n")
        said = "/* Does it.\n   Games: Both games.\n   Versions: Japanese. Slower in File 2. */\nvoid a(void) {\n}\n"
        out = self.marked_for(said, self.online())
        self.assertEqual(out, "/* Does it.\n   Games: Both games.\n   Versions: Japanese. Slower in File 2.\n"
                              "   Not in File 1's PAL release. */\nvoid a(void) {\n}\n")
        self.assertEqual(self.marked_for(out, self.online()), out)

    def test_a_wrong_ending_becomes_the_split_pair(self):
        text = "/* Does it.\n   Both games. */\nvoid a(void) {\n}\n"
        self.assertEqual(self.marked_for(text, self.online()), "/* Does it.\n   Games: Both games.\n"
                         "   Versions: Japanese; not in File 1's PAL release. */\nvoid a(void) {\n}\n")
        text = "/* Does it.\n   Games: Both games.\n   Versions: Japanese. */\nvoid a(void) {\n}\n"
        self.assertEqual(self.marked_for(text, {"f1", "f1us101", "f1us200"}), "/* Does it.\n   Games: File 1 only.\n"
                         "   Versions: Japanese; not in the PAL release. */\nvoid a(void) {\n}\n")

    def test_split_rewrites_each_older_form_and_leaves_the_split_one(self):
        wanted = ("/* Does it.\n   Games: Both games.\n   Versions: Japanese; not in File 1's PAL release. */\n"
                  "void a(void) {\n}\n")
        for text in ("/* Does it.\n   Games: File 1 JP/US + File 2 only.\n"
            "   Versions: Japanese. */\nvoid a(void) {\n}\n",
                     "/* Does it.\n   File 1 JP/US + File 2 only. */\nvoid a(void) {\n}\n", wanted):
            self.assertEqual(self.marked_for(text, self.online(), split=True), wanted)
        coarse = "/* Does it.\n   Both games. */\nvoid a(void) {\n}\n"
        self.assertEqual(self.marked_for(coarse, versions.ALL, split=True),
                         "/* Does it.\n   Games: Both games.\n   Versions: Japanese. */\nvoid a(void) {\n}\n")

    def test_the_versions_words_must_name_the_revision_when_only_one_differs(self):
        some = {"f1", "f1us101", "f1pal"}
        named = ("/* Does it.\n   Games: File 1 only.\n"
            "   Versions: Japanese; not in the USA 2.00 release. */\nvoid a(void) {\n}\n")
        self.assertEqual(self.marked_for(named, some), named)
        loose = ("/* Does it.\n   Games: File 1 only.\n"
            "   Versions: Japanese; not in one USA release. */\nvoid a(void) {\n}\n")
        self.assertNotEqual(self.marked_for(loose, some), loose)
        self.assertEqual(game_lines.versions_now(some), "Versions: Japanese; not in the USA 2.00 release.")

    def test_the_names_of_versions_h_are_answered_for_each_release(self):
        code = ("#include \"versions.h\"\n#if REGION_PAL\nint a;\n#elif RELEASE >= RELEASE_F1_US_V2_00 && HAS_ONLINE\n"
                "int b;\n#else\nint c;\n#endif\n")
        seen = lambda release: "".join(c for c in "abc" if not csource.inside(
            versions.kept(code, next(r for r in versions.RELEASES if r.name == release)), code.index(f"int {c};")))
        self.assertEqual([seen(r) for r in ("f1", "f1us101", "f1us200", "f1pal", "f2", "f2pal")],
                         ["c", "c", "b", "a", "b", "a"])

    def test_a_name_of_versions_h_is_asked_by_value_in_a_file_that_includes_it(self):
        found = versions.asked("src/game/a.c", "#ifdef REGION_PAL\n#endif\n#if REGION_US\n#endif\n")
        self.assertTrue(any("a.c:1: REGION_PAL is always defined" in p for p in found))
        self.assertTrue(any("a.c:3: asks about REGION_US without" in p for p in found))

    def test_elif_and_else_follow_the_branch_that_held(self):
        code = "#ifdef VERSION_F2\nA\n#elif defined(VERSION_F1_PAL)\nB\n#else\nC\n#endif\n"
        seen = lambda release: "".join(c for c in "ABC" if not csource.inside(
            versions.kept(code, next(r for r in versions.RELEASES if r.name == release)), code.index(c)))
        self.assertEqual([seen(r) for r in ("f1", "f1pal", "f2pal")], ["C", "B", "A"])

    def test_a_table_under_an_if_gets_its_own_line_and_the_others_none(self):
        text = ("/* BOTH GAMES | game > test.c */\nstatic int all[2] = {1, 2};\n\n#ifdef VERSION_F2\n"
                "static int two[2] = {1, 2};\n#endif\n\n#ifdef VERSION_F1_PAL\n/* The PAL steps. */\n"
                "static int pal[2] = {1, 2};\n#endif\n")
        out = game_lines.marked(text, game_lines.tables("src/game/test.c", text))
        self.assertIn("#ifdef VERSION_F2\n/* Games: File 2 only.\n   Versions: Japanese. */\nstatic int two", out)
        self.assertIn("/* The PAL steps.\n   Games: File 1 only.\n"
            "   Versions: The PAL release only. */\nstatic int pal", out)
        self.assertIn("*/\nstatic int all", out)
        self.assertEqual(game_lines.marked(out, game_lines.tables("src/game/test.c", out)), out)


class NameLines(unittest.TestCase):
    def test_the_owners_example(self):
        self.assertEqual(name_lines.old_line("sk_pltchange"), "sk_pltchange: soft keyboard, change palette.")
        self.assertEqual(name_lines.line("sk_pltchange"),
                         "sk_pltchange: sk_ stands for soft keyboard, pltchange for change palette.")

    def test_a_name_that_reads_as_plain_words_gets_no_line(self):
        for name in ("Moth_LeaveWall", "load_room_collision_files", "func_005C0080", "D_0071A030"):
            self.assertIsNone(name_lines.line(name), name)

    def test_a_part_nobody_explains_is_left_out_and_not_guessed(self):
        self.assertIsNone(name_lines.line("Scr_Frobnicate"))
        self.assertEqual(name_lines.spell("Scr_Frobnicate"), (None, "Frobnicate"))

    def test_a_line_is_never_longer_than_the_limit(self):
        self.assertTrue(all(len(f"{line}") <= name_lines.LONGEST for line in map(name_lines.line, ["sk_pltchange"])))

    def test_the_line_starts_the_comment_and_is_not_added_twice(self):
        text = "/* Moves it.\n   Both games. */\nvoid sk_pltchange(void) {\n}\n"
        out = spelt(text)
        self.assertEqual(out, "/* sk_pltchange: sk_ stands for soft keyboard, pltchange for change palette.\n"
                              "   Moves it.\n   Both games. */\n"
                              "void sk_pltchange(void) {\n}\n")
        self.assertEqual(spelt(out), out)

    def test_a_comment_that_starts_with_the_name_is_still_a_description(self):
        text = "/* sk_pltchange: moves it. */\nvoid sk_pltchange(void) {\n}\n"
        out = spelt(text)
        self.assertEqual(csource.parse("src/x/test.c", out).functions[0].description, "sk_pltchange: moves it.")

    def test_a_plain_first_sentence_with_the_words_is_enough(self):
        for text in ("/* Changes the soft keyboard's palette.\n   Both games. */\nvoid sk_pltchange(void) {\n}\n",
                     "/* sk_pltchange: changes the keyboard's palette. Then waits. */\nvoid sk_pltchange(void) {\n}\n",
                     "/*\n * Sets the keyboard's next palette.\n */\nvoid sk_pltchange(void) {\n}\n",
                     "// Changes the palette of the keyboard.\nvoid sk_pltchange(void) {\n}\n"):
            self.assertEqual(spelt(text), text)

    def test_the_words_must_be_in_the_first_sentence(self):
        text = "/* Moves it. Then the soft keyboard's palette changes. */\nvoid sk_pltchange(void) {\n}\n"
        self.assertTrue(spelt(text).startswith("/* sk_pltchange: sk_ stands for soft keyboard, pltchange for"))

    def test_the_older_spelt_out_line_is_still_accepted_and_left_out_of_descriptions(self):
        for said in (name_lines.old_line("sk_pltchange"), name_lines.line("sk_pltchange")):
            text = f"/* {said}\n   Moves it. */\nvoid sk_pltchange(void) {{\n}}\n"
            self.assertEqual(spelt(text), text)
            self.assertEqual(csource.parse("src/x/test.c", text).functions[0].description, "Moves it.")

    def test_a_plain_name_sentence_is_a_description(self):
        text = "/* sk_pltchange: changes the soft keyboard's palette. */\nvoid sk_pltchange(void) {\n}\n"
        self.assertEqual(csource.parse("src/x/test.c", text).functions[0].description,
                         "sk_pltchange: changes the soft keyboard's palette.")

    def test_a_part_another_part_already_gives_is_not_asked_for_twice(self):
        self.assertEqual(name_lines.glossed("cnLBS_ReqLogin"), [("cnLBS_", "lobby server request")])

    def test_a_star_comment_and_a_function_without_a_comment(self):
        out = spelt("/*\n * Moves it.\n */\nvoid sk_pltchange(void) {\n}\n\nvoid sk_key_repeat(void) {\n}\n")
        self.assertIn("/*\n * sk_pltchange: sk_ stands for soft keyboard, pltchange for change palette.\n"
                      " * Moves it.\n */", out)
        self.assertIn("/* sk_key_repeat: sk_ stands for soft keyboard. */\nvoid sk_key_repeat", out)

    def test_the_two_tools_give_the_same_text_in_either_order(self):
        text = "void sk_pltchange(void) {\n}\n\n/* Moves it. */\nvoid sk_key_repeat(void) {\n}\n"
        wanted = {"sk_pltchange": BOTH, "sk_key_repeat": TWO}
        one = spelt(games_of(text, wanted))
        two = games_of(spelt(text), wanted)
        self.assertEqual(one, two)
        self.assertEqual(csource.parse("src/x/test.c", one).functions[1].description, "Moves it.")

    def test_every_word_it_knows_is_in_the_glossary(self):
        glossary = (TOOLS.parent / "docs" / "GLOSSARY.md").read_text().lower()
        missing = [word for table in (name_lines.TAGS, name_lines.SHORT) for word in table
                   if word.lower() not in glossary]
        self.assertEqual(missing, [], "add these to docs/GLOSSARY.md before the tool uses them")

    def test_no_line_has_a_full_stop_inside(self):
        self.assertIsNone(re.search(r"\.", name_lines.line("sk_pltchange")[:-1]))


if __name__ == "__main__":
    unittest.main()
