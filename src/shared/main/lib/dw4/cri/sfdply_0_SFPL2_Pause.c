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

long SFPL2_Pause(SfdPly *h, unsigned int mode);

long sfpl2_PauseExec(SfdPly *h, int mode);

// src: DW4 src/cri/sfdply.c SFPL2_Pause
long SFPL2_Pause(SfdPly *h, unsigned int mode)  {
    long r = 0;
    switch (mode) {
    case 2:
        if (h->stat == 4) r = sfpl2_PauseExec(h, mode);
        break;
    case 1:
        if (++h->pauseCnt == mode) r = sfpl2_PauseExec(h, mode);
        break;
    case 0:
        if (--h->pauseCnt == 0) r = sfpl2_PauseExec(h, 0);
        break;
    }
    return r;
}

long sfpl2_PauseExec(SfdPly *h, int mode);
