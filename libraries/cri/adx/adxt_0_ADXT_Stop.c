// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxt_0_ADXT_Stop.c */
/* CRI ADX player: stopping.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_adxt.h"
#include "cri/adxerrs.h"

extern AdxtHookFunc adxt_stop_func;
extern char E02080813_ADXT_Stop_parameter_error[];

/* Stops a sound player: its decoder, its file reading, its file queue and its sound output. The game calls it to
   cut music
   or a voice off. A missing player is reported as an error.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxt.c ADXT_Stop
void ADXT_Stop(AdxtObj *adxt) {
    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080813_ADXT_Stop_parameter_error);
        return;
    }
    if (adxt_stop_func != 0) {
        ADXSJD_Stop(adxt->sjd);
        adxt_stop_func(adxt);
    }
    if (adxt->stm != 0) {
        ADXSTM_ReleaseFileNw(adxt->stm);
    }
    if (adxt->pmode == ADXT_PMODE_SLFILE) {
        LSC_Stop(adxt->lsc);
        if (adxt->sji != 0) {
            adxt->sji->vtbl->reset(adxt->sji);
        }
    }
    ADXT_StopWithoutLsc(adxt);
}
