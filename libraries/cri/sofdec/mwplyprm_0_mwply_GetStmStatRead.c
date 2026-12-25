// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwplyprm_0_mwply_GetStmStatRead.c */
/* CRI Sofdec player: whether a read is running.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwplyprm.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/lsc.h"
#include "cri/cri_mwsfd.h"

/* Says whether a disc read is under way for a movie player right now, through its own reader or its file queue's; 0
   when it has neither. No code in either game calls it.
   Name: from Capcom Fighting Evolution's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwplyprm.c mwPlyGetStatRead
int mwPlyGetStatRead(MwsfdPly *ply) {
    void *stm;
    struct LscObj *lsc;

    if (ply == 0) {
        return 0;
    }
    stm = ply->stm;
    lsc = ply->lsc;
    if (stm == 0) {
        if (lsc == 0) {
            return 0;
        }
        return lsc->stm ? MWSTM_GetStatRead(lsc->stm) : 0;
    }
    return MWSTM_GetStatRead(stm);
}
