// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > adx > adxt_0_ADXT_SetDefKeyString_f1.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names; where Outbreak's name
   differs, a #define line near the top swaps it in. The donor file's other parts are only declared here (named, without
   their code).
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */

#define ADXSJD_SetDefExtString ADX_SetDecodeSteAsMonoSw
#include "cri/adxsjd.h"

/* Sets whether stereo sounds play in mono (one sound from both speakers): it passes the switch on to
   ADX_SetDecodeSteAsMonoSw (the #define line above gives that function its name here; the donor's name for it is
   ADXSJD_SetDefExtString). In: 1 for mono, 0 for stereo. The game calls it when the player picks Stereo or Mono in the
   OPTIONS menu (apply_stereo_mono_option).
   The donor's function at this place, ADXT_SetDefKeyString, compiles to the same bytes: both pass one value straight on
   to one other function. The C keeps the donor's text type for the value; the bytes are the same.
   Name: from Monster Hunter's symbol table (CRI's own name); four other Capcom games' symbol tables give it the same
   name.
   Games: File 1 only.
   Versions: Japanese. */
// src: DW4 src/cri/adxt.c ADXT_SetDefKeyString (the same bytes as this function, under the donor's name)
void ADXT_SetOutputMono(char *str)  {
    ADXSJD_SetDefExtString(str);
}
