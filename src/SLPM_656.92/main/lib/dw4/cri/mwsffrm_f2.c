// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsffrm.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#define E2010801_mwPlyGetFrmSync_inv_hn f2_D_002274A0
#define E202231_mwPlyGetNumSkipDisp_inv_hn D_00227610
#define mwPlyGetFrmSync func_0015D4E0
#include "dw4/cri/sfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply_ob.h" /* Outbreak's layout */
#include "dw4/cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/mwply_ob.h" /* Outbreak's layout of the player handle */
#include "dw4/cri/mwply.h"
#include "dw4/cri/sfh.h"
#include "dw4/cri/sfmpv.h"
#include "dw4/string.h"
#include "dw4/cri/uty.h"
#include "dw4/cri/sud.h"
#include "dw4/cri/cri_mwsfd.h"
#include "dw4/cri/sfd.h"

extern char E2010801_mwPlyGetFrmSync_inv_hn[];

extern char E202231_mwPlyGetNumSkipDisp_inv_hn[];

int MWSFD_GetFrmSync(MwsfdPly *ply);

// src: DW4 src/cri/mwsffrm.c mwPlyGetFrmSync
int mwPlyGetFrmSync(MwsfdPly *ply)  {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(E2010801_mwPlyGetFrmSync_inv_hn);
        return 0;
    }
    return MWSFD_GetFrmSync(ply);
}

int MWSFD_GetFrmSync(MwsfdPly *ply);

// src: DW4 src/cri/mwsffrm.c mwPlyGetNumSkipDisp
int mwPlyGetNumSkipDisp(MwsfdPly *ply)  {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(E202231_mwPlyGetNumSkipDisp_inv_hn);
        return 0;
    }
    return ply->numSkipDisp;
}
