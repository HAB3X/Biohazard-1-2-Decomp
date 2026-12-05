// cc: ee-gcc2.96 -O2 -G0
/* netdnas: reads an unsigned INTEGER of at most four bytes from a BER element. */

#include "netdnas_bsafe.h"

// src: PES6 src/overlays/https/func_00BE8CE8.c func_00BE8CE8
s32 BERDecodeUint4(const BER_ELEMENT *item, u32 *out) {
    u8 data[4];
    ITEM buffer;
    s32 status;

    buffer.data = data;
    buffer.len = sizeof(data);
    status = BERDecodeUnsignedInt(item, &buffer);
    if (status) {
        return status;
    }
    *out = ((u32)data[0] << 24) + ((u32)data[1] << 16) + ((u32)data[2] << 8) + data[3];
    return 0;
}
