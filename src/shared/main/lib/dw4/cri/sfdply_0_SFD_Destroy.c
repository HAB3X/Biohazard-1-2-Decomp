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

extern SfdPly *sfply_handles[8];

int sfply_TrDestroy(SfdPly *h);

// src: DW4 src/cri/sfdply.c SFD_Destroy
int SFD_Destroy(void *sfd)  {
    SfdPly *h = sfd;
    int result;
    int i;
    if (SFLIB_CheckHn(h) != 0) {
        return sfd_ReportError(0, 0xFF000131);
    }
    SFPLY_Stop(h);
    SFHDS_FinishFhd(&h->hdr);
    SFBUF_DestroySj(h);
    result = sfply_TrDestroy(h);
    for (i = 0; i < 8; i++) {
        if (sfply_handles[i] == h) {
            sfply_handles[i] = 0;
        }
    }
    return result;
}

int sfply_TrDestroy(SfdPly *h);

int SFPLY_Stop(void *sfd);
