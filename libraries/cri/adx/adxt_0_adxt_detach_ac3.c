// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxt_0_adxt_detach_ac3.c */
/* CRI ADX player: the AC-3 part.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c.
   Words used here: AHX and AC-3 are two other ways of packing sound (AHX mostly for speech, AC-3 for surround sound);
   the sound player (ADXT) plays one sound from its start to its end.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_adxt.h"

extern AdxtHookFunc adxt_detach_mpa;

/* Takes the AC-3 part (a Dolby surround sound format) off a sound player, when a remover for it is installed. The
   sound player's shut-down runs it.
   @bug: it runs the remover kept in adxt_detach_mpa, the MPEG sound part's, as CRI's own code does (DW4's copy is the
   same). In File 2 that remover is empty (0), so nothing runs.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxt.c adxt_detach_ac3
void adxt_detach_ac3(AdxtObj *adxt) {
    if (adxt_detach_mpa != 0) {
        adxt_detach_mpa(adxt);
    }
}
