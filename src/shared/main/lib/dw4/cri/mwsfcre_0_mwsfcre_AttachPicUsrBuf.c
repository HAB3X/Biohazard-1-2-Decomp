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

extern char E02120501_Internal_Error_mwsfcre_AttachPicUsrBuf[];

extern char E02120502_mwsfcre_AttachPicUsrBuf_usrdatbuf_is_short[];

/* hands the current picture user buffer to SFD; it must hold (nfrmPoolWk + 4) units */
// src: DW4 src/cri/mwsfcre.c mwsfcre_AttachPicUsrBuf
void mwsfcre_AttachPicUsrBuf(MwsfdPly *ply)  {
    MwsfdPicUsrBuf *buf = ply->picUsrBuf;
    char *addr;
    int count;
    int unit;

    if (buf == 0) {
        MWSFSVM_Error(E02120501_Internal_Error_mwsfcre_AttachPicUsrBuf);
        return;
    }
    unit = buf->unit;
    count = ply->cre.nfrmPoolWk + 4;
    addr = buf->addr;
    if (buf->size < count * unit) {
        MWSFSVM_Error(E02120502_mwsfcre_AttachPicUsrBuf_usrdatbuf_is_short);
        return;
    }
    if (MWSFD_GetUsePicUsr() != 1)
        return;
    SFD_SetPicUsrBuf(ply->sfd, addr, count, unit);
}
