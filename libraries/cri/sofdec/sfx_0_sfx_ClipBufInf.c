// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfx_0_sfx_ClipBufInf.c */
/* CRI SFX: cutting a plane.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfx.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfx_ob.h" /* Outbreak's layout */

/* Makes one part of a picture start `x` points to the right and `y` lines down.
   Name: CRI's, from Monster Hunter's symbol list. SFX_ShiftYccPtrByPix calls it for each of a picture's three parts.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfx.c sfxset_ShiftBufInfByPix
void sfxset_ShiftBufInfByPix(SfxPlane *plane, int y, int x) {
    plane->height = plane->height - y;
    plane->addr = plane->addr + y * plane->pitch + x;
}
