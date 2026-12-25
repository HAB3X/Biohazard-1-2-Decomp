// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfsvr_0_mwsfsvr_CheckStmErr.c */
/* CRI Sofdec server: file errors of a player.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsvr.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */

/* Marks a movie player as failed (state 4) when its file reader or its file queue says a disc read could not be done.
   mwSfdExecDecSvrHndl calls it on each round while a movie plays.
   Name: from Capcom Fighting Evolution's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsvr.c mwsfd_CheckFsErr
void mwsfd_CheckFsErr(MwsfdPly *ply) {
    void *stm = ply->stm;
    struct LscObj *lsc;

    if (stm != 0 && MWSTM_IsFsStatErr(stm) != 0) {
        ply->stat = 4;
    }
    lsc = ply->lsc;
    if (lsc != 0 && MWSFLSC_IsFsStatErr(lsc) == 1) {
        ply->stat = 4;
    }
}
