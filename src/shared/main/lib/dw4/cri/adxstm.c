// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxstm.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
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


// src: DW4 src/cri/adxstm.c ADXT_SetupRtimeNumStm
void ADXT_SetupRtimeNumStm(int num) {
    adxstmf_nrml_num = num;
}


/* Reserves the last `num` handles of the table for real-time streams. */
// src: DW4 src/cri/adxstm.c ADXSTMF_SetRtimNum
void ADXSTMF_SetRtimNum(int num) {
    adxstmf_rtim_ofst = ADXSTM_MAX_OBJ - num;
    adxstmf_rtim_num = num;
}

int ADXSTM_Init(void);


// src: DW4 src/cri/adxstm.c ADXSTM_Reset
void ADXSTM_Reset(void) {
}


// src: DW4 src/cri/adxstm.c ADXSTM_Finish
void ADXSTM_Finish(void) {
}

void ADXSTMF_SetupHandleMember(AdxStmObj *stm, CvFsHandle *fd, int fofst, int fsize, SfdSj *sj);

AdxStmObj *ADXSTMF_CreateCvfs(CvFsHandle *fd, int fofst, int fsize, SfdSj *sj);

AdxStmObj *ADXSTMF_CreateCvfsRt(CvFsHandle *fd, int fofst, int fsize, SfdSj *sj);


/* A stream for up to 256 sectors at a time takes a normal handle, a larger one a real-time handle. */
// src: DW4 src/cri/adxstm.c ADXSTM_Create
AdxStmObj *ADXSTM_Create(SfdSj *sj, int maxsct) {
    AdxStmObj *stm;

    if (maxsct < 256) {
        stm = ADXSTMF_CreateCvfs(0, 0, 0, sj);
    } else {
        stm = ADXSTMF_CreateCvfsRt(0, 0, 0, sj);
    }
    return stm;
}

void ADXSTM_Destroy(AdxStmObj *stm);

void ADXSTM_BindFileNw(AdxStmObj *stm, const char *fname, void *dir, int ofst, int nsct);

void ADXSTM_BindFile(AdxStmObj *stm, const char *fname, void *dir, int ofst, int nsct);

void ADXSTM_ReleaseFileNw(AdxStmObj *stm);

void ADXSTM_ReleaseFile(AdxStmObj *stm);

int ADXSTM_IsOpenedFile(AdxStmObj *stm);

int ADXSTM_GetStat(AdxStmObj *stm);

int ADXSTM_Seek(AdxStmObj *stm, int pos);

int ADXSTM_Tell(AdxStmObj *stm);

void adxstm_start_sub(AdxStmObj *stm);

int ADXSTM_Start(AdxStmObj *stm);

int ADXSTM_Start2(AdxStmObj *stm, int maxsct);

void ADXSTM_StopNw(AdxStmObj *stm);

void ADXSTM_Stop(AdxStmObj *stm);

void ADXSTM_EntryEosFunc(AdxStmObj *stm, void (*func)(void *obj), void *obj);

void ADXSTM_SetEos(AdxStmObj *stm, int eos);


// src: DW4 src/cri/adxstm.c adxstm_sj_internal_error
void adxstm_sj_internal_error(void) {
    adxstmf_nosj_cnt++;
}

void adxstmf_stat_exec(AdxStmObj *stm);

void ADXSTMF_ExecHndl(AdxStmObj *stm);

void ADXSTM_ExecServer(void);


// src: DW4 src/cri/adxstm.c ADXSTM_GetCurSct
int ADXSTM_GetCurSct(AdxStmObj *stm, int *nsct) {
    *nsct = ADXSTM_Tell(stm);
    return 1;
}

int ADXSTM_GetBufSize(AdxStmObj *stm, int *min, int *max);


// src: DW4 src/cri/adxstm.c ADXSTM_GetSj
SfdSj *ADXSTM_GetSj(AdxStmObj *stm) {
    return stm->sj;
}

int ADXSTM_SetBufSize(AdxStmObj *stm, int min, int max);

int ADXSTM_SetReqRdSize(AdxStmObj *stm, int nsct);

void ADXSTM_EntryErrFunc(AdxStmObj *stm, int prio);


// src: DW4 src/cri/adxstm.c ADXSTM_GetFileLen
int ADXSTM_GetFileLen(AdxStmObj *stm) {
    return stm->fsize;
}

int ADXSTM_GetFileSct(AdxStmObj *stm);

void ADXSTM_SetPause(AdxStmObj *stm, int sw);

int ADXSTM_GetPause(AdxStmObj *stm);


// src: DW4 src/cri/adxstm.c ADXSTM_GetCvdfsStat
void ADXSTM_GetCvdfsStat(AdxStmObj *stm, int *stat) {
    *stat = cvFsGetStat(stm->fd);
}


/* PS2 discs have no frame address to report. */
// src: DW4 src/cri/adxstm.c ADXSTM_GetFad
int ADXSTM_GetFad(AdxStmObj *stm, int *fad) {
    *fad = 0;
    return 1;
}


// src: DW4 src/cri/adxstm.c ADXSTM_GetFsizeSct
int ADXSTM_GetFsizeSct(const char *fname, int *nsct) {
    int nbyte = cvFsGetFileSize(fname);
    int n = nbyte / ADXSTM_SCT_LEN;

    *nsct = n;
    if (nbyte - n * ADXSTM_SCT_LEN > 0) {
        *nsct = n + 1;
    }
    return 1;
}


// src: DW4 src/cri/adxstm.c ADXSTM_GetFsizeByte
int ADXSTM_GetFsizeByte(const char *fname, int *nbyte) {
    *nbyte = cvFsGetFileSize(fname);
    return 1;
}

void ADXSTM_SetSj(AdxStmObj *stm, SfdSj *sj);

void ADXSTM_SetRdSct(AdxStmObj *stm, int nsct);


// src: DW4 src/cri/adxstm.c ADXSTM_SetOfst
void ADXSTM_SetOfst(AdxStmObj *stm, int ofst) {
    stm->fofst = ofst;
    ADXSTM_Seek(stm, 0);
}


// src: DW4 src/cri/adxstm.c ADXT_SetNumRetry
void ADXT_SetNumRetry(int num) {
    adxstm_max_retry = num;
}

int ADXSTM_GetReadFlg(AdxStmObj *stm);

void ADXSTM_OpenCvfs(AdxStmObj *stm);
