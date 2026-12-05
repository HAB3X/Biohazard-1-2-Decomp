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
#define SFD_COND_SYNC_MODE 15
#define MWSFD_SYNC_NONE 0
#define MWSFD_SYNC_VSYNC 1
#define MWSFD_SYNC_AUDIO 2

int MWSFD_IsEnableHndl(MwsfdPly *ply);

extern char D_002211F0[];

extern char D_00221220[];

// src: DW4 src/cri/mwplyprm.c mwPlyGetSyncMode
int mwPlyGetSyncMode(MwsfdPly *ply)  {
    int value;
    int mode;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_002211F0 /* "E2010802: mwPlyGetSyncMode: handle is invalid." */);
        return -1;
    }
    SFD_GetCond(ply->sfd, SFD_COND_SYNC_MODE, &value);
    switch (value) {
    case 0:
        mode = MWSFD_SYNC_NONE;
        break;
    case 1:
        mode = MWSFD_SYNC_VSYNC;
        break;
    case 2:
        mode = MWSFD_SYNC_AUDIO;
        break;
    default:
        MWSFSVM_Error(D_00221220 /* "E2010803: mwPlyGetSyncMode: mode is invalid." */);
        mode = -1;
        break;
    }
    return mode;
}
