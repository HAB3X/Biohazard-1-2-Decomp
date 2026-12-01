// cc: ee-gcc2.96 -O2 -G0
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_00181ED8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

// src: SYPHON src/lib/func_00181ED8.c func_00181ED8
int func_00181ED8(char* s, char c) {
    char* p = s;
    while (*p != 0 && *p != c) p++;
    if (*p == c) return p - s;
    return -1;
}
