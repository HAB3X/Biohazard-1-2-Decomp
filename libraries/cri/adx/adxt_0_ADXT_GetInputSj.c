// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxt_0_ADXT_GetInputSj.c */
/* CRI ADX player: the input stream.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c.
   Words used here: a pipe is CRI's queue of data (SJ) between two parts of the library, with two lanes: free room
   (SJ_LIN_FREE) and waiting data (SJ_LIN_DATA); the decoder (unpacker) turns packed sound data back into sound values;
   the sound player (ADXT) plays one sound from its start to its end.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_adxt.h"
#include "cri/adxerrs.h"

extern char E02080833_ADXT_GetInputSj_parameter_error[];

/* Gives the pipe (CRI's queue that passes data from one part to the next) that a sound player's decoder (the part that
   unpacks the sound) takes its packed data from; 0 when there is none. No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxt.c ADXT_GetInputSj
SfdSj *ADXT_GetInputSj(AdxtObj *adxt) {
    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080833_ADXT_GetInputSj_parameter_error);
        return 0;
    }
    return adxt->sji;
}
