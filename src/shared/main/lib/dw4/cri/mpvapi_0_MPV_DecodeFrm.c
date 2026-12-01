// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mpvapi.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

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


/* Decodes a picture from memory through a temporary memory stream joint; *used gets the bytes taken. */
// src: DW4 src/cri/mpvapi.c MPV_DecodeFrm
int MPV_DecodeFrm(MpvHn *mpv, SfdSjChunk *buf, int *used, struct SfdFrmPara *para) {
    SfdSj *sj = SJMEM_Create(buf->data, buf->len);
    int result;

    if (sj == 0) {
        return -1;
    }
    result = MPV_DecPicSj(mpv, sj, para);
    *used = buf->len - sj->vtbl->getNumData(sj, 1);
    sj->vtbl->destroy(sj);
    return result;
}

int MPV_SkipFrm(MpvHn *mpv, SfdSjChunk *buf, int *ofst);

void MPVFRM_Init(void);

int MPV_DecPicSj(MpvHn *mpv, SfdSj *sj, struct SfdFrmPara *para);

int MPV_SkipFrmSj(MpvHn *mpv, SfdSj *sj);

int MPV_GetPicInf(MpvHn *mpv, M2vPicAtr *out);

int MPV_GetBitRate(MpvHn *mpv, int *bitRate);

int MPV_GetVbvBufSiz(MpvHn *mpv, int *size, int *delay, int *bytes);

int MPV_GetLinkFlg(MpvHn *mpv, int *inf3, int *inf4);

void mpvapi_Init(void);
