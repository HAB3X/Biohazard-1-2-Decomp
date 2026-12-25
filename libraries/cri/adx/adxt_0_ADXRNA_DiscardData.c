// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxt_0_ADXRNA_DiscardData.c */
/* CRI ADX sound output: dropping samples.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c.
   Words used here: a sound value (a sample) is one measurement of the sound wave (tens of thousands make a second).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/adxrna.h"

/* Throws away up to `nsmpl` sound values waiting in a sound output. Out: how many were dropped.
   ADXT_DiscardSmpl calls it when a movie's sound is pulled back in step.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxrna.c ADXRNA_DiscardData
int ADXRNA_DiscardData(Ps2Rna *rna, int nsmpl) {
    return PS2RNA_DiscardData(rna, nsmpl);
}
