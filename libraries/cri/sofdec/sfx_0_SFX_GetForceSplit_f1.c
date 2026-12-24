// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > sofdec > sfx_0_SFX_GetForceSplit_f1.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfx.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   Games: File 1 only. Versions: Japanese. */

#include "cri/sfx_ob.h" /* Outbreak's layout */

extern int sfxcnv_forcesplit;

/* Returns the "force split" switch of the pixel conversion.
   Games: File 1 only.
   Versions: Japanese. */
// src: DW4 src/cri/sfx.c SFX_GetForceSplit
int SFX_GetForceSplit(void)  {
    return sfxcnv_forcesplit;
}
