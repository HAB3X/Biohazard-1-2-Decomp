// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > adx > adxt_0_ADXT_SetDefKeyString_f1.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names; where Outbreak's name
   differs, a #define line near the top swaps it in. The donor file's other parts are only declared here (named, without
   their code).
   Words used here: a scrambled sound needs its key text to unpack, a guard against copying.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */

#define ADXSJD_SetDefExtString ADX_SetDecodeSteAsMonoSw
#include "cri/adxsjd.h"

/* Sets the key text used for scrambled sounds that have none of their own.
   Games: File 1 only.
   Versions: Japanese. */
// src: DW4 src/cri/adxt.c ADXT_SetDefKeyString (the same bytes as this function, under the donor's name)
void ADXT_SetOutputMono(char *str)  {
    ADXSJD_SetDefExtString(str);
}
