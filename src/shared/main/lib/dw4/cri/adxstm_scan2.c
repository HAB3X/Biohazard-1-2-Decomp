// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxstm.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */
#include "dw4/cri/adxstm_ob.h" /* Outbreak's layout */
#include "dw4/cri/adxstm.h"
#include "dw4/string.h"
#include "dw4/cri/svm.h"
#include "dw4/cri/adx_ps2.h"
#include "dw4/cri/cri_adxt.h"
#include "dw4/cri/adxcrs.h"
#include "dw4/cri/adxerrs.h"
#include "dw4/cri/cri_cvfs.h"
#include "dw4/cri/cri_srd.h"
#include "dw4/cri/sj.h"

#define CVFS_STAT_COMPLETE 1

extern int adxstmf_nrml_ofst;
extern int adxstmf_nrml_num;
extern int adxstmf_rtim_ofst;
extern int adxstmf_rtim_num;

extern int adxstmf_svr_busy;

extern int adxstm_max_retry;
extern int adxstmf_nosj_cnt;

extern AdxStmObj adxstmf_obj[ADXSTM_MAX_OBJ];

void ADXT_SetupRtimeNumStm(int num);

void ADXSTMF_SetRtimNum(int num);

int ADXSTM_Init(void);

void ADXSTM_Reset(void);

void ADXSTM_Finish(void);

void ADXSTMF_SetupHandleMember(AdxStmObj *stm, CvFsHandle *fd, int fofst, int fsize, SfdSj *sj);

AdxStmObj *ADXSTMF_CreateCvfs(CvFsHandle *fd, int fofst, int fsize, SfdSj *sj);

AdxStmObj *ADXSTMF_CreateCvfsRt(CvFsHandle *fd, int fofst, int fsize, SfdSj *sj);

AdxStmObj *ADXSTM_Create(SfdSj *sj, int maxsct);

void ADXSTM_Destroy(AdxStmObj *stm);

void ADXSTM_BindFileNw(AdxStmObj *stm, const char *fname, void *dir, int ofst, int nsct);

void ADXSTM_BindFile(AdxStmObj *stm, const char *fname, void *dir, int ofst, int nsct);


// src: DW4 src/cri/adxstm.c ADXSTM_ReleaseFileNw
void ADXSTM_ReleaseFileNw(AdxStmObj *stm) {
    signed char opened;

    ADXSTM_StopNw(stm);
    SVM_Lock();
    opened = stm->opened;
    if (opened == 1) {
        stm->close_req = opened;
    }
    stm->open_req = 0;
    SVM_Unlock();
}


// src: DW4 src/cri/adxstm.c ADXSTM_ReleaseFile
void ADXSTM_ReleaseFile(AdxStmObj *stm) {
    ADXSTM_Stop(stm);
    ADXSTM_ReleaseFileNw(stm);
    while (stm->opened != 0) {
        ADXT_ExecFsSvr();
    }
}

int ADXSTM_IsOpenedFile(AdxStmObj *stm);


// src: DW4 src/cri/adxstm.c ADXSTM_GetStat
int ADXSTM_GetStat(AdxStmObj *stm) {
    return stm->stat;
}

int ADXSTM_Seek(AdxStmObj *stm, int pos);


// src: DW4 src/cri/adxstm.c ADXSTM_Tell
int ADXSTM_Tell(AdxStmObj *stm) {
    if (stm->fd == 0) {
        return 0;
    }
    return stm->curpos;
}


// src: DW4 src/cri/adxstm.c adxstm_start_sub
void adxstm_start_sub(AdxStmObj *stm) {
    stm->rdbyte = 0;
    stm->rtrycnt = 0;
    if (stm->fsctsz == 0) {
        stm->stat = ADXSTM_STAT_READEND;
    } else {
        stm->stat = ADXSTM_STAT_READ;
    }
    stm->rdflg = 0;
    stm->rdck.data = 0;
    stm->rdck.len = 0;
    stm->start_req = 1;
}

int ADXSTM_Start(AdxStmObj *stm);

int ADXSTM_Start2(AdxStmObj *stm, int maxsct);


/* A stream with a read in flight stops once the read ends; any other stops at once. */
// src: DW4 src/cri/adxstm.c ADXSTM_StopNw
void ADXSTM_StopNw(AdxStmObj *stm) {
    SVM_Lock();
    if (stm->stat == ADXSTM_STAT_READ && stm->rdflg == 1) {
        stm->stop_req = 1;
        if (stm->start_req == 1) {
            stm->start_req = 0;
        }
    } else {
        stm->stat = ADXSTM_STAT_STOP;
    }
    SVM_Unlock();
}

void ADXSTM_Stop(AdxStmObj *stm);


// src: DW4 src/cri/adxstm.c ADXSTM_EntryEosFunc
void ADXSTM_EntryEosFunc(AdxStmObj *stm, void (*func)(void *obj), void *obj) {
    /* matching construct: variant search — stmt order [1, 0]; the unit compiler (Sony EE GCC 2.96 -O2 -G0) keeps independent stores in source order, so the statements follow the retail store order */
    stm->eosfunc = func;
    stm->eosobj = obj;
}

void ADXSTM_SetEos(AdxStmObj *stm, int eos);

void adxstm_sj_internal_error(void);

void adxstmf_stat_exec(AdxStmObj *stm);

void ADXSTMF_ExecHndl(AdxStmObj *stm);

void ADXSTM_ExecServer(void);

int ADXSTM_GetCurSct(AdxStmObj *stm, int *nsct);


// src: DW4 src/cri/adxstm.c ADXSTM_GetBufSize
int ADXSTM_GetBufSize(AdxStmObj *stm, int *min, int *max) {
    *min = stm->minrdsz;
    *max = stm->maxrdsz;
    return 1;
}

SfdSj *ADXSTM_GetSj(AdxStmObj *stm);


// src: DW4 src/cri/adxstm.c ADXSTM_SetBufSize
int ADXSTM_SetBufSize(AdxStmObj *stm, int min, int max) {
    stm->minrdsz = min;
    stm->maxrdsz = max;
    return 1;
}


// src: DW4 src/cri/adxstm.c ADXSTM_SetReqRdSize
int ADXSTM_SetReqRdSize(AdxStmObj *stm, int nsct) {
    stm->reqrdsct = nsct;
    return 1;
}

void ADXSTM_EntryErrFunc(AdxStmObj *stm, int prio);

int ADXSTM_GetFileLen(AdxStmObj *stm);

int ADXSTM_GetFileSct(AdxStmObj *stm);


// src: DW4 src/cri/adxstm.c ADXSTM_SetPause
void ADXSTM_SetPause(AdxStmObj *stm, int sw) {
    stm->pause = sw;
}

int ADXSTM_GetPause(AdxStmObj *stm);

void ADXSTM_GetCvdfsStat(AdxStmObj *stm, int *stat);

int ADXSTM_GetFad(AdxStmObj *stm, int *fad);

int ADXSTM_GetFsizeSct(const char *fname, int *nsct);

int ADXSTM_GetFsizeByte(const char *fname, int *nbyte);


// src: DW4 src/cri/adxstm.c ADXSTM_SetSj
void ADXSTM_SetSj(AdxStmObj *stm, SfdSj *sj) {
    int n;

    stm->sj = sj;
    ADXCRS_Lock();
    n = sj->vtbl->getNumData(sj, 0);
    stm->buflen = n + sj->vtbl->getNumData(sj, 1);
    ADXCRS_Unlock();
    stm->minrdsz = stm->maxrdsz = stm->buflen;
}

void ADXSTM_SetRdSct(AdxStmObj *stm, int nsct);

void ADXSTM_SetOfst(AdxStmObj *stm, int ofst);

void ADXT_SetNumRetry(int num);

int ADXSTM_GetReadFlg(AdxStmObj *stm);

void ADXSTM_OpenCvfs(AdxStmObj *stm);
