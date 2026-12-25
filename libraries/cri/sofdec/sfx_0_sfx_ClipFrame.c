// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfx_0_sfx_ClipFrame.c */
/* CRI SFX: cutting a frame.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfx.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfx_ob.h" /* Outbreak's layout */

void sfxset_ShiftBufInfByPix(SfxPlane *plane, int y, int x);

/* Makes a picture start `x` points to the right and `y` lines down (both rounded down to even numbers), in all three
   of its parts; the colour parts move half as far.
   Name: CRI's, from Monster Hunter's symbol list. The cut-out copy steps (SFX_CnvFrmClipARGB8888, SFX_CnvFrmClipYUV422)
   call it for each picture while a movie plays.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfx.c SFX_ShiftYccPtrByPix
void SFX_ShiftYccPtrByPix(SfxFrame *frm, int x, int y) {
    y = y / 2 * 2;
    x = x / 2 * 2;
    sfxset_ShiftBufInfByPix(&frm->plane[0], y, x);
    sfxset_ShiftBufInfByPix(&frm->plane[1], y >> 1, x >> 1);
    sfxset_ShiftBufInfByPix(&frm->plane[2], y >> 1, x >> 1);
}
