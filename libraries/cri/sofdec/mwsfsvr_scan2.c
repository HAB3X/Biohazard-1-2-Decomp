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

/* A playing movie player's part of the round. When the game had joined a second movie on (end-to-end joining,
   `linkPrev` 1) and the file queue (the list of movie files waiting to be read) is now empty, it tells the decoder no
   more data is coming, reporting an error if the decoder will not take that. When the decoder says the movie has ended
   (decoder state 6), the player is marked ended (player state 3). mwSfdExecDecSvrHndl calls it on each round while a
   movie plays (player state 2).
   Name: from Monster Hunter's symbol table (CRI's own name).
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

/* The movie library's screen-refresh work: takes the time-keeping lock (CRI's lock kind for clock work), runs the
   refresh tick (mwSfdVsync: counts the refresh and moves the decoder's clock on by one sixtieth of a second) and gives
   the lock back. Out: always 0. MWSFSVR_VsyncThrdProc runs it after each screen refresh, or MWSFSVR_MainThrdProc on
   each main-loop turn when the sound manager has no threads of its own.
   Name: from Capcom Fighting Evolution's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsvr.c MWSFSVR_TimeServer
int MWSFSVR_TimeServer(void *obj) {
    int lock = MWSFSVM_LockSync();

    mwSfdVsync();
    mwsfsvr_VsyncEnd((void *)lock);
    return 0;
}
