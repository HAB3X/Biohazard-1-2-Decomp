// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfcre_scan.c */
/* CRI Sofdec player, creation: the stream joint it reads from, the picture user buffer and its memory blocks.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfcre.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */

#define MWSFD_MALLOC_MAX 32
#define MWSFD_ADDINF_BUF_SIZE 0x20000

extern char mwPlyAttachPicUsrBuf_short_msg[];
extern char E20010703B_MWSFCRE_SetSupplySj[];
extern char E2053003_not_enough_work_sfx_wk[];
extern char E2053004_not_enough_work_ainfsj_buf[];

typedef enum SfdSupplyKind {
    SFD_SUPPLY_INPUT_RING = 0,    /* the player's input ring */
    SFD_SUPPLY_MEM = 1,           /* a memory buffer */
    SFD_SUPPLY_USR = 2            /* a caller's SJ */
} SfdSupplyKind;

typedef struct SfdSupplyPrm {
    SfdSupplyKind kind;
    SfdSj *sj;
    unsigned int buf;
    int size;
    int xsize;
    int rsv;                      /* 0 here; a positive value makes SFD refuse a ring supply */
} SfdSupplyPrm;

void *MWSFD_Malloc(MwsfdPly *ply, int size);
void mwsfcre_AllFree(MwsfdPly *ply);

/* Tells a player's movie decoder which pipe its data comes from and where that pipe's memory lies. (A pipe is CRI's
   SJ, a queue of bytes; the input ring is the player's own pipe over its input area, used round and round.) There are
   three cases: the movie is in memory, the movie comes through the player's own input ring, or the game supplies a
   pipe of its own. With no pipe at all it does nothing. A failure stores error code -312 (the data source could not
   be set) and is reported. It runs each time a movie starts (mwPlyStartSeamless, mwSfdStartSj, mwSfdStartMem and
   mwsfsvr_StartStream call it).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfcre.c MWSFCRE_SetSupplySj
void MWSFCRE_SetSupplySj(MwsfdPly *ply) {
    SfdSj *sj = ply->sj;
    void *sfd = ply->sfd;
    SfdSupplyPrm prm;

    if (sj == 0) {
        return;
    }
    if (sj == ply->memSj) {
        prm.kind = SFD_SUPPLY_MEM;
        prm.sj = sj;
        prm.buf = (unsigned int)ply->memBuf;
        prm.size = ply->memSize;
        prm.xsize = 0;
        prm.rsv = 0;
    } else if (sj == ply->defSj) {
        prm.kind = SFD_SUPPLY_INPUT_RING;
        prm.sj = sj;
        prm.buf = (unsigned int)ply->inputBuf;
        prm.size = ply->inputBufSize;
        prm.xsize = ply->inputXSize;
        prm.rsv = 0;
    } else {
        prm.kind = ply->srcType;
        prm.sj = sj;
        prm.buf = ply->srcBuf;
        prm.size = ply->srcSize;
        prm.xsize = ply->srcXSize;
        prm.rsv = 0;
    }
    if (SFD_SetSupplySj(sfd, &prm) != 0) {
        MWSFLIB_SetErrCode(-312);
        MWSFSVM_Error(E20010703B_MWSFCRE_SetSupplySj);
    }
}

void mwsfcre_AttachPicUsrBuf(MwsfdPly *ply);

/* Makes an area the game supplies the place where pictures' extra data is kept; with no area given, the player's own
   one is used again. An area too small for the pictures that can be waiting (plus 4) is reported and refused. No code
   in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfcre.c mwPlyAttachPicUsrBuf
void mwPlyAttachPicUsrBuf(MwsfdPly *ply, char *buf, int size, int unit) {
    MwsfdPicUsrBuf *ub = &ply->attPicUsrBuf;
    MwsfdPicUsrBuf *sys = &ply->sysPicUsrBuf;

    if (buf == 0) {
        ub->addr = 0;
        ub->size = 0;
        ub->unit = 0;
        ply->picUsrBuf = sys;
    } else {
        if (size < (ply->cre.nfrmPoolWk + 4) * unit) {
            MWSFSVM_Error(mwPlyAttachPicUsrBuf_short_msg);
            return;
        }
        ub->addr = buf;
        ub->size = size;
        ub->unit = unit;
        ply->picUsrBuf = ub;
    }
    mwsfcre_AttachPicUsrBuf(ply);
}

/* Makes the ring pipe over a player's input area: a queue of bytes over memory used round and round (after its end,
   writing goes on from its start). mwPlyCreateSofdec calls it when the game makes a movie player.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfcre.c mwsfcre_CreateSj
SfdSj *mwsfcre_CreateSj(MwsfdPly *ply) {
    return SJRBF_Create(ply->inputBuf, ply->inputBufSize, ply->inputXSize);
}

/* Sets up a new player's memory book-keeping: the work area from the settings becomes the place blocks are taken
   from, with none taken yet. mwPlyCreateSofdec calls it when the game makes a movie player.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfcre.c mwsfcre_InitMemMng
void mwsfcre_InitMemMng(MwsfdPly *ply, MwsfdCreInf *cprm) {
    MwsfdMemPool *pool = &ply->pool;
    void **blk = &ply->mallocBlk[MWSFD_MALLOC_MAX - 1];
    int i;

    pool->base = cprm->work;
    pool->size = cprm->workSize;
    pool->cur = cprm->work;
    pool->used = 0;
    ply->mallocCnt = 0;
    for (i = MWSFD_MALLOC_MAX - 1; i >= 0; i--) {
        *blk-- = 0;
    }
}

/* Takes the memory for a player's picture converter and, when in use, 0x20000 bytes (128 KB) for the extra-data pipe
   (extra data a movie can carry besides pictures and sound). Out: 0, or -1 after an error report when memory runs out
   (everything taken so far is given back). mwPlyCreateSofdec calls it when the game makes a movie player.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfcre.c mwsfcre_MallocCompoWork
int mwsfcre_MallocCompoWork(MwsfdPly *ply) {
    MwsfdCreInf *cre = &ply->cre;
    int size = MWSFSFX_CalcHnWorkSiz(cre->maxWidth, cre->maxHeight);
    char *work = MWSFD_Malloc(ply, size);
    char *addInf;

    if (work == 0) {
        MWSFSVM_Error(E2053003_not_enough_work_sfx_wk);
        mwsfcre_AllFree(ply);
        return -1;
    }
    ply->sfxWork = work;
    ply->sfxWorkSize = size;
    if (MWSFTAG_IsUseAinfSj(cre) == 1) {
        addInf = MWSFD_Malloc(ply, MWSFD_ADDINF_BUF_SIZE);
        if (addInf == 0) {
            MWSFSVM_Error(E2053004_not_enough_work_ainfsj_buf);
            mwsfcre_AllFree(ply);
            return -1;
        }
        ply->addInfBase = addInf;
        ply->addInfSize = MWSFD_ADDINF_BUF_SIZE;
    } else {
        ply->addInfBase = 0;
        ply->addInfSize = 0;
    }
    return 0;
}

/* Counts one more memory block as held by a player. Out: the new count. MWSFD_Malloc calls it for each block taken.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfcre.c mwsfcre_IncMallocCnt
int mwsfcre_IncMallocCnt(MwsfdPly *ply) {
    return ++ply->mallocCnt;
}

/* Counts one memory block fewer as held by a player. Out: the new count. MWSFD_Free calls it for each block given
   back.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfcre.c mwsfcre_DecMallocCnt
int mwsfcre_DecMallocCnt(MwsfdPly *ply) {
    return --ply->mallocCnt;
}

/* Gives how many memory blocks a player holds. mwSfdDestroy asks it when the game removes a movie player.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfcre.c mwsfcre_GetMallocCnt
int mwsfcre_GetMallocCnt(MwsfdPly *ply) {
    return ply->mallocCnt;
}
