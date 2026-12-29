// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > not identified > func_002B6318_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/find_char_offset_or_minus_one.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md. */

/* Finds a character in a text. The memory card library's name checks use it: isWildFit looks for "?" and "*" in a
   save-name pattern with it. In: `s`, the text; `c`, the character. Out: how far along it first appears (0 for the
   first letter), or -1 when it does not.
   Called by isWildFit.
   Name: from a fan's label list. */
// src: SYPHON src/lib/find_char_offset_or_minus_one.c find_char_offset_or_minus_one
int find_char_offset_or_minus_one(char* s, char c) {
    char* p = s;
    while (*p != 0 && *p != c) p++;
    if (*p == c) return p - s;
    return -1;
}
