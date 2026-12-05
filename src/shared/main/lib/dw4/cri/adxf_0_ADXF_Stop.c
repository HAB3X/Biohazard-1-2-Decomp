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

void adxf_SetCmdHstry(int id, int kind, int prm0, int prm1, int prm2);

void adxf_CloseSjStm(AdxfHandle *adxf);

void adxf_CloseSjStm(AdxfHandle *adxf);

extern char D_0021BCD8[];

extern char D_0021BD00[];

// src: DW4 src/cri/adxf.c ADXF_Stop
int ADXF_Stop(AdxfHandle *adxf)  {
    adxf_SetCmdHstry(5, 0, (int)adxf, -1, -1);
    if (adxf == 0) {
        ADXERR_CallErrFunc1(D_0021BCD8 /* "E9040822:'adxf' is NULL.(ADXF_Stop)" */);
        return -3;
    }
    if (adxf->stat != 1) {
        if (adxf->stat == 3) {
            adxf->stat = 1;
        } else {
            if (adxf->stm == 0) {
                ADXERR_CallErrFunc1(D_0021BD00 /* "E9040823:'adxf->stm' is NULL.(ADXF_Stop)" */);
                return -1;
            }
            ADXSTM_Stop(adxf->stm);
            ADXCRS_Lock();
            adxf->rdsct = ADXSTM_Tell(adxf->stm) - adxf->ofst;
            adxf_CloseSjStm(adxf);
            adxf->stat = 1;
            ADXCRS_Unlock();
            adxf_SetCmdHstry(5, 1, (int)adxf, -1, -1);
        }
    }
    return adxf->ofst;
}
