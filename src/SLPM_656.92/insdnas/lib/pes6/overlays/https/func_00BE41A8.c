// cc: ee-gcc2.96 -O2 -G0
/* insdnas: library code inside the DNAS overlay (not the DNAS check itself). */
#define func_00BE61C0 func_006B5A50
#include "pes6/https/method_dispatch.h"

// src: PES6 src/overlays/https/func_00BE41A8.c func_00BE41A8
s32 func_006B3A38(MethodPair *pair, void *out, u32 *written, u32 capacity,
                  void *unused, void *options) {
    s32 rc = pair->second->finish.second(pair->secondContext, out, written, capacity, options);
    if (rc)
        return func_00BE61C0(rc);
    return rc;
}
