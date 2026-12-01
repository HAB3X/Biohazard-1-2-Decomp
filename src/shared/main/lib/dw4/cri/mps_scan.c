// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mps.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */
#define mpsdmx_Finish MPSGET_Finish
#include "dw4/cri/mps_ob.h" /* Outbreak's layout */
#include "dw4/cri/mps.h"

extern char cri_mps_version[];
extern MpsHn *mps_curhn;
extern unsigned char mps_endian_mark[4];
extern char *volatile mps_version_ptr;
extern MpsWork *mps_work;


/* matching construct: hand search — returns the validation result on the success path (keeps it live in v0,
   so the copy uses v1/a0); the error path returns no value, as in the implicit-int original */
// src: DW4 src/cri/mps.c MPS_GetPackHd
int MPS_GetPackHd(MpsHn *mps, MpsPackHd *out) {
    int result;

    result = MPSLIB_CheckHn(mps);
    if (result != 0) {
        MPSLIB_SetErr(0, 0xFF020201);
        return;
    }
    *out = mps->pack;
    return result;
}

int MPS_GetSysHdOfKind(MpsHn *mps, MpsSysHd *out, int kind);

int MPS_GetSysHd(MpsHn *mps, MpsSysHd *out);

int MPS_GetPesInf(MpsHn *mps, MpsPesInf *out);

char *MPS_GetVersionStr(void);

int MPS_Init(int nhn, MpsWork *work);

int mpslib_InitLibWork(int nhn, MpsWork *work);

void mpslib_InitErr(MpsErr *err);
int MPS_Destroy(MpsHn *mps);

int mpslib_InitLibWork(int nhn, MpsWork *work);


// src: DW4 src/cri/mps.c MPS_Finish
void MPS_Finish(void) {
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

void MPSLIB_InitErrInf(MpsErr *err);

void mpslib_InitErr(MpsErr *err);

void MPSLIB_InitErrInf(MpsErr *err);

int mpslib_SetErrSub(MpsErr *err, int code);

int MPSLIB_SetErr(MpsHn *mps, int code);

int mpslib_SetErrSub(MpsErr *err, int code);

void mpslib_SetErrFnSub(MpsErr *err, MpsErrFn fn, void *obj);

int MPS_SetErrFn(MpsHn *mps, MpsErrFn fn, void *obj);

void mpslib_SetErrFnSub(MpsErr *err, MpsErrFn fn, void *obj);

int MPS_GetErrInf(MpsHn *mps, MpsErr *out);

int MPSLIB_CheckHn(MpsHn *mps);

MpsHn *mpslib_SearchFreeHn(void);
MpsHn *mpslib_InitHn(MpsHn *mps);

MpsHn *MPS_Create(void);


// src: DW4 src/cri/mps.c mpslib_SearchFreeHn
MpsHn *mpslib_SearchFreeHn(void) {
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

void mps_ResetPackHd(MpsPackHd *pack);
void mpslib_InitSys(MpsSysHd *sysHd);
void mps_ResetPesInf(MpsPesInf *pes);

MpsHn *mpslib_InitHn(MpsHn *mps);

void mps_ResetPackHd(MpsPackHd *pack);

void mpslib_InitSys(MpsSysHd *sysHd);

void mps_ResetPesInf(MpsPesInf *pes);

int MPS_Destroy(MpsHn *mps);
