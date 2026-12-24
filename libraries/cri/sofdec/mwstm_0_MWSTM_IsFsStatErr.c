// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwstm_0_MWSTM_IsFsStatErr.c */
/* CRI Sofdec file stream: whether it has failed.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwstm.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/adxstm_ob.h" /* Outbreak's layout */

/* Says whether a movie file reader has failed. Out: 1 when it has.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwstm.c MWSTM_IsFsStatErr
int MWSTM_IsFsStatErr(AdxStmObj *stm) {
    return ADXSTM_GetStat(stm) == ADXSTM_STAT_ERROR;
}
