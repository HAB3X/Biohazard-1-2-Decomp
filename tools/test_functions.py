#!/usr/bin/env python3
"""Check that tools/functions.py --from-disc refuses a build that was not made from HEAD, and tells padding from a function.

    python3 -I tools/test_functions.py
"""
import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import build  # noqa: E402
import functions  # noqa: E402

HEAD = "a" * 40


class Freshness(unittest.TestCase):
    def stale(self, text):
        with tempfile.TemporaryDirectory() as folder:
            if text is not None:
                (Path(folder) / functions.BUILT_FROM).write_text(text)
            return functions.stale(Path(folder), HEAD)

    def test_a_build_of_head_stands(self):
        self.assertIsNone(self.stale(f"commit {HEAD}\nchanges none\n"))

    def test_a_build_of_another_commit_is_refused(self):
        self.assertIn("not HEAD", self.stale(f"commit {'b' * 40}\nchanges none\n"))

    def test_a_build_with_uncommitted_changes_is_refused(self):
        self.assertIn("not committed", self.stale(f"commit {HEAD}\nchanges uncommitted\n"))

    def test_a_build_with_no_record_is_refused(self):
        self.assertIn("no record", self.stale(None))
        self.assertIn("no record", self.stale(""))
        self.assertIn("not HEAD", self.stale("commit unknown (not a git checkout)\n"))

    def test_build_writes_what_functions_reads(self):
        self.assertEqual(build.BUILT_FROM, functions.BUILT_FROM)
        said = build.built_from()
        self.assertRegex(said, r"^commit [0-9a-f]{40}\nchanges (none|uncommitted)\n$")
        head = said.split()[1]
        with tempfile.TemporaryDirectory() as folder:
            (Path(folder) / build.BUILT_FROM).write_text(said)
            self.assertEqual(functions.stale(Path(folder), head) is None, said.endswith("changes none\n"))


class Padding(unittest.TestCase):
    def test_padding(self):
        self.assertTrue(functions.padding([("nop", ""), ("nop", "")]))
        self.assertFalse(functions.padding([("jr", "$ra"), ("nop", "")]))         # an empty function is a function


if __name__ == "__main__":
    unittest.main()
