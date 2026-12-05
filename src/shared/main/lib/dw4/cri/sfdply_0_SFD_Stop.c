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

/* matching construct: implicit-int return (declared int, no value returned) — epilogue order */
// src: DW4 src/cri/sfdply.c SFD_Stop
int SFD_Stop(void *sfd)  {
    SfdPly *h = sfd;
    if (SFLIB_CheckHn(h) != 0) {
        sfd_ReportError(0, 0xFF000133);
        return;
    }
    SFPLY_Stop(h);
    h->pending = 1;
}

int SFPLY_Stop(void *sfd);
