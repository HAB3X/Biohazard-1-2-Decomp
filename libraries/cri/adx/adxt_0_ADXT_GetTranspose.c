// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxt_0_ADXT_GetTranspose.c */
/* CRI ADX player: the transpose setting, which this version has no code for.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c.
   Words used here: the sound player (ADXT) plays one sound from its start to its end.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_adxt.h"

/* Would give a sound player's pitch-shift settings; this version cannot shift pitch and does nothing. The sound server
   calls it when a sound's header has been read.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxt.c ADXT_GetTranspose
void ADXT_GetTranspose(AdxtObj *adxt, int *fxch, int *fxlev) {
}
