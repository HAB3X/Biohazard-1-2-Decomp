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

void mwPlyStartSeamless(MwsfdPly *ply);

void mwPlySetLpFlg(MwsfdPly *ply, int loop);

void mwPlyEntryAfs(MwsfdPly *ply, int patid, int fid);

extern char D_00221FB0[];

// src: DW4 src/cri/mwsflsc.c mwPlyStartAfsLp
void mwPlyStartAfsLp(MwsfdPly *ply, int patid, int fid)  {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00221FB0 /* "E1122632: mwPlyStartAfsLp: handle is invalid." */);
        return;
    }
    LSC_Stop(ply->lsc);
    mwPlyEntryAfs(ply, patid, fid);
    mwPlySetLpFlg(ply, 1);
    mwPlyStartSeamless(ply);
}
