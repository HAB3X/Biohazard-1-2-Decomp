// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "dw4/cri/sfdply.h"
#include "dw4/cri/sj.h"
#include "dw4/cri/mcp.h"
#include "dw4/cri/mps.h"
#include "dw4/cri/uty.h"
#include "dw4/cri/sfd.h"

int sfply_IsPrepEnd(SfdPly *h);

// src: DW4 src/cri/sfdply.c sfply_IsPrepEnd
int sfply_IsPrepEnd(SfdPly *h)  {
    int audio, video;
    if (SFSET_GetCond(h, 5) == 0) {
        audio = 1;
    } else {
        audio = SFTRN_GetPrepFlg(h, 6);
        audio |= SFTRN_GetTermFlg(h, 6);
    }
    if (SFSET_GetCond(h, 6) == 0) {
        video = 1;
    } else {
        video = SFTRN_GetPrepFlg(h, 7);
        video |= SFTRN_GetTermFlg(h, 7);
    }
    if (audio != 0 && video != 0) return 1;
    return 0;
}
