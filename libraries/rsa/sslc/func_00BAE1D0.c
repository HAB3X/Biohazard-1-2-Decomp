// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BAE1D0.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from RCOM 1.1.0, the maths part under it
   (scrambling, fingerprints, big numbers). The game uses the library for its HTTPS link, the encrypted web link to the
   online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAE1D0.c.
   Words: HMAC: a fingerprint mixed with a secret key, so only the key holder can make or check it; digest: a
   fingerprint, a short number worked out from data (MD2, MD5 and SHA-1 are three ways). Other words:
   libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/m2c.h"
#include "nethttp/sslc/crypto_ctx.h"

/* the digest behind a context: an HMAC context, whose first word is its EVP_MD */
typedef struct {
    /* 0x00 */ s32 *md;      /* its word 2 is the digest's size */
    /* 0x04 */ char unk_04[0x10];
    /* 0x14 */ s32 unk_14;
} Digest;

/* Changes a setting of a fingerprint record. Out: 0, or an error number for an unknown setting.
   Name: from Monster Hunter 1's symbols (the same library).
   Used to scramble or fingerprint the data of the game's HTTPS link. Nothing calls it by name; it sits in a table of
   functions (in crypto_access.c) and runs from there.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BAE1D0.c func_00BAE1D0
s32 crypto_sslc_digest_set_info(void *ctx, s32 id, s32 *value) {
    s32 status;

    status = 0;
    /* Setting 1 writes the word at byte 0x14 of the fingerprint record (unk_14; what it holds is not known yet),
       setting 0xB (11) the third word of its method data (md[2]). Any other setting gives 0x2722 (10018), the code
       these functions give for a setting they do not know. */
    if (id == 1) {
        ((Digest *)((SslcCryptoCtx *)ctx)->data)->unk_14 = (s32)*value;
    } else if (id == 0xB) {
        ((Digest *)((SslcCryptoCtx *)ctx)->data)->md[2] = (s32)*value;
    } else {
        status = 0x2722;
    }
    return status;
}
