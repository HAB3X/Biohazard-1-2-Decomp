// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwplyprm_0_MWSFD_SetFlowLimit.c */
/* CRI Sofdec player: setting how little data may be left before reading goes on.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwplyprm.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_mwsfd.h"

/* Sets, in bytes, how low a movie player's stock of data may fall before reading carries on. The low mark goes to its
   file reader and its file queue; `cap`, the most one read takes, goes to the file reader only. MWSFPLY_SetFlowLimit
   calls it when the game makes a movie player and when a movie starts.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwplyprm.c MWSFD_SetFlowLimit
void MWSFD_SetFlowLimit(MwsfdPly *ply, int limit, int cap) {
    MWSTM_SetFlowLimit(ply->stm, limit, cap);
    MWSFLSC_SetFlowLimit(ply, limit);
}
