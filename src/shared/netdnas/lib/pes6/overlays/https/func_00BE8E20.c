// cc: ee-gcc2.96 -O2 -G0
/* netdnas: library code inside the DNAS overlay (not the DNAS check itself). */
#include "pes6/https/asn_integer.h"

// src: PES6 src/overlays/https/func_00BE8E20.c func_00BE8E20
s32 func_00717F08(const HttpsAsnValue *value, HttpsAsnBytes *out) {
    *out = value->content;
    if (!out->size || (out->data[0] & 0x80))
        return 0x801;
    while (out->size && !out->data[0]) {
        ++out->data;
        --out->size;
    }
    return 0;
}
