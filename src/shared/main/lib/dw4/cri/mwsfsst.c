// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsst.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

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


// src: DW4 src/cri/mwsfsst.c MWSST_CalcWorkAlt
int MWSST_CalcWorkAlt(void) {
    int size0, size1, size2;

    return mwsst_GetWorkSizes(&size0, &size1, &size2);
}


// src: DW4 src/cri/mwsfsst.c MWSST_CalcWorkLarge
int MWSST_CalcWorkLarge(void) {
    int size0, size1, size2;

    return mwsst_GetWorkSizesLarge(&size0, &size1, &size2);
}

int mwsst_GetWorkSizes(int *size0, int *size1, int *size2);


// src: DW4 src/cri/mwsfsst.c mwsst_GetWorkSizesLarge
int mwsst_GetWorkSizesLarge(int *size0, int *size1, int *size2) {
    *size0 = 0x6952C;
    *size1 = 0x13C68;
    *size2 = 0x2000;
    return *size0 + *size1 + *size2;
}


// src: DW4 src/cri/mwsfsst.c MWSST_SetStmNo
void MWSST_SetStmNo(MwsfdPly *ply, int stmNo) {
    mwsst_ChangeStm(ply, stmNo);
}

void mwsst_ChangeStm(MwsfdPly *ply, int stmNo);

SfdSj *mwply_GetInputSj(MwsfdPly *ply);

int mwply_GetInputExtHn(MwsfdPly *ply);


/* runs the table's init on the first call only */
// src: DW4 src/cri/mwsfsst.c mwsst_Init
void mwsst_Init(void) {
    MwsfdInputCb *cb = mwsst_GetCb();
    MwsfdInputCbTbl *tbl = mwsst_GetCbTbl();

    if (tbl != 0 && cb->nInit == 0) {
        if (tbl->init != 0) {
            tbl->init();
        }
        cb->nInit++;
    }
}


/* runs the table's finish when the last init is undone */
// src: DW4 src/cri/mwsfsst.c mwsst_Finish
void mwsst_Finish(void) {
    MwsfdInputCb *cb = mwsst_GetCb();
    MwsfdInputCbTbl *tbl = mwsst_GetCbTbl();

    if (tbl != 0 && cb->nInit != 0 && --cb->nInit == 0 && tbl->finish != 0) {
        tbl->finish();
    }
}


// src: DW4 src/cri/mwsfsst.c mwsst_CalcWork
int mwsst_CalcWork(int *size0, int *size1, int *size2) {
    MwsfdInputCbTbl *tbl = mwsst_GetCbTbl();
    int total = 0;

    if (tbl != 0 && tbl->calcWork != 0) {
        total = tbl->calcWork(size0, size1, size2);
    }
    return total;
}


// src: DW4 src/cri/mwsfsst.c mwsst_CreateExt
int mwsst_CreateExt(char *work, int size) {
    MwsfdInputCbTbl *tbl = mwsst_GetCbTbl();
    int hn = 0;

    if (tbl != 0 && tbl->create != 0) {
        hn = tbl->create(work, size);
    }
    return hn;
}


// src: DW4 src/cri/mwsfsst.c mwsst_DestroyExt
void mwsst_DestroyExt(int hn) {
    MwsfdInputCbTbl *tbl = mwsst_GetCbTbl();

    if (hn != 0 && tbl != 0 && tbl->destroy != 0) {
        tbl->destroy(hn);
    }
}


/* matching construct: in the functions below the handle is read before the table checks
 * (retail loads it in the first branch's delay slot) */
// src: DW4 src/cri/mwsfsst.c mwsst_Start
void mwsst_Start(MwsfdSst *sst) {
    MwsfdInputCbTbl *tbl;

    if (mwsst_IsActive(sst) == 1) {
        int hn;
        SfdSj *sj;

        tbl = mwsst_GetCbTbl();
        hn = sst->extHn;
        sj = sst->sj;
        if (tbl != 0 && tbl->start != 0) {
            tbl->start(hn, sj);
        }
    }
}


// src: DW4 src/cri/mwsfsst.c mwsst_Stop
void mwsst_Stop(MwsfdSst *sst) {
    MwsfdInputCbTbl *tbl;

    if (mwsst_IsActive(sst) == 1) {
        int hn;

        tbl = mwsst_GetCbTbl();
        hn = sst->extHn;
        if (tbl != 0 && tbl->stop != 0) {
            tbl->stop(hn);
        }
    }
}


// src: DW4 src/cri/mwsfsst.c mwsst_GetStat
int mwsst_GetStat(MwsfdSst *sst) {
    MwsfdInputCbTbl *tbl;
    int hn;
    int stat = 0;

    if (mwsst_IsActive(sst) != 1) {
        return 0;
    }
    tbl = mwsst_GetCbTbl();
    hn = sst->extHn;
    if (tbl != 0 && tbl->getStat != 0) {
        stat = tbl->getStat(hn);
    }
    return stat;
}


// src: DW4 src/cri/mwsfsst.c mwsst_Call32
void mwsst_Call32(MwsfdSst *sst, int a, int b) {
    MwsfdInputCbTbl *tbl;
    int hn;

    if (mwsst_IsActive(sst) == 1) {
        tbl = mwsst_GetCbTbl();
        hn = sst->extHn;
        if (tbl != 0 && tbl->func32 != 0) {
            tbl->func32(hn, a, b);
        }
    }
}


// src: DW4 src/cri/mwsfsst.c mwsst_Pause
void mwsst_Pause(MwsfdSst *sst, int sw) {
    MwsfdInputCbTbl *tbl;

    if (mwsst_IsActive(sst) == 1) {
        int hn;

        tbl = mwsst_GetCbTbl();
        hn = sst->extHn;
        if (tbl != 0 && tbl->pause != 0) {
            tbl->pause(hn, sw);
        }
    }
}


// src: DW4 src/cri/mwsfsst.c mwsst_Call40
void mwsst_Call40(MwsfdSst *sst, int arg) {
    MwsfdInputCbTbl *tbl;

    if (mwsst_IsActive(sst) == 1) {
        int hn;

        tbl = mwsst_GetCbTbl();
        hn = sst->extHn;
        if (tbl != 0 && tbl->func40 != 0) {
            tbl->func40(hn, arg);
        }
    }
}


// src: DW4 src/cri/mwsfsst.c mwsst_Call44
int mwsst_Call44(MwsfdSst *sst) {
    MwsfdInputCbTbl *tbl;
    int hn;
    int result = 0;

    if (mwsst_IsActive(sst) != 1) {
        return 0;
    }
    tbl = mwsst_GetCbTbl();
    hn = sst->extHn;
    if (tbl != 0 && tbl->func44 != 0) {
        result = tbl->func44(hn);
    }
    return result;
}

int MWSST_Create(MwsfdPly *ply, char *work, int size, int stmNo);

void MWSST_Restart(MwsfdPly *ply);


// src: DW4 src/cri/mwsfsst.c MWSST_Destroy
void MWSST_Destroy(MwsfdSst *sst) {
    int hn;
    SfdSj *sj;

    if (mwsst_IsActive(sst) == 1) {
        mwsst_GetCbTbl();
        hn = sst->extHn;
        sj = sst->sj;
        if (hn != 0) {
            MWSFSVM_GotoIdleBorder();
            mwsst_Stop((MwsfdSst *)hn);
            sst->created = 0;
            mwsst_DestroyExt(hn);
            sj->vtbl->destroy(sj);
            sst->extHn = 0;
            mwsst_Finish();
        }
    }
}


// src: DW4 src/cri/mwsfsst.c mwsst_GetCb
MwsfdInputCb *mwsst_GetCb(void) {
    return &mwsfd_input_cb_tbl;
}


// src: DW4 src/cri/mwsfsst.c mwsst_GetCbTbl
MwsfdInputCbTbl *mwsst_GetCbTbl(void) {
    return mwsfd_input_cb_tbl.tbl;
}


// src: DW4 src/cri/mwsfsst.c mwsfd_SetInputCbTbl
void mwsfd_SetInputCbTbl(MwsfdInputCbTbl *tbl) {
    mwsfd_input_cb_tbl.tbl = tbl;
}


// src: DW4 src/cri/mwsfsst.c mwsst_IsActive
int mwsst_IsActive(MwsfdSst *sst) {
    if (mwsst_GetCbTbl() == 0) {
        return 0;
    }
    if (sst->created != 1) {
        return 0;
    }
    return sst->extHn != 0;
}
