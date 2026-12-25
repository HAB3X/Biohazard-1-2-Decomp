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


/* A stand-in that does nothing. PS2RNA is the PlayStation 2 sound output part of CRI's sound library (the one that
   plays the game's ADX sound files); in this build its PS2RNA_SetStmHdInfo (by its name, meant to pass on a sound
   stream's header details) was never written. It prints "PS2RNA_SetStmHdInfo: not implemented" for developers
   (the text is kept in the game's data) and answers 0.
   ADXRNA_SetStmHdInfo calls it when the sound library hands a sound's header details to the sound output.
   Name: from the game's own text ("PS2RNA_SetStmHdInfo: not implemented").
   Games: Both games.
   Versions: Japanese. */
// src: PES6 src/overlays/ntgui2eu/softkb/PS2RNA_SetStmHdInfo.c PS2RNA_SetStmHdInfo
s32 PS2RNA_SetStmHdInfo(void) {
    scePrintf(((void *)D_0021F660));
    return 0;
}
