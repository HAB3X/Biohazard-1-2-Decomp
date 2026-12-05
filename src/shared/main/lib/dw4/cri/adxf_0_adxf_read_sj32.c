// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxf.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "dw4/string.h"
#include "dw4/cri/cri_adxf.h"
#include "dw4/cri/adxstm.h"
#include "dw4/cri/adxcrs.h"
#include "dw4/cri/adxerrs.h"
#include "dw4/cri/adx_ps2.h"
#include "dw4/cri/cri_cvfs.h"
#include "dw4/sony/libkernl.h"
#include "dw4/cri/sj.h"

extern struct AdxfHandle {
    signed char used;
    signed char stat;
    signed char sjflag;
    signed char stopnw;
    AdxStmObj *stm;
    SfdSj *sj;
    int fsize_sct;
    int fsize_byte;
    int ofst;
    int rqsct_ofst;
    int rqsct;
    int rdsct;
    void *buf;
    int bsize;
    int rqrdsct;
    int skpsct;
    void *dir;
    const char *fname;
    int stm_ofst;
    int stm_nsct;
};

// src: DW4 src/cri/adxf.c adxf_read_sj32
int adxf_read_sj32(AdxfHandle *adxf, int nsct, SfdSj *sj)  {
    int remaining;
    int count;
    if (ADXSTM_GetStat(adxf->stm) != 1) {
        ADXSTM_Stop(adxf->stm);
    }
    ADXCRS_Lock();
    remaining = adxf->fsize_sct - adxf->ofst;
    adxf->rdsct = 0;
    if (nsct < remaining) {
        remaining = nsct;
    }
    adxf->rqsct_ofst = adxf->skpsct + adxf->ofst;
    adxf->rqsct = remaining;
    if (remaining == 0) {
        adxf->stat = 3;
        count = 0;
    } else {
        ADXSTM_SetEos(adxf->stm, -1);
        ADXSTM_SetSj(adxf->stm, sj);
        ADXSTM_SetReqRdSize(adxf->stm, adxf->rqrdsct);
        adxf->stat = 2;
        adxf->stopnw = 0;
        ADXSTM_SetPause(adxf->stm, 0);
        ADXSTM_Seek(adxf->stm, adxf->ofst);
        ADXSTM_Start2(adxf->stm, adxf->rqsct);
        count = adxf->rqsct;
    }
    ADXCRS_Unlock();
    return count;
}
