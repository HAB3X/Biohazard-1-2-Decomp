// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxt_0_ADXT_Stop.c */
/* CRI ADX player: stopping.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c.
   Words used here: the decoder (unpacker) turns packed sound data back into sound values; the sound player (ADXT) plays
   one sound from its start to its end.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_adxt.h"
#include "cri/adxerrs.h"

extern AdxtHookFunc adxt_stop_func;
extern char E02080813_ADXT_Stop_parameter_error[];

/* Stops a sound player (one music or voice stream): its decoder (the part that unpacks the sound), its file reading,
   its file queue and its sound output. The game calls it to cut music or a voice off. A missing player is reported as
   an error on the debug console (a developer's screen no player sees). The players' start functions (ADXT_StartFname,
   ADXT_StartAfs and the rest) call it first, and ADXT_Destroy calls it when a player is freed.
   Name: from Digimon World 4's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxt.c ADXT_Stop
void ADXT_Stop(AdxtObj *adxt) {
    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080813_ADXT_Stop_parameter_error);
        return;
    }
    /* When an extra stop routine is installed (adxt_stop_func), stop the decoder first and run it. Either way,
       ADXT_StopWithoutLsc at the end stops the decoder and the sound output. */
    if (adxt_stop_func != 0) {
        ADXSJD_Stop(adxt->sjd);
        adxt_stop_func(adxt);
    }
    if (adxt->stm != 0) {
        ADXSTM_ReleaseFileNw(adxt->stm);
    }
    /* The file queue (a list of files played one after another) and the input are stopped only when the player is
       playing such a queue. */
    if (adxt->pmode == ADXT_PMODE_SLFILE) {
        LSC_Stop(adxt->lsc);
        if (adxt->sji != 0) {
            adxt->sji->vtbl->reset(adxt->sji);
        }
    }
    ADXT_StopWithoutLsc(adxt);
}
