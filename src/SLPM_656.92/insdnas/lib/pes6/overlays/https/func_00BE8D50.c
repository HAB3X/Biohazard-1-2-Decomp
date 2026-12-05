// cc: ee-gcc2.96 -O2 -G0
/* insdnas: library code inside the DNAS overlay (not the DNAS check itself). */
#define func_00BE8E88 func_006B8948
#include "pes6/https/asn_integer.h"

// src: PES6 src/overlays/https/func_00BE8D50.c func_00BE8D50
s32 func_006B8810(CryptoCollection *list, u32 tag, s32 flags, const u32 *input) {
    HttpsAsnBytes buffer;
    u8 data[4];
    u32 number;

    if (!input)
        return 0;
    number = *input;
    data[3] = number;
    number >>= 8;
    data[2] = number;
    number >>= 8;
    data[1] = number;
    number >>= 8;
    data[0] = number;
    buffer.data = data;
    buffer.size = sizeof(data);
    return func_00BE8E88(list, tag, flags, &buffer);
}
