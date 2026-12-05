// cc: ee-gcc2.96 -O2 -G0
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002BA9E8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#include "syphon/types.h"

extern char D_00269580[];


// src: SYPHON src/lib/func_002BA9E8.c _sceMcpInit
int _sceMcpInit(void) {
    /* match: goto-shaped loop, kept as matched; no natural loop form has been shown to match. */
    int a0, v0, v1;
    int cond;

    a0 = 0 + -1;
    v0 = (int)D_00269580;
    v1 = 0 + 1;
L002BA9F8:;
    v1 = v1 + -1;
    *(int*)(char*)v0 = a0;
    *(int*)((char*)v0 + 12) = 0;
    cond = v1 >= 0;
    v0 = v0 + 8208;
    if (cond) goto L002BA9F8;
    v0 = 0 + 1;
    goto ret;
ret:
    return v0;
}
