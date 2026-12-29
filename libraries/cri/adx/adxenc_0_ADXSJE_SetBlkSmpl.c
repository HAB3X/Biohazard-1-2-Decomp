// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxenc_0_ADXSJE_SetBlkSmpl.c */
/* CRI ADX encoder (ADXSJE): the samples per block.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxenc.c.
   Words used here: a sound value (a sample) is one measurement of the sound wave (tens of thousands make a second).
   The words these comments use are explained in libraries/README.md. */
#include "cri/adxenc.h"

PredictFilt *pflt_create(int nsmpl);
void pflt_destroy(PredictFilt *entry);

/* Sets how many sound values go in one block, and makes the two guess-and-difference workers again for that size.
   No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name). */
// src: DW4 src/cri/adxenc.c ADXSJE_SetBlkSmpl
void ADXSJE_SetBlkSmpl(AdxEnc *e, int nsmpl) {
    e->nsmpl_blk = nsmpl;
    if (e->pflt[0] != 0) {
        pflt_destroy(e->pflt[0]);
    }
    e->pflt[0] = pflt_create(e->nsmpl_blk);
    if (e->pflt[1] != 0) {
        pflt_destroy(e->pflt[1]);
    }
    e->pflt[1] = pflt_create(e->nsmpl_blk);
}
