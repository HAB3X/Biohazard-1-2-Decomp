// cc: ee-gcc2.96 -O2 -G0
/* netdnas: library code inside the DNAS overlay (not the DNAS check itself). */
#define func_00BE8E20 func_00717F08
#define func_00BF5C98 func_00728348
#define func_00BF5CC0 func_00728370
#include "pes6/https/asn_integer.h"

extern void *func_00BF5C98(void *dst, s32 value, u32 size);
extern void *func_00BF5CC0(void *dst, const void *src, u32 size);

// src: PES6 src/overlays/https/func_00BE8DA8.c func_00BE8DA8
s32 func_00717E90(const HttpsAsnValue *value, HttpsAsnBytes *out) {
    HttpsAsnBytes bytes;
    u32 padding;
    s32 status = func_00BE8E20(value, &bytes);

    if (status)
        return status;
    if (bytes.size > out->size)
        return 0x801;
    padding = out->size - bytes.size;
    func_00BF5C98(out->data, 0, padding);
    func_00BF5CC0(out->data + padding, bytes.data, bytes.size);
    return 0;
}
