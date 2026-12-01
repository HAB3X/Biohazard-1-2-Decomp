// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mpv.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */
#define mpv_FinishLower MPVM2V_Finish
#define mpv_ReportError MPVERR_SetCode
#define mpvcmc_BiMakeMbTa MPVM2V_Destroy
#define mpvcmc_OneMakeMbTa MPVM2V_Create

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


// src: DW4 src/cri/mpv.c mpvlib_InitObjTbl
void mpvlib_InitObjTbl(void) {
    MpvHn *hn = mpv_lib.hn;
    int nhn = mpv_lib.nhn;
    int i;

    for (i = 0; i < nhn; i++, hn++) {
        hn->stat = MPV_HN_FREE;
    }
}

void mpv_BindHnBuffers(MpvHn *hn);

void mpv_InitHw(MpvPool *pool);

void mpvlib_InitWork(int nhn, char *work);

void mpv_ResetPicInf(M2vPicAtr *inf);


// src: DW4 src/cri/mpv.c MPV_Finish
void MPV_Finish(void) {
    mpv_FinishLower();
    mpvlib_FreeLc(mpv_lib.pool, MPV_POOL_SIZE);
}


// src: DW4 src/cri/mpv.c MPV_Create
MpvHn *MPV_Create(void) {
    MpvHn *hn;

    hn = mpvlib_SearchFreeHn();
    if (hn == 0) {
        return 0;
    }
    mpvlib_AllocLc(hn, MPV_HN_SIZE);
    hn = mpvlib_InitHn(hn);
    hn->lower = mpvcmc_OneMakeMbTa(hn);
    return hn;
}


// src: DW4 src/cri/mpv.c mpvlib_SearchFreeHn
MpvHn *mpvlib_SearchFreeHn(void) {
    MpvHn *hn = mpv_lib.hn;
    int nhn = mpv_lib.nhn;
    int i;

    for (i = 0; i < nhn; i++, hn++) {
        if (hn->stat == MPV_HN_FREE) {
            return hn;
        }
    }
    return 0;
}

MpvHn *mpvlib_InitHn(MpvHn *hn);

void MPV_GetDctCnt(MpvHn *hn, int *width, int *height);


// src: DW4 src/cri/mpv.c MPV_Destroy
int MPV_Destroy(MpvHn *hn) {
    if (MPVLIB_CheckHn(hn) != 0) {
        return mpv_ReportError(0, 0xFF030201);
    }
    mpvcmc_BiMakeMbTa(hn);
    mpvlib_FreeLc(hn, MPV_HN_SIZE);
    hn->stat = MPV_HN_FREE;
    return 0;
}

void mpvlib_AllocLc(void *p, int size);


// src: DW4 src/cri/mpv.c mpvlib_FreeLc
void mpvlib_FreeLc(void *p, int size) {
}

void MPV_MbCbFn(void);

int MPV_SetCond(MpvHn *hn, int no, int value);


// src: DW4 src/cri/mpv.c mpvlib_SetCondAll
void mpvlib_SetCondAll(int no, int value) {
    MpvHn *hn = mpv_lib.hn;
    int nhn = mpv_lib.nhn;
    int i;

    for (i = 0; i < nhn; i++, hn++) {
        if (hn->stat == MPV_HN_USED) {
            hn->cond[no] = value;
        }
    }
}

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
