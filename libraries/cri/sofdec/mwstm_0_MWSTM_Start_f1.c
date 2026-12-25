// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > sofdec > mwstm_0_MWSTM_Start_f1.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwstm.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */

#include "cri/adxstm.h"

/* Starts a movie file reader. Out: always 0. No code in File 1 calls it (mwsfsvr_StartStream uses MWSTM_ReqStart
   instead).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 1 only.
   Versions: Japanese. */
// src: DW4 src/cri/mwstm.c MWSTM_Start
int MWSTM_Start(AdxStmObj *stm)  {
    ADXSTM_Start(stm);
    return 0;
}
