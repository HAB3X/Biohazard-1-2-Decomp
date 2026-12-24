// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_0013ED80.gcc_1.c */
/* CRI SFX: reading back the Z scale.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/adx/obj_0013ED80.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define get_PS2RNA_sampling_frequency SFX_GetOutZscale
#include "cri/sfx_ob.h" /* Outbreak's layout */

/* Gives the sampling rate (sound values a second) set on a sound-output record.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/adx/obj_0013ED80.gcc.c get_PS2RNA_sampling_frequency
int get_PS2RNA_sampling_frequency(SfxHn *hn) {
    return hn->zscale;
}
