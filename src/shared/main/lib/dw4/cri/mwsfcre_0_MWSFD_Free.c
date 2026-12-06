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

int mwsfcre_DecMallocCnt(MwsfdPly *ply);

void mwsfcre_OrgFree(MwsfdPly *ply, void *ptr);

void mwsfcre_UsrFree(void *ptr);

// src: DW4 src/cri/mwsfcre.c MWSFD_Free
void MWSFD_Free(MwsfdPly *ply, void *ptr)  {
    if (ply->pool.base != 0) {
        mwsfcre_OrgFree(ply, ptr);
    } else {
        mwsfcre_UsrFree(ptr);
    }
    mwsfcre_DecMallocCnt(ply);
}

void mwsfcre_OrgFree(MwsfdPly *ply, void *ptr);

void mwsfcre_UsrFree(void *ptr);

int mwsfcre_DecMallocCnt(MwsfdPly *ply);

/* Sets a new player's stream conditions: the sync mode and, from the display cycle and latency, the three
   vertical-sync times in microseconds. */
// src: DW4 src/cri/mwsfcre.c MWSFCRE_SetCondSfd
void MWSFCRE_SetCondSfd(MwsfdPly *ply, MwsfdCreInf *cprm, int dispCycle, int dispLatency) {
    void *sfd = ply->sfd;
    double exact;
    int nearest;

    SFD_SetCond(sfd, 8, 0);
    SFD_SetCond(sfd, 1, 1);
    SFD_SetCond(sfd, 0, 0);
    SFD_SetCond(sfd, 23, 4);
    exact = dispCycle * dispLatency * 1000 + 0.5;
    nearest = (int)exact;
    nearest = (nearest > exact) ? nearest - 1 : nearest;
    SFD_SetCond(sfd, 45, nearest);
    SFD_SetCond(sfd, 44, nearest);
    SFD_SetCond(sfd, 42, nearest);
    SFD_SetCond(sfd, 15, 2);
    SFD_SetCond(sfd, 51, 0);
    SFD_SetCond(sfd, 14, 0);
    SFD_SetCond(sfd, 28, 0);
    SFD_SetMpvCond(sfd, 5, 0);
}
