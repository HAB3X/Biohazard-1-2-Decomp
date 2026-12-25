// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libdev > sceDevVu0PutDBit_f2.c */
/* Sony's device library (libdev): whether VU0 stops on the D bit.
   From King's Field IV's decomp (Voicedrew11/kfiv-decomp, MIT; its licence is in LICENSE beside this file):
   src/sce/libdev/sceDevVu0PutStop.c.
   Words used here: a vector unit (VU0, VU1) is one of two small maths processors beside the main one; a VIF is the
   unit in front of each that unpacks the data sent to it; its line of waiting data (FIFO) holds 16-byte pieces.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#include "sdk/libdev/libdev_internal.h"

/* Lets VU0's program stop at its "D" marks, or stops it doing so. VU0 is the first of the console's two small maths
   processors (vector units), beside the main processor. A vector unit's program can carry stop marks on its steps: a
   "D" (debug) mark and a "T" (trace) mark. With this switch on, VU0 stops when it reaches a D mark, so a developer can
   look at it. In: 1 for on, anything else for off. A debugging aid from Sony's library: no code in the game calls it.
   Name: worked out from what it does: Sony's sceDevVu1PutDBit sets the same switch for VU1; this one sets VU0's.
   Games: File 2 only.
   Versions: Japanese. */
// src: KFIV src/sce/libdev/sceDevVu0PutStop.c sceDevVu0PutStop (the same bytes; named as libdev's twin for VU1, sceDevVu1PutDBit)
void sceDevVu0PutDBit(int on) {
    unsigned int s;
    LIBDEV_CFC2(s, vi28);
    if (on == 1) {
        s |= VU0_D_STOPS_ON;
    } else {
        s &= ~VU0_D_STOPS_ON;
    }
    LIBDEV_CTC2(s, vi28);
}
