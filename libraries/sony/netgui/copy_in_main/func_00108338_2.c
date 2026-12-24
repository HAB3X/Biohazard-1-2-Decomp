// cc: ee-gcc2.96 -Os -G0
/* BOTH GAMES | libraries > sony > netgui > copy in main > func_00108338_2.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/ntgui2eu/softkb/func_00108338.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "http/m2c.h"

M2C_UNK scePrintf(M2C_UNK *);
extern char D_0021F660[];


/* Prints one fixed message for developers and returns 0.
   Games: Both games; File 1 also has its own copy in func_00108338_f1.c.
   Versions: Japanese. */
// src: PES6 src/overlays/ntgui2eu/softkb/PS2RNA_SetStmHdInfo.c PS2RNA_SetStmHdInfo
s32 PS2RNA_SetStmHdInfo(void) {
    scePrintf(((void *)D_0021F660));
    return 0;
}
