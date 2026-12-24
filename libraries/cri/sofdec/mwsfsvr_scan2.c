// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfsvr_scan2.c */
/* CRI Sofdec server: the step of a playing player, and the vertical sync step.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsvr.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfd_ob.h" /* Outbreak's layout */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "cri/lsc.h"

extern char D_00222180[];

void mwsfsvr_VsyncEnd(void *obj);
void mwSfdVsync(void);
int MWSFSVM_LockSync(void);

/* A playing movie player's part of the round. After end-to-end joining was switched off, it tells the decoder no
   more data is coming once the file queue is empty. When the decoder reports the end, the player is marked "ended".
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

/* Runs the screen-refresh tick with the time-keeping lock held. Out: 0.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsvr.c MWSFSVR_TimeServer
int MWSFSVR_TimeServer(void *obj) {
    int lock = MWSFSVM_LockSync();

    mwSfdVsync();
    mwsfsvr_VsyncEnd((void *)lock);
    return 0;
}
