// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwplyprm_0_mwPlyGetSyncMode.c */
/* CRI Sofdec player: what the picture is timed by.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwplyprm.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_mwsfd.h"
#include "cri/sfd.h"

#define SFD_COND_SYNC_MODE 15
#define MWSFD_SYNC_NONE 0
#define MWSFD_SYNC_VSYNC 1
#define MWSFD_SYNC_AUDIO 2

extern char D_002211F0[];
extern char D_00221220[];

/* Says what a movie's pictures keep time with: 0 nothing, 1 the screen refresh (each TV picture, 60 a second), 2 the
   sound. -1 with an error report for an invalid player or an unknown setting. No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwplyprm.c mwPlyGetSyncMode
int mwPlyGetSyncMode(MwsfdPly *ply) {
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
