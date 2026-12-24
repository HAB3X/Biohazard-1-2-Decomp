// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxt_0_ADXT_IsIbufSafety.c */
/* CRI ADX player: whether the input buffer is full enough.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c.
   Words used here: the sound player (ADXT) plays one sound from its start to its end.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_adxt.h"
#include "cri/adxerrs.h"

extern char E02080836_ADXT_IsIbufSafety_parameter_error[];

/* Says whether a sound player's input area holds enough packed sound that it need not read more yet. Out: 1 when it
   does; 0 when not, or there is no input; -1 with an error report when no player is given.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxt.c ADXT_IsIbufSafety
int ADXT_IsIbufSafety(AdxtObj *adxt) {
    SfdSj *sji;

    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080836_ADXT_IsIbufSafety_parameter_error);
        return -1;
    }
    sji = adxt->sji;
    if (sji != 0) {
        if (sji->vtbl->getNumData(sji, SJ_LIN_DATA) < adxt->minsct << 11) {
            return 0;
        }
        return 1;
    }
    return 0;
}
