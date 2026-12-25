// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > sofdec > mwplyprm_0_mwPlyGetAdxtHn_f1.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwplyprm.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */

#include "cri/cri_mwsfd.h"

void *MWSFD_GetAdxtHn(MwsfdPly *ply);

extern char D_00220F88[];

/* Gives the sound player (CRI's ADX player, ADXT) that plays a movie's sound track. 0 with an error report for an
   invalid player. No code in File 1 calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 1 only.
   Versions: Japanese. */
// src: DW4 src/cri/mwplyprm.c mwPlyGetAdxtHn
void *mwPlyGetAdxtHn(MwsfdPly *ply)  {
    if (!MWSFD_IsEnableHndl(ply)) {
        MWSFSVM_Error(D_00220F88 /* "E1122639: mwPlyGetAdxtHn: handle is invalid." */);
        return 0;
    }
    return MWSFD_GetAdxtHn(ply);
}
