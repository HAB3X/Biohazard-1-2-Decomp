// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mpvapi.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */
#define mpv_ReportError MPVERR_SetCode

#include "dw4/cri/mpv_ob.h" /* Outbreak's layout */
#include "dw4/cri/mpv.h"
#include "dw4/cri/sj.h"

extern MpvErrObj mpv_err_global;

void mpv_InitLibErr(void);

void mpv_ResetErr(MpvErrObj *err);


// src: DW4 src/cri/mpvapi.c MPV_EntryErrFunc
void MPV_SetErrFunc(MpvHn *mpv, int (*fn)(void *arg), void *arg) {
    MpvErrObj *err;

    if (MPVLIB_CheckHn(mpv) != 0) {
        mpv_ReportError(0, 0xFF030203);
        return;
    }
    err = &mpv->err;
    err->fn = fn;
    err->arg = arg;
}

int MPV_GetErrInf(MpvHn *mpv, MpvErrObj *out);

int mpv_CallErrFn(MpvErrObj *err, int code);

int mpv_ReportError(MpvHn *mpv, int code);

int mpv_CallErrFn(MpvErrObj *err, int code);

int MPV_DecodeFrm(MpvHn *mpv, SfdSjChunk *buf, int *used, struct SfdFrmPara *para);

int MPV_SkipFrm(MpvHn *mpv, SfdSjChunk *buf, int *ofst);

void MPVFRM_Init(void);

int MPV_DecPicSj(MpvHn *mpv, SfdSj *sj, struct SfdFrmPara *para);

int MPV_SkipFrmSj(MpvHn *mpv, SfdSj *sj);

int MPV_GetPicInf(MpvHn *mpv, M2vPicAtr *out);

int MPV_GetBitRate(MpvHn *mpv, int *bitRate);

int MPV_GetVbvBufSiz(MpvHn *mpv, int *size, int *delay, int *bytes);

int MPV_GetLinkFlg(MpvHn *mpv, int *inf3, int *inf4);

void mpvapi_Init(void);
