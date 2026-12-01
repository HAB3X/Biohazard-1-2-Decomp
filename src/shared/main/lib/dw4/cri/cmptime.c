// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cmptime.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "dw4/cri/uty.h"


// src: DW4 src/cri/cmptime.c UTY_CmpTime
int UTY_CmpTime(int num0, int den0, int num1, int den1) {
    long long x = (long long)num0 * den1;
    long long y = (long long)num1 * den0;

    if (y < x) {
        return 0;
    }
    return 1;
}
