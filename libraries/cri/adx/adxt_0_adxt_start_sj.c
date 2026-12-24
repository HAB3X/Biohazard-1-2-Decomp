// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxt_0_adxt_start_sj.c */
/* CRI ADX player: starting on an input stream.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c.
   Words used here: a header is the short description at the front of a sound file (its rate, channels, loop points and
   so on); a pipe is CRI's queue of data (SJ) between two parts of the library, with two lanes: free room (SJ_LIN_FREE)
   and waiting data (SJ_LIN_DATA); the decoder (unpacker) turns packed sound data back into sound values; a loop is a
   stretch of a sound that plays again and again, as music does; the sound player (ADXT) plays one sound from its start
   to its end.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_adxt.h"

extern int adxt_vsync_cnt;

/* Starts a sound player's decoder on a pipe of packed sound: empties the output pipes, sets the decoder to read the
   header, and clears the play counts, loop count and clock.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxt.c adxt_start_sj
void adxt_start_sj(AdxtObj *adxt, SfdSj *sji) {
    int i;

    for (i = 0; i < adxt->maxnch; i++) {
        adxt->sjo[i]->vtbl->reset(adxt->sjo[i]);
    }
    ADXSJD_SetInSj(adxt->sjd, sji);
    adxt->sji = sji;
    ADXSJD_Start(adxt->sjd);
    adxt->stat = ADXT_STAT_DECINFO;
    adxt->lesct = 0x7fffffff;
    adxt->trpnsmpl = -1;
    adxt->lpcnt = 0;
    adxt->pstready_flag = 0;
    adxt->vtime = 0;
    adxt->decofst = 0;
    adxt->vbase = adxt_vsync_cnt;
    if (adxt->amp != 0) {
        ADXAMP_Start(adxt->amp);
    }
}
