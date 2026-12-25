// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxt_0_ADXT_GetErrCode.c */
/* CRI ADX player: its error.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c.
   Words used here: the sound player (ADXT) plays one sound from its start to its end.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_adxt.h"
#include "cri/adxerrs.h"

extern char E02080843_ADXT_GetErrCode_parameter_error[];

/* Gives a sound player's error: none, a decoding fault, or the data not arriving fast enough. -1 with an error report
   when no player is given. The game's sound code (query_stream_channel) asks it about one of its three music and voice
   streams; the movie player's sound part asks it while a movie plays.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxt.c ADXT_GetErrCode
int ADXT_GetErrCode(AdxtObj *adxt) {
    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080843_ADXT_GetErrCode_parameter_error);
        return -1;
    }
    return adxt->ercode;
}
