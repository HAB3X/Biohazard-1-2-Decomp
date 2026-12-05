// cc: ee-gcc2.96 -O2
/* insdnas: shifts a multiprecision integer right by whole words; an emptied value becomes one zero word. File 2's
   insdnas copy of netdnas's code. */

#include "netdnas_bsafe.h"

/* likely: CMP_ShiftRightByCMPWords (high; the same C as netdnas's CMP_ShiftRightByCMPWords builds these bytes; name
   held: apply_names refuses a name the game's C already defines) */
// src: PES6 src/overlays/https/func_00BF2048.c func_00BF2048
s32 func_006C1B08(s32 count, CMPInt *x) {
    x->length -= count;
    if (x->length > 0) {
        T_memmove(x->value, x->value + count, x->length * 8);
        return 0;
    }
    x->length = 1;
    x->value[0] = 0;
    return 0;
}
