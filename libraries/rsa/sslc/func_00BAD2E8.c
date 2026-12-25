// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BAD2E8.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from RCOM 1.1.0, the maths part under it
   (scrambling, fingerprints, big numbers). The game uses the library for its HTTPS link, the encrypted web link to the
   online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAD2E8.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/m2c.h"
#include "nethttp/sslc/crypto_ctx.h"

extern s32 PK_METH_dh(void);

M2C_UNK PK_CTX_set(s32, s32, s32, M2C_UNK, M2C_UNK);

M2C_UNK R_EITEMS_add(s32, M2C_UNK, M2C_UNK, M2C_UNK, s32, M2C_UNK, M2C_UNK);

extern s32 R_rand_get_default(void);

/* Gets a Diffie-Hellman key agreement ready with the shared numbers given. Out: 0, or an error number.
   Name: from Monster Hunter 1's symbols (the same library).
   Used to scramble or fingerprint the data of the game's HTTPS link. Nothing calls it by name; it sits in a table of
   functions (in sslc_lib_tables_f1.c) and runs from there.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BAD2E8.c func_00BAD2E8
s32 crypto_sslc_dh_key_exch_init(SslcCryptoCtx *ctx, s32 params) {
    s32 status;

    status = 0;
    /* No shared numbers given: 0x2721 (10017, RCOM's code for a missing input). No key record: 0x2722 (10018). */
    if (params == 0) {
        status = 0x2721;
    } else if (ctx->data == 0) {
        status = 0x2722;
    } else {
        /* Add the default random source to the numbers' list of parts (part kind 1, entry 2), then set the key record
           up for Diffie-Hellman with them. */
        R_EITEMS_add(params, 1, 2, 0, R_rand_get_default(), 0, 0);
        PK_CTX_set(ctx->data, PK_METH_dh(), params, 0, 0);
    }
    return status;
}
