// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BC6730.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BC6730.c.
   Words: RSA, DSA, DH: key-pair methods; RSA and DSA sign and lock data with a public and a secret key, DH lets two
   sides agree a shared key over an open line; reference count: how many parts of the program still use a record; it is
   freed when that reaches 0. Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/m2c.h"

/* an RSA key, as far as this reaches it */
typedef struct {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ s32 eitems;
    /* 0x08 */ char unk_08[0x4];
    /* 0x0C */ s32 pk_ctx;
    /* 0x10 */ s32 references;
    /* 0x14 */ char unk_14[0x4];
    /* 0x18 */ void *extra_buf;
} RsaKey;

M2C_UNK PK_CTX_free(s32);

M2C_UNK R_EITEMS_free(s32);

s32 R_locked_add(s32, M2C_UNK, M2C_UNK, M2C_UNK *, M2C_UNK);

M2C_UNK R_free(void *);

extern char D_0071D7A8[];

/* Lets go of an RSA key record: counts one user out and, when nobody is left, frees its working record, its list of
   values and itself.
   Name: from Monster Hunter 1's symbols (the same library).
   Used when the game's HTTPS link reads or checks a certificate or a key. Called by EVP_PKEY_free_it, d2i_RSAPublicKey
   and 4 more.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BC6730.c func_00BC6730
void RSA_free(void *rsa) {
    s32 pkCtx;
    s32 eitems;
    void *extraBuf;

    if (rsa != NULL) {
        if (R_locked_add(rsa + 0x10, -1, 9, ((void *)D_0071D7A8), 0xDB) <= 0) {
            pkCtx = ((RsaKey *)rsa)->pk_ctx;
            if (pkCtx != 0) {
                PK_CTX_free(pkCtx);
            }
            eitems = ((RsaKey *)rsa)->eitems;
            if (eitems != 0) {
                R_EITEMS_free(eitems);
            }
            extraBuf = ((RsaKey *)rsa)->extra_buf;
            if (extraBuf != NULL) {
                R_free(extraBuf);
            }
            R_free(rsa);
        }
    }
}
