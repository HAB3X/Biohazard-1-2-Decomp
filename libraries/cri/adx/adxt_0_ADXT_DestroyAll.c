// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxt_0_ADXT_DestroyAll.c */
/* CRI ADX player: freeing every sound player.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c.
   Words used here: the sound player (ADXT) plays one sound from its start to its end.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_adxt.h"

/* Frees every sound player in use.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxt.c ADXT_DestroyAll
void ADXT_DestroyAll(void) {
    AdxtObj *adxt = adxt_obj;
    int i;

    for (i = ADXT_MAX_OBJ - 1; i >= 0; i--, adxt++) {
        if (adxt->used == 1) {
            ADXT_Destroy(adxt);
        }
    }
}
