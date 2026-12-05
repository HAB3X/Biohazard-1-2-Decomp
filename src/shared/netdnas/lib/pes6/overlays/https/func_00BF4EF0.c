// cc: ee-gcc2.96 -O2 -G0
/* netdnas: library code inside the DNAS overlay (not the DNAS check itself). */
#define func_00BF4E28 func_00723F10
#define func_00BF5CC0 func_00728370
#include "pes6/https/decode_context.h"

// src: PES6 src/overlays/https/func_00BF4EF0.c func_00BF4EF0
s32 func_00723FD8(MethodAllocations *state, u32 size, const void *input, void **out) {
    s32 status = func_00BF4E28(state, size, out);

    if (status)
        return status;
    func_00BF5CC0(*out, input, size);
    return 0;
}
