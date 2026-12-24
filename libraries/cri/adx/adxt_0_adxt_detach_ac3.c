// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxt_0_adxt_detach_ac3.c */
/* CRI ADX player: the AC-3 part.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_adxt.h"

extern AdxtHookFunc adxt_detach_mpa;

/* Takes the AC-3 part off a sound player, when that part is installed.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxt.c adxt_detach_ac3
void adxt_detach_ac3(AdxtObj *adxt) {
    if (adxt_detach_mpa != 0) {
        adxt_detach_mpa(adxt);
    }
}
