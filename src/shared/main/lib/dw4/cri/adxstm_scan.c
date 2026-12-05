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

extern int adxstmf_svr_busy;

extern AdxStmObj adxstmf_obj[ADXSTM_MAX_OBJ];

// src: DW4 src/cri/adxstm.c ADXSTM_Init
int ADXSTM_Init(void)  {
    memset(adxstmf_obj, 0, sizeof(adxstmf_obj));
    return 1;
}

// src: DW4 src/cri/adxstm.c ADXSTM_Destroy
void ADXSTM_Destroy(AdxStmObj *stm)  {
    if (stm != 0) {
        ADXSTM_Stop(stm);
        ADXSTM_ReleaseFile(stm);
        stm->used = 0;
        memset(stm, 0, sizeof(AdxStmObj));
    }
}

void ADXSTM_BindFileNw(AdxStmObj *stm, const char *fname, void *dir, int ofst, int nsct);

// src: DW4 src/cri/adxstm.c ADXSTM_BindFile
void ADXSTM_BindFile(AdxStmObj *stm, const char *fname, void *dir, int ofst, int nsct)  {
    ADXSTM_BindFileNw(stm, fname, dir, ofst, nsct);
    do {
        ADXT_ExecFsSvr();
    } while (stm->open_req != 0);
}

void ADXSTM_ReleaseFile(AdxStmObj *stm);

void adxstm_start_sub(AdxStmObj *stm);

// src: DW4 src/cri/adxstm.c ADXSTM_Start
int ADXSTM_Start(AdxStmObj *stm)  {
    ADXCRS_Lock();
    adxstm_start_sub(stm);
    stm->maxsct = ADXSTM_NO_MAXSCT;
    ADXCRS_Unlock();
    return 1;
}

// src: DW4 src/cri/adxstm.c ADXSTM_Start2
int ADXSTM_Start2(AdxStmObj *stm, int maxsct)  {
    ADXCRS_Lock();
    adxstm_start_sub(stm);
    stm->maxsct = maxsct;
    ADXCRS_Unlock();
    return 1;
}

void ADXSTM_StopNw(AdxStmObj *stm);

// src: DW4 src/cri/adxstm.c ADXSTM_Stop
void ADXSTM_Stop(AdxStmObj *stm)  {
    ADXSTM_StopNw(stm);
    do {
        ADXT_ExecFsSvr();
    } while (stm->stat != ADXSTM_STAT_STOP || stm->rdck.data != 0);
}

void ADXSTMF_ExecHndl(AdxStmObj *stm);

// src: DW4 src/cri/adxstm.c ADXSTM_ExecServer
void ADXSTM_ExecServer(void)  {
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

/* Opens the bound file now, running the server step on this stream until the open is done. */
// src: DW4 src/cri/adxstm.c ADXSTM_OpenCvfs
void ADXSTM_OpenCvfs(AdxStmObj *stm)  {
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
