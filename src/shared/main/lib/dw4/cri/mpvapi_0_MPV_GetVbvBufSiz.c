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

void MPV_EntryErrFunc(MpvHn *mpv, int (*fn)(void *arg), void *arg);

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


/* The VBV buffer size in bytes, the VBV delay, and the bytes that delay holds at the bit rate
 * (-1 for a variable bit rate). */
// src: DW4 src/cri/mpvapi.c MPV_GetVbvBufSiz
int MPV_GetVbvBufSiz(MpvHn *mpv, int *size, int *delay, int *bytes) {
    if (MPVLIB_CheckHn(mpv) != 0) {
        return mpv_ReportError(0, 0xFF03020F);
    }
    *size = mpv->vbvBufferSize << 11;
    *delay = mpv->vbvDelay;
    if (mpv->bitRate == 0x3FFFF) {
        *bytes = -1;
    } else {
        *bytes = mpv->vbvDelay * mpv->bitRate / 1800;
    }
    return 0;
}

int MPV_GetLinkFlg(MpvHn *mpv, int *inf3, int *inf4);

void mpvapi_Init(void);
