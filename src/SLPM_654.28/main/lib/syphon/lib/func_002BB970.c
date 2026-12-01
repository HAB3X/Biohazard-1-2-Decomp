// cc: ee-gcc2.96 -O2 -G0
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_00187530.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#include "syphon/types.h"
typedef struct { unsigned char b[16]; } K2BB970;
typedef struct { K2BB970 k; unsigned char pad[12]; } E2BB970;
extern E2BB970 D_0026DDD0[];

// src: SYPHON src/lib/func_00187530.c func_00187530
int func_00187530(int i, K2BB970* k) {
    D_0026DDD0[i].k = *k;
    return 1;
}
