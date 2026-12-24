// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libdev > sceDevVu0PutDbf_f2.c */
/* Sony's device library (libdev): whether VU0 stops on the T bit.
   From King's Field IV's decomp (Voicedrew11/kfiv-decomp, MIT; its licence is in LICENSE beside this file):
   src/sce/libdev/sceDevVu0PutDbf.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define sceDevVu0PutDbf func_00101F30
#include "sdk/libdev/libdev_internal.h"

/* Switches on or off one of the first vector unit's debugging stops (the "T" stop). In: `on`, 1 for on, anything else
   for off.
   Games: File 2 only.
   Versions: Japanese. */
// src: KFIV src/sce/libdev/sceDevVu0PutDbf.c sceDevVu0PutDbf
void sceDevVu0PutDbf(int on) {
    unsigned int s;
    LIBDEV_CFC2(s, vi28);
    if (on == 1) {
        s |= 0x8;
    } else {
        s &= ~0x8;
    }
    LIBDEV_CTC2(s, vi28);
}
