// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libdev > sceDevVif0Continue_f2.c */
/* Sony's device library (libdev): letting VIF0 go on.
   From King's Field IV's decomp (Voicedrew11/kfiv-decomp, MIT; its licence is in LICENSE beside this file):
   src/game/libdev/sceDevVif0Continue.c.
   Games: File 2 only. Versions: Japanese. */
#define sceDevVif0GetStat classify_VIF0_status
#include "sdk/libdev/libdev_internal.h"

/* Cancels VIF0's stall (FBRST bit 3). Returns 0 and does nothing unless VIF0 is in state 1.
   Games: File 2 only.
   Versions: Japanese. */
// src: KFIV src/game/libdev/sceDevVif0Continue.c sceDevVif0Continue
int sceDevVif0Continue(void) {
    if (sceDevVif0GetStat() != 1) {
        return 0;
    }
    LIBDEV_REG32(VIF0_FBRST) = 8;
    return 1;
}
