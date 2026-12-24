// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxt_scan.c */
/* CRI ADX player: when it reads more of the file.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c.
   Words used here: a channel is one track of a sound, such as the left or the right; the sound player (ADXT) plays one
   sound from its start to its end.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_adxt.h"
#include "cri/adxerrs.h"

extern char E02080839_ADXT_SetReloadSct_parameter_error[];
extern char E02080838_ADXT_SetReloadTime_parameter_error[];

/* Sets how low a sound player lets its stock of packed sound fall before reading more from the disc, given as
   seconds of sound. In: `adxt`; `time`; `nch`, `sfreq`, the sound's channels and sampling rate. The limit is the
   whole input area at most. A missing player is reported as an error.
   Games: Both games.
   Versions: Japanese. */
void ADXT_SetReloadTime(AdxtObj *adxt, float time, int nch, int sfreq) {
    int nsct;

    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080838_ADXT_SetReloadTime_parameter_error);
        return;
    }
    nsct = (int)(time * sfreq) / 32 * nch * 18 / 2048;
    adxt->minsct = nsct < adxt->maxsct ? nsct : adxt->maxsct;
}

/* Sets how low a sound player lets its stock of packed sound fall before reading more, in 2,048-byte blocks. A missing
   player is reported as an error.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxt.c ADXT_SetReloadSct
void ADXT_SetReloadSct(AdxtObj *adxt, int minsct) {
    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080839_ADXT_SetReloadSct_parameter_error);
        return;
    }
    adxt->minsct = minsct;
}
