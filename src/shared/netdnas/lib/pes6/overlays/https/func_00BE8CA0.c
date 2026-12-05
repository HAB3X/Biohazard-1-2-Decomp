// cc: ee-gcc2.96 -O2 -G0
/* netdnas: library code inside the DNAS overlay (not the DNAS check itself). */
#define func_00BE8B08 func_00717BF0
#include "pes6/https/asn_integer.h"

// src: PES6 src/overlays/https/func_00BE8CA0.c func_00BE8CA0
s32 func_00717D88(const HttpsAsnValue *value, const u16 *expected) {
    u16 number;
    s32 status = func_00BE8B08(value, &number);

    if (status)
        return status;
    return number == *expected ? 0 : 0x801;
}
