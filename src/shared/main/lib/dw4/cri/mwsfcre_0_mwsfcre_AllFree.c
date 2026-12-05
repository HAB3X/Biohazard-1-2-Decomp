// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfcre.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "dw4/cri/sfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply_ob.h" /* Outbreak's layout */
#include "dw4/cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/mwply_ob.h" /* Outbreak's layout of the player handle */
#include "dw4/cri/cri_mwsfd.h"
#include "dw4/cri/sj.h"
#include "dw4/string.h"
#include "dw4/cri/sfd.h"
#include "dw4/cri/lsc.h"
#include "dw4/cri/sfmpv.h"
#define MWSFD_MALLOC_MAX 32

void mwsfcre_AllFree(MwsfdPly *ply);

void MWSFD_Free(MwsfdPly *ply, void *ptr);

// src: DW4 src/cri/mwsfcre.c mwsfcre_AllFree
void mwsfcre_AllFree(MwsfdPly *ply)  {
    void **blk = &ply->mallocBlk[MWSFD_MALLOC_MAX - 1];
    int i;

    for (i = MWSFD_MALLOC_MAX - 1; i >= 0; i--) {
        if (*blk != 0) {
            MWSFD_Free(ply, *blk);
            *blk = 0;
        }
        blk--;
    }
}
