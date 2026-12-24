// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwplyprm_0_MWSFD_SetFlowLimit.c */
/* CRI Sofdec player: setting how little data may be left before reading goes on.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwplyprm.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_mwsfd.h"

/* Sets how low a movie player's stock of data may fall before reading carries on, in its file reader and in its file
   queue.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwplyprm.c MWSFD_SetFlowLimit
void MWSFD_SetFlowLimit(MwsfdPly *ply, int limit, int cap) {
    MWSTM_SetFlowLimit(ply->stm, limit, cap);
    MWSFLSC_SetFlowLimit(ply, limit);
}
