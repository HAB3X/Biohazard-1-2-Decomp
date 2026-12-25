// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfsvr_scan4.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsvr.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#define MWSFSEE_ChkSupply func_0015F7F8
#define mwlSfdExecDecSvrPlaying func_00163930
#define mwply_UpdateStat func_00163628
#define mwsfd_CheckFsErr func_00163A30
#ifdef VERSION_F2   /* File 2's names for these */
#define func_00163628 mwlSfdExecDecSvrPrep
#endif
#ifdef VERSION_F2   /* File 2's names for these */
#define func_00163930 mwlSfdExecDecSvrPlaying
#endif
#include "cri/sfd_ob.h" /* Outbreak's layout */
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "cri/mwply_ob.h" /* Outbreak's layout of the player handle */
#include "cri/mwply.h"
#include "cri/cri_mwsfd.h"
#include "cri/sj.h"
#include "cri/string_2.h"
#include "cri/sfd.h"
#include "cri/adx_ps2.h"
#include "cri/lsc.h"
#include "cri/svm.h"
#include "libc/newlib_stdio.h"
#ifdef VERSION_F2   /* File 2's names for these */
#define func_00163A30 mwsfd_CheckFsErr
#define func_0015F7F8 MWSFSEE_ChkSupply
#endif

void mwply_UpdateStat(MwsfdPly *ply);

void mwlSfdExecDecSvrPlaying(MwsfdPly *ply);

void mwsfd_CheckFsErr(MwsfdPly *ply);

/* A movie player's own part of the round, by the player's state: while getting ready (state 1) it starts the movie when
   it can (mwlSfdExecDecSvrPrep); while playing (state 2) it watches for the end (mwlSfdExecDecSvrPlaying); stopped (0),
   ended (3) and failed (4) need nothing. Then, whatever the state, it checks for disc errors and keeps the decoder fed.
   Out: always 0. mwsfd_ExecSvrHndl calls it on each round while a movie plays.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsvr.c mwSfdExecDecSvrHndl
int mwSfdExecDecSvrHndl(MwsfdPly *ply)  {
    switch (ply->stat) {
    case 1:
        mwply_UpdateStat(ply);
        break;
    case 2:
        mwlSfdExecDecSvrPlaying(ply);
        break;
    case 0:
    case 3:
    case 4:
    default:
        break;
    }
    mwsfd_CheckFsErr(ply);
    MWSFSEE_ChkSupply(ply);
    return 0;
}

extern char mwply_lnk_err_msg[];
extern char D_00222150[];
int SFD_GetHnStat(void *sfd);
int mwsst_GetStat(MwsfdSst *sst);
void mwsst_Pause(MwsfdSst *sst, int on);
void mwSfdPause(MwsfdPly *ply, int on);
int SFD_SetConcatPlay(void *sfd);
void mwsfsvr_SyncStartSst(MwsfdPly *ply);
int mwsfsvr_StartStream(MwsfdPly *ply);

/* Starts a movie together with its add-on sound-track player. Once the decoder is on standby (decoder state 3) and the
   sound-track player is ready too (its state 2) or has no data waiting, it starts the decoder and lifts the pause
   unless the game asked for one. When the game queued a second movie to follow straight on (`linkReq` 1), it tells the
   decoder to join it to the end, reporting an error if the decoder refuses. Last it lifts the sound-track player's
   pause too, unless the game asked for one. mwsfsvr_StartPlayback calls it for a player that has an add-on sound-track
   player.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsvr.c mwply_CheckPreparedSst (the same bytes as this function, under the donor's name)
void mwsfsvr_SyncStartSst(MwsfdPly *ply) {
    MwsfdSst *sst = &ply->sst;
    int st = SFD_GetHnStat(ply->sfd);
    int sstStat = mwsst_GetStat(sst);

    if (st == 3) {
        if (sstStat == 2 || sst->sj->vtbl->getNumData(sst->sj, 1) == 0) {
            mwPlySfdStart(ply);
            if (ply->pause == 0) {
                mwSfdPause(ply, 0);
            }
            if (ply->linkReq == 1 && SFD_SetConcatPlay(ply->sfd) != 0) {
                MWSFSVM_Error(mwply_lnk_err_msg);
            }
            if (ply->pause == 0) {
                mwsst_Pause(sst, 0);
            }
        }
    }
}

/* Starts reading a player's movie file from the disc: empties the input pipe, points the file reader at the file's
   stretch (counted in 2,048-byte disc blocks), starts it and plugs the pipe into the decoder (MWSFCRE_SetSupplySj).
   Out: 1 when started. -1 straight away, doing nothing, when the reader is still busy reading (reader state 2). -1 also
   when the reader will not start: the player is then marked failed (state 4), the library's error code is set to -102
   and "E211141 MWSTM_ReqStart: can't start" is reported with the file's name; but MWSTM_ReqStart always answers 1 in
   this version, so that branch never runs. mwlSfdExecDecSvrPrep calls it when the game has asked for a file to be
   played.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsvr.c mwsfsvr_StartStm (the same bytes as this function, under the donor's name)
int mwsfsvr_StartStream(MwsfdPly *ply) {
    SfdSj *sj;

    if (MWSTM_GetStat(ply->stm) == 2) {
        return -1;
    }
    sj = ply->sj;
    if (sj != 0) {
        sj->vtbl->reset(sj);
    }
    MWSTM_SetFileRange(ply->stm, ply->fname, ply->stmDir, ply->stmOfst, ply->stmNsct);
    if (MWSTM_ReqStart(ply->stm) == -1) {
        ply->stat = 4;
        MWSFLIB_SetErrCode(-102);
        MWSFSVM_Error(D_00222150, ply->fname);
        ply->stmReq = 0;
        return -1;
    }
    MWSFCRE_SetSupplySj(ply);
    return 1;
}

int MWSFSVM_Lock(void);
void mwsfsvr_UnlockEtc(int lock);
void mwsfsvr_StartPlayback(MwsfdPly *ply);

/* A movie player's part of the round while it is getting ready (player state 1). When a file read was asked for, it
   starts it, holding CRI's library lock (a marker only one job can hold at a time) so no other job changes the
   library's records meanwhile. Then it starts the movie once the decoder is on standby, and marks the player playing
   (state 2) when the decoder is playing (decoder state 4) or has already ended (decoder state 6): a movie that ends
   while still getting ready also passes through playing, where mwlSfdExecDecSvrPlaying marks it ended.
   mwSfdExecDecSvrHndl calls it on each round while the player gets ready.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: GODHAND src/cod/00348d58.c mwlSfdExecDecSvrPrep
void mwlSfdExecDecSvrPrep(MwsfdPly *ply) {
    int pending = ply->stmReq;
    void *sfd = ply->sfd;
    int lock;
    int stat;

    if (pending == 1) {
        lock = MWSFSVM_Lock();
        if (mwsfsvr_StartStream(ply) == pending) {
            ply->stmReq = 0;
        }
        mwsfsvr_UnlockEtc(lock);
    }
    mwsfsvr_StartPlayback(ply);
    stat = SFD_GetHnStat(sfd);
    if (stat == 4 || stat == 6) {
        ply->stat = 2;
    }
}
