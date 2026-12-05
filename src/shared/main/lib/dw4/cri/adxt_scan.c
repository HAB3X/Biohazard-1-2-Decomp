// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#include "dw4/cri/adxsjd_ob.h" /* Outbreak's layout */
#include "dw4/cri/adxstm_ob.h" /* Outbreak's layout */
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

extern char E02080839_ADXT_SetReloadSct_parameter_error[];

/* matching construct: int parameter — retail narrows the 16-bit count only where it is scaled, not on entry */
extern char E02080838_ADXT_SetReloadTime_parameter_error[];

/* Sets the reload level to `time` seconds of `nch` channels at `sfreq`, at most the buffer. */
void ADXT_SetReloadTime(AdxtObj *adxt, float time, int nch, int sfreq) {
    int nsct;

    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080838_ADXT_SetReloadTime_parameter_error);
        return;
    }
    nsct = (int)(time * sfreq) / 32 * nch * 18 / 2048;
    adxt->minsct = nsct < adxt->maxsct ? nsct : adxt->maxsct;
}

// src: DW4 src/cri/adxt.c ADXT_SetReloadSct
void ADXT_SetReloadSct(AdxtObj *adxt, int minsct)  {
    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080839_ADXT_SetReloadSct_parameter_error);
        return;
    }
    adxt->minsct = minsct; /* Outbreak's leaves the stream's buffer size */
}
