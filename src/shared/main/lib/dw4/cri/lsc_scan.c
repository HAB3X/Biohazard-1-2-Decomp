// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/lsc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#include "dw4/cri/adxstm_ob.h" /* Outbreak's layout */
#include "dw4/cri/lsc.h"
#include "dw4/string.h"
#include "dw4/cri/adxstm.h"
#include "dw4/newlib/newlib_stdio.h"

extern enum LscStmStat {
    LSC_STM_STAT_WAIT = 0,
    LSC_STM_STAT_READ = 1,
    LSC_STM_STAT_END = 2
};

void LSC_CallErrFunc(const char *format, ...);

extern char D_0021F118[];

// src: DW4 src/cri/lsc.c lsc_StatRead
void lsc_StatRead(LscObj *lsc)  {
    LscStm *stm;
    int stat;

    if (lsc->stm == 0) {
        LSC_CallErrFunc(D_0021F118 /* "E0007: lsc->fp=NULL\n" */);
        return;
    }
    stm = &lsc->stms[lsc->rpos];
    stat = ADXSTM_GetStat(lsc->stm); /* Outbreak's tests the error first */
    if (stat == 4) {
        lsc->stat = LSC_STAT_ERROR;
    } else if (stat == 2) {
        stm->rdsct = ADXSTM_Tell(lsc->stm);
    } else if (stat == 3) {
        stm->rdsct = lsc->stm_size;
        stm->stat = LSC_STM_STAT_END;
    }
}
