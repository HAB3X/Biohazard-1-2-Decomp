// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BAE210.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C.
   crypto_sslc_dh_ctx_init: gives the owner a new PK context; 0x2715 when out of memory.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAE210.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* the shared headers below still use these donor placeholders */
#define func_00BBDD20 PK_CTX_new
#include "http/types_5.h"
#include "http/key_object.h"

/* Makes the working record for a Diffie-Hellman key agreement. Out: 0, or the "no memory" error number.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BAE210.c func_00BAE210
s32 crypto_sslc_dh_ctx_init(KeyOwner *owner) {
    KeyObject *key = PK_CTX_new();
    owner->key = key;
    return key ? 0 : 0x2715;
}
