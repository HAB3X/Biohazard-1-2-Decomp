// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adx_rnaa_2.c */
/* CRI ADX and Sofdec, from fzero-gx-decomp (CC0): src/dol/adx/adx_rnaa.c.
   Words used here: ADX is CRI's way of packing sound to about a quarter of its size.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/types_3.h"

// ADXRNA_SetWavFname: empty in retail (single blr).

/* Does nothing in the released game.
   Games: Both games.
   Versions: Japanese. */
// src: FZERO src/dol/adx/adx_rnaa.c fn_8004ED80 (the same bytes as this function, under the donor's name)
void ADXRNA_SetWavFname(void) {
}
