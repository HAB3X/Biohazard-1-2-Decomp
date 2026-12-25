// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwstm_1.c */
/* CRI Sofdec file stream: its server step and stopping it.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwstm.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/adxstm_ob.h" /* Outbreak's layout */

/* The movie file reader's round (its regular work). It does nothing: the ADX sound library's own regular work runs the
   file readers. No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwstm.c MWSTM_ExecServer
void MWSTM_ExecServer(void) {
}

/* Asks a movie file reader to stop and let its file go, without waiting for either. mwSfdStopDec calls it when the game
   stops a movie.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwstm.c MWSTM_ReqStop
void MWSTM_ReqStop(AdxStmObj *stm) {
    ADXSTM_StopNw(stm);
    ADXSTM_ReleaseFileNw(stm);
}
