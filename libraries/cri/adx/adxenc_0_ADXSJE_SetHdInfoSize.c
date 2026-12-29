// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxenc_0_ADXSJE_SetHdInfoSize.c */
/* CRI ADX encoder (ADXSJE): the header size.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxenc.c.
   Words used here: a header is the short description at the front of a sound file (its rate, channels, loop points and
   so on).
   The words these comments use are explained in libraries/README.md. */
#include "cri/adxenc.h"

/* Sets the size of the header a packer writes, in bytes. */
// src: DW4 src/cri/adxenc.c ADXSJE_SetHdInfoSize
void ADXSJE_SetHdInfoSize(AdxEnc *e, int size) {
    e->hdinfo_size = size;
}
