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

extern MpvLib mpv_lib;

void mpv_FinishLower(void);

void mpvlib_FreeLc(void *p, int size);

void mpvlib_AllocLc(void *p, int size);

MpvHn *mpvlib_SearchFreeHn(void);

MpvHn *mpvlib_InitHn(MpvHn *hn);

M2vObj *mpvcmc_OneMakeMbTa(MpvHn *hn);

void mpvcmc_BiMakeMbTa(MpvHn *hn);

void mpvlib_SetCondAll(int no, int value);

void mpvlib_InitObjTbl(void);

// src: DW4 src/cri/mpv.c mpvlib_InitObjTbl
void mpvlib_InitObjTbl(void)  {
    MpvHn *hn = mpv_lib.hn;
    int nhn = mpv_lib.nhn;
    int i;

    for (i = 0; i < nhn; i++, hn++) {
        hn->stat = MPV_HN_FREE;
    }
}

// src: DW4 src/cri/mpv.c MPV_Finish
void MPV_Finish(void)  {
    mpv_FinishLower();
    mpvlib_FreeLc(mpv_lib.pool, MPV_POOL_SIZE);
}

// src: DW4 src/cri/mpv.c MPV_Create
MpvHn *MPV_Create(void)  {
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
MpvHn *mpvlib_SearchFreeHn(void)  {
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

// src: DW4 src/cri/mpv.c MPV_Destroy
int MPV_Destroy(MpvHn *hn)  {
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
void mpvlib_FreeLc(void *p, int size)  {
}

// src: DW4 src/cri/mpv.c mpvlib_SetCondAll
void mpvlib_SetCondAll(int no, int value)  {
    MpvHn *hn = mpv_lib.hn;
    int nhn = mpv_lib.nhn;
    int i;

    for (i = 0; i < nhn; i++, hn++) {
        if (hn->stat == MPV_HN_USED) {
            hn->cond[no] = value;
        }
    }
}

int MPVLIB_CheckHn(MpvHn *hn);

void mpv_FinishLower(void);

M2vObj *mpvcmc_OneMakeMbTa(MpvHn *hn);

void mpvcmc_BiMakeMbTa(MpvHn *hn);
