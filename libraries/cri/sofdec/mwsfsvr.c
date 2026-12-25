// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfsvr.c */
/* CRI Sofdec server: starting playback, the vertical sync work and a player's step.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsvr.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define mwsfsvr_cur_ply mwsfd_hn_last
#define mwsfsvr_vsync_cnt mwg_field_no
#define mwsfsvr_vsync_cnt2 mwg_vcnt
#include "cri/sfd_ob.h" /* Outbreak's layout */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */

extern int mwsfsvr_vsync_cnt;
extern volatile int mwsfsvr_vsync_cnt2;    /* match: volatile; without it the second count is shorter */
extern MwsfdPly *mwsfsvr_cur_ply;
extern const char mwply_lnk_err_msg[];

void MWSFD_SetReqSvrBdrHn(MwsfdPly *ply, int sw);
void ADXM_WaitVsync(void);
void SFD_VbIn(void);
void mwsfsvr_SyncStartSst(MwsfdPly *ply);
int MWSFSVM_Unlock(int *flag);
int mwSfdExecDecSvrHndl(MwsfdPly *ply);

/* Makes sure the decoding job (the movie library's regular work, run on its own thread: a job the console runs side by
   side with the game) is not in the middle of a player's work: it asks the job to stay out, waits for the next screen
   refresh (one sixtieth of a second) and checks again, up to 10 times (a sixth of a second). MWSFSVR_CheckForceSvrBdr
   calls it, through mwlSfdSleepDecSvr, when the game stops or pauses a movie and the player asked for this wait.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsvr.c mwsfsvr_ExecForceSvrBdr
void mwsfsvr_ExecForceSvrBdr(MwsfdPly *ply) {
    int i;

    for (i = 0; i < 10; i++) {
        MWSFD_SetReqSvrBdrHn(ply, 1);
        ADXM_WaitVsync();
        MWSFD_SetReqSvrBdrHn(ply, 0);
        if (ply->svrBusy == 0) {
            break;
        }
    }
}

/* Starts a movie playing once its decoder is on standby, ready to start (decoder state 3). It starts the decoder, lifts
   the pause unless the game asked for one, and, when the game queued a second movie to follow straight on (`linkReq`
   1), tells the decoder to join it to the end; if the decoder refuses, it reports an error. mwsfsvr_StartPlayback calls
   it each time the decoding job looks at a player that is getting ready.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsvr.c mwply_CheckPreparedStm (the same bytes as this function, under the donor's name)
void mwsfsvr_StartSfd(MwsfdPly *ply) {
    if (SFD_GetHnStat(ply->sfd) == 3) {
        mwPlySfdStart(ply);
        if (ply->pause == 0) {
            mwSfdPause(ply, 0);
        }
        if (ply->linkReq == 1 && SFD_SetConcatPlay(ply->sfd) != 0) {
            MWSFSVM_Error(mwply_lnk_err_msg);
        }
    }
}

/* Runs at every screen refresh (60 times a second): adds one to the two refresh counts, then gives the movie decoder
   its refresh tick (the beat its clock runs on). A simple lock (a marker only one job can hold) keeps two of these from
   running at once: when the lock is already taken the tick is skipped. MWSFSVR_Vint and MWSFSVR_TimeServer call it.
   Name: from Capcom Fighting Evolution's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsvr.c mwSfdVsync
void mwSfdVsync(void) {
    int *execLock;

    mwsfsvr_vsync_cnt++;
    mwsfsvr_vsync_cnt2++;
    if (mwsfd_init_flag == 1) {
        execLock = &MWSFLIB_GetLibWorkPtr()->execLock;
        if (MWSFSVM_Unlock(execLock) != 0) {
            if (mwsfd_init_flag == 1) {
                SFD_VbIn();
            }
            *execLock = 0;
        }
    }
}

/* Does one round of work for a movie player in use (one round: the work it does each time the decoding job comes back
   to it). First the decoder's part runs (reading data and decoding pictures); then, only while the player's state is
   not 0 (stopped), the player's own part (feeding data, starting playback, noticing the end). Marks are set while each
   part runs so other jobs can tell. Out: 1 when the decoder has more to do straight away, else 0. mwPlyExecSvrHndl
   calls it while a movie plays.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsvr.c mwsfd_ExecSvrHndl
int mwsfd_ExecSvrHndl(MwsfdPly *ply) {
    void *sfd = ply->sfd;
    int used;

    MWSFSVR_SetHnMwplySvrFlg(ply, 1);
    used = ply->used;
    if (used != 1) {
        MWSFSVR_SetHnMwplySvrFlg(ply, 0);
        return 0;
    }
    mwsfsvr_cur_ply = ply;
    MWSFSVR_SetHnSfdSvrFlg(ply, 1);
    SFD_ExecOne(sfd);
    MWSFSVR_SetHnSfdSvrFlg(ply, 0);
    if (ply->stat == 0) {
        ply->execFlg = 0;
    } else {
        ply->execFlg = used;
        mwSfdExecDecSvrHndl(ply);
    }
    MWSFSVR_SetHnMwplySvrFlg(ply, 0);
    return SFD_IsHnSvrWait(sfd) != 1;
}

/* Marks whether the movie library's round (its regular work over all players) is running: 1 while it runs, 0 after.
   MWSFSVR_DecodeServer clears it at the end of each round (its lock test set it to 1 at the start); the library's
   start-up (mwsflib_InitLibWork) also clears it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsvr.c MWSFSVR_SetMwsfdSvrFlg
void MWSFSVR_SetMwsfdSvrFlg(int lock) {
    MWSFLIB_GetLibWorkPtr()->svrLock = lock;
}

/* Asks the decoding job to stay out of a player (`sw` 1), or takes the request back (`sw` 0). The same request is
   written for the whole library too, so while it is up the job leaves every player alone. mwsfsvr_ExecForceSvrBdr and
   mwlSfdSleepDecSvr call it when the game must change a movie safely.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsvr.c MWSFD_SetReqSvrBdrHn
void MWSFD_SetReqSvrBdrHn(MwsfdPly *ply, int sw) {
    MwsfdWork *work = MWSFLIB_GetLibWorkPtr();

    ply->waitingSvr = sw;
    work->waitingSvr = sw;
}

/* Starts a movie playing: together with its add-on sound-track player when the movie player has one, otherwise the
   decoder alone. mwlSfdExecDecSvrPrep and mwsfsvr_StartStream call it when a movie has finished getting ready.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
void mwsfsvr_StartPlayback(MwsfdPly *ply) {
    if (ply->sst.created == 1) {
        mwsfsvr_SyncStartSst(ply);
    } else {
        mwsfsvr_StartSfd(ply);
    }
}
