// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > copy in netdnas > func_00BFCE30_1.c */
/* netdnas: one-shot cipher over whole blocks with one 8-byte key. Returns 0, or -1. The shape of the DNAS2 DES
   one-shots in open-bn's dnas2m11_des.c (make a cipher object, run it over the blocks, destroy it); the cipher and
   direction the maker sets up are not read here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "rcom/netdnas_bsafe.h"

extern s32 func_0072EE38(const u8 key[8], DnasCipher **cipher);

/* Unscrambles a number of 8-byte blocks with DES and one key, in one call. Out: 0, or -1 on failure. The game's DNAS
   program (the disc and network check) uses it.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BFCE30.c func_00BFCE30
s32 func_0072F4D8(const u8 *input, const u8 key[8], u8 *output, s32 blocks) {
    DnasCipher *cipher;

    if (func_0072EE38(key, &cipher) != 0) {
        return -1;
    }
    if (func_0072F338(cipher, input, output, blocks) != 0) {
        return -1;
    }
    return func_0072F3F0(cipher) == 0 ? 0 : -1;
}
