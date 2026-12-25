// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* BOTH GAMES | libraries > sony > libmc > func_00197218.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/ntgui2eu/sdk/libmc/func_00197218.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here. Its data stays in the game's data.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "http/m2c.h"

M2C_UNK GetRomName();
extern char gRomName[];

/* Says whether the program is running on a developer's test console (a "T10K") and not on a console from a shop. It
   does what Sony's IsT10K does. Out: 1 on a test console.
   Name: Sony's, from Monster Hunter's symbol list. The console-settings readers call it first.
   Games: Both games.
   Versions: Japanese. */
// src: PES6 src/overlays/ntgui2eu/sdk/libmc/IsT10K.c IsT10K
s32 IsT10K(void) {
    /* Read the console's version text on first use. */
    if (M2C_FIELD(((void *)gRomName), s8 *, 0) == 0) {
        GetRomName();
    }
    /* The fifth letter is "T" on a test console. */
    return M2C_FIELD(((void *)gRomName), s8 *, 4) == 0x54;
}
