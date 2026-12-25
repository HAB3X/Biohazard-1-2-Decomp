// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BB1A28.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB1A28.c.
   Words: reference count: how many parts of the program still use a record; it is freed when that reaches 0. Other
   words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/m2c.h"

/* a Diffie-Hellman object, as far as this reaches it */
typedef struct {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ s32 eitems;
    /* 0x08 */ char unk_08[0x4];
    /* 0x0C */ s32 pk_ctx;
    /* 0x10 */ s32 references;
} DhKey;

M2C_UNK PK_CTX_free(s32);

M2C_UNK R_EITEMS_free(s32);

s32 R_locked_add(s32, M2C_UNK, M2C_UNK, M2C_UNK *, M2C_UNK);

M2C_UNK R_free(void *);

extern char D_0071C110[];

/* Lets go of a Diffie-Hellman key record: counts one user out and, when nobody is left, frees its working record,
   its list of values and itself.
   Name: from Monster Hunter 1's symbols (the same library).
   Used inside the secure-connection library the game's HTTPS link runs on. Called by DH_params_dup, EVP_PKEY_free_it
   and 3 more.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BB1A28.c func_00BB1A28
void DH_free(void *dh) {
    s32 pkCtx;
    s32 eitems;

    if (dh != NULL) {
        if (R_locked_add(dh + 0x10, -1, 0x17, ((void *)D_0071C110), 0x70) <= 0) {
            pkCtx = ((DhKey *)dh)->pk_ctx;
            if (pkCtx != 0) {
                PK_CTX_free(pkCtx);
            }
            eitems = ((DhKey *)dh)->eitems;
            if (eitems != 0) {
                R_EITEMS_free(eitems);
            }
            R_free(dh);
        }
    }
}
