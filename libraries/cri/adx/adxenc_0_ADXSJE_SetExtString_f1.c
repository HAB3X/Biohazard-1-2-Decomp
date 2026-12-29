// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > adx > adxenc_0_ADXSJE_SetExtString_f1.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxenc.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   Words used here: a scrambled sound needs its key text to unpack, a guard against copying.
   The words these comments use are explained in libraries/README.md. */

#include "cri/string_2.h"
#include "cri/adxenc.h"

int ADXKEY_GenerateKey(const char *str, int len, unsigned short *k0, unsigned short *k1, unsigned short *k2);

/* Sets the key a packer scrambles its sound with, made from a text.
   No code in File 1 calls it.
   Name: from Monster Hunter's symbol table (CRI's own name). */
// src: DW4 src/cri/adxenc.c ADXSJE_SetExtString
void ADXSJE_SetExtString(AdxEnc *e, const char *text)  {
    unsigned short a, b, c;

    ADXKEY_GenerateKey(text, strlen(text), &a, &b, &c);
    e->key = a;
    e->km = b;
    e->ka = c;
}
