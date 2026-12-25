// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxt_0_ADXT_SetWaitPlayStart.c */
/* CRI ADX player: making it wait before it plays.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c.
   Words used here: the sound player (ADXT) plays one sound from its start to its end.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_adxt.h"
#include "cri/adxerrs.h"

extern char E02080830_ADXT_SetWaitPlayStart_parameter_error[];

/* Sets whether a sound player, once ready, waits to be told before it starts sounding. Used to start sound and picture
   together. A missing player is reported as an error.
   Games: Both games; File 2 also has its own copy in adxt_0_ADXT_SetWaitPlayStart_f2.c.
   Versions: Japanese. */
// src: DW4 src/cri/adxt.c ADXT_SetWaitPlayStart
void ADXT_SetWaitPlayStart(AdxtObj *adxt, int flg) {
    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080830_ADXT_SetWaitPlayStart_parameter_error);
        return;
    }
    adxt->pstwait_flag = flg;
}
