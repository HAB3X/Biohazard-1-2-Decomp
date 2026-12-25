// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BB2368.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB2368.c.
   Words: RSA, DSA, DH: key-pair methods; RSA and DSA sign and lock data with a public and a secret key, DH lets two
   sides agree a shared key over an open line; reference count: how many parts of the program still use a record; it is
   freed when that reaches 0. Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/m2c.h"

/* a DSA key, in SSLeay's layout */
typedef struct {
    /* 0x00 */ char unk_00[0xC];
    /* 0x0C */ s32 p;
    /* 0x10 */ s32 q;
    /* 0x14 */ s32 g;
    /* 0x18 */ s32 pub_key;
    /* 0x1C */ s32 priv_key;
    /* 0x20 */ s32 kinv;
    /* 0x24 */ s32 r;
    /* 0x28 */ s32 flags;
    /* 0x2C */ s32 method_mont_p;
    /* 0x30 */ s32 references;
} DsaKey;

extern void BN_clear_free(s32);

M2C_UNK BN_MONT_CTX_free(s32);

s32 R_locked_add(s32, M2C_UNK, M2C_UNK, M2C_UNK *, M2C_UNK);

M2C_UNK R_free(void *);

extern char D_0071C160[];

/* The real work of freeing a DSA key record: counts one user out and, when nobody is left, wipes and frees every
   number in it.
   Name: from Monster Hunter 1's symbols (the same library).
   Used when the game's HTTPS link reads or checks a certificate or a key. Nothing calls it by name; it sits in a table
   of functions (in sslc_globals.c) and runs from there.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BB2368.c func_00BB2368
void DSA_free_internal(void *dsa) {
    s32 p;
    s32 q;
    s32 g;
    s32 pubKey;
    s32 privKey;
    s32 kinv;
    s32 r;
    s32 montP;

    if (dsa != NULL) {
        /* Count one user out: take 1 from the reference count at byte 0x30 of the record, under the library's lock
           number 8 (the last two values go to the lock's own checks; SSLeay passes its source file and line, 0x45 = 69,
           there). Only when no user is left is the key freed. */
        if (R_locked_add(dsa + 0x30, -1, 8, ((void *)D_0071C160), 0x45) <= 0) {
            /* Wipe and free each big number the key holds: p, q and g, the public and private numbers, and the two
               values kept for signing (kinv and r). */
            p = ((DsaKey *)dsa)->p;
            if (p != 0) {
                BN_clear_free(p);
            }
            q = ((DsaKey *)dsa)->q;
            if (q != 0) {
                BN_clear_free(q);
            }
            g = ((DsaKey *)dsa)->g;
            if (g != 0) {
                BN_clear_free(g);
            }
            pubKey = ((DsaKey *)dsa)->pub_key;
            if (pubKey != 0) {
                BN_clear_free(pubKey);
            }
            privKey = ((DsaKey *)dsa)->priv_key;
            if (privKey != 0) {
                BN_clear_free(privKey);
            }
            kinv = ((DsaKey *)dsa)->kinv;
            if (kinv != 0) {
                BN_clear_free(kinv);
            }
            r = ((DsaKey *)dsa)->r;
            if (r != 0) {
                BN_clear_free(r);
            }
            /* Free the speed-up record kept for sums with p (its Montgomery form), then the key record itself. */
            montP = ((DsaKey *)dsa)->method_mont_p;
            if (montP != 0) {
                BN_MONT_CTX_free(montP);
            }
            R_free(dsa);
        }
    }
}
