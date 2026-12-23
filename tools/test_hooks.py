#!/usr/bin/env python3
"""Check tools/hooks.py: checks.py runs before hab3x moves in the main checkout, and the generated pages merge by
keeping one side.

    python3 -I tools/test_hooks.py

Each test makes a throwaway repository with this tools/hooks.py, a tools/checks.py that fails while a file named BAD is
in the tree, and the project's .gitattributes, and installs the hooks there.
"""
import shutil
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
CHECKS = "import pathlib, sys\nsys.exit('checks: BAD is here' if pathlib.Path('BAD').exists() else 0)\n"


class HooksTest(unittest.TestCase):
    def setUp(self):
        self.tmp = Path(tempfile.mkdtemp())
        self.addCleanup(shutil.rmtree, self.tmp)
        self.main = self.tmp / "main"
        (self.main / "tools").mkdir(parents=True)
        shutil.copy(TOOLS / "hooks.py", self.main / "tools" / "hooks.py")
        shutil.copy(TOOLS.parent / ".gitattributes", self.main / ".gitattributes")
        (self.main / "tools" / "checks.py").write_text(CHECKS)
        self.write(self.main, "docs/UNFINISHED.md", "start\n")
        self.git(self.main, "init", "-q", "-b", "hab3x")
        self.git(self.main, "config", "user.name", "test")
        self.git(self.main, "config", "user.email", "test@example.invalid")
        self.commit(self.main, "start")
        subprocess.run([sys.executable, "-I", "tools/hooks.py", "--install"], cwd=self.main, check=True,
                       capture_output=True)
        self.branch = self.tmp / "branch"
        self.git(self.main, "worktree", "add", "-q", "-b", "hab3x-test", str(self.branch), "hab3x")

    def git(self, where, *args, check=True):
        r = subprocess.run(["git", *args], cwd=where, capture_output=True, text=True)
        if check and r.returncode:
            raise AssertionError(f"git {' '.join(args)}: {r.stderr}")
        return r

    def write(self, where, rel, text):
        path = where / rel
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(text)

    def commit(self, where, message):
        self.git(where, "add", "-A")
        self.git(where, "commit", "-q", "-m", message)
        return self.git(where, "rev-parse", "HEAD").stdout.strip()

    def head(self):
        return self.git(self.main, "rev-parse", "hab3x").stdout.strip()

    def test_fast_forward_with_failing_checks_is_refused_and_leaves_the_checkout_alone(self):
        before = self.head()
        self.write(self.branch, "BAD", "x\n")
        self.commit(self.branch, "bad")
        r = self.git(self.main, "merge", "--ff-only", "-q", "hab3x-test", check=False)
        self.assertNotEqual(r.returncode, 0)
        self.assertIn("checks.py fails", r.stderr)
        self.assertEqual(self.head(), before)
        self.assertFalse((self.main / "BAD").exists())
        self.assertEqual(self.git(self.main, "status", "--porcelain").stdout, "")
        self.assertEqual(len(self.git(self.main, "worktree", "list").stdout.splitlines()), 2)   # the check's is gone

    def test_fast_forward_with_passing_checks_lands(self):
        new = self.commit_on_branch("fine.txt", "fine\n")
        r = self.git(self.main, "merge", "--ff-only", "-q", new, check=False)
        self.assertEqual(r.returncode, 0, r.stderr)
        self.assertEqual(self.head(), new)

    def commit_on_branch(self, rel, text):
        self.write(self.branch, rel, text)
        return self.commit(self.branch, rel)

    def test_merge_commit_with_failing_checks_is_refused(self):
        self.commit_on_branch("BAD", "x\n")
        self.write(self.main, "other.txt", "other\n")
        before = self.commit(self.main, "other")
        r = self.git(self.main, "merge", "--no-edit", "-q", "hab3x-test", check=False)
        self.assertNotEqual(r.returncode, 0)
        self.assertEqual(self.head(), before)

    def test_other_branches_are_not_checked(self):
        self.commit_on_branch("BAD", "x\n")
        self.git(self.main, "branch", "other", "hab3x")
        other = self.tmp / "other"
        self.git(self.main, "worktree", "add", "-q", str(other), "other")
        r = self.git(other, "merge", "--ff-only", "-q", "hab3x-test", check=False)
        self.assertEqual(r.returncode, 0, r.stderr)

    def test_generated_pages_keep_one_side_on_a_rebase(self):
        self.write(self.main, "docs/UNFINISHED.md", "hab3x's page\n")
        self.commit(self.main, "page on hab3x")
        self.commit_on_branch("docs/UNFINISHED.md", "the branch's page\n")
        r = self.git(self.branch, "rebase", "hab3x", check=False)
        self.assertEqual(r.returncode, 0, r.stdout + r.stderr)
        self.assertEqual((self.branch / "docs/UNFINISHED.md").read_text(), "hab3x's page\n")

    def test_other_files_still_conflict(self):
        self.write(self.main, "docs/OTHER.md", "start\n")
        self.commit(self.main, "other page")
        self.git(self.branch, "rebase", "-q", "hab3x")
        self.write(self.main, "docs/OTHER.md", "hab3x\n")
        self.commit(self.main, "hab3x's change")
        self.commit_on_branch("docs/OTHER.md", "branch\n")
        r = self.git(self.branch, "rebase", "hab3x", check=False)
        self.assertNotEqual(r.returncode, 0)
        self.git(self.branch, "rebase", "--abort")


if __name__ == "__main__":
    unittest.main()
