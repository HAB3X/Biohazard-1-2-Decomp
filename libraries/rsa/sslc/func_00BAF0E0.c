// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BAF0E0.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   des_encrypt: one DES block in place with a key schedule, either direction, with the initial and final
   permutations; the S-boxes come from RCOM's common data.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAF0E0.c.
   Words: cipher: one way of scrambling data with a key (DES, RC2 and RC4 are three). Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/types_5.h"

typedef unsigned long DES_LONG;

typedef struct {
    u8 pad[0x240];
    DES_LONG sbox[8][64];
} Tables;

extern const Tables *get_common_global(void);

#define ROTATE(a, n) (((a) >> (n)) + ((a) << (32 - (n))))

#define D_ENCRYPT(LL, R, S)                                                                        \
    {                                                                                              \
        DES_LONG shifted;                                                                          \
        const Tables *tables = get_common_global();                                                    \
        t = (R) ^ s[(S) + 1];                                                                      \
        u = (R) ^ s[(S)];                                                                          \
        shifted = (t >> 4) + (t << (32 - 4));                                                      \
        t = shifted;                                                                               \
        LL ^= tables->sbox[0][(u >> 2L) & 0x3f] ^ tables->sbox[2][(u >> 10L) & 0x3f] ^             \
              tables->sbox[4][(u >> 18L) & 0x3f] ^ tables->sbox[6][(u >> 26L) & 0x3f] ^            \
              tables->sbox[1][(t >> 2L) & 0x3f] ^ tables->sbox[3][(t >> 10L) & 0x3f] ^             \
              tables->sbox[5][(t >> 18L) & 0x3f] ^ tables->sbox[7][(t >> 26L) & 0x3f];             \
    }

#define PERM_OP(a, b, t, n, m) ((t) = ((((a) >> (n)) ^ (b)) & (m)), (b) ^= (t), (a) ^= ((t) << (n)))

#define IP(l, r)                                                                                   \
    {                                                                                              \
        register DES_LONG tt;                                                                      \
        PERM_OP(r, l, tt, 4, 0x0f0f0f0fL);                                                         \
        PERM_OP(l, r, tt, 16, 0x0000ffffL);                                                        \
        PERM_OP(r, l, tt, 2, 0x33333333L);                                                         \
        PERM_OP(l, r, tt, 8, 0x00ff00ffL);                                                         \
        PERM_OP(r, l, tt, 1, 0x55555555L);                                                         \
    }

#define FP(l, r)                                                                                   \
    {                                                                                              \
        register DES_LONG tt;                                                                      \
        PERM_OP(l, r, tt, 1, 0x55555555L);                                                         \
        PERM_OP(r, l, tt, 8, 0x00ff00ffL);                                                         \
        PERM_OP(l, r, tt, 2, 0x33333333L);                                                         \
        PERM_OP(r, l, tt, 16, 0x0000ffffL);                                                        \
        PERM_OP(l, r, tt, 4, 0x0f0f0f0fL);                                                         \
    }

/* The heart of DES: scrambles or unscrambles one 8-byte block in 16 rounds, with the opening and closing shuffles of
   the bits.
   Name: from Monster Hunter 1's symbols (the same library).
   Used to scramble or fingerprint the data of the game's HTTPS link. Called only from code not yet turned into C.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BAF0E0.c func_00BAF0E0
void des_encrypt(DES_LONG *data, const DES_LONG *ks, int enc) {
    register DES_LONG l, r, u, t;

    register int i;

    const DES_LONG *s;

    /* Take the block's two 32-bit halves and give them the opening shuffle of their bits (IP, a fixed reordering DES
       starts with). */
    r = data[0];
    l = data[1];

    IP(r, l);

    /* Turn both halves 3 bits to the left (29 to the right), the form the round code below expects. */
    r = ROTATE(r, 29) & 0xffffffffL;
    l = ROTATE(l, 29) & 0xffffffffL;

    /* The 16 rounds, four to a pass of the loop. Each round (D_ENCRYPT) mixes one half with the next part of the key
       schedule (the 16 round keys made from the key) through DES's eight fixed tables, the S-boxes, and adds the result
       into the other half. Scrambling takes the round keys first to last; unscrambling takes them last to first. */
    s = ks;

    if (enc) {
        for (i = 0; i < 32; i += 8) {
            D_ENCRYPT(l, r, i + 0);
            D_ENCRYPT(r, l, i + 2);
            D_ENCRYPT(l, r, i + 4);
            D_ENCRYPT(r, l, i + 6);
        }

    } else {
        for (i = 30; i > 0; i -= 8) {
            D_ENCRYPT(l, r, i - 0);
            D_ENCRYPT(r, l, i - 2);
            D_ENCRYPT(l, r, i - 4);
            D_ENCRYPT(r, l, i - 6);
        }
    }

    /* Undo the turn, give the closing shuffle (FP, the reverse of the opening one) and store the block. */
    l = ROTATE(l, 3) & 0xffffffffL;
    r = ROTATE(r, 3) & 0xffffffffL;

    FP(r, l);
    data[0] = l;
    data[1] = r;
    /* Wipe the working values so no key material is left behind. */
    l = r = t = u = 0;
}
