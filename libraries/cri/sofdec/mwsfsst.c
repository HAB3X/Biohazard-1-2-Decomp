// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfsst.c */
/* CRI Sofdec player: an input stream of its own (SST), run through a table of functions that can be installed.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsst.c.
   Games: Both games. Versions: Japanese. */
#ifdef VERSION_F2   /* File 2's names for these */
#define mwsfd_input_cb_tbl mwsstmng
#endif
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */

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

MwsfdInputCb *mwsst_GetCb(void);
MwsfdInputCbTbl *mwsst_GetCbTbl(void);
int MWSST_IsEnable(MwsfdSst *sst);
void MWSFD_SetSstCh(MwsfdPly *ply, int stmNo);
int MWSST_CalcAdxWorkSize(int *size0, int *size1, int *size2);
int MWSST_CalcAixWorkSize(int *size0, int *size1, int *size2);

/* The work memory the input stream needs, with the smaller buffers.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsst.c MWSST_CalcWorkAlt
int MWSST_CalcWorkAlt(void) {
    int size0, size1, size2;

    return MWSST_CalcAdxWorkSize(&size0, &size1, &size2);
}

/* The work memory the input stream needs, with the larger buffers.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsst.c MWSST_CalcWorkLarge
int MWSST_CalcWorkLarge(void) {
    int size0, size1, size2;

    return MWSST_CalcAixWorkSize(&size0, &size1, &size2);
}

/* The larger sizes: the stream's work, its ring buffer and the ring's extra part; returns their sum.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsst.c MWSST_CalcAixWorkSize
int MWSST_CalcAixWorkSize(int *size0, int *size1, int *size2) {
    *size0 = 0x6952C;
    *size1 = 0x13C68;
    *size2 = 0x2000;
    return *size0 + *size1 + *size2;
}

/* Changes the video stream the input is played as.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsst.c MWSST_SetStmNo
void MWSST_SetStmNo(MwsfdPly *ply, int stmNo) {
    MWSFD_SetSstCh(ply, stmNo);
}

/* Runs the table's init, on the first call only.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsst.c MWSST_Init
void MWSST_Init(void) {
    MwsfdInputCb *cb = mwsst_GetCb();
    MwsfdInputCbTbl *tbl = mwsst_GetCbTbl();

    if (tbl != 0 && cb->nInit == 0) {
        if (tbl->init != 0) {
            tbl->init();
        }
        cb->nInit++;
    }
}

/* Runs the table's finish when the last init is undone.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsst.c MWSST_Finish
void MWSST_Finish(void) {
    MwsfdInputCb *cb = mwsst_GetCb();
    MwsfdInputCbTbl *tbl = mwsst_GetCbTbl();

    if (tbl != 0 && cb->nInit != 0 && --cb->nInit == 0 && tbl->finish != 0) {
        tbl->finish();
    }
}

/* Asks the table how much work memory the stream needs, in three sizes and in all; 0 without a table.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsst.c MWSST_CalcWorkSize
int MWSST_CalcWorkSize(int *size0, int *size1, int *size2) {
    MwsfdInputCbTbl *tbl = mwsst_GetCbTbl();
    int total = 0;

    if (tbl != 0 && tbl->calcWork != 0) {
        total = tbl->calcWork(size0, size1, size2);
    }
    return total;
}

/* Creates the stream in the work memory and returns its handle; 0 without a table.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsst.c MWSST_CreateCoreHn
int MWSST_CreateCoreHn(char *work, int size) {
    MwsfdInputCbTbl *tbl = mwsst_GetCbTbl();
    int hn = 0;

    if (tbl != 0 && tbl->create != 0) {
        hn = tbl->create(work, size);
    }
    return hn;
}

/* Frees the stream.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsst.c MWSST_DestroyCoreHn
void MWSST_DestroyCoreHn(int hn) {
    MwsfdInputCbTbl *tbl = mwsst_GetCbTbl();

    if (hn != 0 && tbl != 0 && tbl->destroy != 0) {
        tbl->destroy(hn);
    }
}

/* Starts the stream into its stream joint, when it is active. */
/* match: here and below the handle is read before the table is checked, as in the game (the load sits in the first
   branch's delay slot).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsst.c mwsst_Start
void mwsst_Start(MwsfdSst *sst) {
    MwsfdInputCbTbl *tbl;

    if (MWSST_IsEnable(sst) == 1) {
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

/* Stops the stream, when it is active.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsst.c MWSST_Stop
void MWSST_Stop(MwsfdSst *sst) {
    MwsfdInputCbTbl *tbl;

    if (MWSST_IsEnable(sst) == 1) {
        int hn;

        tbl = mwsst_GetCbTbl();
        hn = sst->extHn;
        if (tbl != 0 && tbl->stop != 0) {
            tbl->stop(hn);
        }
    }
}

/* The stream's state; 0 when it is not active.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsst.c mwsst_GetStat
int mwsst_GetStat(MwsfdSst *sst) {
    MwsfdInputCbTbl *tbl;
    int hn;
    int stat = 0;

    if (MWSST_IsEnable(sst) != 1) {
        return 0;
    }
    tbl = mwsst_GetCbTbl();
    hn = sst->extHn;
    if (tbl != 0 && tbl->getStat != 0) {
        stat = tbl->getStat(hn);
    }
    return stat;
}

/* Calls the table's function at offset 32 with two values, when the stream is active.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsst.c MWSST_GetTime
void MWSST_GetTime(MwsfdSst *sst, int a, int b) {
    MwsfdInputCbTbl *tbl;
    int hn;

    if (MWSST_IsEnable(sst) == 1) {
        tbl = mwsst_GetCbTbl();
        hn = sst->extHn;
        if (tbl != 0 && tbl->func32 != 0) {
            tbl->func32(hn, a, b);
        }
    }
}

/* Pauses the stream or lets it go on, when it is active.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsst.c mwsst_Pause
void mwsst_Pause(MwsfdSst *sst, int sw) {
    MwsfdInputCbTbl *tbl;

    if (MWSST_IsEnable(sst) == 1) {
        int hn;

        tbl = mwsst_GetCbTbl();
        hn = sst->extHn;
        if (tbl != 0 && tbl->pause != 0) {
            tbl->pause(hn, sw);
        }
    }
}

/* Calls the table's function at offset 40 with one value, when the stream is active.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsst.c MWSST_SetOutVol
void MWSST_SetOutVol(MwsfdSst *sst, int arg) {
    MwsfdInputCbTbl *tbl;

    if (MWSST_IsEnable(sst) == 1) {
        int hn;

        tbl = mwsst_GetCbTbl();
        hn = sst->extHn;
        if (tbl != 0 && tbl->func40 != 0) {
            tbl->func40(hn, arg);
        }
    }
}

/* Calls the table's function at offset 44 and returns its result; 0 when the stream is not active.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsst.c MWSST_GetOutVol
int MWSST_GetOutVol(MwsfdSst *sst) {
    MwsfdInputCbTbl *tbl;
    int hn;
    int result = 0;

    if (MWSST_IsEnable(sst) != 1) {
        return 0;
    }
    tbl = mwsst_GetCbTbl();
    hn = sst->extHn;
    if (tbl != 0 && tbl->func44 != 0) {
        result = tbl->func44(hn);
    }
    return result;
}

/* Stops and frees the stream and its stream joint.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsst.c MWSST_Destroy
void MWSST_Destroy(MwsfdSst *sst) {
    int hn;
    SfdSj *sj;

    if (MWSST_IsEnable(sst) == 1) {
        mwsst_GetCbTbl();
        hn = sst->extHn;
        sj = sst->sj;
        if (hn != 0) {
            MWSFSVM_GotoIdleBorder();
            /* @bug: the handle is passed where MWSST_Stop takes the stream. */
            MWSST_Stop((MwsfdSst *)hn);
            sst->created = 0;
            MWSST_DestroyCoreHn(hn);
            sj->vtbl->destroy(sj);
            sst->extHn = 0;
            MWSST_Finish();
        }
    }
}

/* The record that holds the function table and its init count.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsst.c mwsst_GetCb
MwsfdInputCb *mwsst_GetCb(void) {
    return &mwsfd_input_cb_tbl;
}

/* The installed function table, or 0.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsst.c mwsst_GetCbTbl
MwsfdInputCbTbl *mwsst_GetCbTbl(void) {
    return mwsfd_input_cb_tbl.tbl;
}

/* Installs the function table.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsst.c mwsfd_SetInputCbTbl
void mwsfd_SetInputCbTbl(MwsfdInputCbTbl *tbl) {
    mwsfd_input_cb_tbl.tbl = tbl;
}

/* Whether a table is installed and the stream exists and has a handle.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsst.c MWSST_IsEnable
int MWSST_IsEnable(MwsfdSst *sst) {
    if (mwsst_GetCbTbl() == 0) {
        return 0;
    }
    if (sst->created != 1) {
        return 0;
    }
    return sst->extHn != 0;
}
