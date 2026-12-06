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

// src: DW4 src/cri/adxstm.c ADXSTM_ReleaseFileNw
void ADXSTM_ReleaseFileNw(AdxStmObj *stm)  {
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
void ADXSTM_ReleaseFile(AdxStmObj *stm)  {
    ADXSTM_Stop(stm);
    ADXSTM_ReleaseFileNw(stm);
    while (stm->opened != 0) {
        ADXT_ExecFsSvr();
    }
}

// src: DW4 src/cri/adxstm.c ADXSTM_GetStat
int ADXSTM_GetStat(AdxStmObj *stm)  {
    return stm->stat;
}

// src: DW4 src/cri/adxstm.c ADXSTM_Tell
int ADXSTM_Tell(AdxStmObj *stm)  {
    if (stm->fd == 0) {
        return 0;
    }
    return stm->curpos;
}

// src: DW4 src/cri/adxstm.c adxstm_start_sub
void adxstm_start_sub(AdxStmObj *stm)  {
    stm->rdbyte = 0;
    stm->rtrycnt = 0;
    if (stm->fsize == 0) {
        stm->stat = ADXSTM_STAT_READEND;
    } else {
        stm->stat = ADXSTM_STAT_READ;
    }
    stm->rdflg = 0;
    stm->rdck.data = 0;
    stm->rdck.len = 0;
    stm->start_req = 1;
}

/* A stream with a read in flight stops once the read ends; any other stops at once. */
// src: DW4 src/cri/adxstm.c ADXSTM_StopNw
void ADXSTM_StopNw(AdxStmObj *stm)  {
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
void ADXSTM_EntryEosFunc(AdxStmObj *stm, void (*func)(void *obj), void *obj)  {
    /* matching construct: variant search — stmt order [1, 0]; the unit compiler (Sony EE GCC 2.96 -O2 -G0) keeps independent stores in source order, so the statements follow the retail store order */
    stm->eosfunc = func;
    stm->eosobj = obj;
}

// src: DW4 src/cri/adxstm.c ADXSTM_GetBufSize
int ADXSTM_GetBufSize(AdxStmObj *stm, int *min, int *max)  {
    *min = stm->minrdsz;
    *max = stm->maxrdsz;
    return 1;
}

// src: DW4 src/cri/adxstm.c ADXSTM_SetBufSize
int ADXSTM_SetBufSize(AdxStmObj *stm, int min, int max)  {
    stm->minrdsz = min;
    stm->maxrdsz = max;
    return 1;
}

// src: DW4 src/cri/adxstm.c ADXSTM_SetReqRdSize
int ADXSTM_SetReqRdSize(AdxStmObj *stm, int nsct)  {
    stm->reqrdsct = nsct;
    return 1;
}

// src: DW4 src/cri/adxstm.c ADXSTM_SetPause
void ADXSTM_SetPause(AdxStmObj *stm, int sw)  {
    stm->pause = sw;
}

// src: DW4 src/cri/adxstm.c ADXSTM_SetSj
void ADXSTM_SetSj(AdxStmObj *stm, SfdSj *sj)  {
    int n;

    stm->sj = sj;
    ADXCRS_Lock();
    n = sj->vtbl->getNumData(sj, 0);
    stm->buflen = n + sj->vtbl->getNumData(sj, 1);
    ADXCRS_Unlock();
    stm->minrdsz = stm->maxrdsz = stm->buflen;
}

signed char get_CRI_file_stream_owned_open_file_flag(void *stm) {
    return ((signed char *)stm)[0x45];
}

signed char get_CRI_file_stream_pause_request_byte_candidate(void *stm) {
    return ((signed char *)stm)[0x40];
}

/* Sets the +0x10 length from a number of 2 KB sectors. */
void set_CRI_file_stream_length_from_sector_count(void *stm, int nsct) {
    *(int *)((char *)stm + 0x10) = nsct << 11;
}
