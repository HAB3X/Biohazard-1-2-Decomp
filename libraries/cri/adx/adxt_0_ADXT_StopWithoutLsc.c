// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxt_0_ADXT_StopWithoutLsc.c */
/* CRI ADX player: stopping the output and the decoder.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c.
   Words used here: a pipe is CRI's queue of data (SJ) between two parts of the library, with two lanes: free room
   (SJ_LIN_FREE) and waiting data (SJ_LIN_DATA); the decoder (unpacker) turns packed sound data back into sound values;
   the sound player (ADXT) plays one sound from its start to its end.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define PS2RNA_SetStopFlag PS2RNA_SetDiscardSw
#include "cri/adxrna.h"
#include "cri/adxcrs.h"

/* Stops a sound player's sound output and its decoder (the part that unpacks the sound), but leaves its file queue (its
   list of files to play one after another) alone. A pipe (CRI's queue that passes data from one part to the next) made
   for a sound held in memory is freed; the loudness meter is stopped. ADXT_Stop calls it, and so does
   ADXT_StartSeamless when it starts a file queue.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxt.c ADXT_StopWithoutLsc
void ADXT_StopWithoutLsc(AdxtObj *adxt) {
    SfdSj *sji;

    ADXCRS_Lock();
    ADXRNA_SetTransSw(adxt->rna, 0);
    ADXRNA_SetPlaySw(adxt->rna, 0);
    PS2RNA_SetStopFlag(adxt->rna, 1);
    ADXSJD_Stop(adxt->sjd);
    if (adxt->pmode == ADXT_PMODE_MEM) {
        sji = adxt->sji;
        if (sji != 0) {
            adxt->sji = 0;
            sji->vtbl->destroy(sji);
        }
    }
    if (adxt->amp != 0) {
        ADXAMP_Stop(adxt->amp);
    }
    adxt->sji = 0;
    adxt->stat = ADXT_STAT_STOP;
    adxt->stm_req = 0;
    ADXCRS_Unlock();
}
