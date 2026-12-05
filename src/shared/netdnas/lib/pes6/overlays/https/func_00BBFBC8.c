// cc: ee-gcc2.9-991111 -O2 -G0
/* netdnas: library code inside the DNAS overlay (not the DNAS check itself). */
#define func_00BBFAB8 func_006EFA70
#include "pes6/https/property_record.h"

// src: PES6 src/overlays/https/func_00BBFBC8.c func_00BBFBC8
s32 func_006EFB80(HttpsPropertyRecord *destination, const HttpsPropertyRecord *source, u32 flags) {
    u32 copy = (source->flags & 2) || (flags & 2) ? 2 : 0;
    s32 status;

    status = func_00BBFAB8(destination, source->group, source->key, source->value, source->length, copy);
    destination->type = source->type;
    return status;
}
