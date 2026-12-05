// cc: ee-gcc2.96 -O2 -G0
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B6D20.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#include "syphon/types.h"

extern int _sceMcFatReadFatData(int, int, int);


// src: SYPHON src/lib/func_002B6D20.c _sceMcFatGetNextClust
void _sceMcFatGetNextClust(int a0, int a1, int a2) {
    /* match: goto-shaped loop, kept as matched; no natural loop form has been shown to match. */
    int s0, v0, v1;
    int cond;

    s0 = a2;
    v0 = _sceMcFatReadFatData(a0, a1, a2);
    v1 = 0x7fff0000;
    a0 = 0x81010000;
    v1 = v1 | 0xffff;
    cond = v0 != v1;
    a0 = a0 | 0x9002;
    if (cond) goto L002B6D4C;
    *(int*)(char*)s0 = a0;
L002B6D4C:;
    goto ret;
ret:;
}
