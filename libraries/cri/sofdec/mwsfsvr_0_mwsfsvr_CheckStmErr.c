// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfsvr_0_mwsfsvr_CheckStmErr.c */
/* CRI Sofdec server: file errors of a player.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsvr.c.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */

/* Puts the player in its error state when its file stream or its file list has failed.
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
