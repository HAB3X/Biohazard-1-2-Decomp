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

int sfply_Start(SfdPly *h);

int SFPL2_Standby(void *sfd);

// src: DW4 src/cri/sfdply.c SFD_Start
int SFD_Start(void *sfd)  {
    SfdPly *h = sfd;
    if (SFLIB_CheckHn(h) != 0) {
        return sfd_ReportError(0, 0xFF000132);
    }
    if (SFSET_GetCond(h, 47) == 1) {
        SFPL2_Standby(h);
    } else {
        sfply_Start(h);
    }
    h->pending = 1;
}

int sfply_Start(SfdPly *h);
