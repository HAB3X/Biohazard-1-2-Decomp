// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BB05D0.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   des_encrypt3: three-key triple DES encryption of one block (encrypt, decrypt, encrypt) inside one pair of
   permutations.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB05D0.c.
   Words: cipher: one way of scrambling data with a key (DES, RC2 and RC4 are three). Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/ssleay_091b_types.h"

extern void des_encrypt2(unsigned long *data, des_key_schedule ks, int enc);

/* Scrambles one block with triple DES: scramble with the first key, unscramble with the second, scramble with the
   third.
   Name: from Monster Hunter 1's symbols (the same library).
   Used to scramble or fingerprint the data of the game's HTTPS link. Called only from code not yet turned into C.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BB05D0.c func_00BB05D0
void des_encrypt3(unsigned long *data, des_key_schedule ks1, des_key_schedule ks2, des_key_schedule ks3) {
    register unsigned long l;
    register unsigned long r;
    /* The opening shuffle of the bits (IP), written out: five swaps of bit groups between the two halves. */
    l = data[0];
    r = data[1];
    {
        register unsigned long tt;
        tt = ((r >> 4) ^ l) & 0x0f0f0f0fL, l ^= tt, r ^= tt << 4;
        tt = ((l >> 16) ^ r) & 0x0000ffffL, r ^= tt, l ^= tt << 16;
        tt = ((r >> 2) ^ l) & 0x33333333L, l ^= tt, r ^= tt << 2;
        tt = ((l >> 8) ^ r) & 0x00ff00ffL, r ^= tt, l ^= tt << 8;
        tt = ((r >> 1) ^ l) & 0x55555555L, l ^= tt, r ^= tt << 1;
    };
    data[0] = l;
    data[1] = r;
    /* The three DES passes: scramble with key 1, unscramble with key 2, scramble with key 3. */
    des_encrypt2((unsigned long *)data, ks1, 1);
    des_encrypt2((unsigned long *)data, ks2, 0);
    des_encrypt2((unsigned long *)data, ks3, 1);
    /* The closing shuffle (FP): the same five swaps in reverse order. */
    l = data[0];
    r = data[1];
    {
        register unsigned long tt;
        tt = ((r >> 1) ^ l) & 0x55555555L, l ^= tt, r ^= tt << 1;
        tt = ((l >> 8) ^ r) & 0x00ff00ffL, r ^= tt, l ^= tt << 8;
        tt = ((r >> 2) ^ l) & 0x33333333L, l ^= tt, r ^= tt << 2;
        tt = ((l >> 16) ^ r) & 0x0000ffffL, r ^= tt, l ^= tt << 16;
        tt = ((r >> 4) ^ l) & 0x0f0f0f0fL, l ^= tt, r ^= tt << 4;
    };
    data[0] = l;
    data[1] = r;
}
