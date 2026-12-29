// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwstm_0_MWSTM_SetTrSct.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwstm.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md. */

#include "cri/adxstm.h"
#include "cri/cri_mwsfd.h"

/* Would set how many disc blocks a movie file reader passes on at a time; in this version of the library the step is
   empty (the disc reader has no such setting). Out: always 0. MWSFD_SetTrSct calls it.
   Name: from Monster Hunter's symbol table (CRI's own name). */
// src: DW4 src/cri/mwstm.c MWSTM_SetTrSct
int MWSTM_SetTrSct(AdxStmObj *stm)  {
    return 0;
}
