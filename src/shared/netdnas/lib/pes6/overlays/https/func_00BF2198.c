// cc: ee-gcc2.96 -O2 -G0
/* netdnas: library code inside the DNAS overlay (not the DNAS check itself). */
#include "pes6/https/multiprecision.h"

// src: PES6 src/overlays/https/func_00BF2198.c func_00BF2198
s32 func_00721280(s32 i, HttpsMagnitude *value) {
    while (!value->digits[i] && i > 0)
        --i;
    value->length = i + 1;
    return 0;
}
