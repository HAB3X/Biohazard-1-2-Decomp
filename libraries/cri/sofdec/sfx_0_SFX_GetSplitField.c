// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfx_0_SFX_GetSplitField.c */
/* CRI SFX: the output mode, interlaced or progressive.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfx.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfx_ob.h" /* Outbreak's layout */

/* Says whether a converter writes pictures out as whole images. It reads the same stored value as SFX_GetSplitField.
   Name: CRI's, from Capcom Fighting Evolution's symbol list. The movie player asks it through MWSFD_GetProgOut.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfx.c SFX_GetSplitField (the same bytes as this function, under the donor's name)
int SFX_GetProgOut(SfxHn *hn) {
    return hn->splitField;
}
