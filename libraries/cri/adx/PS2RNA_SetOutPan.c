// cc: ee-gcc2.96 -O2 -G0 -DTARGET_PS2
/* BOTH GAMES | libraries > cri > adx > PS2RNA_SetOutPan.c */
/* CRI PS2RNA sound output: the pan.
   From a matched decomp.me scratch (decomp.me/scratch/ZNG8x).
   Words used here: a channel is one track of a sound, such as the left or the right.
   The words these comments use are explained in libraries/README.md. */

#include "cri/structs_ob.h" /* Outbreak's layout */
#include "cri/common_11.h"
#include "cri/ps2_rna.h"

/* Sets how far left or right one channel of a sound output plays, kept within -15 (left) to 15 (right). */
// src: DECOMPME ZNG8x.c PS2RNA_SetOutPan
void PS2RNA_SetOutPan(ADXRNA rna, Sint32 chno, Sint32 pan) {
    Sint32 val;

    val = pan;

    if (val < -15) {
        val = -15;
    }

    if (val > 15) {
        val = 15;
    }

    rna->pan[chno] = val;
}
