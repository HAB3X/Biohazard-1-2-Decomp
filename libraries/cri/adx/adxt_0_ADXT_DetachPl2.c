// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxt_0_ADXT_DetachPl2.c */
/* CRI ADX player: the Pro Logic II part.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c.
   Words used here: the sound player (ADXT) plays one sound from its start to its end.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_adxt.h"

/* Takes the surround-sound (Pro Logic II) part off a sound player, when that part is installed.
   ADXT_Destroy calls it when a sound player is freed.
   Name: from Digimon World 4's decomp (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxt.c ADXT_DetachPl2
void ADXT_DetachPl2(AdxtObj *adxt) {
    if (adxt_detach_pl2 != 0) {
        adxt_detach_pl2(adxt);
    }
}
