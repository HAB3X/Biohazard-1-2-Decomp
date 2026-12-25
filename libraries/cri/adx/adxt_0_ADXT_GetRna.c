// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxt_0_ADXT_GetRna.c */
/* CRI ADX player: its sound output.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c.
   Words used here: the sound player (ADXT) plays one sound from its start to its end.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_adxt.h"

/* Gives a sound player's sound output: the record of the part that sends the unpacked sound on to the PlayStation 2's
   sound chip. No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxt.c ADXT_GetRna
Ps2Rna *ADXT_GetRna(AdxtObj *adxt) {
    return adxt->rna;
}
