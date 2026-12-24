// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > sofdec > sfx_0_SFX_SetForceSplit_f1.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfx.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */

#include "cri/sfx_ob.h" /* Outbreak's layout */

extern int sfxcnv_forcesplit;

/* Sets the "always handle the two half-images apart" switch.
   Games: File 1 only.
   Versions: Japanese. */
// src: DW4 src/cri/sfx.c SFX_SetForceSplit
void SFX_SetForceSplit(int value)  {
    sfxcnv_forcesplit = value;
}
