// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxt_0_ADXT_GetDefPan.c */
/* CRI ADX player: the default pan.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c.
   Words used here: a channel is one track of a sound, such as the left or the right; a header is the short description
   at the front of a sound file (its rate, channels, loop points and so on).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_adxt.h"

/* Gives the left-right position the sound's header asks for, for one channel; -128 ("not set") when there is none.
   No code in either game calls it.
   Name: from Digimon World 4's decomp (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxt.c ADXT_GetDefPan
short ADXT_GetDefPan(AdxtObj *adxt, int ch) {
    return ADXSJD_GetDefPan(adxt->sjd, ch);
}
