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

// src: DW4 src/cri/adxenc.c adxsje_write68
int adxsje_write68(void *src, int size, int n, SfdSj *sj)  {
    SfdSjChunk ck;
    int nbyte;
    int i;
    int *s4;
    int *d4;
    short *s2;
    short *d2;
    int w;

    nbyte = size * n;
    sj->vtbl->getChunk(sj, 0, nbyte, &ck);
    if (ck.len < nbyte) {
        sj->vtbl->ungetChunk(sj, 0, &ck);
        return 0;
    }
    if (size == 4) {
        s4 = src;
        d4 = (int *)ck.data;
        for (i = 0; i < n; i++) {
            w = *s4++;
            *d4++ = ((w >> 24) & 0xff) | ((w >> 8) & 0xff00) | ((w << 8) & 0xff0000) | (w << 24);
        }
    } else if (size == 2) {
        s2 = src;
        d2 = (short *)ck.data;
        for (i = 0; i < n; i++) {
            *d2++ = ((*s2 >> 8) & 0xff) | ((*s2 << 8) & 0xff00);
            s2++;
        }
    } else if (size == 1) {
        memcpy(ck.data, src, (unsigned short)n);
    } else {
        for (;;) {
        }
    }
    sj->vtbl->putChunk(sj, 1, &ck);
    return n;
}
