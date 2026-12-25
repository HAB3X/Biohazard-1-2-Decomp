// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxtsml.c */
/* CRI ADX player: seamless playing of a list of files.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxtsml.c.
   Words used here: the sound player (ADXT) plays one sound from its start to its end; the error numbers and texts are
   CRI's (listed in libraries/README.md).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_adxt.h"
#include "cri/adxcrs.h"
#include "cri/adxerrs.h"

extern char D_0021C018[];

/* Starts playing the files in a sound player's queue one after another with no gap between them. A missing player is
   reported as an error. The game's sound code calls it to restart a music stream's list of files from the first
   (restart_stream_backend); ADXT_EntryAfs and ADXT_StartFnameLp call it too.
   Name: from Street Fighter III 3rd Strike's decomp (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxtsml.c ADXT_StartSeamless
void ADXT_StartSeamless(AdxtObj *adxt) {
    LscObj *lsc = adxt->lsc; /* A mistake in CRI's code: read before the check for a missing player */
    SfdSj *sji;

    if (adxt == 0) {
        ADXERR_CallErrFunc1(D_0021C018 /* "E02080850 ADXT_StartSeamless: parameter error" */);
        return;
    }
    ADXT_StopWithoutLsc(adxt);
    ADXCRS_Lock();
    adxt_start_sj(adxt, adxt->sjf);
    sji = adxt->sji;
    sji->vtbl->reset(sji);
    adxt->pmode = ADXT_PMODE_SLFILE;
    LSC_SetFlowLimit(lsc, adxt->minsct << 11);
    ADXCRS_Unlock();
    LSC_Start(lsc);
    adxt->lnkflg = 1;
}
