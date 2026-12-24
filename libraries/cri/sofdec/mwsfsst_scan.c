// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfsst_scan.c */
/* CRI Sofdec player: making and resetting the input stream of its own (SST).
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsst.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define SFD_SetStmObject SFD_SetElementOutSj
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

const char E303111_MWSST_Create_worksize_is_short[] = "E303111: MWSST_Create: worksize is short.";
const char E303112_MWSST_Create_cant_create_SJ[] = "E303112: MWSST_Create: can't create SJ.";
const char E303112_MWSST_Create_cant_create_corehn[] = "E303112: MWSST_Create: can't create corehn.";

void SFD_SetStmObject(void *sfd, int stmId, SfdSj *sj, int a3, int t0);
MwsfdInputCbTbl *mwsst_GetCbTbl(void);
int MWSST_IsEnable(MwsfdSst *sst);
void MWSST_Init(void);
int MWSST_CalcWorkSize(int *size0, int *size1, int *size2);
int MWSST_CreateCoreHn(char *work, int size);

/* Moves the add-on sound-track player's pipe from the movie sound track it was fed by to another one. (Sound tracks
   are numbered from 0xC0 in a movie file.)
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsst.c MWSFD_SetSstCh
void MWSFD_SetSstCh(MwsfdPly *ply, int stmNo) {
    MwsfdSst *sst = &ply->sst;
    void *sfd = ply->sfd;
    SfdSj *sj = sst->sj;

    SFD_SetStmObject(sfd, sst->stmNo + 0xC0, 0, 0, 0);
    SFD_SetStmObject(sfd, stmNo + 0xC0, sj, 0, 0);
    sst->stmNo = stmNo;
}

/* Makes a movie player's add-on sound-track player in the work memory given: first its own working room, then the
   ring pipe that the movie decoder fills with one of the movie's sound tracks. In: `ply`; `work`, `size`; `stmNo`,
   which sound track. Out: its record; 0 when no table is installed or, after an error report, the memory is too
   small or a part cannot be made.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsst.c MWSST_Create
int MWSST_Create(MwsfdPly *ply, char *work, int size, int stmNo) {
    MwsfdSst *sst = &ply->sst;
    void *sfd;
    int extSize;
    int ringSize;
    int ringXSize;
    int hn;     /* match: declared before sj; after it the two change registers */
    SfdSj *sj;

    if (mwsst_GetCbTbl() == 0) {
        return 0;
    }
    MWSST_Init();
    sfd = ply->sfd;
    sst->workSize = size;
    sst->work = work;
    sst->stmNo = stmNo;
    if (size < MWSST_CalcWorkSize(&extSize, &ringSize, &ringXSize)) {
        MWSFSVM_Error(E303111_MWSST_Create_worksize_is_short);
        return 0;
    }
    sj = SJRBF_Create(work + extSize, ringSize, ringXSize);
    if (sj == 0) {
        MWSFSVM_Error(E303112_MWSST_Create_cant_create_SJ);
        return 0;
    }
    sst->sj = sj;
    hn = MWSST_CreateCoreHn(work, extSize);
    if (hn == 0) {
        MWSFSVM_Error(E303112_MWSST_Create_cant_create_corehn);
        return 0;
    }
    sst->extHn = hn;
    sst->created = 1;
    SFD_SetStmObject(sfd, stmNo + 0xC0, sj, 0, 0);
    return hn;
}

/* Puts a movie player's add-on sound-track player back to its start: stops it, empties its pipe, and connects the
   pipe to the decoder again.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsst.c MWSST_Restart (the same bytes as this function, under the donor's name)
void MWSST_Reset(MwsfdPly *ply) {
    MwsfdSst *sst = &ply->sst;
    void *sfd = ply->sfd;
    int hn;
    SfdSj *sj;
    int stmNo;

    mwsst_GetCbTbl();
    hn = sst->extHn;
    sj = sst->sj;
    stmNo = sst->stmNo;
    if (MWSST_IsEnable(sst) != 1) {
        return;
    }
    if (hn != 0) {
        /* @bug: the handle is passed where MWSST_Stop takes the stream. */
        MWSST_Stop((MwsfdSst *)hn);
    }
    sj->vtbl->reset(sj);
    SFD_SetStmObject(sfd, stmNo + 0xC0, sj, 0, 0);
}

/* Gives the pipe that feeds a movie player's add-on sound-track player.
   Games: Both games.
   Versions: Japanese. */
SfdSj *mwPlyGetSstInputSj(MwsfdPly *ply) {
    return ply->sst.sj;
}

/* Gives the record of a movie player's add-on sound-track player.
   Games: Both games.
   Versions: Japanese. */
int mwPlyGetSstCoreHn(MwsfdPly *ply) {
    return ply->sst.extHn;
}
