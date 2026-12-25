// cc: ee-gcc2.9-991111+as210 -O0 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BC2220.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   RC2_encrypt: encrypts one 64-bit block, given as two words of two 16-bit halves each, with an expanded RC2 key.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BC2220.c.
   Words: cipher: one way of scrambling data with a key (DES, RC2 and RC4 are three). Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/types_5.h"

#define ROTATE_LEFT(v, n)                                                                          \
    {                                                                                              \
        t = (v) << (n);                                                                            \
        (v) >>= 16 - (n);                                                                          \
        (v) |= t;                                                                                  \
    }

#define MIX(v, prev, other, next) ((v) += ((prev) & (other)) + (~(prev) & (next)))

#define MIX_FIRST_THREE(k)                                                                         \
    {                                                                                              \
        MIX(a, d, c, b);                                                                           \
        b += schedule[(k) + 1];                                                                    \
        ROTATE_LEFT(a, 1);                                                                         \
        MIX(b, a, d, c);                                                                           \
        c += schedule[(k) + 2];                                                                    \
        ROTATE_LEFT(b, 2);                                                                         \
        MIX(c, b, a, d);                                                                           \
        d += schedule[(k) + 3];                                                                    \
        ROTATE_LEFT(c, 3);                                                                         \
    }

#define ENCRYPT_ROUND(k)                                                                           \
    {                                                                                              \
        MIX_FIRST_THREE(k);                                                                        \
        MIX(d, c, b, a);                                                                           \
        a += schedule[(k) + 4];                                                                    \
        ROTATE_LEFT(d, 5);                                                                         \
    }

#define END_ROUND_GROUP(k)                                                                         \
    {                                                                                              \
        MIX_FIRST_THREE(k);                                                                        \
        d += c & b;                                                                                \
        d += ~c & a;                                                                               \
        ROTATE_LEFT(d, 5);                                                                         \
    }

#define MASH()                                                                                     \
    {                                                                                              \
        a += schedule[d & 63];                                                                     \
        b += schedule[a & 63];                                                                     \
        c += schedule[b & 63];                                                                     \
        d += schedule[c & 63];                                                                     \
    }

/* The heart of RC2: scrambles one 8-byte block in 16 mixing rounds with two mashing rounds between.
   Name: from Monster Hunter 1's symbols (the same library).
   Used to scramble or fingerprint the data of the game's HTTPS link. Called only from code not yet turned into C.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BC2220.c func_00BC2220
void RC2_encrypt(u64 *block, const u16 *key) {
    u16 t;
    u16 a, b, c, d;
    const u16 *schedule;
    u64 blockWord;

    /* Split the 8-byte block into four 16-bit words, a to d. */
    schedule = key;
    blockWord = block[0];
    a = (u16)blockWord;
    b = (u16)(blockWord >> 16);
    blockWord = block[1];
    c = (u16)blockWord;
    d = (u16)(blockWord >> 16);
    /* 16 mixing rounds in three groups (5, 6 and 5 rounds), each round using the next four of the 64 key words; between
       groups a mashing step adds in key words picked by the block's own values. */
    a += schedule[0];
    ENCRYPT_ROUND(0);
    ENCRYPT_ROUND(4);
    ENCRYPT_ROUND(8);
    ENCRYPT_ROUND(12);
    END_ROUND_GROUP(16);
    MASH();

    a += schedule[20];
    ENCRYPT_ROUND(20);
    ENCRYPT_ROUND(24);
    ENCRYPT_ROUND(28);
    ENCRYPT_ROUND(32);
    ENCRYPT_ROUND(36);
    END_ROUND_GROUP(40);
    MASH();

    a += schedule[44];
    ENCRYPT_ROUND(44);
    ENCRYPT_ROUND(48);
    ENCRYPT_ROUND(52);
    ENCRYPT_ROUND(56);
    END_ROUND_GROUP(60);

    /* Put the four words back into the block. */
    block[0] = (u64)a | ((u64)b << 16);
    block[1] = (u64)c | ((u64)d << 16);
}
