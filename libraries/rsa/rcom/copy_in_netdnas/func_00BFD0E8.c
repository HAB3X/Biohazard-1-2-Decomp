// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > copy in netdnas > func_00BFD0E8.c */
/* netdnas: scrambles 8-byte blocks with triple DES and a starting value in one call. DES is an old standard scrambler
   that works on 8-byte blocks with an 8-byte key; triple DES runs it three times with three keys. The words these
   comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "rcom/netdnas_bsafe.h"

extern s32 func_0072EA40(const u8 key1[8], const u8 key2[8], const u8 key3[8], const u8 iv[8], DnasCipher **cipher);
extern s32 func_0072EC50(DnasCipher *cipher, const u8 *input, u8 *output, s32 blocks);
extern s32 func_0072ECD0(DnasCipher *cipher);

/* Scrambles a number of 8-byte blocks with triple DES (three 8-byte keys) and a starting value, in one call: makes the
   scrambling record, runs it over the blocks, then finishes and frees it. The starting value is a made-up 8-byte block
   that the chaining rule mixes into the first block. Out: 0, or -1 when any step failed.
   Runs during the DNAS check (Sony's online disc check, run before the game goes online).
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BFD0E8.c func_00BFD0E8
s32 func_0072F790(const u8 *input, const u8 key1[8], const u8 key2[8], const u8 key3[8], u8 *output, const u8 iv[8],
                  s32 blocks) {
    DnasCipher *cipher;

    if (func_0072EA40(key1, key2, key3, iv, &cipher) != 0) {
        return -1;
    }
    if (func_0072EC50(cipher, input, output, blocks) != 0) {
        return -1;
    }
    return func_0072ECD0(cipher) == 0 ? 0 : -1;
}
