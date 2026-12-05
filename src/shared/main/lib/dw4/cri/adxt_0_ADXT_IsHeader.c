// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "dw4/cri/cri_adxt.h"
#include "dw4/string.h"
#include "dw4/sony/libkernl.h"
#include "dw4/cri/adx_ps2.h"
#include "dw4/cri/adxrna.h"
#include "dw4/cri/adxsjd.h"
#include "dw4/cri/adxstm.h"
#include "dw4/cri/adxamp.h"
#include "dw4/cri/adxdcd.h"
#include "dw4/cri/adxcrs.h"
#include "dw4/cri/adxerrs.h"
#include "dw4/cri/cri_adxf.h"
#include "dw4/cri/sj.h"
#include "dw4/cri/lsc.h"
#include "dw4/cri/ps2rna.h"

/* Whether the data starts with an ADX header (0x8000 then its length); returns the length. */
// src: DW4 src/cri/adxt.c ADXT_IsHeader
int ADXT_IsHeader(unsigned char *buf, int len, int *hdrlen)  {
    short ofst;
    signed char type;
    signed char bsize;
    signed char bits;
    signed char nch;
    int nsmpl;
    int blksmpl;
    int sfreq;
    unsigned short word;

    if (len < 2) {
        return 0;
    }
    word = *(unsigned short *)buf;
    if ((unsigned short)((word >> 8) | (word << 8)) != 0x8000) {
        return 0;
    }
    if (ADX_DecodeInfo(buf, len, &ofst, &type, &bsize, &bits, &nch, &sfreq, &nsmpl, &blksmpl) < 0) {
        return 0;
    }
    *hdrlen = ofst;
    return 1;
}
