// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BAD7C8_1.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C.
   crypto_sslc_null_cipher_decrypt: the null cipher copies its input.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/types_5.h"

extern void *memcpy(void *dst, const void *src, u32 size);

/* The "no scrambling" method, other direction: copies the data across. Out: 0, or an error number.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BAD7C8.c func_00BAD7C8
s32 crypto_sslc_null_cipher_decrypt(void *context, const void *input, u32 size, void *out, u32 *outSize) {
    s32 result;

    if (memcpy(out, input, size)) {
        *outSize = size;
        result = 0;
    } else {
        result = 10001;
    }
    return result;
}
