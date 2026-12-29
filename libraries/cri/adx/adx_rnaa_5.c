// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adx_rnaa_5.c */
/* From Shadow the Hedgehog's GameCube decomp (dev-camo/shadow-decomp, used with the owner's permission, PERMISSIONS.md round 3): its CRI C, recompiled for the PS2: src/CRI/adx_rnaa.c.
   The functions below compile to the same bytes as Outbreak's. The donor file's other parts are only
   declared here.
   Words used here: a sound value (a sample) is one measurement of the sound wave (tens of thousands make a second).
   The words these comments use are explained in libraries/README.md. */

#include "cri/adxrna.h"

/* Passes on to this console's sound output how many bits (on-off values) make each sound value. A sound player
   runs it when a sound starts (adxt_stat_decinfo).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games; File 2 also has its own copy in adx_rnaa_3_f2.c. */
// src: SHADOWCRI src/CRI/adx_rnaa.c ADXRNA_SetBitPerSmpl
void ADXRNA_SetBitPerSmpl(Ps2Rna *rna, int bps)  {
    PS2RNA_SetBitPerSmpl(rna, bps);
}
