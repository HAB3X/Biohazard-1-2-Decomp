// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsffrm.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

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

extern char E301271_mwsffrm_DecideFrmType_Invalid_Pstruct[];

extern char E1122615_mwPlyRelCurFrm_inv_hn[];

extern char E202231_mwPlyGetNumSkipDisp_inv_hn[];

int MWSFD_IsEnablePicUsr(MwsfdPly *ply);

int mwsffrm_DecideFrmType(MwsfdPly *ply, SfdFrameInfo *frm);

// src: DW4 src/cri/mwsffrm.c mwsffrm_DecideFrmType
int mwsffrm_DecideFrmType(MwsfdPly *ply, SfdFrameInfo *frm)  {
    int ret = 0;

    switch ((unsigned int)frm->picture_structure) {
    case 1:
    case 2:
        ret = 2;
        break;
    case 3:
        if (frm->progressive_frame == 0)
            ret = 2;
        break;
    case 0:
    default:
        MWSFSVM_Error(E301271_mwsffrm_DecideFrmType_Invalid_Pstruct);
        break;
    }
    if (MWSFD_GetUsePicUsr() == 1 && MWSFD_IsFrmDivField(ply) == 1)
        ret = 2;
    return ret;
}

// src: DW4 src/cri/mwsffrm.c MWSFD_GetPicUsrDat
void MWSFD_GetPicUsrDat(MwsfdPly *ply, char **ud, int *udsize)  {
    char *data = ply->ud;
    int size = ply->udsize;

    *udsize = size;
    *ud = data;
}

// src: DW4 src/cri/mwsffrm.c MWSFD_IsEnablePicUsr
int MWSFD_IsEnablePicUsr(MwsfdPly *ply)  {
    return ply->ud != 0;
}

// src: DW4 src/cri/mwsffrm.c mwPlyRelCurFrm
void mwPlyRelCurFrm(MwsfdPly *ply)  {
    int limit;
    int count;
    void *frm;
    void *sfd;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(E1122615_mwPlyRelCurFrm_inv_hn);
        return;
    }
    limit = ply->limit;
    count = ply->count;
    frm = ply->curFrm;
    sfd = mwPlyGetSfdHn(ply);
    if (count < limit) {
        SFD_RelFrm(sfd, frm);
        ply->limit = ply->count = ply->count + 1;
    }
}

/* the counter advanced by one while below its limit, the counter at the limit, 0 past it */
// src: DW4 src/cri/mwsffrm.c MWSFD_GetLastFrmCnt
int MWSFD_GetLastFrmCnt(MwsfdPly *ply)  {
    int limit = ply->limit;
    int count = ply->count;
    int next;

    if (count < limit)
        next = count + 1;
    else if (limit == count)
        next = count;
    else
        next = 0;
    return next;
}

// src: DW4 src/cri/mwsffrm.c mwPlyGetNumSkipDisp
int mwPlyGetNumSkipDisp(MwsfdPly *ply)  {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(E202231_mwPlyGetNumSkipDisp_inv_hn);
        return 0;
    }
    return ply->numSkipDisp;
}

void MWSFFRM_ClearColAdj(MwsfdPly *ply) {
    int *adj = (int *)((char *)ply + 0xB4);

    adj[0] = 0;
    adj[1] = 0;
    MWSFSFX_SetColAdj(ply, 0);
}

int MWSFD_IsUseColAdj(char *ply) {
    int *adj = (int *)(ply + 0xB4);
    int a = adj[0];
    int b = adj[1];
    int use = 0;

    if (a == 1) {
        use = b == a;
    }
    return use;
}
