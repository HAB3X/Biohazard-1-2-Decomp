// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > sofdec > mwplyprm_0_mwPlyGetNumVideoCh_f1.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwplyprm.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */

#include "cri/cri_mwsfd.h"
#include "cri/sfd.h"

void MWSFD_GetMvInf(MwsfdPly *ply, SfdMvInf *inf);

extern char D_00221138[];

/* Gives how many picture tracks a movie has. -1 with an error report for an invalid player.
   Games: File 1 only.
   Versions: Japanese. */
// src: DW4 src/cri/mwplyprm.c mwPlyGetNumVideoCh
int mwPlyGetNumVideoCh(MwsfdPly *ply)  {
    SfdMvInf inf;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00221138 /* "E2080802 mwPlyGetNumVideoCh: handle is invalid." */);
        return -1;
    }
    MWSFD_GetMvInf(ply, &inf);
    return inf.videoBound;
}
