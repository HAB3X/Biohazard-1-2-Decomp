// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxt_0_ADXT_GetTime.c */
/* CRI ADX player: the time played.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c.
   Words used here: a sound value (a sample) is one measurement of the sound wave (tens of thousands make a second); the
   sound player (ADXT) plays one sound from its start to its end.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_adxt.h"
#include "cri/adxerrs.h"

#define ADXT_TIME_RESYNC_MS 60.0f

enum AdxtTmode {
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

/* Says how far a sound has played, as a count and how many of that count make a second. The library can keep time in
   two ways: by counting sound values played, or by counting screen refreshes, which gives a steadier clock for keeping
   pictures in step. In: `adxt`, the sound player; `ncount`, `tscale`, where to put the two numbers. The sound player's
   pause (ADXT_Pause) and the movie player's sound part call it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxt.c ADXT_GetTime
void ADXT_GetTime(AdxtObj *adxt, int *ncount, int *tscale) {
    int nsmpl;
    int sfreq;
    int mode;
    float diff;

    if (adxt == 0 || ncount == 0 || tscale == 0) {
        ADXERR_CallErrFunc1(E02080815_ADXT_GetTime_parameter_error);
        return;
    }
    /* The plain way: count sound values. */
    if (adxt_time_mode == ADXT_TMODE_STD) {
        ADXT_GetTimeSfreq2(adxt, ncount, tscale);
        return;
    }
    /* The screen-refresh way, while playing: the clock reading saved at the last check point (`vtime`) plus the
       screen refreshes since then, in hundredths of a refresh (so 100 per refresh). If that differs from the true
       time by the sound values played by more than 60 milliseconds (ADXT_TIME_RESYNC_MS), the check point moves to the
       true time. */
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
    /* After the end: the sound's full length in clock counts, plus the clock count saved at the last check point
       (`vtime`) and one count more, as CRI's code does. */
    } else if (adxt->stat == ADXT_STAT_PLAYEND) {
        nsmpl = ADXSJD_GetTotalNumSmpl(adxt->sjd);
        sfreq = ADXSJD_GetSfreq(adxt->sjd);
        nsmpl *= 16 / ADXSJD_GetOutBps(adxt->sjd);
        *ncount = (int)((float)nsmpl / (float)sfreq * (float)adxt_time_unit);
        *ncount += (int)(adxt->vtime + 1);
    } else {
        *ncount = 0;
    }
    /* Add the sound player's time offset. */
    *ncount += adxt->time_ofst;
    *tscale = adxt_time_unit;
}
