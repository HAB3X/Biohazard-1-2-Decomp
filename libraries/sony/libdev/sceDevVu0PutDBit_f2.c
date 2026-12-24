// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libdev > sceDevVu0PutDBit_f2.c */
/* Sony's device library (libdev): whether VU0 stops on the D bit.
   From King's Field IV's decomp (Voicedrew11/kfiv-decomp, MIT; its licence is in LICENSE beside this file):
   src/sce/libdev/sceDevVu0PutStop.c.
   Words used here: a vector unit (VU0, VU1) is one of two small maths processors beside the main one; a VIF is the
   unit in front of each that unpacks the data sent to it; its line of waiting data (FIFO) holds 16-byte pieces.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define sceDevVu0PutDBit func_00101F00
#include "sdk/libdev/libdev_internal.h"

/* Lets VU0 (the first vector unit, a maths helper processor) stop its program at its "D" marks, or stops it
   doing so. A debugging aid. In: 1 for on, anything else for off.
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
