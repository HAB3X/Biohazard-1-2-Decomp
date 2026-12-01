// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mpv.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define mpv_ReportError MPVERR_SetCode
#define mpvhook_Init func_0014FFB0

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


// src: DW4 src/cri/mpv.c MPV_GetVersionStr
char *MPV_GetVersionStr(void) {
    return cri_mpv_version;
}

int MPV_IsDecodable(unsigned char *data, int size);

int MPV_Init(int count, void *work);


// src: DW4 src/cri/mpv.c mpvlib_ChkFatal
int mpvlib_ChkFatal(void) {
    if (mpv_build_inf.magic != 0x5a5a5a5a) {
        return mpv_ReportError(0, 0xff03ff02);
    }
    if (mpv_endian_mark[0] != 4) {
        for (;;) {
            ((void (*)(void))-1)();
        }
    }
    return 0;
}


// src: DW4 src/cri/mpv.c mpvlib_ChkCacheMode
void mpvlib_ChkCacheMode(void) {
}


// src: DW4 src/cri/mpv.c MPVLIB_ConvIix
int MPVLIB_ConvIix(int flags) {
    if (mpv_lib.optionFlag != 0) {
        flags |= 0x02000000;
    }
    return flags;
}


// src: DW4 src/cri/mpv.c MPVLIB_ConvOix
int MPVLIB_ConvOix(int flags) {
    if (mpv_lib.initFlag != 0) {
        flags |= 0x02000000;
    }
    return flags;
}


/* builds the saturation table, then keeps a copy at `copy` and points mpv_clamp at the copy's centre */
// src: DW4 src/cri/mpv.c mpv_InitClampTable
void mpv_InitClampTable(unsigned char *copy) {
    mpv_BuildClampTable();
    if (copy != 0) {
        UTY_MemcpyDword(copy, mpv_clamp_table, 256);
        mpv_clamp = copy + 384;
    }
}


/* 384 zeros, the ramp 0..255 and 384 x 0xFF: mpv_clamp[v] saturates v in -384..639 to 0..255 */
// src: DW4 src/cri/mpv.c mpv_BuildClampTable
void mpv_BuildClampTable(void) {
    unsigned char *p = mpv_clamp_table;
    int i;

    for (i = 0; i < 384; i++) {
        *p++ = 0;
    }
    for (i = 0; i < 256; i++) {
        *p++ = i;
    }
    for (i = 0; i < 384; i++) {
        *p++ = 0xFF;
    }
    mpv_clamp = &mpv_clamp_table[384];
}

void mpvlib_InitObjTbl(void);

void mpv_BindHnBuffers(MpvHn *hn);


// src: DW4 src/cri/mpv.c mpv_InitHw
void mpv_InitHw(MpvPool *pool) {
}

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


// src: DW4 src/cri/mpv.c MPV_MbCbFn
void MPV_MbCbFn(void) {
}

int MPV_SetCond(MpvHn *hn, int no, int value);

void mpvlib_SetCondAll(int no, int value);

int MPV_GetCond(MpvHn *hn, int no, int *value);


// src: DW4 src/cri/mpv.c MPVLIB_CheckHn
int MPVLIB_CheckHn(MpvHn *hn) {
    mpv_cur_hn = hn;
    if (hn == 0) {
        return -1;
    }
    if (hn->stat != MPV_HN_USED) {
        return -1;
    }
    return 0;
}

int mpv_IsLowerReady(void);


// src: DW4 src/cri/mpv.c mpv_InitLower
void mpv_InitLower(void) {
    mpv_InstallHooks();
    mpvhook_Init(8, mpv_lower_work, 0x3840);
}

void mpv_FinishLower(void);

M2vObj *mpvcmc_OneMakeMbTa(MpvHn *hn);

void mpvcmc_BiMakeMbTa(MpvHn *hn);

void mpv_SetLowerCond(MpvHn *hn, int no, int value);

int mpv_StartLower(MpvHn *hn, SfdSj *sj);

void mpv_GetLowerInf(MpvHn *hn);


// src: DW4 src/cri/mpv.c mpv_MulDiv
int mpv_MulDiv(int a, int b, int c) {
    return UTY_MulDiv(a, b, c);
}

int UTY_MulDiv(int a, int b, int c);

int UTY_MulDivRound(long long a, long long b, long long c);

long long UTY_MulDivRound64(long long a, long long b, long long c);
