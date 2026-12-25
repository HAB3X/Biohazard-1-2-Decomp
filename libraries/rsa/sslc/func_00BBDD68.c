// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BBDD68.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from RCOM 1.1.0, the maths part under it
   (scrambling, fingerprints, big numbers). The game uses the library for its HTTPS link, the encrypted web link to the
   online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   PK_CTX_free: runs the methods' destructor, frees the parameter list and the context if it was allocated.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BBDD68.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* the shared headers below still use these donor placeholders */
#define func_00BBFDA0 R_EITEMS_free
#define func_00BC0A88 R_free
#include "http/types_5.h"
#include "http/key_object.h"

/* Frees a public-key working record, letting its set of methods tidy up first.
   Name: from Monster Hunter 1's symbols (the same library).
   Used when the game's HTTPS link reads or checks a certificate or a key. Called by DH_new_meth,
   crypto_sslc_dh_ctx_final and 4 more.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BBDD68.c func_00BBDD68
void PK_CTX_free(KeyObject *key) {
    const KeyMethods *methods = key->methods;
    if (methods) {
        methods->destroy(key);
    }
    if (key->parameters) {
        R_EITEMS_free(key->parameters);
    }
    if (key->flags & 1) {
        R_free(key);
    }
}
