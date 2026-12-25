// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxt_0_ADXT_GetDataId.c */
/* CRI ADX player: the data ID.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c.
   Words used here: a header is the short description at the front of a sound file (its rate, channels, loop points and
   so on); the sound player (ADXT) plays one sound from its start to its end.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_adxt.h"

/* Gives the identity text in a sound player's sound header; 0 when there is none.
   No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxt.c ADXT_GetDataId
char *ADXT_GetDataId(AdxtObj *adxt) {
    return ADXSJD_GetDataId(adxt->sjd);
}
