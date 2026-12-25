// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwplyprm_0_MWSFD_IsEnableHndl.c */
/* CRI Sofdec player: checking a handle.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwplyprm.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_mwsfd.h"

/* Says whether a movie player record is in use. Out: not 0 when it is; 0 for none or a free one. Nearly every movie
   player function asks it first, and reports an error when the answer is 0.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwplyprm.c MWSFD_IsEnableHndl
int MWSFD_IsEnableHndl(MwsfdPly *ply) {
    int used = 0;

    if (ply != 0) {
        used = ply->used;
    }
    return used;
}
