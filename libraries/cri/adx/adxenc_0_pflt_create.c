// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxenc_0_pflt_create.c */
/* CRI ADX encoder: taking a prediction filter.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxenc.c.
   Words used here: ADX is CRI's way of packing sound to about a quarter of its size; a sound value (a sample) is one
   measurement of the sound wave (tens of thousands make a second).
   The words these comments use are explained in libraries/README.md. */
#include "cri/adxenc.h"

PredictFilt adxsje_prdflt_obj[16] = {0};

IirFilt *iirflt_create(void);

/* Makes a guess-and-difference worker for blocks of `nsmpl` sound values, with a rebuild worker of its own. (It
   works out, for each sound value, how far it is from the guess; those differences are what ADX stores.) Out: the
   worker, or 0 when none is free.
   ADXSJE_Create and ADXSJE_SetBlkSmpl call it.
   Name: from Monster Hunter's symbol table (CRI's own name). */
// src: DW4 src/cri/adxenc.c pflt_create
PredictFilt *pflt_create(int nsmpl) {
    IirFilt *pred = iirflt_create();
    PredictFilt *entry;
    int i;

    if (pred == 0) {
        return 0;
    }
    for (i = 0; i < 16; i++) {
        entry = &adxsje_prdflt_obj[i];
        if (entry->used == 0) {
            break;
        }
    }
    /* @bug: with no free entry, these go into the last one, which is in use. */
    entry->nsmpl = nsmpl;
    entry->iflt = pred;
    if (i < 16) {
        entry->used = 1;
        return entry;
    }
    return 0;
}
