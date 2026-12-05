// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwplyprm.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "dw4/cri/mwply.h"
#include "dw4/cri/lsc.h"
#include "dw4/cri/cri_mwsfd.h"
#include "dw4/cri/sfd.h"

int MWSFD_IsEnableHndl(MwsfdPly *ply);

/* While playing, the SFD handle's state refines the player's: 4 and 6 read as playback end (2), a
 * negative state as an error (4). */
extern char D_00221198[];

// src: DW4 src/cri/mwplyprm.c mwSfdGetStat
int mwSfdGetStat(MwsfdPly *ply)  {
    int stat;
    int sfdStat;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFLIB_SetErrCode(-12);
        MWSFSVM_Error(D_00221198 /* "W2004 mwSfdGetStat: handle is invalid" */);
        return 0;
    }
    stat = ply->stat;
    if (stat == 2) {
        sfdStat = SFD_GetHnStat(ply->sfd);
        if (sfdStat == 4 || sfdStat == 6) {
            return 2;
        }
        return (sfdStat < 0) ? 4 : 1;
    }
    return stat;
}
