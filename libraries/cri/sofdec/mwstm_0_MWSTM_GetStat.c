// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwstm_0_MWSTM_GetStat.c */
/* CRI Sofdec file stream: its state.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwstm.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/adxstm_ob.h" /* Outbreak's layout */

/* Gives a movie file reader's state, as the ADX disc reader numbers it: 1 stopped, 2 reading, 3 read to the end, 4
   failed. mwsfsvr_StartStream and mwPlyChkSupply ask it while a movie plays.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwstm.c MWSTM_GetStat
int MWSTM_GetStat(AdxStmObj *stm) {
    return ADXSTM_GetStat(stm);
}
