// cc: ee-gcc2.96 -Os -G0
/* FILE 1 ONLY | libraries > sony > netgui > copy in main > func_00108338_f1.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/ntgui2eu/softkb/func_00108338.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */
#include "http/m2c.h"

M2C_UNK scePrintf(M2C_UNK *);
extern char D_0021F5B8[];

/* Prints one fixed message for developers and returns 0.
   Games: File 1 only.
   Versions: Japanese. */
// src: PES6 src/overlays/ntgui2eu/softkb/PS2RNA_IsOverflow.c PS2RNA_IsOverflow
s32 PS2RNA_IsOverflow(void) {
    scePrintf(((void *)D_0021F5B8) /* "PS2RNA_IsOverflow: not implemented\n" */);
    return 0;
}
