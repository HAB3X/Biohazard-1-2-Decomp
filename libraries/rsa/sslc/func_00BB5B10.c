// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BB5B10.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   HMAC: one-shot HMAC of a block, into output or a static buffer.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB5B10.c.
   Words: HMAC: a fingerprint mixed with a secret key, so only the key holder can make or check it; digest: a
   fingerprint, a short number worked out from data (MD2, MD5 and SHA-1 are three ways). Other words:
   libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/types_5.h"

typedef struct HmacContext HmacContext;

typedef struct env_md_st DigestMethod;

extern u8 D_007206F8[];

extern HmacContext *HMAC_new(void);

extern int HMAC_Init(HmacContext *, const u8 *key, int keyLen, const DigestMethod *digest);

extern void HMAC_Update(HmacContext *, const u8 *data, int length);

extern int HMAC_Final(HmacContext *, u8 *output, unsigned int *size);

extern void HMAC_free(HmacContext *);

/* Works out a keyed fingerprint of a block of data in one call. Out: where the result was put, or 0 on failure.
   Name: from Monster Hunter 1's symbols (the same library).
   Used to scramble or fingerprint the data of the game's HTTPS link. Nothing in the game calls it; it came with the
   library.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BB5B10.c func_00BB5B10
u8 *HMAC(const DigestMethod *digest, const u8 *key, int keyLen, const u8 *data, int length, u8 *output,
         unsigned int *size) {
    u8 *result = 0;
    HmacContext *ctx;
    if (!output) {
        output = D_007206F8;
    }
    ctx = HMAC_new();
    if (HMAC_Init(ctx, key, keyLen, digest)) {
        HMAC_Update(ctx, data, length);
        result = HMAC_Final(ctx, output, size) ? output : 0;
    }
    if (ctx) {
        HMAC_free(ctx);
    }
    return result;
}
