// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BAE278.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from RCOM 1.1.0, the maths part under it
   (scrambling, fingerprints, big numbers). The game uses the library for its HTTPS link, the encrypted web link to the
   online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAE278.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/m2c.h"
#include "nethttp/sslc/crypto_ctx.h"

s32 PK_get_info(s32, M2C_UNK, M2C_UNK, s32);

/* Answers question number 1 about a Diffie-Hellman record (the size of its numbers). Out: 0, or the "not supported"
   error number for other questions.
   Name: from Monster Hunter 1's symbols (the same library).
   Used to scramble or fingerprint the data of the game's HTTPS link. Nothing calls it by name; it sits in a table of
   functions (in crypto_access.c) and runs from there.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BAE278.c func_00BAE278
s32 crypto_sslc_dh_get_info(SslcCryptoCtx *ctx, s32 id, s32 out) {
    /* Question 1 is passed to the key code as its question 0x103 (the size of the numbers); any other gives 0x2722
       (10018), the code for a question these functions do not know. */
    if (id == 1) {
        return PK_get_info(ctx->data, 0x103, 0, out);
    }
    return 0x2722;
}
