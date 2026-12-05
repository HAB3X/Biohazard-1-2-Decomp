// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsflsc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "dw4/cri/mwply.h"
#include "dw4/cri/lsc.h"
#include "dw4/stdio.h"
#include "dw4/string.h"
#include "dw4/cri/cri_mwsfd.h"
#include "dw4/cri/sfd.h"
#include "dw4/cri/cri_adxf.h"

void mwPlySetLpFlg(MwsfdPly *ply, int loop);

void mwPlyReleaseSeamless(MwsfdPly *ply);

extern char D_00221EE0[];

// src: DW4 src/cri/mwsflsc.c mwPlyReleaseLp
void mwPlyReleaseLp(MwsfdPly *ply)  {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00221EE0 /* "E1122631: mwPlyReleaseLp: handle is invalid." */);
        return;
    }
    mwPlySetLpFlg(ply, 0);
    mwPlyReleaseSeamless(ply);
}

void mwPlyReleaseSeamless(MwsfdPly *ply);
