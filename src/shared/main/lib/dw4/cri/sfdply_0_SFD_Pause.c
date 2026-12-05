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

// src: DW4 src/cri/sfdply.c SFD_Pause
int SFD_Pause(void *sfd, int sw)  {
    SfdPly *h = sfd;
    int mode;
    int pause;
    if (SFLIB_CheckHn(h) != 0) {
        return sfd_ReportError(0, 0xFF000142);
    }
    pause = h->pause;
    mode = 1;
    if (sw == 0) {
        if (pause == 0) {
            return 0;
        }
        mode = 0;
    } else if (pause != 0) {
        mode = 2;
    }
    h->pause = sw;
    SFPL2_Pause(h, mode);
    /* matching construct: permuter-found do-while(0) around the flag store; without it the beqz delay
       slot takes the error code's ori instead of mode = 1 (2 words) */
    do {
        h->pending = 1;
    } while (0);
}

long SFPL2_Pause(SfdPly *h, unsigned int mode);
