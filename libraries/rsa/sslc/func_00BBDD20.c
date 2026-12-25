// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BBDD20.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from RCOM 1.1.0, the maths part under it
   (scrambling, fingerprints, big numbers). The game uses the library for its HTTPS link, the encrypted web link to the
   online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   PK_CTX_new: allocates a PK context with RCOM's default methods.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BBDD20.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* the shared headers below still use these donor placeholders */
#define func_00BBDD20 PK_CTX_new
#define func_00BC0A38 R_malloc
#include "http/types_5.h"
#include "http/key_object.h"

/* Makes an empty working record for public-key sums. Out: the record, or 0 when memory runs out.
   Name: from Monster Hunter 1's symbols (the same library).
   Used when the game's HTTPS link reads or checks a certificate or a key. Called by DH_new_meth,
   crypto_sslc_dh_ctx_init and 2 more.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BBDD20.c func_00BBDD20
KeyObject *PK_CTX_new(void) {
    KeyObject *key = R_malloc(sizeof(KeyObject));
    KeyObject *result = 0;
    if (key) {
        /* Flag 1: made in memory. D_00718548 is the default table of key methods; no numbers and no private data
           yet. */
        key->flags = 1;
        key->methods = &D_00718548;
        key->parameters = 0;
        key->privateData = 0;
        result = key;
    }
    return result;
}
