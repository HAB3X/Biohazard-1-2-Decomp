// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxt_0_ADXT_DiscardSmpl.c */
/* CRI ADX player: dropping samples.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c.
   Words used here: a sound value (a sample) is one measurement of the sound wave (tens of thousands make a second); the
   sound player (ADXT) plays one sound from its start to its end.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/adxrna.h"

enum AdxtTmode {
    ADXT_TMODE_STD = 0,
    ADXT_TMODE_NTSC = 1,
    ADXT_TMODE_PAL = 2
};

extern int adxt_vsync_cnt;
extern int adxt_time_mode;
extern int adxt_time_unit;

/* Throws away sound waiting in a paused player's output, and brings the sound player's clock up to date. Movies use
   it to pull sound back in step with the picture. In: `adxt`; `nsmpl`, how many sound values. Out: how many were
   dropped; 0 when the sound player is not paused.
   The movie code calls it (SFADXT_Pause).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxt.c ADXT_DiscardSmpl
int ADXT_DiscardSmpl(AdxtObj *adxt, int nsmpl) {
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
