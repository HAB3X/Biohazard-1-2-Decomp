// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfx_0_SFX_SetSplitField.c */
/* CRI SFX: the output mode, interlaced or progressive.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfx.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfx_ob.h" /* Outbreak's layout */

/* Sets whether a converter writes pictures out as whole images. It writes the same stored value as
   SFX_SetSplitField.
   Name: CRI's, from Monster Hunter's symbol list. The movie player sets it through MWSFD_SetProgOut.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfx.c SFX_SetSplitField (the same bytes as this function, under the donor's name)
void SFX_SetProgOut(SfxHn *hn, int value) {
    hn->splitField = value;
}
