// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfx.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#define SFX_GetExtFlag func_0017D388
#define SUD_AnalyExtFlag SUD_AnalyTypeInterlace
#include "dw4/cri/sfx_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfx.h"
#include "dw4/cri/sud.h"
#include "dw4/string.h"
#include "dw4/cri/sj.h"

// src: DW4 src/cri/sfx.c SFX_GetExtFlag
int SFX_GetExtFlag(SfxHn *hn)  {
    /* matching construct: manual — the pair pointer is kept, so retail addresses both words from obj+96 */
    int *sud = hn->sud;
    return SUD_AnalyExtFlag((char *)sud[0], sud[1]);
}
