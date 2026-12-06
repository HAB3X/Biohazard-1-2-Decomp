// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfrna.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#define SFD_GetOutPan func_00165F28
#ifdef VERSION_F2   /* File 2's names for these */
#define func_00165F28 SFD_GetOutPan
#endif
#include "dw4/cri/sfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply_ob.h" /* Outbreak's layout */
#include "dw4/cri/mwply_ob.h" /* Outbreak's layout */
#include "dw4/cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/mwply.h"
#include "dw4/cri/cri_mwsfd.h"
#include "dw4/cri/sfd.h"

// src: DW4 src/cri/mwsfrna.c MWSFRNA_GetOutPan
int MWSFRNA_GetOutPan(MwsfdPly *ply, int ch)  {
    return SFD_GetOutPan(ply->sfd, ch);
}

extern int mwrsc_owner;
extern char mwrsc_sfdrsc[];
extern char mwrsc_usrrsc[];
void mwrsc_WaitSprDmaEnd(void);
void MWSPR_SaveSprMem(int spr, int size, void *dst);
void MWSPR_RestoreSprMem(void *src, int size, int spr);
void MWDMA_WaitEnd(int ch);

/* Gives the scratchpad back: saves the movie's 16 KiB and restores the user's. */
void MWRSC_RestoreRsc(void) {
    if (mwrsc_owner != 0) {
        mwrsc_WaitSprDmaEnd();
        MWSPR_SaveSprMem(0, 0x4000, mwrsc_sfdrsc);
        MWDMA_WaitEnd(8);
        MWSPR_RestoreSprMem(mwrsc_usrrsc, 0x4000, 0);
        MWDMA_WaitEnd(9);
        mwrsc_owner = 0;
    }
}

extern int mwrsc_owner;
extern char mwrsc_sfdrsc[];
extern char mwrsc_usrrsc[];
void mwrsc_WaitSprDmaEnd(void);
void MWSPR_SaveSprMem(int spr, int size, void *dst);
void MWSPR_RestoreSprMem(void *src, int size, int spr);
void MWDMA_WaitEnd(int ch);

void MWRSC_SaveRsc(void) {
    if (mwrsc_owner != 1) {
        mwrsc_WaitSprDmaEnd();
        MWSPR_SaveSprMem(0, 0x4000, mwrsc_usrrsc);
        MWDMA_WaitEnd(8);
        MWSPR_RestoreSprMem(mwrsc_sfdrsc, 0x4000, 0);
        MWDMA_WaitEnd(9);
        mwrsc_owner = 1;
    }
}
