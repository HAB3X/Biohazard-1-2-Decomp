// cc: ee-gcc2.9-991111+as210 -O0 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BC4048.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   RC2_decrypt: decrypts one block, undoing RC2_encrypt's rounds in reverse.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BC4048.c.
   Words: cipher: one way of scrambling data with a key (DES, RC2 and RC4 are three). Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/types_5.h"

#define ROTATE_RIGHT(value, amount)                                                                \
    {                                                                                              \
        t = (value) << (16 - (amount));                                                            \
        (value) >>= (amount);                                                                      \
        (value) |= t;                                                                              \
    }

#define REVERSE_MIX(a, b, c, d, k, s)                                                              \
    {                                                                                              \
        ROTATE_RIGHT(a, s);                                                                        \
        (a) = (a) - schedule[k] - ((b) & (c)) - (~(b) & (d));                                      \
    }

#define REVERSE_ROUND(k)                                                                           \
    {                                                                                              \
        REVERSE_MIX(d, c, b, a, (k) + 3, 5);                                                       \
        REVERSE_MIX(c, b, a, d, (k) + 2, 3);                                                       \
        REVERSE_MIX(b, a, d, c, (k) + 1, 2);                                                       \
        REVERSE_MIX(a, d, c, b, (k), 1);                                                           \
    }

#define REVERSE_MASH()                                                                             \
    {                                                                                              \
        d -= schedule[c & 63];                                                                     \
        c -= schedule[b & 63];                                                                     \
        b -= schedule[a & 63];                                                                     \
        a -= schedule[d & 63];                                                                     \
    }

/* Unscrambles one 8-byte block of RC2: the rounds of scrambling run backwards.
   Name: from Monster Hunter 1's symbols (the same library).
   Used to scramble or fingerprint the data of the game's HTTPS link. Called only from code not yet turned into C.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BC4048.c func_00BC4048
void RC2_decrypt(u64 *block, const u16 *key) {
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
    /* The 16 rounds of scrambling undone, last first, with the two mashing steps undone between the groups. */
    REVERSE_ROUND(60);
    REVERSE_ROUND(56);
    REVERSE_ROUND(52);
    REVERSE_ROUND(48);
    REVERSE_ROUND(44);
    REVERSE_MASH();

    REVERSE_ROUND(40);
    REVERSE_ROUND(36);
    REVERSE_ROUND(32);
    REVERSE_ROUND(28);
    REVERSE_ROUND(24);
    REVERSE_ROUND(20);
    REVERSE_MASH();

    REVERSE_ROUND(16);
    REVERSE_ROUND(12);
    REVERSE_ROUND(8);
    REVERSE_ROUND(4);
    REVERSE_ROUND(0);

    /* Put the four words back into the block. */
    block[0] = (u64)a | ((u64)b << 16);
    block[1] = (u64)c | ((u64)d << 16);
}
