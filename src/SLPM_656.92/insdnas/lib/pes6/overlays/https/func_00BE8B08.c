// cc: ee-gcc2.96 -O2 -G0
/* insdnas: library code inside the DNAS overlay (not the DNAS check itself). */
#define func_00BE8DA8 func_006B8868
#include "pes6/https/asn_integer.h"

// src: PES6 src/overlays/https/func_00BE8B08.c func_00BE8B08
s32 func_006B85C8(const HttpsAsnValue *value, u16 *out) {
    HttpsAsnBytes buffer;
    u8 data[2];
    s32 status;

    buffer.data = data;
    buffer.size = sizeof(data);
    status = func_00BE8DA8(value, &buffer);
    if (status)
        return status;
    *out = ((u16)data[0] << 8) | data[1];
    return 0;
}
