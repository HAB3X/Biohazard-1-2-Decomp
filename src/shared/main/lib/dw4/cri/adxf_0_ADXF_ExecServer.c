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

#define ADXF_HANDLE_COUNT 16

extern AdxfHandle adxf_obj[ADXF_HANDLE_COUNT];

void adxf_ExecOne(AdxfHandle *adxf);

// src: DW4 src/cri/adxf.c ADXF_ExecServer
void ADXF_ExecServer(void)  {
    AdxfHandle *adxf;
    int remaining;
    remaining = 15;
    ADXCRS_Lock();
    adxf = adxf_obj;
    do {
        if (adxf->used == 1) {
            adxf_ExecOne(adxf);
        }
        remaining--;
        adxf++;
    } while (remaining >= 0);
    ADXCRS_Unlock();
}
