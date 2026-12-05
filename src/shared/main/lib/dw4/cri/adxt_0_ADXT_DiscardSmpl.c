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

extern enum AdxtTmode {
    ADXT_TMODE_STD = 0,      
    ADXT_TMODE_NTSC = 1,
    ADXT_TMODE_PAL = 2
};

extern int adxt_vsync_cnt;

extern int adxt_time_mode;

extern int adxt_time_unit;

void ADXT_GetTime(AdxtObj *adxt, int *ncount, int *tscale);

void ADXT_ExecServer(void);

/* Drops queued samples from the renderer, runs a server pass and restarts the V-sync time from there. */
// src: DW4 src/cri/adxt.c ADXT_DiscardSmpl
int ADXT_DiscardSmpl(AdxtObj *adxt, int nsmpl)  {
    int ndiscard;
    int mode;
    int ncount;
    int tscale;

    if (adxt->pause_flag == 0) {
        return 0;
    }
    ndiscard = ADXRNA_DiscardData(adxt->rna, nsmpl);
    ADXT_ExecServer();
    mode = adxt_time_mode;
    adxt_time_mode = ADXT_TMODE_STD;
    ADXT_GetTime(adxt, &ncount, &tscale);
    adxt_time_mode = mode;
    adxt->vtime = (float)ncount / (float)tscale * (float)adxt_time_unit;
    adxt->vbase = adxt_vsync_cnt;
    return ndiscard;
}
