#!/usr/bin/env python3
"""Check that tools/land.py keeps its promises about the lock, the fast-forward and stale builds.

    python3 -I tools/test_land.py

Each test makes a throwaway git repository in a temporary folder and runs land.py's own functions there.
"""
import json
import shutil
import subprocess
import sys
import tempfile
import types
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import land  # noqa: E402

OTHER = "six-9 2026-12-22T01:00:00Z hab3x-six-9 pid 1"
MINE = "six-land 2026-12-22T02:00:00Z hab3x-land pid 2"


class LandTest(unittest.TestCase):
    def setUp(self):
        self.tmp = Path(tempfile.mkdtemp())
        self.addCleanup(shutil.rmtree, self.tmp)
        self.main = self.tmp / "main"
        self.main.mkdir()
        self.git(self.main, "init", "-q", "-b", land.TARGET)
        self.git(self.main, "config", "user.name", "test")
        self.git(self.main, "config", "user.email", "test@example.invalid")
        self.write(self.main, "include/thing.h", "typedef int Thing;\n")
        self.write(self.main, "include/door.h", "typedef int Door;\n")
        self.write(self.main, "src/crow.c", '#include "thing.h"\nint Crow_Land(Thing t) { return t; }\n')
        self.write(self.main, "src/door.c", '#include "door.h"\nint Door_Open(Door d) { return d; }\n')
        self.commit(self.main, "start")
        self.branch = self.tmp / "branch"
        self.git(self.main, "worktree", "add", "-q", "-b", "hab3x-six-9", str(self.branch), land.TARGET)

    def git(self, where, *args):
        return subprocess.run(["git", *args], cwd=where, capture_output=True, text=True, check=True).stdout.strip()

    def write(self, where, rel, text):
        path = where / rel
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(text)

    def commit(self, where, message):
        self.git(where, "add", "-A")
        self.git(where, "commit", "-q", "-m", message)
        return self.git(where, "rev-parse", "HEAD")

    # --- the lock

    def test_lock_held_by_someone_else_is_never_removed(self):
        lock = self.tmp / "merge.lock"
        lock.mkdir()
        Path(f"{lock}.owner").write_text(OTHER + "\n")
        with self.assertRaises(land.Refused) as said:
            with land.Lock(lock, MINE, wait_minutes=0):
                self.fail("took a lock someone else holds")
        self.assertIn(OTHER, str(said.exception))
        self.assertTrue(lock.is_dir())
        self.assertEqual(Path(f"{lock}.owner").read_text(), OTHER + "\n")

    def test_release_only_with_own_owner_line(self):
        lock = self.tmp / "merge.lock"
        with land.Lock(lock, MINE, wait_minutes=0):
            self.assertEqual(Path(f"{lock}.owner").read_text().strip(), MINE)
            Path(f"{lock}.owner").write_text(OTHER + "\n")      # someone else's line now: not ours to remove
        self.assertTrue(lock.is_dir())
        self.assertEqual(Path(f"{lock}.owner").read_text().strip(), OTHER)
        Path(f"{lock}.owner").write_text(MINE + "\n")
        self.assertTrue(land.release(lock, MINE))
        self.assertFalse(lock.exists())
        self.assertFalse(Path(f"{lock}.owner").exists())

    # --- the fast-forward

    def test_ff_only_refuses_a_diverged_main(self):
        self.write(self.branch, "src/crow.c", '#include "thing.h"\nint Crow_Land(Thing t) { return t + 1; }\n')
        mine = self.commit(self.branch, "crow lands later")
        self.write(self.main, "src/door.c", '#include "door.h"\nint Door_Open(Door d) { return d + 1; }\n')
        theirs = self.commit(self.main, "door opens later")
        with self.assertRaises(land.Refused) as said:
            land.fast_forward(self.main, mine)
        self.assertIn("would not fast-forward", str(said.exception))
        self.assertEqual(self.git(self.main, "rev-parse", land.TARGET), theirs)

    def test_fast_forward_moves_hab3x_when_it_can(self):
        self.write(self.branch, "src/crow.c", '#include "thing.h"\nint Crow_Land(Thing t) { return t + 1; }\n')
        mine = self.commit(self.branch, "crow lands later")
        land.fast_forward(self.main, mine)
        self.assertEqual(self.git(self.main, "rev-parse", land.TARGET), mine)
        self.assertIn("t + 1", (self.main / "src/crow.c").read_text())

    # --- a stale build

    def build_on_branch(self):
        self.write(self.branch, "src/crow.c", '#include "thing.h"\nint Crow_Land(Thing t) { return t + 1; }\n')
        built = self.commit(self.branch, "crow lands later")
        return built, self.git(self.branch, "merge-base", "HEAD", land.TARGET)

    def gain_and_rebase(self, rel, text):
        self.write(self.main, rel, text)
        onto = self.commit(self.main, f"hab3x changes {rel}")
        self.assertTrue(land.rebase(self.branch, onto))
        return onto

    def test_refuses_when_hab3x_changed_a_header_the_branch_includes(self):
        built, base = self.build_on_branch()
        onto = self.gain_and_rebase("include/thing.h", "typedef short Thing;\n")
        reasons = land.rebuild_reasons(self.branch, built, base, onto)
        self.assertTrue(any(r.startswith("include/thing.h:") for r in reasons), reasons)

    def test_refuses_when_hab3x_changed_the_branch_file(self):
        built, base = self.build_on_branch()
        self.write(self.main, "src/crow.c", '/* Crows. */\n#include "thing.h"\nint Crow_Land(Thing t) { return t; }\n')
        onto = self.commit(self.main, "hab3x describes crows")
        self.assertTrue(land.rebase(self.branch, onto))
        reasons = land.rebuild_reasons(self.branch, built, base, onto)
        self.assertTrue(any(r.startswith("src/crow.c:") for r in reasons), reasons)

    def test_refuses_a_change_made_after_the_build(self):
        built, base = self.build_on_branch()
        self.write(self.branch, "src/crow.c", '#include "thing.h"\nint Crow_Land(Thing t) { return t + 2; }\n')
        self.commit(self.branch, "crow lands even later")
        reasons = land.rebuild_reasons(self.branch, built, base, base)
        self.assertTrue(any("after the build" in r for r in reasons), reasons)

    def test_lets_through_what_the_branch_does_not_use(self):
        built, base = self.build_on_branch()
        onto = self.gain_and_rebase("include/door.h", "typedef short Door;\n")
        self.assertEqual(land.rebuild_reasons(self.branch, built, base, onto), [])

    # --- a symbol list both sides changed
    #     (one both sides add to conflicts in git; land.rebase keeps both sides' lines)

    LIST = "config/GAME/netwk.symbol_addrs.txt"
    LINES = "Thing_Get = 0x00000010; // type:func\nDoor_Open = 0x00000020; // type:func\n"
    CROW = ('#include "thing.h"\nint Thing_Get(void);\nint func_00000050(void);\n'
            "int Crow_Land(Thing t) { return t + Thing_Get() + func_00000050(); }\n")

    def build_with_a_symbol_line(self):
        self.write(self.main, self.LIST, self.LINES)
        self.git(self.branch, "rebase", "-q", self.commit(self.main, "a symbol list"))
        self.write(self.branch, "src/crow.c", self.CROW)
        self.write(self.branch, self.LIST, self.LINES + "Crow_Land = 0x00000030; // type:func\n")
        built = self.commit(self.branch, "crow lands, by name")
        return built, self.git(self.branch, "merge-base", "HEAD", land.TARGET)

    def test_a_disjoint_symbol_list_change_needs_no_rebuild(self):
        built, base = self.build_with_a_symbol_line()
        onto = self.gain_and_rebase(self.LIST, self.LINES + "Door_Shut = 0x00000040; // type:func\n")
        merged = (self.branch / self.LIST).read_text()
        self.assertIn("Crow_Land = 0x00000030", merged)
        self.assertIn("Door_Shut = 0x00000040", merged)
        self.assertEqual(land.rebuild_reasons(self.branch, built, base, onto), [])
        self.assertEqual(land.lists_changed_on_both(self.branch, built, base, onto), [self.LIST])

    def test_refuses_when_hab3x_changed_a_name_the_branch_uses(self):
        built, base = self.build_with_a_symbol_line()
        onto = self.gain_and_rebase(self.LIST, self.LINES.replace("Thing_Get = 0x00000010", "Thing_Get = 0x00000014"))
        reasons = land.rebuild_reasons(self.branch, built, base, onto)
        self.assertTrue(any("Thing_Get changed on hab3x, and the branch's code uses it" in r for r in reasons), reasons)

    def test_refuses_when_hab3x_named_an_address_the_branch_calls_by_address(self):
        built, base = self.build_with_a_symbol_line()
        onto = self.gain_and_rebase(self.LIST, self.LINES + "Door_Shut = 0x00000050; // type:func\n")
        reasons = land.rebuild_reasons(self.branch, built, base, onto)
        self.assertTrue(any("0x00000050" in r and "address name" in r for r in reasons), reasons)

    def test_refuses_when_both_sides_named_one_address(self):
        built, base = self.build_with_a_symbol_line()
        onto = self.gain_and_rebase(self.LIST, "Crow_Fly = 0x00000030; // type:func\n" + self.LINES)   # no git conflict
        reasons = land.rebuild_reasons(self.branch, built, base, onto)
        self.assertTrue(any("0x00000030 changed on both" in r for r in reasons), reasons)

    def test_refuses_a_symbol_line_added_after_the_build(self):
        built, base = self.build_with_a_symbol_line()
        onto = self.gain_and_rebase(self.LIST, self.LINES + "Door_Shut = 0x00000040; // type:func\n")
        self.write(self.branch, self.LIST, (self.branch / self.LIST).read_text() + "Crow_Fly = 0x00000060; // type:func\n")
        self.commit(self.branch, "one more name after the build")
        reasons = land.rebuild_reasons(self.branch, built, base, onto)
        self.assertTrue(any("plain union" in r for r in reasons), reasons)

    # --- the lists written again after the clean build

    def fake_from_disc(self, text):
        def tool(where, *args):
            self.assertEqual(args, ("functions.py", "--from-disc"))
            self.write(Path(where), "config/SLPM_654.28/functions.tsv", text)
            return 0, "written"
        return tool

    def test_lists_written_after_the_build_are_committed_and_the_build_stands(self):
        built, base = self.build_on_branch()
        self.patch("tool", self.fake_from_disc("program\taddress\nmain\t00100000\n"))
        self.patch("regenerate", lambda where: self.write(Path(where), "docs/UNFINISHED.md", "fewer left\n"))
        new = land.refresh_lists(self.branch, built)
        self.assertEqual(self.git(self.branch, "rev-parse", "HEAD"), new)
        self.assertEqual(set(self.git(self.branch, "show", "--name-only", "--format=", new).split()),
                         {"config/SLPM_654.28/functions.tsv", "docs/UNFINISHED.md"})
        self.assertEqual(self.git(self.branch, "status", "--porcelain"), "")
        self.assertEqual(land.rebuild_reasons(self.branch, built, base, base), [])

    def test_lists_already_current_make_no_commit(self):
        built, _ = self.build_on_branch()
        self.write(self.branch, "config/SLPM_654.28/functions.tsv", "same\n")
        built = self.commit(self.branch, "table")
        self.patch("tool", self.fake_from_disc("same\n"))
        self.patch("regenerate", lambda where: None)
        self.assertIsNone(land.refresh_lists(self.branch, built))
        self.assertEqual(self.git(self.branch, "rev-parse", "HEAD"), built)

    def test_lists_that_change_a_build_input_ask_for_another_build(self):
        built, _ = self.build_on_branch()
        self.patch("tool", self.fake_from_disc("table\n"))
        self.patch("regenerate", lambda where: self.write(Path(where), "src/crow.c", "/* Crows. */\n"))
        with self.assertRaises(land.Refused) as said:
            land.refresh_lists(self.branch, built)
        self.assertIn("src/crow.c", str(said.exception))
        self.assertIn("--build again", str(said.exception))

    def test_a_failing_from_disc_is_refused(self):
        built, _ = self.build_on_branch()
        self.patch("tool", lambda where, *args: (1, "build/SLPM_654.28/main: built from 0123abcd, not HEAD"))
        with self.assertRaises(land.Refused) as said:
            land.refresh_lists(self.branch, built)
        self.assertIn("not HEAD", str(said.exception))

    # --- a lead-ruled raise of one ratchet cell

    NUMBERS = ("# numbers\nfolder\tnames\tdisagree\nf\t0\t0\n"
               "include\t1\t172\n")

    def test_squash_keeps_a_lead_ruled_raise(self):
        self.write(self.main, "config/ratchet.tsv", self.NUMBERS)
        onto = self.commit(self.main, "numbers")
        self.git(self.branch, "rebase", "-q", onto)
        self.write(self.branch, "src/crow.c", '#include "thing.h"\nint Crow_Land(Thing t) { return t + 1; }\n')
        self.commit(self.branch, "crow lands later")
        seen = []
        self.patch("regenerate", lambda where: None)
        self.patch("finished_functions", lambda where, onto: [])
        self.patch("ratchet", lambda where, names: (seen.append(
            (Path(where) / "config/ratchet.tsv").read_text()), ([], [], "ratchet: fine"))[1])
        raise_ = land.Raise("include", "disagree", 2, "lead ruling: caller-side declaration")
        land.squash(self.branch, onto, [], "WIP: test", [raise_])
        self.assertIn("include\t1\t174\n", seen[0])
        self.assertIn("include\t1\t174\n", (self.branch / "config/ratchet.tsv").read_text())
        message = self.git(self.branch, "log", "-1", "--format=%B")
        self.assertIn("Ratchet raised: include disagree +2 (lead ruling: caller-side declaration)", message)

    def test_a_raise_needs_a_lead_ruling_reason(self):
        for reason in (None, "", "it is fine"):
            with self.assertRaises(land.Refused):
                land.raises([["include", "disagree", "2"]], [reason] if reason is not None else [])
        with self.assertRaises(land.Refused):
            land.raises([["include", "disagree", "-1"]], ["lead ruling: x"])
        self.assertEqual(land.raises([["include", "disagree", "2"]], ["lead ruling: x"]),
                         [land.Raise("include", "disagree", 2, "lead ruling: x")])

    def test_a_raise_names_a_real_problem(self):
        path = self.tmp / "ratchet.tsv"
        path.write_text(self.NUMBERS)
        with self.assertRaises(land.Refused):
            land.apply_raises(path, [land.Raise("include", "disagre", 2, "lead ruling: x")])
        land.apply_raises(path, [land.Raise("newfolder", "names", 3, "lead ruling: x")])
        self.assertIn("newfolder\t3\t0\n", path.read_text())

    def test_ratchet_drops_what_needs_no_allowance(self):
        said = {("--add", "Lib_Fn", "Old_Fn", "New_Fn"): (1, "ratchet: no C file of the games' own code defines Lib_Fn"),
                ("--add", "Old_Fn", "New_Fn"): (1, "ratchet: Old_Fn is not new: its games already had C for it in a.c"),
                ("--add", "New_Fn"): (0, "ratchet: 10 problems allowed before, 11 now")}
        self.patch("tool", lambda where, name, *args: said[args])
        self.assertEqual(land.ratchet(self.branch, ["Lib_Fn", "Old_Fn", "New_Fn"]),
                         (["New_Fn"], ["Lib_Fn", "Old_Fn"], "ratchet: 10 problems allowed before, 11 now"))

    def patch(self, name, value):
        old = getattr(land, name)
        setattr(land, name, value)
        self.addCleanup(setattr, land, name, old)

    # --- small parts

    def test_symbol_lists_keep_both_sides_unless_they_disagree(self):
        both = ("a = 0x10; // type:func\n<<<<<<< ours\nb = 0x20; // type:func\n=======\n"
                "c = 0x30; // type:func\n>>>>>>> x\n")
        self.assertEqual(land.merge_symbol_lists(both), "a = 0x10; // type:func\nb = 0x20; // type:func\n"
                                                        "c = 0x30; // type:func\n")
        clash = "<<<<<<< ours\nb = 0x20; // type:func\n=======\nb2 = 0x20; // type:func\n>>>>>>> x\n"
        self.assertIsNone(land.merge_symbol_lists(clash))

    def test_compare_wants_every_program_equal(self):
        base = "[f1.main] OK   " + "a" * 40 + "\n[f1.game] OK   " + "b" * 40 + "\n"
        self.assertEqual(land.compare(base, base), (2, []))
        self.assertEqual(land.compare(base.replace("b" * 40, "c" * 40), base), (2, ["f1.game: hash differs"]))


class TrainTest(unittest.TestCase):
    """--queue and --train: every queued branch onto hab3x in order, one build, the bad ones dropped back."""

    def setUp(self):
        self.tmp = Path(tempfile.mkdtemp())
        self.addCleanup(shutil.rmtree, self.tmp)
        self.main = self.tmp / "main"
        self.main.mkdir()
        LandTest.git(self, self.main, "init", "-q", "-b", land.TARGET)
        LandTest.git(self, self.main, "config", "user.name", "test")
        LandTest.git(self, self.main, "config", "user.email", "test@example.invalid")
        self.write(self.main, "src/crow.c", "int Crow_Land(void) { return 0; }\n")
        self.write(self.main, "config/ratchet.tsv", "folder\tnames\nsrc\t3\n")
        self.write(self.main, "docs/UNFINISHED.md", "**10 functions are unfinished: 4 in File 1 and 6 in File 2.**\n")
        self.write(self.main, ".gitignore", "build/\nasm/\n")
        self.commit(self.main, "start")
        api = self.tmp / "api-run"
        api.mkdir()
        self.run_ = types.SimpleNamespace(main=self.main, api=api, lock=api / "merge.lock", log=api / "merge-log.md",
                                          queue=api / "land-queue.jsonl", queue_lock=api / "land-queue.lock",
                                          dropped=api / "land-queue-dropped.md",
                                          last_build=api / "last-landing-build.json", agent="lead", where=None)
        self.builds = []
        self.patch("regenerate", lambda where: None)
        self.patch("finished_functions", lambda where, onto: [])
        self.patch("ratchet", lambda where, names: (list(names), [], "ratchet: fine"))
        self.patch("refresh_lists", lambda where, built: None)
        self.patch("clean_build", self.fake_build)
        self.patch("tool", self.fake_tool)

    write = LandTest.write
    commit = LandTest.commit
    patch = LandTest.patch

    def git(self, where, *args):
        return LandTest.git(self, where, *args)

    def fake_build(self, run, where):
        """19 equal unless the tree has src/bad.c."""
        self.builds.append(self.git(where, "rev-parse", "HEAD"))
        bad = (Path(where) / "src/bad.c").exists()
        return (1 if bad else 0), land.PROGRAMS, (["f1.game: hash differs"] if bad else []), Path(where) / "log"

    def fake_tool(self, where, *args):
        if args[0] == "checks.py":
            return (1, "ratchet: worse") if (Path(where) / "src/unreadable.c").exists() else (0, "fine")
        return 0, ""

    def agent(self, name, files):
        """A branch with one commit on hab3x, checked by --check, queued."""
        where = self.tmp / name
        self.git(self.main, "worktree", "add", "-q", "-b", f"hab3x-{name}", str(where), land.TARGET)
        for rel, text in files.items():
            self.write(where, rel, text)
        head = self.commit(where, f"{name}'s work")
        land.write_record(where, {"checked": head, "names": [f"{name.title()}_Fn"]})
        self.run_.where, self.run_.agent = where, name
        land.queue(self.run_, f"{name}'s change")
        return where

    def lander(self):
        where = self.tmp / "train"
        self.git(self.main, "worktree", "add", "-q", "-b", "hab3x-train", str(where), land.TARGET)
        self.run_.where, self.run_.agent = where, "lead"
        return where

    def test_queue_takes_only_a_branch_as_check_left_it(self):
        where = self.tmp / "late"
        self.git(self.main, "worktree", "add", "-q", "-b", "hab3x-late", str(where), land.TARGET)
        self.write(where, "src/late.c", "int Late(void);\n")
        head = self.commit(where, "late")
        land.write_record(where, {"checked": head})
        self.write(where, "src/late.c", "int Late(void) { return 1; }\n")
        self.commit(where, "after the check")
        self.run_.where, self.run_.agent = where, "late"
        with self.assertRaises(land.Refused) as said:
            land.queue(self.run_, "late")
        self.assertIn("--check", str(said.exception))

    def test_a_clean_train_lands_every_branch_with_one_build(self):
        self.agent("crow", {"src/crow2.c": "int Crow_Fly(void);\n"})
        self.agent("moth", {"src/moth.c": "int Moth_Fly(void);\n"})
        start = self.git(self.main, "rev-parse", land.TARGET)
        self.lander()
        land.train(self.run_, wait_minutes=0)
        self.assertEqual(len(self.builds), 1)
        subjects = self.git(self.main, "log", "--format=%s", f"{start}..{land.TARGET}").splitlines()
        self.assertEqual(subjects, ["moth's change (train of 2: 19 match, checks pass)",
                                    "crow's change (train of 2: 19 match, checks pass)"])
        self.assertEqual(self.git(self.main, "rev-parse", f"{land.TARGET}^{{tree}}"),
                         self.git(self.main, "rev-parse", f"{self.builds[0]}^{{tree}}"))
        log = self.run_.log.read_text().splitlines()
        self.assertEqual(len(log), 3)
        self.assertIn("| crow | ", log[0])
        self.assertIn("| train (lead) | ", log[2])
        self.assertEqual(land.read_queue(self.run_.queue), [])
        self.assertFalse(self.run_.lock.exists())
        self.assertEqual(json.loads(self.run_.last_build.read_text())["built"], self.builds[0])

    def test_a_conflict_and_a_broken_build_are_dropped_back_and_the_rest_lands(self):
        self.agent("crow", {"src/crow.c": "int Crow_Land(void) { return 1; }\n"})
        moth = self.agent("moth", {"src/crow.c": "int Crow_Land(void) { return 2; }\n"})   # conflicts with crow
        self.agent("bad", {"src/bad.c": "broken\n"})
        self.agent("ok", {"src/ok.c": "int Ok(void);\n"})
        start = self.git(self.main, "rev-parse", land.TARGET)
        self.lander()
        land.train(self.run_, wait_minutes=0)
        subjects = self.git(self.main, "log", "--format=%s", f"{start}..{land.TARGET}").splitlines()
        self.assertEqual(subjects, ["ok's change (train of 2: 19 match, checks pass)",
                                    "crow's change (train of 2: 19 match, checks pass)"])
        dropped = self.run_.dropped.read_text()
        self.assertIn("hab3x-moth", dropped)
        self.assertIn("hab3x-bad", dropped)
        self.assertIn("hash differs", land.read_record(moth.parent / "bad")["dropped"]["reason"])
        self.assertIn("src/crow.c", land.read_record(moth)["dropped"]["reason"])
        self.assertNotIn("checked", land.read_record(moth))
        self.assertEqual(land.read_queue(self.run_.queue), [])
        self.assertFalse((self.main / "src/bad.c").exists())

    def test_failing_checks_drop_the_branch_that_brings_them(self):
        self.agent("crow", {"src/crow2.c": "int Crow_Fly(void);\n"})
        self.agent("ugly", {"src/unreadable.c": "int x;\n"})
        self.lander()
        land.train(self.run_, wait_minutes=0)
        self.assertIn("ratchet: worse", self.run_.dropped.read_text() + json.dumps(
            land.read_record(self.tmp / "ugly")))
        self.assertTrue((self.main / "src/crow2.c").exists())
        self.assertFalse((self.main / "src/unreadable.c").exists())

    def test_the_train_needs_a_branch_with_nothing_of_its_own(self):
        self.agent("crow", {"src/crow2.c": "int Crow_Fly(void);\n"})
        where = self.lander()
        self.write(where, "src/mine.c", "int Mine;\n")
        self.commit(where, "the lander's own work")
        with self.assertRaises(land.Refused):
            land.train(self.run_, wait_minutes=0)
        self.assertEqual(len(land.read_queue(self.run_.queue)), 1)
        self.assertFalse(self.run_.lock.exists())

    def test_the_last_landing_build_is_placed_only_when_it_is_hab3x_s(self):
        self.agent("crow", {"src/crow2.c": "int Crow_Fly(void);\n"})
        where = self.lander()
        land.train(self.run_, wait_minutes=0)
        built = json.loads(self.run_.last_build.read_text())["built"]
        for i in range(land.PROGRAMS):
            self.write(where, f"build/SLPM_654.28/p{i}/link.map", "map\n")
            self.write(where, f"build/SLPM_654.28/p{i}/built-from.txt", f"commit {built}\nchanges none\n")
        self.write(where, "asm/SLPM_654.28/main/text.s", "glabel x\n")
        land.place_build(self.run_)
        stamp = (self.main / "build/SLPM_654.28/p0/built-from.txt").read_text()
        self.assertIn(f"commit {self.git(self.main, 'rev-parse', land.TARGET)}", stamp)
        self.assertTrue((self.main / "asm/SLPM_654.28/main/text.s").exists())
        self.write(self.main, "src/crow2.c", "int Crow_Fly(int);\n")        # hab3x moves on: the build is stale
        self.commit(self.main, "later")
        with self.assertRaises(land.Refused) as said:
            land.place_build(self.run_)
        self.assertIn("src/crow2.c", str(said.exception))

    def test_the_placed_build_is_the_commit_built_not_the_lists_commit_after_it(self):
        def lists_commit(where, built):
            self.write(where, "config/drafts_broken.txt", f"from {built}\n")
            return self.commit(where, f"Lists written again from the clean build of {built[:9]}")
        self.patch("refresh_lists", lists_commit)
        self.agent("crow", {"src/crow2.c": "int Crow_Fly(void);\n"})
        where = self.lander()
        land.train(self.run_, wait_minutes=0)
        built = json.loads(self.run_.last_build.read_text())["built"]
        self.assertEqual(built, self.builds[-1])
        for i in range(land.PROGRAMS):
            self.write(where, f"build/SLPM_654.28/p{i}/link.map", "map\n")
            self.write(where, f"build/SLPM_654.28/p{i}/built-from.txt", f"commit {self.builds[-1]}\nchanges none\n")
        self.write(where, "asm/SLPM_654.28/main/text.s", "glabel x\n")
        land.place_build(self.run_)


if __name__ == "__main__":
    unittest.main()
