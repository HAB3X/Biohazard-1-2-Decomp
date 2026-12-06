// cc: ee-gcc2.9-991111 -O2 -G0
/* From King's Field IV's decomp (Voicedrew11/kfiv-decomp, MIT; its licence is in LICENSE beside this file): src/sce/libdev/sceDevVu0PutDbf.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */
#define sceDevVu0PutDbf set_or_clear_VU_control_vi28_bit_three_on_argument_equals_one

#include "kfiv/sce/libdev/libdev_internal.h"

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
