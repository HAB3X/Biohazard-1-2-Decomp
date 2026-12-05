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

extern char D_0021BB38[];

// src: DW4 src/cri/adxf.c adxf_SetFileInfoEx
int adxf_SetFileInfoEx(AdxfHandle *adxf, const char *fname, void *dir)  {
    int size;
    if (fname == 0) {
        ADXERR_CallErrFunc1(D_0021BB38 /* "E9081901:illigal parameter fname=null.(ADXF_Open)" */);
        return -1;
    }
    adxf->dir = dir;
    adxf->fname = fname;
    adxf->ofst = 0;
    ADXSTM_BindFile(adxf->stm, fname, dir, 0, 0xfffff);
    if (ADXSTM_GetStat(adxf->stm) == 4) {
        ADXSTM_ReleaseFile(adxf->stm);
        return -1;
    }
    adxf->fsize_byte = ADXSTM_GetFileLen(adxf->stm);
    size = adxf->fsize_byte / 2048; /* Outbreak's counts the sectors itself */
    adxf->stm_ofst = 0;
    adxf->fsize_sct = size;
    adxf->stm_nsct = size;
    return 0;
}
