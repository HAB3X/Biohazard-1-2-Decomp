// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxt_0_ADXT_EntryFltFunc.c */
/* CRI ADX player: the function that sees the samples.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c.
   Words used here: the decoder (unpacker) turns packed sound data back into sound values.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_adxt.h"

/* Stores a function that is shown each stretch of unpacked sound before it is played.
   No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxt.c ADXT_EntryFltFunc
void ADXT_EntryFltFunc(AdxtObj *adxt, AdxtFltFunc func, void *obj) {
    ADXSJD_EntryFltFunc(adxt->sjd, func, obj);
}
