// cc: ee-gcc2.9-991111 -O2 -G0
/* NETHTTP.BIN: the HTTPS libraries. */
#define func_00BBDEF0 PK_priv_enc
#include "pes6/https/key_object.h"

// src: PES6 src/overlays/https/func_00BADA68.c func_00BADA68
s32 crypto_sslc_rsa_private_encrypt(KeyOwner *owner, const u8 *input, u32 length, u8 *output, u32 *written) {
    return func_00BBDEF0(owner->key, output, written, 0xffffffffU, input, length, 0);
}
