// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxt_0_ADXT_GetNumSmplObuf.c */
/* CRI ADX player: the samples in the output buffer.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c.
   Words used here: a sound value (a sample) is one measurement of the sound wave (tens of thousands make a second); a
   channel is one track of a sound, such as the left or the right; the decoder (unpacker) turns packed sound data back
   into sound values.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_adxt.h"
#include "cri/adxerrs.h"

extern char E02080837_ADXT_GetNumSmplObuf_parameter_error[];

/* Gives how many unpacked sound values (samples, one measurement of the sound wave each) of one channel (the left or
   the right speaker's sound) are waiting to be played; -1 with an error report when no player is given or the channel
   number is below 0. ADXT_GetTimeSfreq2 calls it to work out how far a sound has played.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxt.c ADXT_GetNumSmplObuf
int ADXT_GetNumSmplObuf(AdxtObj *adxt, int ch) {
    SfdSj *sjo;

    if (adxt == 0 || ch < 0) {
        ADXERR_CallErrFunc1(E02080837_ADXT_GetNumSmplObuf_parameter_error);
        return -1;
    }
    sjo = adxt->sjo[ch];
    if (sjo != 0) {
        return sjo->vtbl->getNumData(sjo, SJ_LIN_DATA) / 2;
    }
    return 0;
}
