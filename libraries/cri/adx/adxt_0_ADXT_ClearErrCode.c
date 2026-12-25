// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxt_0_ADXT_ClearErrCode.c */
/* CRI ADX player: clearing the error.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c.
   Words used here: the sound player (ADXT) plays one sound from its start to its end.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_adxt.h"
#include "cri/adxerrs.h"

extern char E02080844_ADXT_ClearErrCode_parameter_error[];

/* Clears a sound player's error and the counts behind it. A missing player is reported as an error.
   No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxt.c ADXT_ClearErrCode
void ADXT_ClearErrCode(AdxtObj *adxt) {
    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080844_ADXT_ClearErrCode_parameter_error);
        return;
    }
    adxt->ercode = ADXT_ERR_OK;
    adxt->edecpos = 0;
    adxt->edeccnt = 0;
    adxt->eshrtcnt = 0;
}
