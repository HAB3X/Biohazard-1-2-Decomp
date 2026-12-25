// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfx_scan2.c */
/* CRI SFX: the largest alpha value.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfx.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfx_ob.h" /* Outbreak's layout */

void SFXSET_SetTblPtn(SfxHn *hn, int value);

/* Sets the largest see-through value, for every converter, and has this converter's table built again.
   Name: CRI's, from Monster Hunter's symbol list. The movie player sets it through MWSFD_SetMaxAlpha.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfx.c SFX_SetMaxAlpha
void SFX_SetMaxAlpha(SfxHn *hn, int value) {
    CFT_SetMaxAlpha(value);
    SFXSET_SetTblPtn(hn, 0);
}
