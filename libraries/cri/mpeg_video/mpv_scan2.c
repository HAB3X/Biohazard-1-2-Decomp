// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > mpeg video > mpv_scan2.c */
/* CRI MPV movie decoder: setting up a handle.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mpv.c.
   Words used here: a pipe is CRI's queue of data (SJ) that carries movie data from one part of the library to the next;
   the picture decoder (MPV) unpacks a movie's pictures.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define mpv_ResetErr MPVERR_InitErrInf
#include "cri/mpv_ob.h" /* Outbreak's layout */
#include "cri/mps.h"

extern MpvLib mpv_lib;
void mpv_BindHnBuffers(MpvHn *hn);
void mpv_ResetPicInf(M2vPicAtr *inf);

/* Sets a picture decoder up for use: points it at the shared work areas, copies the library's current settings, clears
   its error and picture details, sets its skip counts (pictures asked to skip, pictures skipped) to 0, copies
   setting 7 into its maxCount (what it counts is not known yet), clears its three clock values and its stream kind,
   takes away any user-data
   pipes (a pipe is a queue of bytes one part fills and another empties; these carry extra data stored in the movie
   beside the pictures), and marks it in use. Runs from MPV_Create, when the game makes its movie player.
   Name: from Digimon World 4's decomp (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mpv.c mpvlib_InitHn
MpvHn *mpvlib_InitHn(MpvHn *hn) {
    int i;

    mpv_BindHnBuffers(hn);
    hn->rsv = 0;
    UTY_MemcpyDword(hn->cond, mpv_lib.cond, MPV_COND_MAX);
    mpv_ResetErr(&hn->err);
    mpv_ResetPicInf(&hn->picInf);
    hn->skipReq = 0;
    hn->skipCnt = 0;
    hn->maxCount = hn->cond[7];
    hn->strmType = 0;
    hn->stc[0] = 0;
    hn->stc[1] = 0;
    hn->stc[2] = 0;
    hn->idcPrec = 0;
    for (i = 0; i < 4; i++) {
        MPV_SetUsrSj(hn, i, 0, 0, 0);
    }
    MPV_SetPicUsrBuf(hn, 0, 0);
    hn->stat = MPV_HN_USED;
    return hn;
}
