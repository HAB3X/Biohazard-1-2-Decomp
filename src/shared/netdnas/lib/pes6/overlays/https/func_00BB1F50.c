// cc: ee-gcc2.9-991111 -O2 -G0
/* netdnas: library code inside the DNAS overlay (not the DNAS check itself). */
#include "pes6/https/rcom_digest.h"

// src: PES6 src/overlays/https/func_00BB1F50.c func_00BB1F50
void func_006E2418(RcomEvpDigest *context, const void *data, u32 size) {
    context->method->update(context->state, data, (u64)size);
}
