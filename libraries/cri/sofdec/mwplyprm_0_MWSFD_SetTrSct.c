// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwplyprm_0_MWSFD_SetTrSct.c */
/* CRI Sofdec player: sectors per transfer.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwplyprm.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#ifdef VERSION_F2   /* File 2's names for these */
#define MWSTM_SetTrSct func_00164108
#endif
#include "cri/cri_mwsfd.h"

/* Asks the movie player's file reader to set how many disc blocks it moves at a time. It takes no number: it only
   hands over the reader, and the reader's own version does nothing with it. Out: 0. No code in either game calls
   it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwplyprm.c MWSFD_SetTrSct
int MWSFD_SetTrSct(MwsfdPly *ply) {
    return MWSTM_SetTrSct(ply->stm);
}
