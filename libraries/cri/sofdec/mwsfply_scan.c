// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfply_scan.c */
/* CRI Sofdec player: starting a file, stopping and pausing.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfply.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define mwply_SetFnameAll MWSFPLY_ReqStartFname
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "cri/lsc.h"

void mw_sfd_start_ex(MwsfdPly *ply);
void mwply_SetFnameAll(MwsfdPly *ply, char *fname);

/* Does the work of starting a file: stops whatever was playing, restarts the player on its own input ring, notes the
   file name, and asks for the file to be read.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfply.c mwSfdStartFnameSub
void mwSfdStartFnameSub(MwsfdPly *ply, char *fname, int ofst, int nsct) {
    ply->sj = ply->defSj;
    mwSfdStopDec(ply);
    mw_sfd_start_ex(ply);
    mwply_SetFnameAll(ply, fname);
    MWSFSEE_StartFnameSub1(ply, ofst, nsct);
    MWSFSEE_StartFnameSub2(ply, ofst, nsct);
}

extern char D_00220E20[];

/* Stops a movie, its end-to-end joining and its file queue. The game calls it when a movie ends or the player skips
   it. An invalid player is reported as an error.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfply.c mwSfdStop
void mwSfdStop(MwsfdPly *ply) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00220E20 /* "E1122602 mwSfdStop: handle is invalid." */);
        return;
    }
    mwSfdStopDec(ply);
    mwPlyLinkStm(ply, 0);
    ply->nEntry = 0;
    LSC_Stop(ply->lsc);
}

extern char D_00220E48[];
extern char D_00220E70[];
extern char D_00220E98[];
extern char D_00220EA0[];

/* Pauses a movie or lets it carry on. In: `ply`; `sw`, 1 to pause, 0 to carry on. With the "pause at a handover
   point" setting on, a movie with sound first lets the decoding job come to rest, so picture and sound stop
   together. The player's file reading is paused too. An invalid player is reported as an error, as is a pause the
   decoder refuses.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfply.c mwSfdPause
void mwSfdPause(MwsfdPly *ply, int sw) {
    void *sfd;
    int value;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00220E48 /* "E1122604 mwSfdPause; handle is invalid." */);
        return;
    }
    sfd = ply->sfd;
    if (ply->pause == 0 && sw == 0) {
        return;
    }
    if (MWSFD_GetPauseBdr() == 1 && ply->cre.type == 1) {
        if (SFD_GetCond(sfd, 6, &value) == 0) {
            if (value == 1) {
                mwlSfdSleepDecSvr(ply);
            }
        } else {
            mwlSfdSleepDecSvr(ply);
        }
    }
    if (SFD_Pause(sfd, sw) != 0) {
        MWSFLIB_SetErrCode(-310);
        MWSFSVM_Error(D_00220E70 /* "E2007 mwSfdPause; can't pause (%s)" */,
                      sw == 1 ? D_00220E98 /* "ON" */ : D_00220EA0 /* "OFF" */);
    }
    mwsst_Pause(&ply->sst, sw);
    ply->pause = sw;
}
