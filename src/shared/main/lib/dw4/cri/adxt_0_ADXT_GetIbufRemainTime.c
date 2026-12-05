// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "dw4/cri/cri_adxt.h"
#include "dw4/string.h"
#include "dw4/sony/libkernl.h"
#include "dw4/cri/adx_ps2.h"
#include "dw4/cri/adxrna.h"
#include "dw4/cri/adxsjd.h"
#include "dw4/cri/adxstm.h"
#include "dw4/cri/adxamp.h"
#include "dw4/cri/adxdcd.h"
#include "dw4/cri/adxcrs.h"
#include "dw4/cri/adxerrs.h"
#include "dw4/cri/cri_adxf.h"
#include "dw4/cri/sj.h"
#include "dw4/cri/lsc.h"
#include "dw4/cri/ps2rna.h"

extern char E02080835_ADXT_GetIbufRemainTime_parameter_error[];

int ADXT_GetStat(AdxtObj *adxt);

int ADXT_GetSfreq(AdxtObj *adxt);

int ADXT_GetNumChan(AdxtObj *adxt);

/* Seconds of sound the input buffer holds. */
// src: DW4 src/cri/adxt.c ADXT_GetIbufRemainTime
float ADXT_GetIbufRemainTime(AdxtObj *adxt)  {
    float time;
    int nbyte;
    int nch;

    time = 0.0f;
    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080835_ADXT_GetIbufRemainTime_parameter_error);
        return -1.0f;
    }
    if (ADXT_GetStat(adxt) >= ADXT_STAT_PREP && adxt->sji != 0) {
        nbyte = adxt->sji->vtbl->getNumData(adxt->sji, SJ_LIN_DATA);
        nch = ADXT_GetNumChan(adxt);
        time = (float)(nbyte / (nch * 18) * 32) / (float)ADXT_GetSfreq(adxt);
    }
    return time;
}
