// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfx.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "dw4/cri/sfx.h"
#include "dw4/cri/sud.h"
#include "dw4/string.h"
#include "dw4/cri/sj.h"

// src: DW4 src/cri/sfx.c SFX_SetSplitField
void SFX_SetSplitField(SfxHn *hn, int value) __asm__("SFX_SetProgOut");

void SFX_SetSplitField(SfxHn *hn, int value)  {
    hn->splitField = value;
}

void SFX_SetProgOut(SfxHn *hn, int value);
