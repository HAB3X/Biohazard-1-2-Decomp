// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxt_0_ADXT_GetNumChan.c */
/* CRI ADX player: the channels.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c.
   Words used here: a channel is one track of a sound, such as the left or the right; a header is the short description
   at the front of a sound file (its rate, channels, loop points and so on); the sound player (ADXT) plays one sound
   from its start to its end.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_adxt.h"
#include "cri/adxerrs.h"

extern char E02080820_ADXT_GetNumChan_parameter_error[];

/* Gives how many channels a sound player's sound has: 1 for mono (one sound for both speakers), 2 for stereo (left and
   right); 0 before the header (the short description at the front of a sound file) has been read; -1 with an error
   report when no player is given. The sound server calls it while a sound gets ready to play; the movie player's sound
   part calls it when a movie starts.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxt.c ADXT_GetNumChan
int ADXT_GetNumChan(AdxtObj *adxt) {
    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080820_ADXT_GetNumChan_parameter_error);
        return -1;
    }
    if (adxt->stat >= ADXT_STAT_PREP) {
        return ADXSJD_GetNumChan(adxt->sjd);
    }
    return 0;
}
