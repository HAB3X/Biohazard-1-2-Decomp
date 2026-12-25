// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > func_00BFCEB8_f2.c */
/* INSDNAS.BIN, File 2's DNAS installer: a one-call DES scrambler with an 8-byte key and a starting value (the usual
   chaining): make the record, run it over the blocks, destroy it. The same shape as the DNAS2 DES one-calls in
   open-bn's dnas2m11_des.c. File 2's copy of netdnas's func_0072F960; the matching C came from Pro Evolution Soccer
   6's decomp (the // src: tag). Words such as block, chaining rule and starting value are explained in
   libraries/README.md. The direction, read from the game's code: the routine that runs the blocks (func_006D4058)
   goes through B_EncryptUpdate (func_006C2AE0), so this one scrambles.
   Games: File 2 only.
   Versions: Japanese. */

#include "rcom/netdnas_bsafe.h"

extern s32 func_006D3C48(const u8 key[8], const u8 iv[8], DnasCipher **cipher);
extern s32 func_006D4058(DnasCipher *cipher, const u8 *input, u8 *output, s32 blocks);
extern s32 func_006D4110(DnasCipher *cipher);

/* Scrambles a number of 8-byte blocks with DES, an 8-byte key and an 8-byte starting value, in one call: sets a
   scrambler up (func_006D3C48), runs the data through (func_006D4058), and finishes and destroys it (func_006D4110).
   Out: 0, or -1 on any failure. No caller was found in the C or the asm.
   Games: File 2 only.
   Versions: Japanese. */
// src: PES6 src/overlays/https/func_00BFCEB8.c func_00BFCEB8
s32 func_006D49E8(const u8 *input, const u8 key[8], u8 *output, const u8 iv[8], s32 blocks) {
    DnasCipher *cipher;

    if (func_006D3C48(key, iv, &cipher) != 0) {
        return -1;
    }
    if (func_006D4058(cipher, input, output, blocks) != 0) {
        return -1;
    }
    return func_006D4110(cipher) == 0 ? 0 : -1;
}
