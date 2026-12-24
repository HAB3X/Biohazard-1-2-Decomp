// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwplyprm_scan2.c */
/* CRI Sofdec player: skipping B pictures.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwplyprm.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */

extern char D_00221020[];

/* Sets whether in-between pictures may be skipped when time is short (mode 1 allows it). An invalid player is
   reported as an error.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwplyprm.c mwPlySetBpicSkip
void mwPlySetBpicSkip(MwsfdPly *ply, int mode) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00221020 /* "E1122628: mwPlySetBpicSkip: handle is invalid." */);
        return;
    }
    SFD_SetCond(ply->sfd, 4, mode != 1);
}

