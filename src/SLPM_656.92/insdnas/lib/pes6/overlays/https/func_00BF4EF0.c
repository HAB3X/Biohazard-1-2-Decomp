// cc: ee-gcc2.96 -O2 -G0
/* insdnas: library code inside the DNAS overlay (not the DNAS check itself). */
#define func_00BF4E28 func_006C48E8
#define func_00BF5CC0 func_006C8D48
#include "pes6/https/decode_context.h"

// src: PES6 src/overlays/https/func_00BF4EF0.c func_00BF4EF0
s32 func_006C49B0(MethodAllocations *state, u32 size, const void *input, void **out) {
    s32 status = func_00BF4E28(state, size, out);

    if (status)
        return status;
    func_00BF5CC0(*out, input, size);
    return 0;
}
