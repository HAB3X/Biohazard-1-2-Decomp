// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libdev > sceDevVif0Continue_f2.c */
/* Sony's device library (libdev): letting VIF0 go on.
   From King's Field IV's decomp (Voicedrew11/kfiv-decomp, MIT; its licence is in LICENSE beside this file):
   src/game/libdev/sceDevVif0Continue.c.
   Words used here: a vector unit (VU0, VU1) is one of two small maths processors beside the main one; a VIF is the
   unit in front of each that unpacks the data sent to it; its line of waiting data (FIFO) holds 16-byte pieces.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define sceDevVif0GetStat classify_VIF0_status
#include "sdk/libdev/libdev_internal.h"

/* Lets VIF0 carry on after sceDevVif0Pause halted it. VIF0 is the unit in front of VU0 that unpacks the data sent to
   it. Out: 1 when it was halted and now carries on, 0 otherwise. A debugging aid from Sony's library: no code in the
   game calls it.
   Name: Sony's, from King's Field IV's decomp (other decomps have the same code under the same name).
   Games: File 2 only.
   Versions: Japanese. */
// src: KFIV src/game/libdev/sceDevVif0Continue.c sceDevVif0Continue
int sceDevVif0Continue(void) {
    if (sceDevVif0GetStat() != 1) {
        return 0;
    }
    LIBDEV_REG32(VIF0_FBRST) = VIF_FBRST_CARRY_ON;
    return 1;
}
