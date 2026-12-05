// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwplyprm.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "dw4/cri/mwply.h"
#include "dw4/cri/lsc.h"
#include "dw4/cri/cri_mwsfd.h"
#include "dw4/cri/sfd.h"

/* The read status of the player's file stream, or else of the stream of its link stream controller;
 * 0 without a handle or a stream. */
// src: DW4 src/cri/mwplyprm.c mwply_GetStmStatRead
int mwply_GetStmStatRead(MwsfdPly *ply)  {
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
