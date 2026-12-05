// cc: ee-gcc2.9-991111 -O2 -G0
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C: crypto_sslc_rsa_ctx_init.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAE210.c. */

/* the donor headers' and sources' names for these */
#define func_00BBDD20 PK_CTX_new
#include "pes6/types.h"
#include "pes6/https/key_object.h"

// src: PES6 src/overlays/https/func_00BAE210.c func_00BAE210
s32 crypto_sslc_rsa_ctx_init(KeyOwner *owner) {
    KeyObject *key = func_00BBDD20();
    owner->key = key;
    return key ? 0 : 0x2715;
}
