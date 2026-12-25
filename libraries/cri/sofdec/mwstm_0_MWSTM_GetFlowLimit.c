// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwstm_0_MWSTM_GetFlowLimit.c */
/* CRI Sofdec file stream: reading its limits.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwstm.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/adxstm_ob.h" /* Outbreak's layout */

/* Gives a movie file reader's two limits in bytes: a new disc read starts when the data waiting in its pipe falls below
   the first (`min`), and one read fetches at most the second (`max`). MWSFD_GetFlowLimit passes it on to the game.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwstm.c MWSTM_GetFlowLimit
void MWSTM_GetFlowLimit(AdxStmObj *stm, int *min, int *max) {
    ADXSTM_GetBufSize(stm, min, max);
}
