// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxt_0_ADXT_GetStat.c */
/* CRI ADX player: its state.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c.
   Words used here: a header is the short description at the front of a sound file (its rate, channels, loop points and
   so on); the sound player (ADXT) plays one sound from its start to its end.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_adxt.h"
#include "cri/adxerrs.h"

extern char E02080814_ADXT_GetStat_parameter_error[];

/* Gives a sound player's state: stopped, reading the header, getting ready, playing, finishing or ended, or failed. The
   game checks it to know when a voice line or tune is over. -1 with an error report when no player is given. The game's
   sound code calls it every frame (30 a second) while it fades its music and voice streams.
   Name: from Digimon World 4's decomp.
   Games: Both games; File 2 also has its own copy in adxt_0_ADXT_GetStat_f2.c.
   Versions: Japanese. */
// src: DW4 src/cri/adxt.c ADXT_GetStat
int ADXT_GetStat(AdxtObj *adxt) {
    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080814_ADXT_GetStat_parameter_error);
        return -1;
    }
    return adxt->stat;
}
