// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > func_00BFD0E8_f2.c */
/* insdnas: one-shot cipher over whole blocks with three 8-byte keys and an initial vector. Returns 0, or -1. The
   shape of the DNAS2 DES one-shots in open-bn's dnas2m11_des.c (make a cipher object, run it over the blocks,
   destroy it); the cipher and direction the maker sets up are not read here. File 2's insdnas copy of netdnas's
   func_0072F790.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

#include "rcom/netdnas_bsafe.h"

extern s32 func_006D3EC8(const u8 key1[8], const u8 key2[8], const u8 key3[8], const u8 iv[8], DnasCipher **cipher);
extern s32 func_006D40D8(DnasCipher *cipher, const u8 *input, u8 *output, s32 blocks);
extern s32 func_006D4158(DnasCipher *cipher);

/* Scrambles a number of 8-byte blocks with triple DES (three keys) and a starting value, in one call. Out: 0, or -1
   on failure. The game's DNAS program (the disc and network check) uses it.
   Games: File 2 only.
   Versions: Japanese. */
// src: PES6 src/overlays/https/func_00BFD0E8.c func_00BFD0E8
s32 func_006D4C18(const u8 *input, const u8 key1[8], const u8 key2[8], const u8 key3[8], u8 *output, const u8 iv[8],
                  s32 blocks) {
    DnasCipher *cipher;

    if (func_006D3EC8(key1, key2, key3, iv, &cipher) != 0) {
        return -1;
    }
    if (func_006D40D8(cipher, input, output, blocks) != 0) {
        return -1;
    }
    return func_006D4158(cipher) == 0 ? 0 : -1;
}
