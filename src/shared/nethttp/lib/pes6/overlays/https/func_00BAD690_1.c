// cc: ee-gcc2.9-991111 -O2 -G0
/* NETHTTP.BIN: the HTTPS libraries. */
#define func_00BB3E00 EVP_DecryptInit
#include "pes6/https/cipher_adapter.h"

// src: PES6 src/overlays/https/func_00BAD690.c func_00BAD690
s32 crypto_sslc_decrypt_init(RcomCipher *context, const CipherBytes *key, const CipherBytes *iv) {
    const u8 *bytes = key ? key->bytes : 0;

    if (key && bytes && key->length != context->cipher->flags)
        return 10023;
    return func_00BB3E00(context->cipher, 0, bytes, iv->bytes) ? 0 : 10001;
}
