// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > sofdec > sfx_0_SFX_SetForceSplit_f1.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfx.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */

#include "cri/sfx_ob.h" /* Outbreak's layout */

extern int sfxcnv_forcesplit;

/* Sets the "always handle the two half-images apart" switch.
   Name: from Digimon World 4's decomp. Nothing in the game calls it.
   Games: File 1 only.
   Versions: Japanese. */
// src: DW4 src/cri/sfx.c SFX_SetForceSplit
void SFX_SetForceSplit(int value)  {
    sfxcnv_forcesplit = value;
}
