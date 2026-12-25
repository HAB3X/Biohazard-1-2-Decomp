// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > not identified > func_002B6318_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/find_char_offset_or_minus_one.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */

/* Finds a character in a text. The memory card library's name checks use it: isWildFit looks for "?" and "*" in a
   save-name pattern with it. In: `s`, the text; `c`, the character. Out: how far along it first appears (0 for the
   first letter), or -1 when it does not.
   Called by isWildFit.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
// src: SYPHON src/lib/find_char_offset_or_minus_one.c find_char_offset_or_minus_one
int find_char_offset_or_minus_one(char* s, char c) {
    char* p = s;
    while (*p != 0 && *p != c) p++;
    if (*p == c) return p - s;
    return -1;
}
