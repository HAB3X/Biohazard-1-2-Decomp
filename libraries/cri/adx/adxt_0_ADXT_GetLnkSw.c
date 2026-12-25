// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxt_0_ADXT_GetLnkSw.c */
/* CRI ADX player: the seamless link switch.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c.
   Words used here: the sound player (ADXT) plays one sound from its start to its end.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_adxt.h"

/* Gives a sound player's "play files end to end without a gap" switch. No code in either game calls it.
   Name: from a Capcom game's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxt.c ADXT_GetLnkSw
int ADXT_GetLnkSw(AdxtObj *adxt) {
    return adxt->lnkflg;
}
