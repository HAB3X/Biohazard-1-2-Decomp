// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BB6AA8.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   md2_block: MD2's transform of one 16-byte block, updating the state and checksum.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB6AA8.c.
   Words: digest: a fingerprint, a short number worked out from data (MD2, MD5 and SHA-1 are three ways). Other words:
   libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/ssleay_091b_types.h"

extern void *memcpy(void *, const void *, size_t);

extern void *memset(void *, int, size_t);

unsigned int S[256] = {
     41,  46,  67, 201, 162, 216, 124,   1,
     61,  54,  84, 161, 236, 240,   6,  19,
     98, 167,   5, 243, 192, 199, 115, 140,
    152, 147,  43, 217, 188,  76, 130, 202,
     30, 155,  87,  60, 253, 212, 224,  22,
    103,  66, 111,  24, 138,  23, 229,  18,
    190,  78, 196, 214, 218, 158, 222,  73,
    160, 251, 245, 142, 187,  47, 238, 122,
    169, 104, 121, 145,  21, 178,   7,  63,
    148, 194,  16, 137,  11,  34,  95,  33,
    128, 127,  93, 154,  90, 144,  50,  39,
     53,  62, 204, 231, 191, 247, 151,   3,
    255,  25,  48, 179,  72, 165, 181, 209,
    215,  94, 146,  42, 172,  86, 170, 198,
     79, 184,  56, 210, 150, 164, 125, 182,
    118, 252, 107, 226, 156, 116,   4, 241,
     69, 157, 112,  89, 100, 113, 135,  32,
    134,  91, 207, 101, 230,  45, 168,   2,
     27,  96,  37, 173, 174, 176, 185, 246,
     28,  70,  97, 105,  52,  64, 126,  15,
     85,  71, 163,  35, 221,  81, 175,  58,
    195,  92, 249, 206, 186, 197, 234,  38,
     44,  83,  13, 110, 133,  40, 132,   9,
    211, 223, 205, 244,  65, 129,  77,  82,
    106, 220,  55, 200, 108, 193, 171, 250,
     36, 225, 123,   8,  12, 189, 177,  74,
    120, 136, 149, 139, 227,  99, 232, 109,
    233, 203, 213, 254,  59,   0,  29,  57,
    242, 239, 183,  14, 102,  88, 208, 228,
    166, 119, 114, 248, 235, 117,  75,  10,
     49,  68,  80, 180, 143, 237,  31,  26,
    219, 153, 141,  51, 159,  17, 131,  20,
};

/* The heart of MD2: stirs one 16-byte block into the running state through a fixed table of 256 numbers.
   Name: from Monster Hunter 1's symbols (the same library).
   Used to scramble or fingerprint the data of the game's HTTPS link. Called by MD2_Update and MD2_Final.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BB6AA8.c func_00BB6AA8
void md2_block(MD2_CTX *c, unsigned char *d) {
    register unsigned int t;
    register unsigned int *sp1;
    register unsigned int *sp2;
    register int i;
    register int j;
    unsigned int state[48];
    sp1 = c->state;
    sp2 = c->cksm;
    /* Build a 48-number working state: the running state, the new block, and the two mixed together. Alongside, add the
       block into the check block (cksm) through the fixed table S (256 numbers). */
    j = sp2[16 - 1];
    for (i = 0; i < 16; i++) {
        state[i] = sp1[i];
        state[i + 16] = (t = d[i]);
        state[i + 32] = t ^ sp1[i];
        j = (sp2[i] ^= S[t ^ j]);
    }

    /* 18 rounds: each round runs through all 48 numbers, mixing each with the table entry picked by the one before it;
       after a round the picking number moves on by the round's number. */
    t = 0;
    for (i = 0; i < 18; i++) {
        for (j = 0; j < 48; j += 8) {
            t = (state[j + 0] ^= S[t]);
            t = (state[j + 1] ^= S[t]);
            t = (state[j + 2] ^= S[t]);
            t = (state[j + 3] ^= S[t]);
            t = (state[j + 4] ^= S[t]);
            t = (state[j + 5] ^= S[t]);
            t = (state[j + 6] ^= S[t]);
            t = (state[j + 7] ^= S[t]);
        }

        t = (t + i) & 0xff;
    }

    /* The first 16 numbers are the new running state; wipe the working state so nothing is left behind. */
    memcpy(sp1, state, 16 * (sizeof(unsigned int)));
    memset(state, 0, 48 * (sizeof(unsigned int)));
}
