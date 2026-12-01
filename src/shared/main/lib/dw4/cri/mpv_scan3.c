// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mpv.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */
#define mpv_InitLibErr MPVERR_Init
#define mpv_ReportError MPVERR_SetCode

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


// src: DW4 src/cri/mpv.c MPV_Init
int MPV_Init(int count, void *work) {
    int result;
    MpvPool *pool;

    mpv_version_ptr = cri_mpv_version;
    result = mpvlib_ChkFatal();
    if (result != 0) {
        if (result != 0xFF03FF05) {
            for (;;) {
            }
        }
        return result;
    }
    mpvlib_ChkCacheMode();
    mpvlib_InitWork(count, (char *)MPVLIB_ConvOix((int)work));
    pool = mpv_lib.pool;
    mpv_InitLibErr(); /* Outbreak's has no mpvapi_Init */
    mpv_InitClampTable(pool->clamp);
    mpvlib_InitObjTbl();
    mpv_InitHw(pool);
    mpv_InitLower();
    return 0;
}

int mpvlib_ChkFatal(void);

void mpvlib_ChkCacheMode(void);

int MPVLIB_ConvIix(int flags);

int MPVLIB_ConvOix(int flags);

void mpv_InitClampTable(unsigned char *copy);

void mpv_BuildClampTable(void);

void mpvlib_InitObjTbl(void);


// src: DW4 src/cri/mpv.c mpv_BindHnBuffers
void mpv_BindHnBuffers(MpvHn *hn) {
    MpvPool *pool = mpv_lib.pool;

    hn->mbBuf = pool->mb;
    hn->blkBuf = pool->blk;
    hn->dctBuf = pool->dct;
    hn->clampY = mpv_clamp;
    hn->clampC = mpv_clamp;
}

void mpv_InitHw(MpvPool *pool);

void mpvlib_InitWork(int nhn, char *work);

void mpv_ResetPicInf(M2vPicAtr *inf);

void MPV_Finish(void);

MpvHn *MPV_Create(void);

MpvHn *mpvlib_SearchFreeHn(void);

MpvHn *mpvlib_InitHn(MpvHn *hn);

void MPV_GetDctCnt(MpvHn *hn, int *width, int *height);

int MPV_Destroy(MpvHn *hn);

void mpvlib_AllocLc(void *p, int size);

void mpvlib_FreeLc(void *p, int size);

void MPV_MbCbFn(void);


/* sets condition `no` of a handle, or with no handle the default of every new and every live handle */
// src: DW4 src/cri/mpv.c MPV_SetCond
int MPV_SetCond(MpvHn *hn, int no, int value) {
    int *cond;

    if (no == MPV_COND_CBFN && value == 0) {
        value = (int)MPV_MbCbFn;
    }
    if (hn == 0) {
        mpvlib_SetCondAll(no, value);
        cond = mpv_lib.cond;
    } else {
        if (MPVLIB_CheckHn(hn) != 0) {
            return mpv_ReportError(0, 0xFF030202);
        }
        cond = hn->cond;
    }
    cond[no] = value; /* Outbreak's has no lower decoder to pass it to */
    return 0;
}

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
