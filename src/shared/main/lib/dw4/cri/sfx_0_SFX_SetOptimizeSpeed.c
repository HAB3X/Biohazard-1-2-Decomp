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

void SFXSUD_Init(void);

// src: DW4 src/cri/sfx.c SFX_SetOptimizeSpeed
void CFT_SetOptimizeSpeed__as_SUD_Init(int sw) __asm__("SUD_Init");

void SFX_SetOptimizeSpeed(int sw) __asm__("SFXSUD_Init");

void SFX_SetOptimizeSpeed(int sw)  {
    CFT_SetOptimizeSpeed__as_SUD_Init(sw);
}

void SFXSUD_Init(void);
