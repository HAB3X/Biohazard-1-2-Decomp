// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxenc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "dw4/string.h"
#include "dw4/cri/cri_adxt.h"
#include "dw4/cri/adxenc.h"
#include "dw4/cri/adxcrs.h"
#include "dw4/cri/adxdcd.h"
#include "dw4/cri/skg.h"

int adxsje_nsmpl_to_ofst(int count, int base, int bits);

// src: DW4 src/cri/adxenc.c ADXSJE_CalcLpInfo
void ADXSJE_CalcLpInfo(int nch, int len, int len2, int *hdrlen, int *pad, int *size, int *size2)  {
    int blk;
    int nblk;
    int body;
    int hdr;
    int tail;

    blk = nch == 1 ? 64 : 32;
    *pad = (blk - len % blk) % blk;
    nblk = (len + *pad) / 32 * nch;
    body = nblk * 18;
    hdr = ADX_CalcHdrInfoLen(1, 0, 4, 4);
    tail = (2048 - (body + hdr + 4) % 2048) % 2048;
    *hdrlen = hdr + tail;
    *size = adxsje_nsmpl_to_ofst(nch, *hdrlen, len + *pad);
    *size2 = adxsje_nsmpl_to_ofst(nch, *hdrlen, len2 + *pad);
}
