// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfx_0_SFX_GetMaxAlpha.c */
/* CRI SFX: the largest alpha value.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfx.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfx_ob.h" /* Outbreak's layout */

/* Gives the largest see-through value (how solid a dot can be) that the colour converter writes; it only passes on
   CFT_GetMaxAlpha's answer.
   Name: CRI's, from Monster Hunter's symbol list. The movie player asks it through MWSFD_GetMaxAlpha.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfx.c SFX_GetMaxAlpha
int SFX_GetMaxAlpha(SfxHn *hn) {
    return CFT_GetMaxAlpha();
}
