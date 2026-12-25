// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxt_0_ADXT_GetIbufRemainTime.c */
/* CRI ADX player: how long the input lasts.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c.
   Words used here: the sound player (ADXT) plays one sound from its start to its end.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_adxt.h"
#include "cri/adxerrs.h"

extern char E02080835_ADXT_GetIbufRemainTime_parameter_error[];

/* Says how many seconds of sound are waiting, still packed, in a sound player's input area (the store that holds sound
   read from the disc but not yet unpacked). It shows whether the disc is keeping up. -1 with an error report when no
   player is given. No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxt.c ADXT_GetIbufRemainTime
float ADXT_GetIbufRemainTime(AdxtObj *adxt) {
    float time;
    int nbyte;
    int nch;

    time = 0.0f;
    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080835_ADXT_GetIbufRemainTime_parameter_error);
        return -1.0f;
    }
    if (ADXT_GetStat(adxt) >= ADXT_STAT_PREP && adxt->sji != 0) {
        nbyte = adxt->sji->vtbl->getNumData(adxt->sji, SJ_LIN_DATA);
        nch = ADXT_GetNumChan(adxt);
        time = (float)(nbyte / (nch * 18) * 32) / (float)ADXT_GetSfreq(adxt);
    }
    return time;
}
