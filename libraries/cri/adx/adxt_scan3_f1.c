// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > adx > adxt_scan3_f1.c */
/* CRI ADX player: silence.
   Words used here: ADX is CRI's way of packing sound to about a quarter of its size; a sound value (a sample) is one
   measurement of the sound wave (tens of thousands make a second); a channel is one track of a sound, such as the left
   or the right; the sound player (ADXT) plays one sound from its start to its end.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */
#include "cri/cri_adxt.h"
#include "cri/string_2.h"

#ifndef VERSION_F2    /* File 2 builds it from its own file */
/* Puts silent ADX blocks into a sound player's input, to fill a gap in a movie's sound. An ADX block is 18 bytes for 32
   sound values (samples) of one channel; all zeros is silence. The input is a ring: its free room may run to the end of
   the store and go on again at the start, so the room comes in up to two pieces and the work is done in two goes. In:
   `adxt`, the sound player; `nch`, how many channels (1 mono, 2 stereo); `nsmpl`, how many sound values of silence.
   Out: how many sound values of silence went in. The movie player's sound part calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 1 only.
   Versions: Japanese. */
// src: DW4 src/cri/adxt.c ADXT_InsertSilence
int ADXT_InsertSilence(AdxtObj *adxt, int nch, int nsmpl) {
    SfdSj *sj;
    SfdSjChunk ck;
    SfdSjChunk rest;
    int flen;
    int total;
    int done;
    int n;
    int nblk;

    sj = adxt->sji;
    if (sj == 0) {
        return 0;
    }
    nblk = nsmpl / 32;
    flen = nch * 18;
    total = nblk * flen;
    done = 0;
    sj->vtbl->getChunk(sj, SJ_LIN_FREE, total, &ck);
    n = ck.len / flen * flen;
    memset(ck.data, 0, n);
    SJ_SplitChunk(&ck, n, &ck, &rest);
    sj->vtbl->putChunk(sj, SJ_LIN_DATA, &ck);
    sj->vtbl->ungetChunk(sj, SJ_LIN_FREE, &rest);
    done += n;
    sj->vtbl->getChunk(sj, SJ_LIN_FREE, total - done, &ck);
    n = ck.len / flen * flen;
    memset(ck.data, 0, n);
    SJ_SplitChunk(&ck, n, &ck, &rest);
    sj->vtbl->putChunk(sj, SJ_LIN_DATA, &ck);
    sj->vtbl->ungetChunk(sj, SJ_LIN_FREE, &rest);
    done += n;
    return done / flen * 32;
}
#endif
