// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > adx > adxt_0_ADXT_GetFmtBps_f1.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   Words used here: a sound value (a sample) is one measurement of the sound wave (tens of thousands make a second); a
   header is the short description at the front of a sound file (its rate, channels, loop points and so on).
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */

#include "cri/adxrna.h"

extern char E02080821_ADXT_GetFmtBps_parameter_error[];

/* Gives how many bits (the 0s and 1s a number is stored as) each sound value takes in the packed sound file; 0 before
   the header (the short description at the front of a sound file) has been read; -1 with an error report when no player
   is given. No code in File 1 calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 1 only.
   Versions: Japanese. */
// src: DW4 src/cri/adxt.c ADXT_GetFmtBps
int ADXT_GetFmtBps(AdxtObj *adxt)  {
    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080821_ADXT_GetFmtBps_parameter_error);
        return -1;
    }
    if (adxt->stat >= ADXT_STAT_PREP) {
        return ADXSJD_GetFmtBps(adxt->sjd);
    }
    return 0;
}
