// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing
/* netdnas: library code inside the DNAS overlay (not the DNAS check itself). */
#define func_00BF5CC0 func_00728370
#define func_00BF5D40 func_007283F0
#define func_00BF5DD0 func_00728480
#include "pes6/https/crypto_properties.h"

extern void *func_00BF5D40(u32 size);
extern void func_00BF5DD0(void *data);

// src: PES6 src/overlays/https/func_00BED380.c func_00BED380
s32 func_0071C468(CryptoObject *object, void *data, u32 size, void (*destroy)(void *)) {
    CryptoAllocation *entries;
    u32 capacity;

    if (object->allocationCapacity < object->allocationCount + 1) {
        capacity = object->allocationCount + 10;
        entries = func_00BF5D40(capacity * sizeof(*entries));
        if (!entries)
            return 0x206;
        func_00BF5CC0(entries, object->allocations, object->allocationCount * sizeof(*entries));
        func_00BF5DD0(object->allocations);
        object->allocations = entries;
        object->allocationCapacity = capacity;
    }
    object->allocations[object->allocationCount].data = data;
    object->allocations[object->allocationCount].size = size;
    object->allocations[object->allocationCount++].destroy = destroy;
    return 0;
}
