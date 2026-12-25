// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > adx_rnaa_3.c */
/* CRI ADX and Sofdec, from fzero-gx-decomp (CC0): src/dol/adx/adx_rnaa.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/types_3.h"

// CFT_Ycc420plnToYcc422pix2UserTable: empty in the released game (its only instruction is the return).

/* Would turn a picture from one brightness-and-colour layout into another through a table the caller gives: from
   "planes" (all the brightness values together, then the colour values) into dots stored in pairs that share one colour
   value. It is empty in this build, so it does nothing. Runs when the picture converter is given a colour table for
   that change (sfxcnv_CallYcc420plnToYuv422).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: FZERO src/dol/adx/adx_rnaa.c fn_8004ED80 (the same bytes as this function, under the donor's name)
void CFT_Ycc420plnToYcc422pix2UserTable(void) {
}
