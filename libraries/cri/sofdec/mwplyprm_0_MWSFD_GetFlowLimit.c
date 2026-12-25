// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwplyprm_0_MWSFD_GetFlowLimit.c */
/* CRI Sofdec player: how little data may be left before reading goes on.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwplyprm.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_mwsfd.h"

/* Gives, in bytes, how low a movie player's stock of data may fall before its file reader reads more, and the most
   one read takes. No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwplyprm.c MWSFD_GetFlowLimit
void MWSFD_GetFlowLimit(MwsfdPly *ply, int *limit, int *cap) {
    MWSTM_GetFlowLimit(ply->stm, limit, cap);
}
