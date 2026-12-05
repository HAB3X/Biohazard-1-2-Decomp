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

void sfply_ExecOneSub(SfdPly *h);

int sfply_TrExecServer(SfdPly *h);

// src: DW4 src/cri/sfdply.c sfply_ExecOneSub
void sfply_ExecOneSub(SfdPly *h)  {
    sfply_TrExecServer(h);
    SFSEE_ExecServer(h);
}

int sfply_TrExecServer(SfdPly *h);
