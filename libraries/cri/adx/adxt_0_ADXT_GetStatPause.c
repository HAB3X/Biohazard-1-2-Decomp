// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxt_0_ADXT_GetStatPause.c */
/* CRI ADX player: whether it is paused.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c.
   Words used here: the sound player (ADXT) plays one sound from its start to its end.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_adxt.h"
#include "cri/adxerrs.h"

extern char E02080847_ADXT_GetStatPause_parameter_error[];

/* Says whether a sound player is paused; 0 with an error report when no player is given. No code in either game calls
   it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxt.c ADXT_GetStatPause
int ADXT_GetStatPause(AdxtObj *adxt) {
    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080847_ADXT_GetStatPause_parameter_error);
        return 0;
    }
    return adxt->pause_flag;
}
