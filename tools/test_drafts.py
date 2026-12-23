#!/usr/bin/env python3
"""Check that tools/drafts.py refuses a draft that does not compile and lets a good one through, and that the draft
switch both it and tools/try.py use keeps a comment that runs on from the #ifdef line.

    python3 -I tools/test_drafts.py

Each test writes a small C file under build/, runs the real tool on it for File 1, and reads its answer. Without the
Metrowerks compilers the tests are skipped (tools/drafts.py cannot compile either).
"""
import os
import shutil
import subprocess
import sys
import unittest
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
ROOT = TOOLS.parent
HERE = ROOT / "build" / "test_drafts"
GOOD = """/* A test file. */
typedef int s32;

/* Adds one. */
s32 add_one(s32 x) {
    return x + 1;
}

#ifdef NON_MATCHING   /* a note that runs on
                         to a second line, as many drafts have */
/* Adds two. */
s32 add_two(s32 x) {
    return add_one(add_one(x));
}
#endif
"""
BROKEN = GOOD.replace("return add_one(add_one(x));", "return add_one(x) + renamed_away;")


class SwitchOn(unittest.TestCase):
    """csource.one_draft: no compiler needed."""

    def test_comment_running_on_is_kept(self):
        sys.path.insert(0, str(TOOLS))
        import csource
        (start, _), = csource.CFile("sample.c", GOOD).drafts
        alone = csource.one_draft(GOOD, start)
        self.assertEqual(alone, GOOD.replace("#ifdef NON_MATCHING", "#if 1"))
        self.assertEqual(csource.without_comments(alone).count("*/"), 0)    # no comment left half open


def have_compiler():
    sys.path.insert(0, str(TOOLS))
    import build
    cc, _ = build.compiler_for(ROOT / "src/game/rooms/rooms.c", "f1")
    return (ROOT / "tools/compilers" / cc / "mwccps2.exe").exists()


@unittest.skipUnless(have_compiler(), "no Metrowerks compiler here (python3 configure.py --compilers)")
class Drafts(unittest.TestCase):
    def run_tool(self, text):
        HERE.mkdir(parents=True, exist_ok=True)
        f = HERE / "sample.c"
        f.write_text(text)
        return subprocess.run([sys.executable, "-I", str(TOOLS / "drafts.py"), str(f), "--games", "f1"], cwd=ROOT,
                              capture_output=True, text=True, env=dict(os.environ, BUILD_CACHE="0"))

    def tearDown(self):
        shutil.rmtree(HERE, ignore_errors=True)

    def test_good_draft_passes(self):
        r = self.run_tool(GOOD)
        self.assertEqual(r.returncode, 0, r.stdout + r.stderr)
        self.assertIn("every draft compiles", r.stdout)

    def test_broken_draft_is_refused(self):
        r = self.run_tool(BROKEN)
        self.assertNotEqual(r.returncode, 0, r.stdout)
        self.assertIn("draft add_two (f1) does not compile", r.stdout)
        self.assertIn("renamed_away", r.stdout)

    def test_try_compiles_draft_with_comment_running_on(self):
        # try.py tries a draft alone when the whole file fails: the other draft here does not compile, and add_two must
        # still be compiled (it is not in the game, so try.py says it is not found there, not that it does not compile)
        HERE.mkdir(parents=True, exist_ok=True)
        f = HERE / "sample.c"
        f.write_text(GOOD + "\n#ifdef NON_MATCHING\ns32 add_three(s32 x) { return renamed_away; }\n#endif\n")
        r = subprocess.run([sys.executable, "-I", str(TOOLS / "try.py"), "f1.main", str(f), "add_two"], cwd=ROOT,
                           capture_output=True, text=True, env=dict(os.environ, BUILD_CACHE="0"))
        self.assertNotIn("does not compile", r.stdout + r.stderr)

    def test_matched_code_is_not_judged(self):
        r = self.run_tool(GOOD.replace("#ifdef NON_MATCHING", "#ifdef SOMETHING_ELSE"))
        self.assertEqual(r.returncode, 0, r.stdout + r.stderr)


if __name__ == "__main__":
    unittest.main()
