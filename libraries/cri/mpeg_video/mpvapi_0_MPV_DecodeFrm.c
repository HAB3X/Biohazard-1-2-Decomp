// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > mpeg video > mpvapi_0_MPV_DecodeFrm.c */
/* CRI MPV movie decoder: decoding a picture from memory.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mpvapi.c.
   Words used here: a pipe is CRI's queue of data (SJ) that carries movie data from one part of the library to the next.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/mpv.h"

/* Would decode one picture from a block of memory, by wrapping the block in a pipe (a queue of data) made just for
   this call and thrown away after. In this build the decoding itself always fails. Nothing in the game calls it. In:
   `buf`, the block; `used`, where to put the bytes taken. Out: -1.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mpvapi.c MPV_DecodeFrm
int MPV_DecodeFrm(MpvHn *mpv, SfdSjChunk *buf, int *used, struct SfdFrmPara *para) {
    SfdSj *sj = SJMEM_Create(buf->data, buf->len);
    int result;

    if (sj == 0) {
        return -1;
    }
    result = MPV_DecPicSj(mpv, sj, para);
    *used = buf->len - sj->vtbl->getNumData(sj, 1);
    sj->vtbl->destroy(sj);
    return result;
}

