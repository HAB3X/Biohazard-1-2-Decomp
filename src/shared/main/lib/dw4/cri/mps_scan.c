// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mps.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#define mpsdmx_Finish MPSGET_Finish
#include "dw4/cri/mps_ob.h" /* Outbreak's layout */
#include "dw4/cri/mps.h"

extern MpsWork *mps_work;

/* matching construct: hand search — returns the validation result on the success path (keeps it live in v0,
   so the copy uses v1/a0); the error path returns no value, as in the implicit-int original */
// src: DW4 src/cri/mps.c MPS_GetPackHd
int MPS_GetPackHd(MpsHn *mps, MpsPackHd *out)  {
    int result;

    result = MPSLIB_CheckHn(mps);
    if (result != 0) {
        MPSLIB_SetErr(0, 0xFF020201);
        return;
    }
    *out = mps->pack;
    return result;
}

int MPS_Destroy(MpsHn *mps);

// src: DW4 src/cri/mps.c MPS_Finish
void MPS_Finish(void)  {
    MpsWork *work = mps_work;
    MpsHn *hn = work->hn;
    int nhn = work->nhn;
    int i;

    for (i = 0; i < nhn; i++) {
        MpsHn *mps = &hn[i];
        if (mps->stat != MPS_HN_FREE)
            MPS_Destroy(mps);
    }
    mpsutl_Finish();
    mpsdmx_Finish();
}

int MPSLIB_SetErr(MpsHn *mps, int code);

int MPSLIB_CheckHn(MpsHn *mps);

MpsHn *mpslib_SearchFreeHn(void);

// src: DW4 src/cri/mps.c mpslib_SearchFreeHn
MpsHn *mpslib_SearchFreeHn(void)  {
    int nhn = mps_work->nhn;
    MpsHn *hn = mps_work->hn;
    int i;

    for (i = 0; i < nhn; i++) {
        if (hn[i].stat == MPS_HN_FREE) {
            return &hn[i];
        }
    }
    return 0;
}

int MPS_Destroy(MpsHn *mps);

void mpslib_InitPack(int *pack) {
    pack[0] = -1;
    pack[1] = -1;
    pack[2] = -1;
}

void UTY_MemsetDword(void *dst, int value, unsigned int count);
void MPSLIB_InitErrInf(void *inf);
void mpslib_InitSys(void *sys);
void mpslib_InitPket(void *pket);

int *mpslib_InitHn(int *hn) {
    UTY_MemsetDword(hn, 0, 0x30);
    hn[0] = 2;
    MPSLIB_InitErrInf(hn + 1);
    hn[4] = 2;
    mpslib_InitPack(hn + 5);
    mpslib_InitSys(hn + 8);
    mpslib_InitSys(hn + 16);
    mpslib_InitSys(hn + 24);
    mpslib_InitSys(hn + 32);
    mpslib_InitPket(hn + 40);
    return hn;
}
