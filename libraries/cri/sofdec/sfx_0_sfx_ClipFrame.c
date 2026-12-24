// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfx_0_sfx_ClipFrame.c */
/* CRI SFX: cutting a frame.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfx.c.
   Games: Both games. Versions: Japanese. */
#include "cri/sfx_ob.h" /* Outbreak's layout */

void sfxset_ShiftBufInfByPix(SfxPlane *plane, int y, int x);

/* Makes a frame start x pixels to the right and y rows down, both rounded down to an even number; the colour planes
   move half as far.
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
