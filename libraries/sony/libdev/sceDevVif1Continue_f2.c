// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libdev > sceDevVif1Continue_f2.c */
/* Sony's device library (libdev): letting VIF1 go on.
   From King's Field IV's decomp (Voicedrew11/kfiv-decomp, MIT; its licence is in LICENSE beside this file):
   src/game/libdev/sceDevVif1Continue.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define sceDevVif1GetStat classify_VIF1_status
#include "sdk/libdev/libdev_internal.h"

/* Lets VIF1 (the unit that unpacks drawing data) carry on after it was halted. Out: 1 when it was halted and now
   carries on, 0 otherwise.
   Games: File 2 only.
   Versions: Japanese. */
// src: KFIV src/game/libdev/sceDevVif1Continue.c sceDevVif1Continue
int sceDevVif1Continue(void) {
    if (sceDevVif1GetStat() != 1) {
        return 0;
    }
    LIBDEV_REG32(VIF1_FBRST) = 8;
    return 1;
}
