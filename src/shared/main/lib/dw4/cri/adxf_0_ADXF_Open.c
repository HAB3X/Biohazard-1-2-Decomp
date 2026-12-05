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

AdxfHandle *adxf_CreateAdxFs(void);

int adxf_SetFileInfoEx(AdxfHandle *adxf, const char *fname, void *dir);

// src: DW4 src/cri/adxf.c ADXF_Open
AdxfHandle *ADXF_Open(const char *fname, void *dir)  {
    AdxfHandle *adxf;
    adxf_SetCmdHstry(1, 0, (int)fname, (int)dir, -1);
    adxf = adxf_CreateAdxFs();
    if (adxf != 0) {
        if (adxf_SetFileInfoEx(adxf, fname, dir) < 0) {
            ADXF_Close(adxf);
            adxf = 0;
        }
    }
    adxf_SetCmdHstry(1, 1, (int)fname, (int)dir, -1);
    return adxf;
}

void ADXF_Close(AdxfHandle *adxf);
