// cc: ee-gcc2.96 -O2 -G0
/* netdnas: library code inside the DNAS overlay (not the DNAS check itself). */
#define func_00BE61C0 func_00715078
#include "pes6/https/method_dispatch.h"

// src: PES6 src/overlays/https/func_00BE4118.c func_00BE4118
s32 func_00713018(MethodPair *pair, void *out, u32 *written, u32 capacity, const void *input,
                  u32 size, void *unused, void *options) {
    s32 rc = pair->second->update(pair->secondContext, out, written, capacity,
                                  input, size, options);
    if (rc)
        return func_00BE61C0(rc);
    return rc;
}
