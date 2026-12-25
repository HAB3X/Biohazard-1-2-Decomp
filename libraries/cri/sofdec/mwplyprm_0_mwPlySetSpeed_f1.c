// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > sofdec > mwplyprm_0_mwPlySetSpeed_f1.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwplyprm.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */

#include "cri/cri_mwsfd.h"
#include "cri/sfd.h"

extern char D_002214C8[];

/* Sets how fast a movie plays, in thousandths: 1,000 is normal speed, 500 half speed. An invalid player is reported as
   an error. No code in File 1 calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 1 only.
   Versions: Japanese. */
// src: DW4 src/cri/mwplyprm.c mwPlySetSpeed
void mwPlySetSpeed(MwsfdPly *ply, int speed)  {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_002214C8 /* "E302251: mwPlySetSpeed: handle is invalid." */);
        return;
    }
    SFD_SetSpeed(mwPlyGetSfdHn(ply), speed);
}
