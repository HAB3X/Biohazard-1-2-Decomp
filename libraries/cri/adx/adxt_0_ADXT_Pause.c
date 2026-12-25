// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxt_0_ADXT_Pause.c */
/* CRI ADX player: pausing.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c.
   Words used here: the sound player (ADXT) plays one sound from its start to its end.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/adxrna.h"
#include "cri/adxcrs.h"

enum AdxtTmode {
    ADXT_TMODE_STD = 0,
    ADXT_TMODE_NTSC = 1,
    ADXT_TMODE_PAL = 2
};

extern int adxt_vsync_cnt;
extern int adxt_time_mode;
extern int adxt_time_unit;
extern char E02080846_ADXT_Pause_parameter_error[];

/* Pauses a sound player (one of CRI's players, each playing one music or voice stream) or lets it carry on. The game's
   sound code calls it when it pauses or starts one of its music and voice streams. In: `adxt`, the sound player; `sw`,
   1 to pause, 0 to carry on. Pausing turns the sound output off; carrying on turns it back on. The player's clock is
   held where it stood. A missing player is reported as an error.
   Name: from Digimon World 4's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxt.c ADXT_Pause
void ADXT_Pause(AdxtObj *adxt, int sw) {
    int stat;
    int mode;
    int ncount;
    int tscale;

    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080846_ADXT_Pause_parameter_error);
        return;
    }
    stat = adxt->stat;
    if (sw == adxt->pause_flag) {
        return;
    }
    ADXCRS_Lock();
    adxt->pause_flag = sw;
    if (stat == ADXT_STAT_PLAYING || stat == ADXT_STAT_DECEND) {
        if (sw == 1) {
            ADXRNA_SetPlaySw(adxt->rna, 0);
        } else {
            ADXRNA_SetPlaySw(adxt->rna, 1);
            adxt->vbase = adxt_vsync_cnt;
        }
        mode = adxt_time_mode;
        adxt_time_mode = ADXT_TMODE_STD;
        ADXT_GetTime(adxt, &ncount, &tscale);
        adxt_time_mode = mode;
        adxt->vtime = (float)ncount / (float)tscale * (float)adxt_time_unit;
    }
    ADXCRS_Unlock();
}
