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

extern char cri_mpv_version[];
extern char *volatile mpv_version_ptr;
extern MpvBuildInf mpv_build_inf;
extern unsigned char mpv_endian_mark[4];
extern int mpv_default_cond[MPV_COND_MAX];
extern MpvLib mpv_lib;
extern MpvHn *mpv_cur_hn;
extern char mpv_lower_work[];
extern unsigned char mpv_clamp_table[1024];
extern unsigned char *mpv_clamp;

int mpv_IsLowerReady(void);
void mpv_BuildClampTable(void);
void mpv_FinishLower(void);
void mpvlib_FreeLc(void *p, int size);
void mpvlib_AllocLc(void *p, int size);
MpvHn *mpvlib_SearchFreeHn(void);
MpvHn *mpvlib_InitHn(MpvHn *hn);
M2vObj *mpvcmc_OneMakeMbTa(MpvHn *hn);
void mpv_BindHnBuffers(MpvHn *hn);
void mpv_ResetPicInf(M2vPicAtr *inf);
void mpvcmc_BiMakeMbTa(MpvHn *hn);
void MPV_MbCbFn(void);
void mpvlib_SetCondAll(int no, int value);
void mpv_SetLowerCond(MpvHn *hn, int no, int value);
void mpv_GetLowerInf(MpvHn *hn);
int UTY_MulDiv(int a, int b, int c);

void mpv_InitLower(void);
int MPVLIB_ConvOix(int flags);
void mpvlib_ChkCacheMode(void);
void mpv_InitClampTable(unsigned char *copy);
void mpvlib_InitObjTbl(void);
void mpv_InitHw(MpvPool *pool);
void mpvlib_InitWork(int nhn, char *work);
int mpvlib_ChkFatal(void);

char *MPV_GetVersionStr(void);

int MPV_IsDecodable(unsigned char *data, int size);

int MPV_Init(int count, void *work);

int mpvlib_ChkFatal(void);

void mpvlib_ChkCacheMode(void);

int MPVLIB_ConvIix(int flags);

int MPVLIB_ConvOix(int flags);

void mpv_InitClampTable(unsigned char *copy);

void mpv_BuildClampTable(void);

void mpvlib_InitObjTbl(void);

void mpv_BindHnBuffers(MpvHn *hn);

void mpv_InitHw(MpvPool *pool);

void mpvlib_InitWork(int nhn, char *work);

void mpv_ResetPicInf(M2vPicAtr *inf);

void MPV_Finish(void);

MpvHn *MPV_Create(void);

MpvHn *mpvlib_SearchFreeHn(void);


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

void MPV_GetDctCnt(MpvHn *hn, int *width, int *height);

int MPV_Destroy(MpvHn *hn);

void mpvlib_AllocLc(void *p, int size);

void mpvlib_FreeLc(void *p, int size);

void MPV_MbCbFn(void);

int MPV_SetCond(MpvHn *hn, int no, int value);

void mpvlib_SetCondAll(int no, int value);

int MPV_GetCond(MpvHn *hn, int no, int *value);

int MPVLIB_CheckHn(MpvHn *hn);

int mpv_IsLowerReady(void);

void mpv_InitLower(void);

void mpv_FinishLower(void);

M2vObj *mpvcmc_OneMakeMbTa(MpvHn *hn);

void mpvcmc_BiMakeMbTa(MpvHn *hn);

void mpv_SetLowerCond(MpvHn *hn, int no, int value);

int mpv_StartLower(MpvHn *hn, SfdSj *sj);

void mpv_GetLowerInf(MpvHn *hn);

int mpv_MulDiv(int a, int b, int c);

int UTY_MulDiv(int a, int b, int c);

int UTY_MulDivRound(long long a, long long b, long long c);

long long UTY_MulDivRound64(long long a, long long b, long long c);
