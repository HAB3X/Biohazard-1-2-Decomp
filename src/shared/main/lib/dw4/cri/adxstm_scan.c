// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxstm.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */
#define adxstmf_svr_busy adxstmf_execsvr_flg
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


// src: DW4 src/cri/adxstm.c ADXSTM_Init
int ADXSTM_Init(void) {
    memset(adxstmf_obj, 0, sizeof(adxstmf_obj));
    return 1;
}

void ADXSTM_Reset(void);

void ADXSTM_Finish(void);

void ADXSTMF_SetupHandleMember(AdxStmObj *stm, CvFsHandle *fd, int fofst, int fsize, SfdSj *sj);

AdxStmObj *ADXSTMF_CreateCvfs(CvFsHandle *fd, int fofst, int fsize, SfdSj *sj);

AdxStmObj *ADXSTMF_CreateCvfsRt(CvFsHandle *fd, int fofst, int fsize, SfdSj *sj);

AdxStmObj *ADXSTM_Create(SfdSj *sj, int maxsct);


// src: DW4 src/cri/adxstm.c ADXSTM_Destroy
void ADXSTM_Destroy(AdxStmObj *stm) {
    if (stm != 0) {
        ADXSTM_Stop(stm);
        ADXSTM_ReleaseFile(stm);
        stm->used = 0;
        memset(stm, 0, sizeof(AdxStmObj));
    }
}

void ADXSTM_BindFileNw(AdxStmObj *stm, const char *fname, void *dir, int ofst, int nsct);


// src: DW4 src/cri/adxstm.c ADXSTM_BindFile
void ADXSTM_BindFile(AdxStmObj *stm, const char *fname, void *dir, int ofst, int nsct) {
    ADXSTM_BindFileNw(stm, fname, dir, ofst, nsct);
    do {
        ADXT_ExecFsSvr();
    } while (stm->open_req != 0);
}

void ADXSTM_ReleaseFileNw(AdxStmObj *stm);

void ADXSTM_ReleaseFile(AdxStmObj *stm);

int ADXSTM_IsOpenedFile(AdxStmObj *stm);

int ADXSTM_GetStat(AdxStmObj *stm);

int ADXSTM_Seek(AdxStmObj *stm, int pos);

int ADXSTM_Tell(AdxStmObj *stm);

void adxstm_start_sub(AdxStmObj *stm);


// src: DW4 src/cri/adxstm.c ADXSTM_Start
int ADXSTM_Start(AdxStmObj *stm) {
    ADXCRS_Lock();
    adxstm_start_sub(stm);
    stm->maxsct = ADXSTM_NO_MAXSCT;
    ADXCRS_Unlock();
    return 1;
}


// src: DW4 src/cri/adxstm.c ADXSTM_Start2
int ADXSTM_Start2(AdxStmObj *stm, int maxsct) {
    ADXCRS_Lock();
    adxstm_start_sub(stm);
    stm->maxsct = maxsct;
    ADXCRS_Unlock();
    return 1;
}

void ADXSTM_StopNw(AdxStmObj *stm);


// src: DW4 src/cri/adxstm.c ADXSTM_Stop
void ADXSTM_Stop(AdxStmObj *stm) {
    ADXSTM_StopNw(stm);
    do {
        ADXT_ExecFsSvr();
    } while (stm->stat != ADXSTM_STAT_STOP || stm->rdck.data != 0);
}

void ADXSTM_EntryEosFunc(AdxStmObj *stm, void (*func)(void *obj), void *obj);

void ADXSTM_SetEos(AdxStmObj *stm, int eos);

void adxstm_sj_internal_error(void);

void adxstmf_stat_exec(AdxStmObj *stm);

void ADXSTMF_ExecHndl(AdxStmObj *stm);


// src: DW4 src/cri/adxstm.c ADXSTM_ExecServer
void ADXSTM_ExecServer(void) {
    int i;

    if (SVM_TestAndSet(&adxstmf_svr_busy) != 0) {
        for (i = 0; i < ADXSTM_MAX_OBJ; i++) {
            if (adxstmf_obj[i].used == 1) {
                ADXSTMF_ExecHndl(&adxstmf_obj[i]);
            }
        }
        *(volatile int *)&adxstmf_svr_busy = 0;
    }
}

int ADXSTM_GetCurSct(AdxStmObj *stm, int *nsct);

int ADXSTM_GetBufSize(AdxStmObj *stm, int *min, int *max);

SfdSj *ADXSTM_GetSj(AdxStmObj *stm);

int ADXSTM_SetBufSize(AdxStmObj *stm, int min, int max);

int ADXSTM_SetReqRdSize(AdxStmObj *stm, int nsct);

void ADXSTM_EntryErrFunc(AdxStmObj *stm, int prio);

int ADXSTM_GetFileLen(AdxStmObj *stm);

int ADXSTM_GetFileSct(AdxStmObj *stm);

void ADXSTM_SetPause(AdxStmObj *stm, int sw);

int ADXSTM_GetPause(AdxStmObj *stm);

void ADXSTM_GetCvdfsStat(AdxStmObj *stm, int *stat);

int ADXSTM_GetFad(AdxStmObj *stm, int *fad);

int ADXSTM_GetFsizeSct(const char *fname, int *nsct);

int ADXSTM_GetFsizeByte(const char *fname, int *nbyte);

void ADXSTM_SetSj(AdxStmObj *stm, SfdSj *sj);

void ADXSTM_SetRdSct(AdxStmObj *stm, int nsct);

void ADXSTM_SetOfst(AdxStmObj *stm, int ofst);

void ADXT_SetNumRetry(int num);

int ADXSTM_GetReadFlg(AdxStmObj *stm);


/* Opens the bound file now, running the server step on this stream until the open is done. */
// src: DW4 src/cri/adxstm.c ADXSTM_OpenCvfs
void ADXSTM_OpenCvfs(AdxStmObj *stm) {
    if (stm->fname != 0 && stm->fd == 0) {
        stm->open_req = 1;
        do {
            if (SVM_TestAndSet(&adxstmf_svr_busy) == 1) {
                ADXSTMF_ExecHndl(stm);
                adxstmf_svr_busy = 0;
            }
        } while (stm->open_req != 0);
    }
}
