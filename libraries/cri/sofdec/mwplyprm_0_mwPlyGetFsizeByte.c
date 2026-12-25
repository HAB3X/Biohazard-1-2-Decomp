// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwplyprm_0_mwPlyGetFsizeByte.c */
/* CRI Sofdec player: the movie file's size.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwplyprm.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_mwsfd.h"

/* Gives the size of a movie player's file in bytes; 0 when it has no file reader. No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwplyprm.c mwPlyGetFsizeByte
int mwPlyGetFsizeByte(MwsfdPly *ply) {
    int len;
    void *stm = ply->stm;

    if (stm == 0) {
        return 0;
    }
    MWSTM_GetFsizeByte(stm, &len);
    return len;
}
