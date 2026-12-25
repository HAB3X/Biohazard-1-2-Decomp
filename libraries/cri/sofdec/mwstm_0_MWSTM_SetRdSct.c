// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwstm_0_MWSTM_SetRdSct.c */
/* CRI Sofdec file stream: the size of its reads.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwstm.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/adxstm_ob.h" /* Outbreak's layout */

/* Sets the most disc blocks (2,048 bytes each) a movie file reader asks for in one read. With no reader it does
   nothing. Out: always 0. MWSFD_SetRdSct passes the game's value on.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwstm.c MWSTM_SetRdSct
int MWSTM_SetRdSct(AdxStmObj *stm, int nsct) {
    if (stm == 0) {
        return 0;
    }
    ADXSTM_SetReqRdSize(stm, nsct);
    return 0;
}
