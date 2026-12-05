// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mpvapi.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "dw4/cri/mpv.h"
#include "dw4/cri/sj.h"

/* Decodes a picture from memory through a temporary memory stream joint; *used gets the bytes taken. */
// src: DW4 src/cri/mpvapi.c MPV_DecodeFrm
int MPV_DecodeFrm(MpvHn *mpv, SfdSjChunk *buf, int *used, struct SfdFrmPara *para)  {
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

int MPV_DecPicSj(MpvHn *mpv, SfdSj *sj, struct SfdFrmPara *para);
