// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mpv.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#define mpv_ResetErr MPVERR_InitErrInf
#include "dw4/cri/mpv_ob.h" /* Outbreak's layout */
#include "dw4/cri/mpv.h"
#include "dw4/cri/mps.h"
#include "dw4/cri/uty.h"
#include "dw4/support/softfloat.h"

extern MpvLib mpv_lib;

MpvHn *mpvlib_InitHn(MpvHn *hn);

void mpv_BindHnBuffers(MpvHn *hn);

void mpv_ResetPicInf(M2vPicAtr *inf);

void mpv_BindHnBuffers(MpvHn *hn);

void mpv_ResetPicInf(M2vPicAtr *inf);

// src: DW4 src/cri/mpv.c mpvlib_InitHn
MpvHn *mpvlib_InitHn(MpvHn *hn)  {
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
