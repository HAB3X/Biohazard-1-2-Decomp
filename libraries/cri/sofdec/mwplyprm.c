// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwplyprm.c */
/* CRI Sofdec player: the input joint, the reload time and the speed as a factor.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwplyprm.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */

extern char D_00221468[];

/* Gives the pipe a movie player takes its file data from. (A pipe is CRI's SJ: a queue of bytes that one part of the
   library writes into and another reads out of.) 0 with an error report for an invalid player. mwPlyStartAfs calls
   it when a movie starts from an AFS archive (one of the disc's big files that hold many smaller ones).
   Name: from Monster Hunter's symbol table (CRI's own name).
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

/* Sets how low a movie player lets its stock of data fall before reading more from the disc. `ratio` is in seconds:
   the limit is that many seconds of movie at its highest data rate, and the whole input area at most. No code in
   either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwplyprm.c mwPlySetReloadTime
void mwPlySetReloadTime(MwsfdPly *ply, float ratio) {
    /* The input area's size in bytes, and the limit: the highest data rate (in bits a second) turned into bytes a
       second, in whole 2,048-byte disc blocks ("/ 16384 << 11" is / 8, rounded down to 2,048s), times the seconds. */
    int cap = ply->inputBufSize;
    int limit = (float)((ply->cre.maxBps / 16384) << 11) * ratio;

    if (cap < limit) {
        limit = cap;
    }
    MWSFD_SetFlowLimit(ply, limit, cap);
}

extern char D_002214F8[]; /* "E211051: mwPlySetFloatSpeed: handle is invalid." */

/* Sets a movie's playing speed as a factor (1.0 is normal, 0.5 half speed). The decoder takes it in thousandths,
   rounded to the nearest. An invalid player is reported as an error. No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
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
