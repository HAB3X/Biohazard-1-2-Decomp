// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > mwsfsst_f2.c */
/* CRI Sofdec player: an input stream of its own (SST), run through a table of functions that can be installed.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsst.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define mwsfd_input_cb_tbl mwsstmng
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

/* Starts the add-on sound-track player through its table, on the first call only. The add-on sound-track player is
   reached through a table of functions that a game installs only if it wants it.
   Games: File 2 only.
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

/* Shuts the add-on sound-track player down through its table, when the last user is done.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsst.c MWSST_Finish
void MWSST_Finish(void) {
    MwsfdInputCb *cb = mwsst_GetCb();
    MwsfdInputCbTbl *tbl = mwsst_GetCbTbl();

    if (tbl != 0 && cb->nInit != 0 && --cb->nInit == 0 && tbl->finish != 0) {
        tbl->finish();
    }
}

/* Asks the add-on's table how much work memory a sound-track player needs, as three sizes and their sum; 0 when no
   table is installed.
   Games: File 2 only.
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

/* Makes the add-on's sound-track player in the work memory, through its table. Out: its record, or 0 when no table
   is installed.
   Games: File 2 only.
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

/* Frees the add-on's sound-track player, through its table.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsst.c MWSST_DestroyCoreHn
void MWSST_DestroyCoreHn(int hn) {
    MwsfdInputCbTbl *tbl = mwsst_GetCbTbl();

    if (hn != 0 && tbl != 0 && tbl->destroy != 0) {
        tbl->destroy(hn);
    }
}

/* Starts the add-on sound-track player on its pipe, if a movie player has one.
   match: a note for programmers: the code is spelled this way because only this spelling rebuilds the game's exact
   machine code. here and below the handle is read before the table is checked, as in the game (the load sits in the
   first branch's delay slot).
   Games: File 2 only.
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

/* Stops the add-on sound-track player, if a movie player has one.
   Games: File 2 only.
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

/* Gives the add-on sound-track player's state; 0 when there is none.
   Games: File 2 only.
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

/* Asks the add-on sound-track player for its playing time, if there is one.
   Games: File 2 only.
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

/* Pauses the add-on sound-track player or lets it carry on, if there is one.
   Games: File 2 only.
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

/* Stops and frees a movie player's add-on sound-track player and its pipe, after letting the decoding job come to
   rest.
   Games: File 2 only.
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

/* Gives the record that holds the add-on's function table and its count of users.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsst.c mwsst_GetCb
MwsfdInputCb *mwsst_GetCb(void) {
    return &mwsfd_input_cb_tbl;
}

/* Gives the add-on's installed function table, or 0 when the game installed none.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsst.c mwsst_GetCbTbl
MwsfdInputCbTbl *mwsst_GetCbTbl(void) {
    return mwsfd_input_cb_tbl.tbl;
}

/* Says whether a movie player has a working add-on sound-track player: a table is installed, and the player was made
   and has its record.
   Games: File 2 only.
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
