// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxt_0_ADXT_IsCompleted.c */
/* CRI ADX player: whether the sound is over.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c.
   Words used here: the sound player (ADXT) plays one sound from its start to its end.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_adxt.h"
#include "cri/adxerrs.h"

extern char E02080802_ADXT_IsCompleted_parameter_error[];

/* Says whether a sound player's sound has been played right to its end. -1 with an error report when no player is
   given. No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxt.c ADXT_IsCompleted
int ADXT_IsCompleted(AdxtObj *adxt) {
    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080802_ADXT_IsCompleted_parameter_error);
        return -1;
    }
    return adxt->stat == ADXT_STAT_PLAYEND;
}
