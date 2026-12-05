// cc: ee-gcc2.9-991111 -O2 -G0
/* NETHTTP.BIN: the HTTPS libraries. */
#include "pes6/https/rcom_digest.h"

// src: PES6 src/overlays/https/func_00BB1F50.c func_00BB1F50
void EVP_DigestUpdate(RcomEvpDigest *context, const void *data, u32 size) {
    context->method->update(context->state, data, (u64)size);
}
