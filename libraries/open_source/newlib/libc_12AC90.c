// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > open source > newlib > libc_12AC90.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libc/libc_12AC90.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define func_0012AC90 strtok_r

/* Cuts a text into pieces at any of a set of separator characters, one piece for each call. It does what the C
   library's strtok_r does. In: `s`, the text on the first call and 0 after; `delim`, the separators; `lasts`, where it
   remembers how far it has got. Out: the next piece, or 0 when there are no more.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libc/libc_12AC90.c func_0012AC90
char *func_0012AC90(char *s, const char *delim, char **lasts) {
    char *spanp;
    int c, sc;
    char *tok;
    /* Step 1. Carry on from where the last call stopped. */
    if (s == 0 && (s = *lasts) == 0) return 0;
cont:
    /* Step 2. Skip separators at the front. Nothing but separators left: finished. */
    c = *s++;
    for (spanp = (char *)delim; (sc = *spanp++) != 0;) {
        if (c == sc) goto cont;
    }
    if (c == 0) {
        *lasts = 0;
        return 0;
    }
    /* Step 3. The piece starts here. Find the next separator, put an end mark over it, and remember the place after
       it. */
    tok = s - 1;
    for (;;) {
        c = *s++;
        spanp = (char *)delim;
        do {
            if ((sc = *spanp++) == c) {
                if (c == 0) s = 0;
                else s[-1] = 0;
                *lasts = s;
                return tok;
            }
        } while (sc != 0);
    }
}
