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

/* Makes sure the decoding job is not in the middle of a player's work: asks it to stay out and waits a screen
   refresh, up to 10 times, until it has left.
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

/* Starts a movie sounding and showing once its decoder is ready: starts the decoder, lifts the pause unless the game
   asked for one, and switches end-to-end joining on if asked for.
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

/* Runs at every screen refresh: counts it, and gives the movie decoder its refresh signal (the tick its clock runs
   on), unless a call is already in there.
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

/* Does one round of work for a movie player in use: first the decoder's round (decoding pictures), then the player's
   own (feeding data, changing state). Marks are set while each runs so other jobs can tell. Out: whether the decoder
   has more to do right away.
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

/* Marks whether the movie library's round is running.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsvr.c MWSFSVR_SetMwsfdSvrFlg
void MWSFSVR_SetMwsfdSvrFlg(int lock) {
    MWSFLIB_GetLibWorkPtr()->svrLock = lock;
}

/* Asks the decoding job to stay out of a player, or takes the request back.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsvr.c MWSFD_SetReqSvrBdrHn
void MWSFD_SetReqSvrBdrHn(MwsfdPly *ply, int sw) {
    MwsfdWork *work = MWSFLIB_GetLibWorkPtr();

    ply->waitingSvr = sw;
    work->waitingSvr = sw;
}

/* Starts a movie sounding and showing: together with the add-on sound-track player when the movie player has one,
   otherwise the decoder alone.
   Games: Both games.
   Versions: Japanese. */
void mwsfsvr_StartPlayback(MwsfdPly *ply) {
    if (ply->sst.created == 1) {
        mwsfsvr_SyncStartSst(ply);
    } else {
        mwsfsvr_StartSfd(ply);
    }
}
