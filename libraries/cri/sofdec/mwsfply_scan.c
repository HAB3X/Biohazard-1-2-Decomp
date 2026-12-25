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
   file name (MWSFPLY_ReqStartFname, under its #define name mwply_SetFnameAll), and tells the two hooks that a part of
   the file starts (`ofst`, where; `nsct`, how many 2,048-byte disc blocks; -1 for all). mwPlyStartFname calls it; no
   code in either game calls that.
   Name: from Monster Hunter's symbol table (CRI's own name).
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

/* Stops a movie, its end-to-end joining and its file queue. Movie_StopPlayback and Movie_Destroy call it through the
   player's table of functions, when a movie is stopped or removed. An invalid player is reported as an error.
   Name: from Monster Hunter's symbol table (CRI's own name).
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

/* Pauses a movie or lets it carry on. In: `ply`; `sw`, 1 to pause, 0 to carry on; carrying on when not paused does
   nothing. With the "pause border" setting on, a movie with sound first puts its decoding job to sleep, both to pause
   and to carry on, when decoder setting 6 (the sound switch) is 1 or cannot be read. The player's sound part is paused
   too. An invalid player is reported as an error; a pause the decoder refuses stores error code -310 and is reported.
   Movie_StopAndSilence pauses the movie through the player's table of functions; the library's own start-up steps
   pause and unpause it as a movie begins.
   Name: from Monster Hunter's symbol table (CRI's own name).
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
