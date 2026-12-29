// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxenc_0_ADXSJE_SetAinfOutputPan.c */
/* CRI ADX encoder (ADXSJE): the default pan.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxenc.c.
   Words used here: a channel is one track of a sound, such as the left or the right; a header is the short description
   at the front of a sound file (its rate, channels, loop points and so on).
   The words these comments use are explained in libraries/README.md. */
#include "cri/adxenc.h"

/* Sets the left-right position the header asks for, for one channel. The first such setting adds a 36-byte extra
   information block to the header.
   No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name). */
// src: DW4 src/cri/adxenc.c ADXSJE_SetAinfOutputPan
void ADXSJE_SetAinfOutputPan(AdxEnc *e, int ch, int pan) {
    if (e->ainf_flg != 1) {
        e->ainf_flg = 1;
        e->hdinfo_size += 36;
    }
    e->outpan[ch] = pan;
}
