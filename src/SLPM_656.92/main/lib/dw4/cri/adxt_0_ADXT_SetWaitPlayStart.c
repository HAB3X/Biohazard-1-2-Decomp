// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address. Everything else of the file is a
   declaration here. */

#define E02080830_ADXT_SetWaitPlayStart_parameter_error D_00223CD0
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

extern char E02080830_ADXT_SetWaitPlayStart_parameter_error[];

// src: DW4 src/cri/adxt.c ADXT_SetWaitPlayStart
void ADXT_SetWaitPlayStart(AdxtObj *adxt, int flg)  {
    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080830_ADXT_SetWaitPlayStart_parameter_error);
        return;
    }
    adxt->pstwait_flag = flg;
}
