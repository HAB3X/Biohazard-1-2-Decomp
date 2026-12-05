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

extern int sfx_init_cnt;

extern int sfxcnv_forcesplit;

extern char *volatile sfx_version_ptr;

char *sfx_GetVersionStr(void);

void sfx_InitLibWork(void);

void SFXSUD_Init(void);

// src: DW4 src/cri/sfx.c SFX_Init
void SFX_Init(void)  {
    int *initialised = &sfx_init_cnt;
    if (*initialised > 0) {
        return;
    }
    sfx_version_ptr = sfx_GetVersionStr();
    sfx_InitLibWork();
    SFXSUD_Init();
    SFXZ_Init();
    SFXA_Init();
    sfxcnv_forcesplit = 0;
    (*initialised)++;
}

char *sfx_GetVersionStr(void);

void sfx_InitLibWork(void);

void SFXSUD_Init(void);
