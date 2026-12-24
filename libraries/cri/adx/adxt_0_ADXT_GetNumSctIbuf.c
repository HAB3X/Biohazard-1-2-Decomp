// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxt_0_ADXT_GetNumSctIbuf.c */
/* CRI ADX player: the sectors in the input buffer.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c.
   Words used here: the sound player (ADXT) plays one sound from its start to its end.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_adxt.h"
#include "cri/adxerrs.h"

extern char E02080834_ADXT_GetNumSctIbuf_parameter_error[];

/* Gives how many whole 2,048-byte blocks of packed data are waiting in a sound player's input area; -1 with an error
   report when no player is given.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxt.c ADXT_GetNumSctIbuf
int ADXT_GetNumSctIbuf(AdxtObj *adxt) {
    SfdSj *sji;

    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080834_ADXT_GetNumSctIbuf_parameter_error);
        return -1;
    }
    sji = adxt->sji;
    if (sji != 0) {
        return sji->vtbl->getNumData(sji, SJ_LIN_DATA) / ADXT_SCT_LEN;
    }
    return 0;
}
