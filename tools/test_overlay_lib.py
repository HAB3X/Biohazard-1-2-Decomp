#!/usr/bin/env python3
"""Check that tools/overlay_lib.py carries the hand-kept lines of an old <target>.lib.txt into a rewrite.

    python3 -I tools/test_overlay_lib.py

The whole rewrite needs a build; this checks the part that picks which old lines to keep. After a build,
`python -I tools/overlay_lib.py f1 netdnas nethttp` (and f2) should leave config/*/netdnas.lib*.txt unchanged.
"""
import sys
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parent))
import overlay_lib  # noqa: E402

OLD = """# Functions of netdnas built from another overlay's C: both overlays link the same library.
#   <address here> <function> <source file>
0x006cd698 i2d_ASN1_BIT_STRING libraries/rsa/sslc/crypto/asn1/a_bitstr.c
0x007121c0 AHFeedbackCipherConstructor libraries/rsa/rcom/lent_to_disc_check/ah.c
0x007122b0 AHFeedbackCipherDestructor libraries/rsa/rcom/lent_to_disc_check/ah.c
= AHFeedbackCipherConstructor 0x007121c0
= memcpy 0x006c1000
jt ConvertAlgaeError 0x007799b0 libraries/rsa/rcom/lent_to_disc_check/alga.c
"""


class HandKept(unittest.TestCase):
    def test_keeps_functions_the_lender_does_not_link(self):
        old = overlay_lib.OldList(OLD, {"i2d_ASN1_BIT_STRING"})
        self.assertEqual(old.functions, [
            (0x007121C0, "AHFeedbackCipherConstructor", "libraries/rsa/rcom/lent_to_disc_check/ah.c"),
            (0x007122B0, "AHFeedbackCipherDestructor", "libraries/rsa/rcom/lent_to_disc_check/ah.c")])

    def test_keeps_symbol_and_data_lines(self):
        old = overlay_lib.OldList(OLD, set())
        self.assertEqual(old.symbols, {"AHFeedbackCipherConstructor": 0x007121C0, "memcpy": 0x006C1000})
        self.assertEqual(old.jumps, {("ConvertAlgaeError", "libraries/rsa/rcom/lent_to_disc_check/alga.c"): 0x007799B0})
        self.assertEqual(len(old.functions), 3)

    def test_no_functions_kept_when_the_lender_links_everything(self):
        linked = {"i2d_ASN1_BIT_STRING", "AHFeedbackCipherConstructor", "AHFeedbackCipherDestructor"}
        self.assertEqual(overlay_lib.OldList(OLD, linked).functions, [])

    def test_no_old_list(self):
        old = overlay_lib.OldList("", set())
        self.assertEqual((old.functions, old.symbols, old.jumps), ([], {}, {}))


OWN_C = """\
#define func_00700000 BN_own_name
int func_00700000(int a) { return a; }
#ifdef NON_MATCHING
int draft_only(void) { return 0; }
#endif
#ifdef VERSION_F2
int file2_only(void) { return 2; }
#endif
"""


class OwnC(unittest.TestCase):
    """The destination's own C is read from the source: the lists can be written before the destination builds."""

    def overlay(self, key, elf):
        ov = overlay_lib.Overlay.__new__(overlay_lib.Overlay)
        ov.key, ov.elf, ov.target = key, elf, "netdnas"
        ov.build = overlay_lib.ROOT / "build" / "no-such-build"         # no objects anywhere
        return ov

    def test_no_build_needed(self):
        with tempfile.TemporaryDirectory(dir=overlay_lib.ROOT) as folder:
            source = Path(folder) / "own.c"
            source.write_text(OWN_C)
            with patch.object(overlay_lib.folders, "sources",
                              lambda owner, target: [source] if owner == overlay_lib.folders.BOTH else []):
                self.assertEqual(self.overlay("f1", "SLPM_654.28").own_c(), {"func_00700000", "BN_own_name"})
                self.assertEqual(self.overlay("f2", "SLPM_656.92").own_c(),
                                 {"func_00700000", "BN_own_name", "file2_only"})

    def test_the_real_netdnas(self):
        for key, elf in (("f1", "SLPM_654.28"), ("f2", "SLPM_656.92")):
            self.assertGreater(len(self.overlay(key, elf).own_c()), 300)


if __name__ == "__main__":
    unittest.main()
