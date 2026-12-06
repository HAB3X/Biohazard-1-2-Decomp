// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsfx.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#include "dw4/cri/sfx_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply_ob.h" /* Outbreak's layout */
#include "dw4/cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/mwply_ob.h" /* Outbreak's layout of the player handle */
#include "dw4/cri/mwply.h"
#include "dw4/cri/sfx.h"
#include "dw4/string.h"
#include "dw4/cri/cri_mwsfd.h"
#include "dw4/cri/sfd.h"
#include "dw4/cri/sj.h"

extern char D_002218A0[];

extern char D_002218D8[];

extern char D_00221920[];

// src: DW4 src/cri/mwsfsfx.c mwPlyFxSetCompoMode
void mwPlyFxSetCompoMode(MwsfdPly *ply, int mode)  {
    int compo = mode;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_002218A0 /* "E201214: mwPlyFxSetCompoMode: handle is invalid." */);
        return;
    }
    if (ply->addInfSj == 0) {
        if (mode == 0x101) {
            MWSFSVM_Error(D_002218D8 /* "E204011: mwPlyFxSetCompoMode: COMPO_Z needs setting in MWPLY Creation." */);
            return;
        }
        if (mode == 0) {
            MWSFSVM_Error(D_00221920 /* "E204012: mwPlyFxSetCompoMode: COMPO_AUTO needs setting in MWPLY Creation." */);
            return;
        }
    }
    MWSFSFX_SetCompoMode(ply, compo); /* Outbreak's takes the mode as it is */
}

void MWSFSFX_SetCompoMode(MwsfdPly *ply, int mode);

/* The luminance-key parameters of the sfx: the first two come back as they are, the key as 1 only when it was 1.
   The key goes out through the enum type (MwsfdLumiKey), so its store does not alias the int stores. */
// src: DW4 src/cri/mwsfsfx.c mwPlyFxGetLumiPrm
void mwPlyFxGetLumiPrm(MwsfdPly *ply, int *first, int *second, MwsfdLumiKey *flag)  {
    int a;
    int b;
    int c;
    MwsfdLumiKey fl;

    SFX_GetALumiPrm(MWSFSFX_GetSfxHn(ply), &a, &b, &c);
    /* match: the block as a do/while (0) is what keeps the load of b behind the xori; written plainly the two swap. */
    do {
        fl = (c ^ 1) != 0 ? 0 : c;
        *first = a;
        *flag = fl;
        *second = b;
    } while (0);
}
