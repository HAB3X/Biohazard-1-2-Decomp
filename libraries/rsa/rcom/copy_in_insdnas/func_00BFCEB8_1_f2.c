// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > func_00BFCEB8_1_f2.c */
/* INSDNAS.BIN, File 2's DNAS installer: a one-call DES unscrambler with an 8-byte key and a starting value (the
   usual chaining): make the record, run it over the blocks, destroy it. The same shape as the DNAS2 DES one-calls in
   open-bn's dnas2m11_des.c; the matching C came from Pro Evolution Soccer 6's decomp (the // src: tag). Words such
   as block, chaining rule and starting value are explained in libraries/README.md. The direction, read from the
   game's code: the routine that runs the blocks (func_006D47C0) goes through B_DecryptUpdate (func_006C2D08), so
   this one unscrambles.
   Games: File 2 only.
   Versions: Japanese. */

#include "rcom/netdnas_bsafe.h"

extern s32 func_006D43B0(const u8 key[8], const u8 iv[8], DnasCipher **cipher);
extern s32 func_006D47C0(DnasCipher *cipher, const u8 *input, u8 *output, s32 blocks);
extern s32 func_006D4878(DnasCipher *cipher);

/* Unscrambles a number of 8-byte blocks with DES, an 8-byte key and an 8-byte starting value, in one call: sets an
   unscrambler up (func_006D43B0), runs the data through (func_006D47C0), and finishes and destroys it
   (func_006D4878). Out: 0, or -1 on any failure. No caller was found in the C or the asm.
   Games: File 2 only.
   Versions: Japanese. */
// src: PES6 src/overlays/https/func_00BFCEB8.c func_00BFCEB8
s32 func_006D4DE8(const u8 *input, const u8 key[8], u8 *output, const u8 iv[8], s32 blocks) {
    DnasCipher *cipher;

    if (func_006D43B0(key, iv, &cipher) != 0) {
        return -1;
    }
    if (func_006D47C0(cipher, input, output, blocks) != 0) {
        return -1;
    }
    return func_006D4878(cipher) == 0 ? 0 : -1;
}
