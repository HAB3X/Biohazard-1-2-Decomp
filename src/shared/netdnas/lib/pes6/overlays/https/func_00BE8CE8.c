// cc: ee-gcc2.96 -O2 -G0
/* netdnas: library code inside the DNAS overlay (not the DNAS check itself). */
#define func_00BE8DA8 func_00717E90
#include "pes6/https/asn_integer.h"

// src: PES6 src/overlays/https/func_00BE8CE8.c func_00BE8CE8
s32 func_00717DD0(const HttpsAsnValue *value, u32 *out) {
    u8 data[4];
    HttpsAsnBytes buffer;
    s32 status;

    buffer.data = data;
    buffer.size = sizeof(data);
    status = func_00BE8DA8(value, &buffer);
    if (status)
        return status;
    *out = ((u32)data[0] << 24) + ((u32)data[1] << 16) + ((u32)data[2] << 8) + data[3];
    return 0;
}
