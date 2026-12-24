// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BCC5D0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   set_dh: replaces a temporary DH slot with a copy of the parameters carrying a fresh key pair.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/types_5.h"

typedef struct TemporaryKey TemporaryKey;

extern TemporaryKey *DH_params_dup(const TemporaryKey *source);

extern s32 DH_generate_key(TemporaryKey *key);

extern void DH_free(TemporaryKey *key);

extern void ERR_put_error(s32, s32, s32, const char *, s32);

/* Gives a slot its own copy of a Diffie-Hellman key with a freshly made secret; any key the slot held is freed. Out:
   1, or 0 with an error noted.
   @bug: when DH_generate_key fails, the duplicate made just before is not freed.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BCC5D0.c func_00BCC5D0
s32 set_dh(TemporaryKey **slot, const TemporaryKey *key) {
    TemporaryKey *copy = DH_params_dup(key);

    if (!copy || !DH_generate_key(copy)) {
        ERR_put_error(20, 214, 0x805, 0, 0);
        return 0;
    }
    if (*slot) {
        DH_free(*slot);
    }
    *slot = copy;
    return 1;
}
