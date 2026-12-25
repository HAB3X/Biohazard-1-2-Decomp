// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfx_0_SFX_ShiftYccPtrByLine.c */
/* CRI SFX: moving a frame's planes down.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfx.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfx_ob.h" /* Outbreak's layout */

void sfxset_ShiftBufInfByLine(SfxPlane *plane, int lines);

/* Makes a picture start some lines lower (an even number), in all three of its parts; the colour parts move half as
   many lines.
   Name: CRI's, from Monster Hunter's symbol list. The picture copy steps call it for each picture stored as two
   half-images, while a movie plays.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfx.c SFX_ShiftYccPtrByLine
void SFX_ShiftYccPtrByLine(SfxFrame *frm, int lines) {
    lines = lines / 2 * 2;
    sfxset_ShiftBufInfByLine(&frm->plane[0], lines);
    sfxset_ShiftBufInfByLine(&frm->plane[1], lines >> 1);
    sfxset_ShiftBufInfByLine(&frm->plane[2], lines >> 1);
}
