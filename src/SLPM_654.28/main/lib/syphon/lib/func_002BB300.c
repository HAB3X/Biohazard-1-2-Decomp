// cc: ee-gcc2.96 -O2 -G0
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_00186EC0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#include "syphon/types.h"

extern const unsigned int dat_0048BE60[142];


// src: SYPHON src/lib/func_00186EC0.c func_00186EC0
int func_00186EC0(int a0, int a1) {
    /* match: goto-shaped loop, kept as matched; no natural loop form has been shown to match. */
    int a2, v0, v1;
    int cond;

    v0 = a0 << 1;
    a2 = 0;
    v0 = v0 + a0;
    v0 = v0 << 5;
    v0 = v0 + a0;
    v0 = v0 << 2;
    a0 = (int)((char*)dat_0048BE60);
    a0 = a0 + v0;
    v1 = *(int*)(char*)a0;
L002BB328:;
    a0 = a0 + 4;
    cond = v1 == a1;
    v0 = 0 + 1;
    if (cond) goto L002BB350;
    a2 = a2 + 1;
    v0 = a2 < 32;
    if (v0 != 0) {
    v1 = *(int*)(char*)a0;
    goto L002BB328;
    }
    v0 = 0;
L002BB350:;
    goto ret;
ret:
    return v0;
}
