// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BB1C98.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB1C98.c.
   Words: reference count: how many parts of the program still use a record; it is freed when that reaches 0. Other
   words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/m2c.h"

/* a Diffie-Hellman object, as far as this reaches it */
typedef struct {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ s32 eitems;
    /* 0x08 */ s32 method;
    /* 0x0C */ s32 pk_ctx;
    /* 0x10 */ s32 references;
    /* 0x14 */ s32 flags; /* 0x100: the PK context has been set up */
} DhKey;

M2C_UNK PK_CTX_set(s32, s32, s32, M2C_UNK, M2C_UNK);

s32 PK_phase1(s32, M2C_UNK);

/* Makes this side's secret number and public number for a Diffie-Hellman agreement. Out: 1 when it worked.
   Name: from Monster Hunter 1's symbols (the same library).
   Used inside the secure-connection library the game's HTTPS link runs on. Called by set_dh.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BB1C98.c func_00BB1C98
s32 DH_generate_key(DhKey *dh) {
    s32 flags;

    flags = dh->flags;
    if (!(flags & 0x100)) {
        dh->flags = (s32)(flags | 0x100);
        PK_CTX_set(dh->pk_ctx, dh->method, dh->eitems, 0, 0);
    }
    return PK_phase1(dh->pk_ctx, 0) == 0;
}
