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

extern char E2053001_MWSFD_Malloc_cnt_over[];

void *MWSFD_Malloc(MwsfdPly *ply, int size);

void *mwsfcre_OrgMalloc(MwsfdPly *ply, int size);

void *mwsfcre_UsrMalloc(int size);

int mwsfcre_IncMallocCnt(MwsfdPly *ply);

/* from the player's pool when it has one, else through the installed malloc function; each block is
 * recorded for mwsfcre_AllFree */
// src: DW4 src/cri/mwsfcre.c MWSFD_Malloc
void *MWSFD_Malloc(MwsfdPly *ply, int size)  {
    void *block;

    if (ply->mallocCnt >= MWSFD_MALLOC_MAX) {
        MWSFSVM_Error(E2053001_MWSFD_Malloc_cnt_over);
        return 0;
    }
    if (size < 0) {
        return 0;
    }
    if (ply->pool.base != 0) {
        block = mwsfcre_OrgMalloc(ply, size);
    } else {
        block = mwsfcre_UsrMalloc(size);
    }
    if (block != 0) {
        ply->mallocBlk[ply->mallocCnt] = block;
        mwsfcre_IncMallocCnt(ply);
    }
    return block;
}

void *mwsfcre_OrgMalloc(MwsfdPly *ply, int size);

void *mwsfcre_UsrMalloc(int size);

int mwsfcre_IncMallocCnt(MwsfdPly *ply);
