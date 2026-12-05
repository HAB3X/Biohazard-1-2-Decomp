// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxf.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#include "dw4/cri/adxstm_ob.h" /* Outbreak's layout */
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

/* Outbreak's counts the sectors here, and the bytes from them */
extern char D_0021BE00[];

// src: DW4 src/cri/adxf.c ADXF_GetFsizeSct
int ADXF_GetFsizeSct(AdxfHandle *adxf)  {
    int sct;

    if (adxf == 0) {
        ADXERR_CallErrFunc1(D_0021BE00 /* "E9040828:'adxf' is NULL.(ADXF_GetFsizeSct)" */);
        return -3;
    }
    if (adxf->fsize_sct > 0xFFFFE) {
        ADXSTM_OpenCvfs(adxf->stm);
        if (ADXSTM_GetStat(adxf->stm) == 4) {
            return -5;
        }
    }
    sct = ADXSTM_GetFileLen(adxf->stm) / 2048;
    adxf->fsize_sct = sct;
    if (sct > 0xFFFFE) {
        return -5;
    }
    return sct;
}

// src: DW4 src/cri/adxf.c ADXF_GetFsizeByte
int ADXF_GetFsizeByte(AdxfHandle *adxf)  {
    return ADXF_GetFsizeSct(adxf) << 11;
}
