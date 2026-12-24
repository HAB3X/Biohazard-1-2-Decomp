// cc: ee-gcc2.9-991111-01 -O2 -G0
/* FILE 2 ONLY | libraries > unidentified > func_002B6318_f2.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B6318.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address. Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define func_002B6318 func_001821A8

/* Finds the first place a character appears in a text. In: `s`, the text; `c`, the character. Out: its place counted
   from 0, or -1 when it does not appear.
   Games: File 2 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002B6318.c func_002B6318
int func_002B6318(char* s, char c) {
    char* p = s;
    while (*p != 0 && *p != c) p++;
    if (*p == c) return p - s;
    return -1;
}
