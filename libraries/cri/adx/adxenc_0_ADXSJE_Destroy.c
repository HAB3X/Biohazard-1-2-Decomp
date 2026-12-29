// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxenc_0_ADXSJE_Destroy.c */
/* CRI ADX encoder (ADXSJE): giving an encoder back.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxenc.c.
   The words these comments use are explained in libraries/README.md. */
#include "cri/adxcrs.h"
#include "cri/adxenc.h"
#include "cri/string_2.h"

void pflt_destroy(PredictFilt *entry);

/* Frees a sound packer and its two guess-and-difference workers, with the library's lock held.
   ADXT_InsertHdrSfa frees its packer with it.
   Name: from Monster Hunter's symbol table (CRI's own name). */
// src: DW4 src/cri/adxenc.c ADXSJE_Destroy
void ADXSJE_Destroy(AdxEnc *e) {
    if (e == 0) {
        return;
    }
    ADXCRS_Lock();
    if (e->pflt[0] != 0) {
        pflt_destroy(e->pflt[0]);
    }
    if (e->pflt[1] != 0) {
        pflt_destroy(e->pflt[1]);
    }
    memset(e, 0, 4);       /* used, stat, maxnch and endflag */
    ADXCRS_Unlock();
}
