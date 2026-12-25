// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwstm_0_MWSTM_GetStatRead.c */
/* CRI Sofdec file stream: whether a read is going on.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwstm.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/adxstm_ob.h" /* Outbreak's layout */

/* Says whether a disc read is under way for a movie file reader right now: 1 when one is. mwPlyGetStatRead passes it on
   to the game.
   Name: from Digimon World 4's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwstm.c MWSTM_GetStatRead
int MWSTM_GetStatRead(AdxStmObj *stm) {
    return ADXSTM_GetReadFlg(stm);
}
