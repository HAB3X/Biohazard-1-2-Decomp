// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwstm_0_MWSTM_ReqStart.c */
/* CRI Sofdec file stream: starting it.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwstm.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/adxstm_ob.h" /* Outbreak's layout */

/* Asks a movie file reader to start reading. Out: what the ADX disc reader answers, which in this version is always 1.
   mwsfsvr_StartStream calls it when a movie starts.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwstm.c MWSTM_ReqStart
int MWSTM_ReqStart(AdxStmObj *stm) {
    return ADXSTM_Start(stm);
}
