// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxt_0_ADXT_GetOutPan.c */
/* CRI ADX player: the pan.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c.
   Words used here: a channel is one track of a sound, such as the left or the right; the sound player (ADXT) plays one
   sound from its start to its end.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_adxt.h"
#include "cri/adxerrs.h"

extern char E02080826_ADXT_GetOutPan_parameter_error[];

/* Gives the left-right position of one of a sound player's channels; 0 with an error report when no player is given.
   The position runs from -15 (far left) to 15 (far right); 0 is the middle. The game's sound code
   (query_stream_channel) asks it about one of its music and voice streams; the movie player's sound part asks it too.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxt.c ADXT_GetOutPan
int ADXT_GetOutPan(AdxtObj *adxt, int ch) {
    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080826_ADXT_GetOutPan_parameter_error);
        return 0;
    }
    return adxt->outpan[ch];
}
