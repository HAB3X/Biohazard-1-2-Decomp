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

extern struct AdxfPtInfo {
    AdxfPtInfo *next;
    int size;
    int nfile;
    unsigned short nentry;
    signed char type;
     
    signed char rev;
    char fname[256];
    void *curdir;
    int base;
    unsigned int top;
};

extern AdxfPtInfo *adxf_ptinfo[256];

extern char D_0021BEB8[];

extern char D_0021BEE0[];

// src: DW4 src/cri/adxf.c adxf_ChkPrmGfr
int adxf_ChkPrmGfr(unsigned int ptid, int flid)  {
    AdxfPtInfo *ptinfo;

    if (ptid >= 256) {
        ADXERR_CallErrFunc1(D_0021BEB8 /* "E9040828:'ptid' is range outside." */);
        return -3;
    }
    ptinfo = adxf_ptinfo[ptid];
    if (ptinfo == 0) {
        ADXERR_CallErrFunc1(D_0021BEB8 /* "E9040828:'ptid' is range outside." */);
        return -3;
    }
    if (flid < 0 || flid >= ptinfo->nfile) {
        ADXERR_CallErrFunc1(D_0021BEE0 /* "E9040828:'flid' is range outside." */);
        return -3;
    }
    return 0;
}
