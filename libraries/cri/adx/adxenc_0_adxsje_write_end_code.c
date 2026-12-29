// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxenc_0_adxsje_write_end_code.c */
/* CRI ADX encoder (ADXSJE): the end of the file.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxenc.c.
   Words used here: ADX is CRI's way of packing sound to about a quarter of its size; a pipe is CRI's queue of data (SJ)
   between two parts of the library, with two lanes: free room (SJ_LIN_FREE) and waiting data (SJ_LIN_DATA); a loop is a
   stretch of a sound that plays again and again, as music does.
   The words these comments use are explained in libraries/README.md. */
#include "cri/adxenc.h"

int adxsje_write68(void *src, int size, int n, SfdSj *sj);

/* Writes the block that ends an ADX sound: the mark 0x8001, its length, and zeros. With a loop the zeros run on to
   the next 2,048-byte boundary. Out: the bytes written, or 0 when the output pipe has no room yet.
   adxsje_encode_exec calls it at the end of the sound.
   Name: from Monster Hunter's symbol table (CRI's own name). */
// src: DW4 src/cri/adxenc.c adxsje_write_end_code
int adxsje_write_end_code(AdxEnc *e) {
    int len;
    unsigned short tag;
    char zero;
    int n;
    int i;
    SfdSj *sj;
    int ofst;

    sj = e->sjo;
    ofst = e->total_encdtlen;
    if (e->nloop <= 0) {
        len = e->blklen;
    } else {
        len = (ofst + e->blklen + 2047) / 2048 * 2048 - ofst;
    }
    n = len - 4;
    if (sj->vtbl->getNumData(sj, SJ_LIN_FREE) < len) {
        return 0;
    }
    tag = 0x8001;
    adxsje_write68(&tag, 2, 1, sj);
    tag = n;
    adxsje_write68(&tag, 2, 1, sj);
    zero = 0;
    for (i = 0; i < n; i++) {
        adxsje_write68(&zero, 1, 1, sj);
    }
    return len;
}
