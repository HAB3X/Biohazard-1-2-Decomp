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

int MPSDEL_CheckDelim(unsigned char *p);
void mpsdec_DecPackHd(MpsPackHd *out, unsigned char *p, int *len);
void mpsdec_DecSysHd(MpsSysHd *out, unsigned char *p, int *len);
void mpsdec_DecPketHd(void *out, unsigned char *p, int *len, int mode);

/* Decodes the header at p by its start code kind (left in *kind, the bytes taken in *len); 1 for a pack or
   system header, 0 for a packet or no header. */
int mpsdec_DecOneHd(MpsHn *mps, unsigned char *p, int unused, int *len, int *kind) {
    int ret;
    unsigned int k;

    *len = 0;
    k = MPSDEL_CheckDelim(p);
    *kind = k;
    ret = 0;
    switch (k) {
    case MPS_SC_PACK:
        ret = 1;
        mpsdec_DecPackHd(&mps->pack, p, len);
        break;
    case MPS_SC_SYSHDR:
        ret = 1;
        mpsdec_DecSysHd(&mps->sysHd, p, len);
        break;
    case MPS_SC_PES:
        mpsdec_DecPketHd(&mps->ob160, p, len, mps->pesSw);
        break;
    }
    return ret;
}
