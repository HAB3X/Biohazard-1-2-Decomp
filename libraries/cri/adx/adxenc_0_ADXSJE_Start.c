// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxenc_0_ADXSJE_Start.c */
/* CRI ADX encoder (ADXSJE): starting to encode.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxenc.c.
   Words used here: a sound value (a sample) is one measurement of the sound wave (tens of thousands make a second); a
   pipe is CRI's queue of data (SJ) between two parts of the library, with two lanes: free room (SJ_LIN_FREE) and
   waiting data (SJ_LIN_DATA).
   The words these comments use are explained in libraries/README.md. */
#include "cri/string_2.h"
#include "cri/adxenc.h"

/* Starts a packer: puts the silent sound values that go in front into every input pipe, clears the counts, and moves
   to "getting ready". If an input pipe has no room for the silence, it halts.
   ADXT_InsertHdrSfa calls it to start writing a movie sound track's header.
   Name: from Monster Hunter's symbol table (CRI's own name). */
// src: DW4 src/cri/adxenc.c ADXSJE_Start
void ADXSJE_Start(AdxEnc *x) {
    SfdSjChunk ck;
    int i;
    int len;

    for (i = 0; i < x->nch; i++) {
        len = x->ins_nsmpl * 2;
        if (len > 0) {
            x->sji[i]->vtbl->getChunk(x->sji[i], SJ_LIN_FREE, len, &ck);
            if (ck.len != len) {
                x->sji[i]->vtbl->ungetChunk(x->sji[i], SJ_LIN_FREE, &ck);
                for (;;) {
                }
            }
            memset(ck.data, 0, ck.len);
            x->sji[i]->vtbl->putChunk(x->sji[i], SJ_LIN_DATA, &ck);
        }
    }
    x->total_encsmpl = 0;
    x->total_encdtlen = 0;
    x->encpos = 0;
    x->endflag = 0;
    x->stat = 1;
}
