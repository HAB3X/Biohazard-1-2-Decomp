// cc: ee-gcc2.96 -O2 -G0
/* insdnas: library code inside the DNAS overlay (not the DNAS check itself). */
#define func_00BED380 func_006BCE40
#define func_00BF5C98 func_006C8D20
#define func_00BF5DD0 func_006C8E58
#include "pes6/https/crypto_properties.h"

extern void *func_00BF5C98(void *, s32 value, u32 size);
extern void func_00BF5DD0(void *);
extern s32 func_00BED380(CryptoObject *, void *, u32, void (*)(void *));

// src: PES6 src/overlays/https/func_00BED318.c func_00BED318
s32 func_006BCDD8(CryptoObject *object, void **allocation, u32 size) {
    s32 status = func_00BED380(object, *allocation, size, 0);

    if (!status)
        return 0;
    func_00BF5C98(*allocation, 0, size);
    func_00BF5DD0(*allocation);
    *allocation = 0;
    return status;
}
