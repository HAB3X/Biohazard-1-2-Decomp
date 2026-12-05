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
#define ADXT_TIME_RESYNC_MS 60.0f

extern enum AdxtTmode {
    ADXT_TMODE_STD = 0,      
    ADXT_TMODE_NTSC = 1,
    ADXT_TMODE_PAL = 2
};

extern int adxt_vsync_cnt;

extern int adxt_time_mode;

extern int adxt_dbg_time_sw;

extern int adxt_time_unit;

extern float adxt_time_diff;

extern char E02080815_ADXT_GetTime_parameter_error[];

void ADXT_GetTimeSfreq2(AdxtObj *adxt, int *ncount, int *tscale);

void adxt_time_adjust_trap(void);

/* In a V-sync time mode the time counts V-syncs while playing, resynchronised to the sample time
 * whenever the two drift more than 60 ms apart. */
// src: DW4 src/cri/adxt.c ADXT_GetTime
void ADXT_GetTime(AdxtObj *adxt, int *ncount, int *tscale)  {
    int nsmpl;
    int sfreq;
    int mode;
    float diff;

    if (adxt == 0 || ncount == 0 || tscale == 0) {
        ADXERR_CallErrFunc1(E02080815_ADXT_GetTime_parameter_error);
        return;
    }
    if (adxt_time_mode == ADXT_TMODE_STD) {
        ADXT_GetTimeSfreq2(adxt, ncount, tscale);
        return;
    }
    adxt_time_diff = 0;
    if (adxt->stat == ADXT_STAT_PLAYING || adxt->stat == ADXT_STAT_DECEND) {
        if (adxt->pause_flag == 0) {
            *ncount = (adxt_vsync_cnt - adxt->vbase) * 100 + adxt->vtime;
        } else {
            *ncount = adxt->vtime;
        }
        ADXT_GetTimeSfreq2(adxt, &nsmpl, &sfreq);
        diff = ((float)nsmpl / (float)sfreq - (float)*ncount / (float)adxt_time_unit) * 1000.0f;
        adxt_time_diff = diff;
        if (diff > ADXT_TIME_RESYNC_MS || diff < -ADXT_TIME_RESYNC_MS) {
            if (adxt_dbg_time_sw == 1) {
                mode = adxt_time_mode;
                adxt_time_mode = ADXT_TMODE_STD;
                ADXT_GetTime(adxt, &nsmpl, &sfreq);
                adxt_time_mode = mode;
                adxt_time_adjust_trap();
            }
            adxt->vtime = (float)nsmpl / (float)sfreq * (float)adxt_time_unit;
            adxt->vbase = adxt_vsync_cnt;
        }
    } else if (adxt->stat == ADXT_STAT_PLAYEND) {
        nsmpl = ADXSJD_GetTotalNumSmpl(adxt->sjd);
        sfreq = ADXSJD_GetSfreq(adxt->sjd);
        nsmpl *= 16 / ADXSJD_GetOutBps(adxt->sjd);
        *ncount = (int)((float)nsmpl / (float)sfreq * (float)adxt_time_unit);
        *ncount += (int)(adxt->vtime + 1);
    } else {
        *ncount = 0;
    }
    *ncount += adxt->time_ofst;
    *tscale = adxt_time_unit;
}
