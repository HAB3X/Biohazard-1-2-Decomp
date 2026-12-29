// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxenc_0_ADXSJE_ClearAinf.c */
/* CRI ADX encoder (ADXSJE): dropping the volume, pan and data ID.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxenc.c.
   Words used here: a header is the short description at the front of a sound file (its rate, channels, loop points and
   so on).
   The words these comments use are explained in libraries/README.md. */
#include "cri/adxenc.h"
#include "cri/string_2.h"

/* Takes the extra information (volume, positions, identity) out of a packer's header settings.
   No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name). */
// src: DW4 src/cri/adxenc.c ADXSJE_ClearAinf
void ADXSJE_ClearAinf(AdxEnc *e) {
    if (e->ainf_flg == 1) {
        e->ainf_flg = 0;
        /* @bug: adds the 36 bytes of this part to the header size once more instead of taking them away. */
        e->hdinfo_size += 36;
    }
    e->outvol = 0;
    e->outpan[0] = -128;
    e->outpan[1] = -128;
    memset(e->dataid, 0, 16);
}
