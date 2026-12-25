// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > adx > adxt_0_ADXT_IsReadyPlayStart_f2.c */
/* CRI ADX player: ready to start.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c.
   Words used here: the sound player (ADXT) plays one sound from its start to its end.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#include "cri/cri_adxt.h"
#include "cri/adxerrs.h"

extern char E02080831_ADXT_IsReadyPlayStart_parameter_error[];

/* Says whether a sound player that was told to wait before starting is now ready to start. Used to start sound and
   picture at the same instant. -1 with an error report when no player is given. The game's sound code
   (query_stream_channel_start_ready) asks it before it starts a music or voice stream.
   Name: from Digimon World 4's decomp.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/adxt.c ADXT_IsReadyPlayStart
int ADXT_IsReadyPlayStart(AdxtObj *adxt) {
    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080831_ADXT_IsReadyPlayStart_parameter_error);
        return -1;
    }
    return adxt->pstready_flag;
}
