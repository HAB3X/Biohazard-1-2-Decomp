// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwplyprm.c */
/* CRI Sofdec player: the input joint, the reload time and the speed as a factor.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwplyprm.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */

extern char D_00221468[];

/* Gives the pipe a movie player takes its file data from. 0 with an error report for an invalid player.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwplyprm.c mwPlyGetInputSj
SfdSj *mwPlyGetInputSj(MwsfdPly *ply) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00221468 /* "E1122624: mwPlyGetInputSj: handle is invalid." */);
        return 0;
    }
    return ply->defSj;
}

/* Sets how low a movie player lets its stock of data fall before reading more from the disc, as the seconds of movie
   that stock lasts at the movie's highest data rate. The limit is the whole input area at most.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwplyprm.c mwPlySetReloadTime
void mwPlySetReloadTime(MwsfdPly *ply, float ratio) {
    int cap = ply->inputBufSize;
    int limit = (float)((ply->cre.maxBps / 16384) << 11) * ratio;

    if (cap < limit) {
        limit = cap;
    }
    MWSFD_SetFlowLimit(ply, limit, cap);
}

extern char D_002214F8[]; /* "E211051: mwPlySetFloatSpeed: handle is invalid." */

/* Sets a movie's playing speed as a factor (1.0 is normal). The decoder takes it in thousandths, rounded to the
   nearest. An invalid player is reported as an error.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwplyprm.c mwPlySetFloatSpeed
void mwPlySetFloatSpeed(MwsfdPly *ply, float speed) {
    void *sfd;
    double rounded;
    int milli;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_002214F8);
        return;
    }
    sfd = mwPlyGetSfdHn(ply);
    rounded = speed * 1000.0f + 0.5;
    milli = (int)rounded;
    SFD_SetSpeed(sfd, (milli > rounded) ? milli - 1 : milli);
}
