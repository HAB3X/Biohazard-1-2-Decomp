// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsffrm.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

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

extern char E1122629_mwPlySetFrmSync_inv_hn[];

void mwply_GetFrmUsrData(MwsfdPly *ply, SfdFrameInfo *frm, MwsfdFrm *out) __asm__("mwsffrm_SetPicUsrInf");

void mwply_GetFrmUsrData(MwsfdPly *ply, SfdFrameInfo *frm, MwsfdFrm *out);

// src: DW4 src/cri/mwsffrm.c mwPlySetFrmSync
void mwPlySetFrmSync(MwsfdPly *ply, int frmSync)  {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(E1122629_mwPlySetFrmSync_inv_hn);
        return;
    }
    ply->frmSync = frmSync;
}

/* the frame's user data without its 4-byte header; none while picture user data is off or the
 * player still uses its system buffer */
// src: DW4 src/cri/mwsffrm.c mwply_GetFrmUsrData
void mwply_GetFrmUsrData(MwsfdPly *ply, SfdFrameInfo *frm, MwsfdFrm *out)  {
    MwsfdPicUsrBuf *sys = &ply->sysPicUsrBuf;
    MwsfdPicUsrBuf *cur = ply->picUsrBuf;
    char *data = frm->picUsr->data;
    int size = frm->picUsr->len;

    if (MWSFD_GetUsePicUsr() != 1 || cur == sys) {
        out->usrdat = 0;
        out->usrdatlen = 0;
        return;
    }
    if (data != 0 && size >= 5) {
        data += 4;
        size -= 4;
    }
    out->usrdat = data;
    out->usrdatlen = size;
}
