// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxt_0_adxt_disp_rna_stat.c */
/* CRI ADX player: printing how full the output buffers are.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c.
   Words used here: a channel is one track of a sound, such as the left or the right.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_adxt.h"
#include "sdk/libkernl.h"

extern char ntmp0_4d_ntmp2_4d_sum_4d[];
extern char niop0_4d_niop2_4d_sum_4d[];
extern char stat_4d_ttl_4d[];

/* Prints three lines for developers on the debug console (a screen no player sees): how much of channel 0's sound is
   waiting and how much room is left on this processor's side; the same for the sound chip's side (the second processor,
   which plays the sound); and the player's state with the grand total. No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxt.c adxt_disp_rna_stat
void adxt_disp_rna_stat(AdxtObj *adxt) {
    Ps2Rna *rna = adxt->rna;
    void *sjrmt = PS2RNA_GetSjiop(rna, 0);
    SfdSj *sjuni = PS2RNA_GetSjtmp(rna, 0);
    int ntmp1 = sjuni->vtbl->getNumData(sjuni, SJ_LIN_DATA);
    int ntmp0 = sjuni->vtbl->getNumData(sjuni, SJ_LIN_FREE);
    int niop1 = SJRMT_GetNumData(sjrmt, SJ_LIN_DATA);
    int niop0 = SJRMT_GetNumData(sjrmt, SJ_LIN_FREE);

    scePrintf(ntmp0_4d_ntmp2_4d_sum_4d, ntmp1, ntmp0, ntmp1 + ntmp0);
    scePrintf(niop0_4d_niop2_4d_sum_4d, niop1, niop0, niop1 + niop0);
    scePrintf(stat_4d_ttl_4d, adxt->stat, ntmp1 + ntmp0 + niop1 + niop0);
}
