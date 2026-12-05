// cc: ee-gcc2.9-991111 -O2
/* netdnas: library code inside the DNAS overlay (not the DNAS check itself). */
#define func_00BBFE50 func_006EFE08
#include "pes6/https/property_context.h"

// src: PES6 src/overlays/https/func_00BB1B18.c func_00BB1B18
s32 func_006E1FE0(HttpsPropertyContext *context, s32 key, void *value, u32 auxiliary) {
    return func_00BBFE50(context->properties, 0x12, key, 2, value, auxiliary, 0x12);
}
