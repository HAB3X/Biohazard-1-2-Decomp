// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwstm_0_MWSTM_GetFlowLimit.c */
/* CRI Sofdec file stream: reading its limits.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwstm.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/adxstm_ob.h" /* Outbreak's layout */

/* Gives a movie file reader's two limits in bytes: a read starts when the pipe's data falls below the first, and
   takes at most the second.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwstm.c MWSTM_GetFlowLimit
void MWSTM_GetFlowLimit(AdxStmObj *stm, int *min, int *max) {
    ADXSTM_GetBufSize(stm, min, max);
}
