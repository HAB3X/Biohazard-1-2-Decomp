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

extern int SFPLY_cond_dfl_guard[];

void sfply_ChkCondDfl(void);

// src: DW4 src/cri/sfdply.c sfply_ChkCondDfl
void sfply_ChkCondDfl(void)  {
    if (SFPLY_cond_dfl_guard[0] != 0x5A5A5A5A) {
        sfd_ReportError(0, 0xFF000201);
    }
}
