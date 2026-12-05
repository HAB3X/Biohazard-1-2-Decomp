// cc: ee-gcc2.96 -O2 -G0
/* insdnas: library code inside the DNAS overlay (not the DNAS check itself). */
#define func_00BEB708 func_006BB1C8
#include "pes6/https/asn_integer.h"

extern s32 func_00BEB708(u32 *encodedSize, u32 *tag, u32 *extraTagBytes, HttpsAsnBytes *out, const u8 *data, u32 size);

// src: PES6 src/overlays/https/func_00BEAE98.c func_00BEAE98
s32 func_006BA958(u32 tag, const u8 *data, u32 size, HttpsAsnBytes *out) {
    u32 encodedSize, type, extraTagBytes;
    s32 status = func_00BEB708(&encodedSize, &type, &extraTagBytes, out, data, size);

    if (status)
        return status;
    if (type != tag || !encodedSize)
        return 0x801;
    return 0;
}
