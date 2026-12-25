// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxt_0_ADXT_GetFilter.c */
/* CRI ADX player: the filter setting, which this version has no code for.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c.
   Words used here: the sound player (ADXT) plays one sound from its start to its end.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_adxt.h"

/* Would give a sound player's filter settings (a filter cuts high or low tones out of a sound); this version has no
   filter and does nothing. No code in either game calls it. The source tag below names a different function: the
   donor's function whose code is the same as this one's.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxt.c ADXT_GetSurround (the same bytes as this function, under the donor's name)
void ADXT_GetFilter(AdxtObj *adxt, int *coff, int *q) {
}
