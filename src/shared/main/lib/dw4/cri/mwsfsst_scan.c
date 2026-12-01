// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsst.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define SFD_SetStmObject SFD_SetElementOutSj

#include "dw4/cri/sfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply_ob.h" /* Outbreak's layout */
#include "dw4/cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/mwply_ob.h" /* Outbreak's layout of the player handle */
#include "dw4/cri/mwply.h"
#include "dw4/cri/sj.h"
#include "dw4/cri/cri_mwsfd.h"

typedef struct MwsfdInputCbTbl {
    void (*init)(void);                                        /* 0 */
    void (*finish)(void);                                      /* 4 */
    int (*calcWork)(int *size0, int *size1, int *size2);       /* 8 */
    int (*create)(char *work, int size);                       /* 12 */
    void (*destroy)(int hn);                                   /* 16 */
    void (*start)(int hn, SfdSj *sj);                          /* 20 */
    void (*stop)(int hn);                                      /* 24 */
    int (*getStat)(int hn);                                    /* 28 */
    void (*func32)(int hn, int a, int b);                      /* 32 */
    void (*pause)(int hn, int sw);                             /* 36 */
    void (*func40)(int hn, int arg);                           /* 40 */
    int (*func44)(int hn);                                     /* 44 */
} MwsfdInputCbTbl;

typedef struct MwsfdInputCb {
    MwsfdInputCbTbl *tbl;
    int nInit;
} MwsfdInputCb;

extern MwsfdInputCb mwsfd_input_cb_tbl;
extern char E303111_MWSST_Create_worksize_is_short[];
extern char E303112_MWSST_Create_cant_create_SJ[];
extern char E303112_MWSST_Create_cant_create_corehn[];

void SFD_SetStmObject(void *sfd, int stmId, SfdSj *sj, int a3, int t0);

MwsfdInputCb *mwsst_GetCb(void);
MwsfdInputCbTbl *mwsst_GetCbTbl(void);
int mwsst_IsActive(MwsfdSst *sst);
void mwsst_ChangeStm(MwsfdPly *ply, int stmNo);
int mwsst_GetWorkSizes(int *size0, int *size1, int *size2);
int mwsst_GetWorkSizesLarge(int *size0, int *size1, int *size2);

int MWSST_CalcWork(void);

int MWSST_CalcWorkAlt(void);

int MWSST_CalcWorkLarge(void);

int mwsst_GetWorkSizes(int *size0, int *size1, int *size2);

int mwsst_GetWorkSizesLarge(int *size0, int *size1, int *size2);

void MWSST_SetStmNo(MwsfdPly *ply, int stmNo);


/* moves the SST's SJ from the SFD stream it feeds to stream 0xC0 + stmNo */
// src: DW4 src/cri/mwsfsst.c mwsst_ChangeStm
void mwsst_ChangeStm(MwsfdPly *ply, int stmNo) {
    MwsfdSst *sst = &ply->sst;
    void *sfd = ply->sfd;
    SfdSj *sj = sst->sj;

    SFD_SetStmObject(sfd, sst->stmNo + 0xC0, 0, 0, 0);
    SFD_SetStmObject(sfd, stmNo + 0xC0, sj, 0, 0);
    sst->stmNo = stmNo;
}

SfdSj *mwply_GetInputSj(MwsfdPly *ply);

int mwply_GetInputExtHn(MwsfdPly *ply);

void mwsst_Init(void);

void mwsst_Finish(void);

int mwsst_CalcWork(int *size0, int *size1, int *size2);

int mwsst_CreateExt(char *work, int size);

void mwsst_DestroyExt(int hn);

void mwsst_Start(MwsfdSst *sst);

void mwsst_Stop(MwsfdSst *sst);

int mwsst_GetStat(MwsfdSst *sst);

void mwsst_Call32(MwsfdSst *sst, int a, int b);

void mwsst_Pause(MwsfdSst *sst, int sw);

void mwsst_Call40(MwsfdSst *sst, int arg);

int mwsst_Call44(MwsfdSst *sst);


/* builds the SST input on the work buffer: the external input's work first, then the SJ ring over
 * the rest, and binds the ring to the SFD as video stream 0xC0 + stmNo. Returns the external
 * input handle, 0 when the table is not installed or a step fails. */
// src: DW4 src/cri/mwsfsst.c MWSST_Create
int MWSST_Create(MwsfdPly *ply, char *work, int size, int stmNo) {
    MwsfdSst *sst = &ply->sst;
    void *sfd;
    int extSize;
    int ringSize;
    int ringXSize;
    int hn; /* matching construct: declaration-order search — hn declared before sj gives retail its saved registers */
    SfdSj *sj;

    if (mwsst_GetCbTbl() == 0) {
        return 0;
    }
    mwsst_Init();
    sfd = ply->sfd;
    sst->workSize = size;
    sst->work = work;
    sst->stmNo = stmNo;
    if (size < mwsst_CalcWork(&extSize, &ringSize, &ringXSize)) {
        MWSFSVM_Error(E303111_MWSST_Create_worksize_is_short);
        return 0;
    }
    sj = SJRBF_Create(work + extSize, ringSize, ringXSize);
    if (sj == 0) {
        MWSFSVM_Error(E303112_MWSST_Create_cant_create_SJ);
        return 0;
    }
    sst->sj = sj;
    hn = mwsst_CreateExt(work, extSize);
    if (hn == 0) {
        MWSFSVM_Error(E303112_MWSST_Create_cant_create_corehn);
        return 0;
    }
    sst->extHn = hn;
    sst->created = 1;
    SFD_SetStmObject(sfd, stmNo + 0xC0, sj, 0, 0);
    return hn;
}


/* stops the external input, resets the SJ and binds it to the SFD stream again; as retail does,
 * the external handle is what is passed for the input to stop */
// src: DW4 src/cri/mwsfsst.c MWSST_Restart
void MWSST_Restart(MwsfdPly *ply) __asm__("MWSST_Reset");
void MWSST_Restart(MwsfdPly *ply) {
    MwsfdSst *sst = &ply->sst;
    void *sfd = ply->sfd;
    int hn;
    SfdSj *sj;
    int stmNo;

    mwsst_GetCbTbl();
    hn = sst->extHn;
    sj = sst->sj;
    stmNo = sst->stmNo;
    if (mwsst_IsActive(sst) != 1) {
        return;
    }
    if (hn != 0) {
        mwsst_Stop((MwsfdSst *)hn);
    }
    sj->vtbl->reset(sj);
    SFD_SetStmObject(sfd, stmNo + 0xC0, sj, 0, 0);
}

void MWSST_Destroy(MwsfdSst *sst);

MwsfdInputCb *mwsst_GetCb(void);

MwsfdInputCbTbl *mwsst_GetCbTbl(void);

void mwsfd_SetInputCbTbl(MwsfdInputCbTbl *tbl);

int mwsst_IsActive(MwsfdSst *sst);
