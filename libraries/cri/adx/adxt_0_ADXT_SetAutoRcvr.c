// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxt_0_ADXT_SetAutoRcvr.c */
/* CRI ADX player: what it does after an error.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c.
   Words used here: the sound player (ADXT) plays one sound from its start to its end.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_adxt.h"

/* Sets what a sound player does by itself after an error: nothing, stop, or try to carry on. The game's sound code sets
   it when it sets up its music and voice streams (init_audio_streams); the movie player's sound part sets it when it
   makes a player.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxt.c ADXT_SetAutoRcvr
void ADXT_SetAutoRcvr(AdxtObj *adxt, int rmode) {
    adxt->autorcvr = rmode;
}
