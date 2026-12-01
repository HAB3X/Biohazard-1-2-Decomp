// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mpvapi.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define mpv_ResetErr scePrintf
#define mpv_err_global D_0021F5E0

#include "dw4/cri/mpv.h"
#include "dw4/cri/sj.h"

extern MpvErrObj mpv_err_global;


// src: DW4 src/cri/mpvapi.c mpv_InitLibErr
void mpv_InitLibErr(void) __asm__("PS2RNA_ClearOverflow");
void mpv_InitLibErr(void) {
    mpv_ResetErr(&mpv_err_global);
}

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

int MPV_GetVbvBufSiz(MpvHn *mpv, int *size, int *delay, int *bytes);

int MPV_GetLinkFlg(MpvHn *mpv, int *inf3, int *inf4);

void mpvapi_Init(void);
