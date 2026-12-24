// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* BOTH GAMES | libraries > sony > libmc > func_00197218.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/ntgui2eu/sdk/libmc/func_00197218.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define D_005CAA58 gRomName
#define func_001971A8 GetRomName
#define func_00197218 IsT10K
#include "http/m2c.h"

M2C_UNK func_001971A8();
extern char D_005CAA58[];

/* Says whether the program is running on a developer's test console (a "T10K") and not on a console from a shop. It
   does what Sony's IsT10K does. Out: 1 on a test console.
   Games: Both games.
   Versions: Japanese. */
// src: PES6 src/overlays/ntgui2eu/sdk/libmc/func_00197218.c func_00197218
s32 func_00197218(void) {
    /* Read the console's version text on first use. */
    if (M2C_FIELD(((void *)D_005CAA58), s8 *, 0) == 0) {
        func_001971A8();
    }
    /* The fifth letter is "T" on a test console. */
    return M2C_FIELD(((void *)D_005CAA58), s8 *, 4) == 0x54;
}
