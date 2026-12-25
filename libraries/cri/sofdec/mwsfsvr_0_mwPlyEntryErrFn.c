// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfsvr_0_mwPlyEntryErrFn.c */
/* CRI Sofdec player: the function errors are reported to.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsvr.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/adx_ps2.h"

/* Hands CRI's sound manager (ADXM) the game's function for movie library errors, with `obj`, a value handed back to it
   on each call. No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsvr.c mwPlyEntryErrFn
void mwPlyEntryErrFn(void (*fn)(void *obj, const char *msg), void *obj) {
    ADXM_SetCbErr(fn, obj);
}
