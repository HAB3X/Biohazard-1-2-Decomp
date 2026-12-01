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

void ADXSTM_ReleaseFileNw(AdxStmObj *stm);

void ADXSTM_ReleaseFile(AdxStmObj *stm);

int ADXSTM_IsOpenedFile(AdxStmObj *stm);

int ADXSTM_GetStat(AdxStmObj *stm);


// src: DW4 src/cri/adxstm.c ADXSTM_Seek
int ADXSTM_Seek(AdxStmObj *stm, int pos) {
    int size = stm->fsctsz; /* Outbreak's: the file size in bytes */

    stm->curpos = pos;
    if (size < pos * 2048) {
        stm->curpos = size / 2048 + (size - size / 2048 * 2048 > 0);
    }
    return stm->curpos;
}

int ADXSTM_Tell(AdxStmObj *stm);

void adxstm_start_sub(AdxStmObj *stm);

int ADXSTM_Start(AdxStmObj *stm);

int ADXSTM_Start2(AdxStmObj *stm, int maxsct);

void ADXSTM_StopNw(AdxStmObj *stm);

void ADXSTM_Stop(AdxStmObj *stm);

void ADXSTM_EntryEosFunc(AdxStmObj *stm, void (*func)(void *obj), void *obj);


/* A negative sector puts the end of the stream at the end of the file. */
// src: DW4 src/cri/adxstm.c ADXSTM_SetEos
void ADXSTM_SetEos(AdxStmObj *stm, int eos) {
    int size;

    if (eos >= 0) {
        stm->eos = eos;
        return;
    }
    /* Outbreak's keeps the file size in bytes there: the sectors, rounded up */
    size = stm->fsctsz;
    stm->eos = size / 2048 + (size - size / 2048 * 2048 > 0);
}

void adxstm_sj_internal_error(void);

void adxstmf_stat_exec(AdxStmObj *stm);

void ADXSTMF_ExecHndl(AdxStmObj *stm);

void ADXSTM_ExecServer(void);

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

void ADXSTM_OpenCvfs(AdxStmObj *stm);
