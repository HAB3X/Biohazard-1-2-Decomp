// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsfx.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#define MWSFD_SetMaxAlpha func_00162108
#define SFX_GetTypeCcs func_0017D368
#define SFX_GetTypeDivField func_0017D348
#define SFX_SetColAdj func_0017D120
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

void *MWSFSFX_GetSfxHn(MwsfdPly *ply);

// src: DW4 src/cri/mwsfsfx.c MWSFSFX_SetColAdj
void MWSFSFX_SetColAdj(MwsfdPly *ply, int value)  {
    SFX_SetColAdj(ply->sfx, value);
}

// src: DW4 src/cri/mwsfsfx.c MWSFSFX_IsFrmCcs
int MWSFSFX_IsFrmCcs(MwsfdPly *ply)  {
    return SFX_GetTypeCcs(ply->sfx);
}

// src: DW4 src/cri/mwsfsfx.c MWSFD_IsFrmDivField
int MWSFD_IsFrmDivField(MwsfdPly *ply)  {
    return SFX_GetTypeDivField(ply->sfx);
}

extern char D_00228928[];

// src: DW4 src/cri/mwsfsfx.c MWSFD_SetMaxAlpha
void MWSFD_SetMaxAlpha(MwsfdPly *ply, int value)  {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00228928 /* "E304162: MWSFD_GetMaxAlpha: handle is invalid." */);
        return;
    }
    SFX_SetMaxAlpha(MWSFSFX_GetSfxHn(ply), value);
}
