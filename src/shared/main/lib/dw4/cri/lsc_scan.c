// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/lsc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */
#include "dw4/cri/adxstm_ob.h" /* Outbreak's layout */
#include "dw4/cri/lsc.h"
#include "dw4/string.h"
#include "dw4/cri/adxstm.h"
#include "dw4/newlib/newlib_stdio.h"

#define LSC_MAX_OBJ 32

extern enum LscStmStat {
    LSC_STM_STAT_WAIT = 0,
    LSC_STM_STAT_READ = 1,
    LSC_STM_STAT_END = 2
};

typedef struct LscCrs {
    int word[4];
} LscCrs;

extern LscObj lsc_objs[LSC_MAX_OBJ];

void LSC_LockCrs(LscCrs *crs);
void LSC_UnlockCrs(LscCrs *crs);
void lsc_ExecHndl(LscObj *lsc);

LscObj *lsc_Alloc(void);

LscObj *LSC_Create(SfdSj *sj);

void LSC_Destroy(LscObj *lsc);

void LSC_SetStmHndl(LscObj *lsc, void *stm);

int LSC_EntryFname(LscObj *lsc, const char *fname);

int LSC_EntryFileRange(LscObj *lsc, const char *fname, void *dir, int ofst, int nsct);

void LSC_ResetEntry(LscObj *lsc);

void LSC_Start(LscObj *lsc);

void LSC_Stop(LscObj *lsc);

void LSC_Pause(LscObj *lsc, int sw);

void LSC_ExecServer(void);

int LSC_GetStat(LscObj *lsc);

int LSC_GetNumStm(LscObj *lsc);

int LSC_GetStmId(LscObj *lsc, int no);

const char *LSC_GetStmFname(LscObj *lsc, int id);

int LSC_GetStmStat(LscObj *lsc, int id);

int LSC_GetStmRdSct(LscObj *lsc, int id);

void LSC_SetFlowLimit(LscObj *lsc, int min);

int LSC_GetFlowLimit(LscObj *lsc);

extern LscStatFunc lsc_stat_func;
extern void *lsc_stat_obj;
extern void *lsc_stat_usr;
extern int lsc_stat_reserved;
extern LscErrFunc lsc_err_func;
extern void *lsc_err_obj;
extern char lsc_err_msg[256];
extern char *volatile lsc_build;
extern char lsc_objs_tag[];
extern int lsc_init_cnt;
extern LscObj lsc_objs[LSC_MAX_OBJ];

void LSC_EntryChgStatFunc(LscStatFunc func, void *obj, void *usr);

void LSC_CallStatFunc(void);

void LSC_SetLpFlg(LscObj *lsc, int loop);

#define LSC_LOCK() do { SJCRS_Lock(); } while (0)

void LSC_LockCrs(LscCrs *crs);

void LSC_UnlockCrs(LscCrs *crs);

void LSC_EntryErrFunc(LscErrFunc func, void *obj);

void LSC_CallErrFunc(const char *format, ...);

void lsc_EntrySvrInt(void);

void lsc_DeleteSvrInt(void);

void LSC_Init(void);

void LSC_Finish(void);

void lsc_StatWait(LscObj *lsc);


extern char D_0021F118[];
// src: DW4 src/cri/lsc.c lsc_StatRead
void lsc_StatRead(LscObj *lsc) {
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

void lsc_EndStm(LscObj *lsc);

void lsc_ExecHndl(LscObj *lsc);
