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

extern char E02080836_ADXT_IsIbufSafety_parameter_error[];

/* Whether the input buffer holds at least the reload size. */
// src: DW4 src/cri/adxt.c ADXT_IsIbufSafety
int ADXT_IsIbufSafety(AdxtObj *adxt)  {
    SfdSj *sji;

    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080836_ADXT_IsIbufSafety_parameter_error);
        return -1;
    }
    sji = adxt->sji;
    if (sji != 0) {
        if (sji->vtbl->getNumData(sji, SJ_LIN_DATA) < adxt->minsct << 11) {
            return 0;
        }
        return 1;
    }
    return 0;
}
