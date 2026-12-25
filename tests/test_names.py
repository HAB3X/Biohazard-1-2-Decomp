"""tools/names.py: a `// src:` line names its source, and the source word says how sure the name is."""
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import names  # noqa: E402


class Judge(unittest.TestCase):
    def test_published_library_sources_prove_a_name(self):
        for word in ("FREEBSD", "FDLIBM", "NEWLIB", "ZLIB", "OPENBN", "SSLEAY"):
            level, why = names.judge([f"{word} the same code in the library's source"], "")
            self.assertEqual(level, names.PROVEN, word)
            self.assertIn("published source", why)

    def test_a_guess_beside_a_library_name_is_only_good(self):
        self.assertEqual(names.judge(["FREEBSD malloc_pages"], "type:func guess")[0], names.GOOD)

    def test_behaviour_stays_a_good_guess(self):
        self.assertEqual(names.judge(["BEHAVIOUR what the code shows"], "")[0], names.GOOD)

    def test_an_unknown_word_is_another_decomps_name(self):
        self.assertEqual(names.judge(["SOMEDECOMP its name"], ""), (names.GOOD, names.OTHER_DECOMP[1] + " (SOMEDECOMP its name)"))


if __name__ == "__main__":
    unittest.main()
