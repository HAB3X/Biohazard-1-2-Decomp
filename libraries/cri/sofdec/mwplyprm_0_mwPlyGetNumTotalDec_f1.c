// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > sofdec > mwplyprm_0_mwPlyGetNumTotalDec_f1.c */
/* CRI Sofdec player: how many pictures have been decoded. From Digimon World 4's decomp (crashbashash/DW4_Decomp, used
   with the author's permission): src/cri/mwplyprm.c.
   The words these comments use are explained in libraries/README.md. */

#include "cri/sfd_ob.h" /* Outbreak's layout */
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "cri/mwply_ob.h" /* Outbreak's layout of the player handle */

void MWSFD_GetPlyInf(MwsfdPly *ply, SfdPlyInf *inf);

extern char D_002212A8[];

/* Gives how many pictures a movie player has decoded. 0 with an error report for an invalid player. No code in File 1
   calls it.
   Name: from Capcom Fighting Evolution's symbol table (CRI's own name). */
// src: DW4 src/cri/mwplyprm.c mwPlyGetNumTotalDec
int mwPlyGetNumTotalDec(MwsfdPly *ply)  {
    SfdPlyInf inf;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_002212A8 /* "E1122620: mwPlyGetNumTotalDec: handle is invalid." */);
        return 0;
    }
    MWSFD_GetPlyInf(ply, &inf);
    return inf.numTotalDec;
}
