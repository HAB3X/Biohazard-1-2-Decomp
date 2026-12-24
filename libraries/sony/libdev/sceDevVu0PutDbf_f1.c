// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 ONLY | libraries > sony > libdev > sceDevVu0PutDbf_f1.c */
/* From King's Field IV's decomp (Voicedrew11/kfiv-decomp, MIT; its licence is in LICENSE beside this file): src/sce/libdev/sceDevVu0PutDbf.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */
#define sceDevVu0PutDbf set_or_clear_vi28_bit3

#include "sdk/libdev/libdev_internal.h"

/* Switches on or off one of the first vector unit's debugging stops (the "T" stop). In: `on`, 1 for on, anything else
   for off.
   Games: File 1 only.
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
