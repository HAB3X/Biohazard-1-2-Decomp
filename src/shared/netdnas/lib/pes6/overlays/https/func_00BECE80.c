// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing
/* netdnas: library code inside the DNAS overlay (not the DNAS check itself). */
#define func_00BED498 func_0071C580
#include "pes6/https/crypto_properties.h"

extern s32 func_00BED498(CryptoObject *, void **allocation, u32 size);

// src: PES6 src/overlays/https/func_00BECE80.c func_00BECE80
s32 func_0071BF68(CryptoObject *object, const CryptoMethod *method, void *value) {
    s32 status = func_00BED498(object, (void **)&object->properties, (object->methodCount + 1) * sizeof(CryptoProperty));

    if (status)
        return status;
    object->properties[object->methodCount].method = method;
    object->properties[object->methodCount].value = value;
    ++object->methodCount;
    return 0;
}
