// cc: ee-gcc2.96 -Os -G0
/* BOTH GAMES | libraries > sony > netgui > copy in main > func_00108338_2.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/ntgui2eu/softkb/func_00108338.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define D_005F76F0 D_0021F660
#define func_00108338 PS2RNA_SetStmHdInfo
#define func_0019DBD0 scePrintf
#include "http/m2c.h"

M2C_UNK func_0019DBD0(M2C_UNK *);
extern char D_005F76F0[];


/* Prints one fixed message for developers and returns 0.
   Games: Both games; File 1 also has its own copy in func_00108338_f1.c.
   Versions: Japanese. */
// src: PES6 src/overlays/ntgui2eu/softkb/func_00108338.c func_00108338
s32 func_00108338(void) {
    func_0019DBD0(((void *)D_005F76F0));
    return 0;
}
