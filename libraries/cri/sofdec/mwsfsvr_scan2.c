// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfsvr_scan2.c */
/* CRI Sofdec server: the step of a playing player, and the vertical sync step.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsvr.c.
   Games: Both games. Versions: Japanese. */
#include "cri/sfd_ob.h" /* Outbreak's layout */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "cri/lsc.h"

extern char D_00222180[];

void mwsfsvr_VsyncEnd(void *obj);
void mwSfdVsync(void);
int MWSFSVM_LockSync(void);

/* The server's step for a playing player: after the link switch went off, ends the supply once the file list is empty,
   and marks the player as ended when Sofdec is.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsvr.c mwlSfdExecDecSvrPlaying
void mwlSfdExecDecSvrPlaying(MwsfdPly *ply) {
    void *sfd = ply->sfd;

    if (ply->linkPrev == 1) {
        if (LSC_GetNumStm(ply->lsc) == 0) {
            if (SFD_TermSupply(sfd) != 0) {
                MWSFSVM_Error(D_00222180 /* "E99072102 mwlSfdExecDecSvrPlaying: can't term" */);
            }
            ply->linkPrev = 0;
        }
    }
    if (SFD_GetHnStat(sfd) == 6) {
        ply->stat = 3;
    }
}

/* The vertical sync step, under the sync lock.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsvr.c MWSFSVR_TimeServer
int MWSFSVR_TimeServer(void *obj) {
    int lock = MWSFSVM_LockSync();

    mwSfdVsync();
    mwsfsvr_VsyncEnd((void *)lock);
    return 0;
}
