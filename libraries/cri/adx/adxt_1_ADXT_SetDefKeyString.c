// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxt_1_ADXT_SetDefKeyString.c */
/* CRI ADX player: the default key text.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c.
   Words used here: a scrambled sound needs its key text to unpack, a guard against copying.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_adxt.h"

/* Sets the key text used for scrambled sounds that have none of their own.
   Games: Both games; File 1 also has its own copy in adxt_0_ADXT_SetDefKeyString_f1.c.
   Versions: Japanese. */
// src: DW4 src/cri/adxt.c ADXT_SetDefKeyString
void ADXT_SetDefKeyString(char *str) {
    ADXSJD_SetDefExtString(str);
}
