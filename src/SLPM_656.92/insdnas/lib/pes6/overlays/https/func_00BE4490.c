// cc: ee-gcc2.96 -O2 -G0
/* insdnas: library code inside the DNAS overlay (not the DNAS check itself). */
#define func_00BE61C0 func_006B5A50
#include "pes6/types.h"
#include "pes6/https/method_dispatch.h"

// src: PES6 src/overlays/https/func_00BE4490.c func_00BE4490
s32 func_006B3D20(MethodPair *pair, void *key, void *state, void *out, u32 *written, const void *in,
                  u32 length, void *options) {
    s32 status =
        pair->first->finish.first(pair->firstContext, key, state, out, written, in, length, options);
    if (status)
        return func_00BE61C0(status);
    return status;
}
