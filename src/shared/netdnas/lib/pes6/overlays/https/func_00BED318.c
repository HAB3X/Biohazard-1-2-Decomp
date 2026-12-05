// cc: ee-gcc2.96 -O2 -G0
/* netdnas: library code inside the DNAS overlay (not the DNAS check itself). */
#define func_00BED380 func_0071C468
#define func_00BF5C98 func_00728348
#define func_00BF5DD0 func_00728480
#include "pes6/https/crypto_properties.h"

extern void *func_00BF5C98(void *, s32 value, u32 size);
extern void func_00BF5DD0(void *);
extern s32 func_00BED380(CryptoObject *, void *, u32, void (*)(void *));

// src: PES6 src/overlays/https/func_00BED318.c func_00BED318
s32 func_0071C400(CryptoObject *object, void **allocation, u32 size) {
    s32 status = func_00BED380(object, *allocation, size, 0);

    if (!status)
        return 0;
    func_00BF5C98(*allocation, 0, size);
    func_00BF5DD0(*allocation);
    *allocation = 0;
    return status;
}
