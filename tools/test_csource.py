#!/usr/bin/env python3
"""Check that tools/csource.py finds every kind of function definition the tree holds.

    python3 -I tools/test_csource.py
"""
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import csource  # noqa: E402

OLD_STYLE = """\
int setu_match(a, b, base)
int a;
u8 b;
int base;
{
    return a + b + base;
}

void after(void)
{
}
"""

SSLEAY = """\
static int MS_CALLBACK file_read(b,out,outl)
BIO *b;
char *out;
int outl;
    {
    int ret=0;

    if (b->init && (out != NULL))
        {
        ret=fread(out,1,(int)outl,(FILE *)b->ptr);
        }
    return(ret);
    }

int BIO_new_fp(stream)
FILE *stream;
    {
    return 0;
    }
"""

NOT_DEFINITIONS = """\
int prototype(int a, char *b);
DECLARE_TABLE(first, second)
int counter;
static int table[] = { 1, 2 };
"""


def found(text):
    return [(f.name, f.code.strip()) for f in csource.CFile("libraries/test/test.c", text).functions]


class Definitions(unittest.TestCase):
    def test_old_style_definition(self):
        self.assertEqual([name for name, _ in found(OLD_STYLE)], ["setu_match", "after"])
        self.assertEqual(found(OLD_STYLE)[0][1], "return a + b + base;")

    def test_old_style_with_indented_braces(self):
        names = found(SSLEAY)
        self.assertEqual([name for name, _ in names], ["file_read", "BIO_new_fp"])
        self.assertTrue(names[0][1].endswith("return(ret);"), names[0][1])
        self.assertEqual(names[1][1], "return 0;")

    def test_old_style_parameters_read_as_a_prototype(self):
        params = [f.params for f in csource.CFile("libraries/test/test.c", SSLEAY + OLD_STYLE).functions]
        self.assertEqual(params[:3], ["BIO *b, char *out, int outl", "FILE *stream", "int a, u8 b, int base"])
        self.assertEqual(csource.old_style_params("p, q, n", "char *p, q[4];"), "char *p, char q[4], int n")

    def test_prototypes_macros_and_tables_are_not_definitions(self):
        self.assertEqual(found(NOT_DEFINITIONS), [])

    def test_new_style_definitions_unchanged(self):
        text = "int f(int a)\n{\n    return a;\n}\nint g(void) { return 1; }\n"
        self.assertEqual(found(text), [("f", "return a;"), ("g", "return 1; }")])


if __name__ == "__main__":
    unittest.main()
