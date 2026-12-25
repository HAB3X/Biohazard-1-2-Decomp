// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BAFBF0.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   des_encrypt2: DES rounds without the initial and final permutations, for triple DES.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAFBF0.c.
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

/* The 16 rounds of DES on one block without the opening and closing shuffles, for use inside triple DES.
   Name: from Monster Hunter 1's symbols (the same library).
   Used to scramble or fingerprint the data of the game's HTTPS link. Called by des_encrypt3 and des_decrypt3.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BAFBF0.c func_00BAFBF0
void des_encrypt2(DES_LONG *data, const DES_LONG *ks, int enc) {
    register DES_LONG l, r, u, t;

    register int i;

    const DES_LONG *s;

    /* Take the block's two 32-bit halves and turn them 3 bits to the left (29 to the right), the form the round code
       below expects. */
    r = data[0];
    l = data[1];

    r = ROTATE(r, 29) & 0xffffffffL;
    l = ROTATE(l, 29) & 0xffffffffL;

    /* The 16 rounds, four to a pass of the loop. Each round (D_ENCRYPT) mixes one half with the next round key through
       DES's eight fixed tables (the S-boxes) and adds the result into the other half. Scrambling takes the round keys
       first to last; unscrambling, last to first. */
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

    /* Undo the turn and store the block, then wipe the working values. */
    data[0] = ROTATE(l, 3) & 0xffffffffL;
    data[1] = ROTATE(r, 3) & 0xffffffffL;
    l = r = t = u = 0;
}
