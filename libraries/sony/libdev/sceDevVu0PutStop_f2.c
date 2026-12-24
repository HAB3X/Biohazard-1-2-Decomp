// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libdev > sceDevVu0PutStop_f2.c */
/* Sony's device library (libdev): whether VU0 stops on the D bit.
   From King's Field IV's decomp (Voicedrew11/kfiv-decomp, MIT; its licence is in LICENSE beside this file):
   src/sce/libdev/sceDevVu0PutStop.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define sceDevVu0PutStop func_00101F00
#include "sdk/libdev/libdev_internal.h"

/* Switches on or off one of the first vector unit's debugging stops (the "D" stop). In: `on`, 1 for on, anything else
   for off.
   Games: File 2 only.
   Versions: Japanese. */
// src: KFIV src/sce/libdev/sceDevVu0PutStop.c sceDevVu0PutStop
void sceDevVu0PutStop(int on) {
    unsigned int s;
    LIBDEV_CFC2(s, vi28);
    if (on == 1) {
        s |= 0x4;
    } else {
        s &= ~0x4;
    }
    LIBDEV_CTC2(s, vi28);
}
