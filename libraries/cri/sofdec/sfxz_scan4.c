// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfxz_scan4.c */
/* CRI SFX, depth part (SFXZ): a handle's start values.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfxz.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfx_ob.h" /* Outbreak's layout */

/* Clears a depth record's range, so it counts as not set.
   Name: CRI's, from Monster Hunter's symbol list. Runs when a movie opens and a depth record is taken (SFXZ_Create).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfxz.c sfxzmv_InitHn
void sfxzmv_InitHn(SfxZHn *zhn) {
    zhn->zmin = 0.0f;
    zhn->zmax = 0.0f;
}
