// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfx.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "dw4/cri/sfx.h"
#include "dw4/cri/sud.h"
#include "dw4/string.h"
#include "dw4/cri/sj.h"

void sfx_ClipBufInf(SfxPlane *plane, int first, int second);

// src: DW4 src/cri/sfx.c sfx_ClipFrame
void sfx_ClipFrame(SfxFrame *frm, int second, int first)  {
    first = first / 2 * 2;
    second = second / 2 * 2;
    sfx_ClipBufInf(&frm->plane[0], first, second);
    sfx_ClipBufInf(&frm->plane[1], first >> 1, second >> 1);
    sfx_ClipBufInf(&frm->plane[2], first >> 1, second >> 1);
}

void sfx_ClipBufInf(SfxPlane *plane, int first, int second);
