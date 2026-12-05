// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#define ADXRNA_GetOutBalance func_0012C5D0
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

extern char E02080825_ADXT_SetOutPan_parameter_error[];

extern char E8101208_ADXT_SetOutPan_parameter_error[];

extern char E02080870_ADXT_SetOutBalance_parameter_error[];

/* -128 asks for the header's pan; a stereo stream then puts its channels 15 to either side. */
// src: DW4 src/cri/adxt.c ADXT_SetOutPan
void ADXT_SetOutPan(AdxtObj *adxt, int ch, int pan)  {
    int defpan;

    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080825_ADXT_SetOutPan_parameter_error);
        return;
    }
    /* Outbreak's keeps the pan with the stream's default and hands the RNA the pan asked for */
    defpan = ADXSJD_GetDefPan(adxt->sjd, ch);
    if (defpan == -128) {
        defpan = 0;
    }
    adxt->outpan[ch] = defpan + pan;
    if (ch < adxt->maxnch) {
        ADXRNA_SetOutPan(adxt->rna, ch, pan);
    } else {
        ADXERR_CallErrFunc1(E8101208_ADXT_SetOutPan_parameter_error);
    }
}

// src: DW4 src/cri/adxt.c ADXT_SetOutBalance
void ADXT_SetOutBalance(AdxtObj *adxt, int balance)  {
    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080870_ADXT_SetOutBalance_parameter_error);
        return;
    }
    /* Outbreak's lets the RNA clamp it and keeps what the RNA has */
    ADXRNA_SetOutBalance(adxt->rna, balance);
    adxt->outbalance = ADXRNA_GetOutBalance(adxt->rna);
}
