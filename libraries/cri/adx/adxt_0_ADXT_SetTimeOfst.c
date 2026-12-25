// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxt_0_ADXT_SetTimeOfst.c */
/* CRI ADX player: the time offset and the seamless link switch.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c.
   Words used here: the sound player (ADXT) plays one sound from its start to its end.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
/* likely: ADXT_SetLnkSw (high; DW4's handle member and the order of its functions) */
#define ADXT_SetLnkSw set_ADXT_seamless_next_header_scan_flag
#include "cri/cri_adxt.h"

/* Sets a number that is added to a sound player's reported playing time, in sound values (samples). The movie player's
   sound part sets it when a movie jumps to a new place (SFADXT_Seek).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxt.c ADXT_SetTimeOfst
void ADXT_SetTimeOfst(AdxtObj *adxt, int ofst) {
    adxt->time_ofst = ofst;
}

/* Sets a sound player's "play files end to end without a gap" switch. No code in either game calls it.
   Name: from Digimon World 4's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxt.c ADXT_SetLnkSw
void ADXT_SetLnkSw(AdxtObj *adxt, int sw) {
    adxt->lnkflg = sw;
}
