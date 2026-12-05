// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxf.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#define adxf_dcache_sw adxf_ocbi_fg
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

extern int adxf_dcache_sw;

void ADXF_Ocbi(void *base, int length);

void adxf_SetCmdHstry(int id, int kind, int prm0, int prm1, int prm2);

int adxf_read_sj32(AdxfHandle *adxf, int nsct, SfdSj *sj);

extern char D_0021BBF0[];

extern char D_0021BC18[];

extern char D_0021BC48[];

extern char D_0021BC70[];

// src: DW4 src/cri/adxf.c ADXF_ReadNw32
int ADXF_ReadNw32(AdxfHandle *adxf, int nsct, void *buf)  {
    SfdSj *sj;
    int size;
    int ret;
    adxf_SetCmdHstry(4, 0, (int)adxf, nsct, (int)buf);
    if (adxf == 0) {
        ADXERR_CallErrFunc1(D_0021BBF0 /* "E9040816:'adxf' is NULL.(ADXF_ReadNw32)" */);
        return -3;
    }
    if (nsct < 0) {
        ADXERR_CallErrFunc1(D_0021BC18 /* "E9040817:'nsct' is negative.(ADXF_ReadNw32)" */);
        return -3;
    }
    if (buf == 0) {
        ADXERR_CallErrFunc1(D_0021BC48 /* "E9040818:'buf' is NULL.(ADXF_ReadNw32)" */);
        return -3;
    }
    if (adxf->stat == 2)
        return 0;
    if (adxf->sj != 0) {
        ADXERR_CallErrFunc1(D_0021BC70 /* "E9040821:'sj' must be NULL.(ADXF_ReadNw32)" */);
        return -1;
    }
    size = nsct << 11;
    sj = SJRBF_Create(buf, size, 0);
    if (sj == 0)
        return -2;
    ADXCRS_Lock();
    adxf->buf = buf;
    adxf->sj = sj;
    adxf->bsize = size;
    if (adxf_dcache_sw == 1)
        ADXF_Ocbi(buf, size);
    ADXCRS_Unlock();
    ret = adxf_read_sj32(adxf, nsct, adxf->sj);
    if (ret <= 0) {
        ADXCRS_Lock();
        if (adxf->sj != 0) {
            adxf->sj->vtbl->destroy(adxf->sj);
            adxf->sj = 0;
        }
        ADXCRS_Unlock();
    }
    adxf->sjflag = 0;
    adxf_SetCmdHstry(4, 1, (int)adxf, nsct, (int)buf);
    return ret;
}
