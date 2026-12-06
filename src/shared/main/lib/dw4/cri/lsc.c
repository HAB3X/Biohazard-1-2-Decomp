// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/lsc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "dw4/cri/adxstm_ob.h" /* Outbreak's layout */
#include "dw4/cri/lsc.h"
#include "dw4/string.h"
#include "dw4/cri/adxstm.h"
#include "dw4/newlib/newlib_stdio.h"

extern enum LscStmStat {
    LSC_STM_STAT_WAIT = 0,
    LSC_STM_STAT_READ = 1,
    LSC_STM_STAT_END = 2
};

typedef struct LscCrs {
    int word[4];
} LscCrs;

void LSC_LockCrs(LscCrs *crs);

void LSC_UnlockCrs(LscCrs *crs);

LscObj *lsc_Alloc(void);

extern char D_0021EF88[];

extern char D_0021EFB8[];

// src: DW4 src/cri/lsc.c LSC_Create
LscObj *LSC_Create(SfdSj *sj)  {
    LscCrs crs;
    LscObj *lsc;
    int size;
    int i;

    if (sj == 0) {
        LSC_CallErrFunc(D_0021EF88 /* "E0001: Illigal parameter=sj (LSC_Create)\n" */);
        return 0;
    }
    LSC_LockCrs(&crs);
    lsc = lsc_Alloc();
    if (lsc == 0) {
        LSC_CallErrFunc(D_0021EFB8 /* "E0002: Not enough instance (LSC_Create)\n" */);
    } else {
        lsc->stat = LSC_STAT_STOP;
        lsc->sj = sj;
        size = sj->vtbl->getNumData(sj, 0) + sj->vtbl->getNumData(sj, 1);
        lsc->flow_max = size;
        lsc->flow_min = size * 8 / 10;
        for (i = LSC_MAX_STM - 1; i >= 0; i--) {
            lsc->stms[i].stat = LSC_STM_STAT_WAIT;
        }
        lsc->used = 1;
    }
    LSC_UnlockCrs(&crs);
    return lsc;
}

// src: DW4 src/cri/lsc.c LSC_Destroy
void LSC_Destroy(LscObj *lsc)  {
    if (lsc != 0) {
        LSC_Stop(lsc);
        lsc->used = 0;
        memset(lsc, 0, sizeof(LscObj));
    }
}

// src: DW4 src/cri/lsc.c LSC_SetStmHndl
void LSC_SetStmHndl(LscObj *lsc, void *stm)  {
    lsc->stm = stm;
}

// src: DW4 src/cri/lsc.c LSC_EntryFname
int LSC_EntryFname(LscObj *lsc, const char *fname)  {
    return LSC_EntryFileRange(lsc, fname, 0, 0, 0xFFFFF);
}

extern char D_0021EFE8[];

extern char D_0021F010[];

// src: DW4 src/cri/lsc.c LSC_EntryFileRange
int LSC_EntryFileRange(LscObj *lsc, const char *fname, void *dir, int ofst, int nsct)  {
    LscStm *stm;
    int last;
    unsigned int len;
    unsigned int i;
    int prev;
    int id;

    if (lsc == 0) {
        LSC_CallErrFunc(D_0021EFE8 /* "E0003: Illigal parameter lsc=NULL\n" */);
        return -1;
    }
    if (lsc->nstm >= LSC_MAX_STM) {
        return -1;
    }
    if (fname == 0) {
        LSC_CallErrFunc(D_0021F010 /* "E0011: Illigal parameter fname=%s\n" */, fname);
        return -1;
    }
    last = (lsc->wpos + LSC_MAX_STM - 1) % LSC_MAX_STM;
    stm = &lsc->stms[lsc->wpos];
    stm->fname = fname;
    prev = lsc->stms[last].id;
    id = 0;
    if (prev != 0x7FFFFFFF) {
        id = prev + 1;
    }
    stm->id = id;
    len = strlen(fname);
    stm->fname_sum = 0;
    for (i = 0; i < len; i++) {
        stm->fname_sum += (unsigned char)fname[i];
    }
    stm->ofst = ofst;
    stm->nsct = nsct;
    stm->rdsct = 0;
    stm->stat = LSC_STM_STAT_WAIT;
    stm->dir = dir;
    lsc->wpos = (lsc->wpos + 1) % LSC_MAX_STM;
    lsc->nstm++;
    if (lsc->stat == LSC_STAT_WAIT) {
        lsc->stat = LSC_STAT_EXEC;
    }
    return id;
}

extern char D_0021EFE8[];

// src: DW4 src/cri/lsc.c LSC_ResetEntry
void LSC_ResetEntry(LscObj *lsc)  {
    if (lsc == 0) {
        LSC_CallErrFunc(D_0021EFE8 /* "E0003: Illigal parameter lsc=NULL\n" */);
        return;
    }
    if (lsc->stat == LSC_STAT_STOP) {
        lsc->wpos = 0;
        lsc->rpos = 0;
        lsc->nstm = 0;
    }
}

extern char D_0021EFE8[];

// src: DW4 src/cri/lsc.c LSC_Start
void LSC_Start(LscObj *lsc)  {
    if (lsc == 0) {
        LSC_CallErrFunc(D_0021EFE8 /* "E0003: Illigal parameter lsc=NULL\n" */);
        return;
    }
    if (lsc->stat != LSC_STAT_STOP) {
        LSC_Stop(lsc);
    }
    if (lsc->nstm > 0) {
        lsc->stat = LSC_STAT_EXEC;
    } else {
        lsc->stat = LSC_STAT_WAIT;
    }
}

extern char D_0021EFE8[];

// src: DW4 src/cri/lsc.c LSC_Stop
void LSC_Stop(LscObj *lsc)  {
    if (lsc == 0) {
        LSC_CallErrFunc(D_0021EFE8 /* "E0003: Illigal parameter lsc=NULL\n" */);
        return;
    }
    if (lsc->stat != LSC_STAT_STOP) {
        lsc->stat = LSC_STAT_STOP;
        if (lsc->stm != 0 && lsc->reading == 1) {
            ADXSTM_Stop(lsc->stm);
            lsc->reading = 0;
        }
        lsc->stm_size = 0;
        LSC_ResetEntry(lsc);
        lsc->errcnt = 0;
    }
}

extern char D_0021EFE8[];

extern char D_0021F058[];

// src: DW4 src/cri/lsc.c LSC_GetStmStat
int LSC_GetStmStat(LscObj *lsc, int id)  {
    int i;

    if (lsc == 0) {
        LSC_CallErrFunc(D_0021EFE8 /* "E0003: Illigal parameter lsc=NULL\n" */);
        return -1;
    }
    for (i = 0; i < LSC_MAX_STM; i++) {
        if (lsc->stms[i].id == id) {
            break;
        }
    }
    if (i == LSC_MAX_STM) {
        LSC_CallErrFunc(D_0021F058 /* "E0012: Can not find stream ID =%d\n" */, id);
        return -1;
    }
    return lsc->stms[i].stat;
}

extern char D_0021EFE8[];

extern char D_0021F058[];

// src: DW4 src/cri/lsc.c LSC_GetStmRdSct
int LSC_GetStmRdSct(LscObj *lsc, int id)  {
    int i;

    if (lsc == 0) {
        LSC_CallErrFunc(D_0021EFE8 /* "E0003: Illigal parameter lsc=NULL\n" */);
        return 0;
    }
    for (i = 0; i < LSC_MAX_STM; i++) {
        if (lsc->stms[i].id == id) {
            break;
        }
    }
    if (i == LSC_MAX_STM) {
        LSC_CallErrFunc(D_0021F058 /* "E0012: Can not find stream ID =%d\n" */, id);
        return 0;
    }
    return lsc->stms[i].rdsct;
}

extern char D_0021EFE8[];

extern char D_0021F080[];

// src: DW4 src/cri/lsc.c LSC_SetFlowLimit
void LSC_SetFlowLimit(LscObj *lsc, int min)  {
    if (lsc == 0) {
        LSC_CallErrFunc(D_0021EFE8 /* "E0003: Illigal parameter lsc=NULL\n" */);
        return;
    }
    if (min < 0 || lsc->flow_max < min) {
        LSC_CallErrFunc(D_0021F080 /* "E0010: Illigal parameter min_val=%d\n" */, min);
        return;
    }
    lsc->flow_min = min;
}

extern char D_0021EFE8[];

// src: DW4 src/cri/lsc.c LSC_GetFlowLimit
int LSC_GetFlowLimit(LscObj *lsc)  {
    if (lsc == 0) {
        LSC_CallErrFunc(D_0021EFE8 /* "E0003: Illigal parameter lsc=NULL\n" */);
        return -1;
    }
    return lsc->flow_min;
}

extern LscStatFunc lsc_stat_func;

extern void *lsc_stat_obj;

extern void *lsc_stat_usr;

extern LscErrFunc lsc_err_func;

extern void *lsc_err_obj;

extern char lsc_err_msg[256];

// src: DW4 src/cri/lsc.c LSC_EntryChgStatFunc
void LSC_EntryChgStatFunc(LscStatFunc func, void *obj, void *usr)  {
    if (func == 0) {
        lsc_stat_func = 0;
        lsc_stat_obj = 0;
        lsc_stat_usr = 0;
        return;
    }
    lsc_stat_func = func;
    lsc_stat_obj = obj;
    lsc_stat_usr = usr;
}

// src: DW4 src/cri/lsc.c LSC_CallStatFunc
void LSC_CallStatFunc(void)  {
    if (lsc_stat_func != 0) {
        lsc_stat_func(lsc_stat_obj, lsc_stat_usr);
    }
}

extern char D_0021EFE8[];

// src: DW4 src/cri/lsc.c LSC_SetLpFlg
void LSC_SetLpFlg(LscObj *lsc, int loop)  {
    if (lsc == 0) {
        LSC_CallErrFunc(D_0021EFE8 /* "E0003: Illigal parameter lsc=NULL\n" */);
        return;
    }
    lsc->loop = loop;
}

#define LSC_LOCK() do { SJCRS_Lock(); } while (0)

// src: DW4 src/cri/lsc.c LSC_LockCrs
void LSC_LockCrs(LscCrs *crs)  {
    LSC_LOCK();
}

// src: DW4 src/cri/lsc.c LSC_UnlockCrs
void LSC_UnlockCrs(LscCrs *crs)  {
    SJCRS_Unlock();
}

// src: DW4 src/cri/lsc.c LSC_EntryErrFunc
void LSC_EntryErrFunc(LscErrFunc func, void *obj)  {
    if (func == 0) {
        lsc_err_func = 0;
        lsc_err_obj = 0;
        return;
    }
    lsc_err_func = func;
    lsc_err_obj = obj;
}

// src: DW4 src/cri/lsc.c LSC_CallErrFunc
void LSC_CallErrFunc(const char *format, ...)  {
    va_list args;

    va_start(args, format);
    vsprintf(lsc_err_msg, format, args);
    va_end(args);
    if (lsc_err_func != 0) {
        lsc_err_func(lsc_err_obj, lsc_err_msg);
    }
}

// src: DW4 src/cri/lsc.c lsc_EntrySvrInt
void lsc_EntrySvrInt(void)  {
}

// src: DW4 src/cri/lsc.c lsc_DeleteSvrInt
void lsc_DeleteSvrInt(void)  {
}

extern char D_0021F0D8[];

// src: DW4 src/cri/lsc.c lsc_StatWait
void lsc_StatWait(LscObj *lsc)  {
    LscStm *stm = &lsc->stms[lsc->rpos];
    const char *fname;
    unsigned int len;
    unsigned int i;
    int sum;

    if (lsc->nstm <= 0) {
        return;
    }
    ADXSTM_StopNw(lsc->stm);
    ADXSTM_ReleaseFileNw(lsc->stm);
    fname = stm->fname;
    len = strlen(fname);
    sum = 0;
    for (i = 0; i < len; i++) {
        sum += (unsigned char)fname[i];
    }
    if (sum != stm->fname_sum) {
        LSC_CallErrFunc(D_0021F0D8 /* "E0013: '%s' is different from entry file name.(LSC_ExecServer)\n" */, stm->fname);
        return;
    }
    ADXSTM_BindFileNw(lsc->stm, stm->fname, stm->dir, stm->ofst, stm->nsct);
    ADXSTM_SetEos(lsc->stm, stm->nsct);
    lsc->stm_size = stm->nsct;
    stm->rdsct = 0;
    lsc->reading = 0;
    ADXSTM_SetBufSize(lsc->stm, lsc->flow_min, lsc->flow_max);
    ADXSTM_Seek(lsc->stm, 0);
    ADXSTM_Start(lsc->stm);
    lsc->reading = 1;
    stm->stat = LSC_STM_STAT_READ;
}

// src: DW4 src/cri/lsc.c lsc_EndStm
void lsc_EndStm(LscObj *lsc)  {
    const char *fname = 0;
    void *dir = 0;
    int ofst = 0;
    int nsct = 0;
    LscStm *stm;

    if (lsc->stm == 0) {
        return;
    }
    if (lsc->loop == 1) {
        stm = &lsc->stms[lsc->rpos];
        fname = stm->fname;
        dir = stm->dir;
        ofst = stm->ofst;
        nsct = stm->nsct;
    }
    lsc->rpos = (lsc->rpos + 1) % LSC_MAX_STM;
    if (--lsc->nstm <= 0) {
        LSC_CallStatFunc();
        lsc->stat = LSC_STAT_WAIT;
    }
    if (lsc->loop == 1) {
        LSC_EntryFileRange(lsc, fname, dir, ofst, nsct);
    }
}

extern char D_0021F118[];

// src: DW4 src/cri/lsc.c lsc_StatRead
void lsc_StatRead(LscObj *lsc)  {
    LscStm *stm;
    int stat;

    if (lsc->stm == 0) {
        LSC_CallErrFunc(D_0021F118 /* "E0007: lsc->fp=NULL\n" */);
        return;
    }
    stm = &lsc->stms[lsc->rpos];
    stat = ADXSTM_GetStat(lsc->stm); /* Outbreak's tests the error first */
    if (stat == 4) {
        lsc->stat = LSC_STAT_ERROR;
    } else if (stat == 2) {
        stm->rdsct = ADXSTM_Tell(lsc->stm);
    } else if (stat == 3) {
        stm->rdsct = lsc->stm_size;
        stm->stat = LSC_STM_STAT_END;
    }
}

// src: DW4 src/cri/lsc.c lsc_ExecHndl
void lsc_ExecHndl(LscObj *lsc)
{
    if (lsc->pause != 1 && lsc->stat == LSC_STAT_EXEC && lsc->nstm > 0) {
        if (lsc->stms[lsc->rpos].stat == LSC_STM_STAT_READ) {
            lsc_StatRead(lsc);
        }
        if (lsc->stms[lsc->rpos].stat == LSC_STM_STAT_END) {
            lsc_EndStm(lsc);
        }
        if (lsc->stms[lsc->rpos].stat == LSC_STM_STAT_WAIT) {
            lsc_StatWait(lsc);
        }
    }
}
