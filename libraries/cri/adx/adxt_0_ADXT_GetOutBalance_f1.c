// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > adx > adxt_0_ADXT_GetOutBalance_f1.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   Words used here: the sound player (ADXT) plays one sound from its start to its end.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */

#include "cri/adxrna.h"

extern char E02080871_ADXT_GetOutBalance_parameter_error[];

/* Gives a sound player's left-right balance; 0 with an error report when no player is given. On this console the answer
   is always 0 (the middle): ADXT_SetOutBalance keeps what the sound output reports back, which is always 0. No code in
   File 1 calls it.
   Name: from a Capcom game's symbol table (CRI's own name).
   Games: File 1 only.
   Versions: Japanese. */
// src: DW4 src/cri/adxt.c ADXT_GetOutBalance
int ADXT_GetOutBalance(AdxtObj *adxt)  {
    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080871_ADXT_GetOutBalance_parameter_error);
        return 0;
    }
    return adxt->outbalance;
}
