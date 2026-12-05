// cc: ee-gcc2.96 -O2 -G0
/* insdnas: sets a multiprecision integer's length from its highest nonzero word at or below the given one. File 2's
   insdnas copy of netdnas's code. */

#include "netdnas_bsafe.h"

/* likely: CMP_RecomputeLength (high; the same C as netdnas's CMP_RecomputeLength builds these bytes; name held:
   apply_names refuses a name the game's C already defines) */
// src: PES6 src/overlays/https/func_00BF2198.c func_00BF2198
s32 func_006C1C58(s32 top, CMPInt *x) {
    while (!x->value[top] && top > 0) {
        --top;
    }
    x->length = top + 1;
    return 0;
}
