// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfx_0_SFX_SetMaxRowToYccPln.c */
/* CRI SFX: the height of a frame's planes.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfx.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfx_ob.h" /* Outbreak's layout */

/* Sets how many lines a picture's three parts have, for a given height rounded down to an even number; the two
   colour parts have half as many lines as the brightness part.
   Name: CRI's, from Monster Hunter's symbol list. The picture copy steps call it for each picture stored as two
   half-images, while a movie plays.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfx.c SFX_SetMaxRowToYccPln
void SFX_SetMaxRowToYccPln(SfxFrame *frm, int height) {
    height = height / 2 * 2;
    frm->plane[0].height = height;
    frm->plane[1].height = height >> 1;
    frm->plane[2].height = height >> 1;
}
