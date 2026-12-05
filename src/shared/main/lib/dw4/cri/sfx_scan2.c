// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfx.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#include "dw4/cri/sfx_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfx.h"
#include "dw4/cri/sud.h"
#include "dw4/string.h"
#include "dw4/cri/sj.h"

void SFXSET_SetTblPtn(SfxHn *hn, int value);

void SFXSET_SetTblPtn(SfxHn *hn, int value);

// src: DW4 src/cri/sfx.c SFX_SetMaxAlpha
void SFX_SetMaxAlpha(SfxHn *hn, int value)  {
    CFT_SetMaxAlpha(value); /* Outbreak's sets no alpha-3 parameters */
    SFXSET_SetTblPtn(hn, 0);
}
