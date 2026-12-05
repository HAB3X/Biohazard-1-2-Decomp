// cc: ee-gcc2.9-991111 -O2 -G0
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   EVP_DigestUpdate: feeds bytes into the context's digest. */

#include "pes6/https/rcom_digest.h"

// src: PES6 src/overlays/https/func_00BB1F50.c func_00BB1F50
void EVP_DigestUpdate(RcomEvpDigest *context, const void *data, u32 size) {
    context->method->update(context->state, data, (u64)size);
}
