// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > copy in netdnas > func_00BFCEB8_1.c */
/* netdnas: scrambles 8-byte blocks with DES and a starting value in one call. DES is an old standard scrambler that
   works on 8-byte blocks with an 8-byte key; triple DES runs it three times with three keys. The words these comments
   use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "rcom/netdnas_bsafe.h"

extern s32 func_0073EAF8(const u8 key[8], const u8 iv[8], DnasCipher **cipher);
extern s32 func_0073EF08(DnasCipher *cipher, const u8 *input, u8 *output, s32 blocks);
extern s32 func_0073EFC0(DnasCipher *cipher);

/* Scrambles a number of 8-byte blocks with DES, a key and a starting value, in one call: makes the scrambling record,
   runs it over the blocks, then finishes and frees it. The starting value is a made-up 8-byte block that the chaining
   rule mixes into the first block. Out: 0, or -1 when any step failed.
   A second copy, in the part of File 1's DNAS program that handles protected data such as the online update (the DNAS
   installer).
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BFCEB8.c func_00BFCEB8
s32 func_0073F898(const u8 *input, const u8 key[8], u8 *output, const u8 iv[8], s32 blocks) {
    DnasCipher *cipher;

    if (func_0073EAF8(key, iv, &cipher) != 0) {
        return -1;
    }
    if (func_0073EF08(cipher, input, output, blocks) != 0) {
        return -1;
    }
    return func_0073EFC0(cipher) == 0 ? 0 : -1;
}
