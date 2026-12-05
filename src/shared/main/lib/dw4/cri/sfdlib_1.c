// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdlib.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#define sfmpvps2_Init SFPLY_Init
#include "dw4/cri/mcp.h"
#include "dw4/cri/mps.h"
#include "dw4/cri/sfd.h"
#include "dw4/cri/sfdply.h"
#include "dw4/cri/sj.h"
#include "dw4/cri/svm.h"

void sfd_InitModules(void) __asm__("sflib_InitSub");

void sfd_InitModules(void);

// src: DW4 src/cri/sfdlib.c sfd_InitModules
void sfd_InitModules(void)  {
    sfmpvps2_Init();
    SFHDS_Init();
}
