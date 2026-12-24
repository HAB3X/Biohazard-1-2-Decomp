// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libpad2 > libpad2_26B1F0.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libdbc/libdbc_26B1F0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#define D_004FBB88 pad2_info
#include "libgcc/types_7.h"
#define F_(b, o, T) (*(T*)((char*)(b) + (o)))
#pragma mpwc_relax on

extern unsigned int D_00211F60[4];

extern char D_004FBB88;

/* Starts the controller library. The game calls it once at start-up, before it opens any controller. In: `mode` is not
   used. Out: 1.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libdbc/libdbc_26B1F0.c scePad2Init
int scePad2Init(int mode)  {
    char *var_a0;

    /* Mark the library started, and clear its records of all 16 possible controller connections. */
    (*(int*)D_00211F60) = 1;
    var_a0 = &D_004FBB88;
    do {
        F_(var_a0, 0x0, int) = 0;
        F_(var_a0, 0x4, int) = 0;
        F_(var_a0, 0x8, int) = 0;
        F_(var_a0, 0xC, int) = 0;
        var_a0 += 0x334;
    } while ((int) var_a0 < (int) (&D_004FBB88 + 0x3340));
    return 1;
}
