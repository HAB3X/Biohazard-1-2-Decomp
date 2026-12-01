// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mps.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */
#include "dw4/cri/mps_ob.h" /* Outbreak's layout */
#include "dw4/cri/mps.h"

extern char cri_mps_version[];
extern MpsHn *mps_curhn;
extern unsigned char mps_endian_mark[4];
extern char *volatile mps_version_ptr;
extern MpsWork *mps_work;

int MPS_GetPackHd(MpsHn *mps, MpsPackHd *out);

int MPS_GetSysHdOfKind(MpsHn *mps, MpsSysHd *out, int kind);

int MPS_GetSysHd(MpsHn *mps, MpsSysHd *out);

int MPS_GetPesInf(MpsHn *mps, MpsPesInf *out);

char *MPS_GetVersionStr(void);

int MPS_Init(int nhn, MpsWork *work);

int mpslib_InitLibWork(int nhn, MpsWork *work);

void mpslib_InitErr(MpsErr *err);
int MPS_Destroy(MpsHn *mps);


// src: DW4 src/cri/mps.c mpslib_InitLibWork
int mpslib_InitLibWork(int nhn, MpsWork *work) {
    MpsHn *hn;
    int i;

    mps_work = work;
    UTY_MemsetDword(work, 0, nhn * 48 + 4); /* 192-byte handles in Outbreak */
    mpslib_InitErr(&mps_work->err);
    mps_work->nhn = nhn;
    hn = mps_work->hn;
    if (nhn > 0) {
        i = nhn;
        do {
            hn->stat = MPS_HN_FREE;
            hn++;
        } while (--i != 0);
    }
    return 0;
}

void MPS_Finish(void);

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

MpsHn *mpslib_SearchFreeHn(void);

void mps_ResetPackHd(MpsPackHd *pack);
void mpslib_InitSys(MpsSysHd *sysHd);
void mps_ResetPesInf(MpsPesInf *pes);

MpsHn *mpslib_InitHn(MpsHn *mps);

void mps_ResetPackHd(MpsPackHd *pack);

void mpslib_InitSys(MpsSysHd *sysHd);

void mps_ResetPesInf(MpsPesInf *pes);

int MPS_Destroy(MpsHn *mps);
